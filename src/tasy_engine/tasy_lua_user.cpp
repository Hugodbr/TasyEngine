#include "tasy_lua_user.hpp"

#include <tasy_lua_binder.hpp>
#include "tasy_engine.hpp"
#include <2d_rendering/components/tasy_panel.hpp>
#include <filesystem>
#include <algorithm>
#include <unordered_map>


bool tasy::lua_user::init() {
    if (!tasy::LuaBinder::init_lua(lua_state.value()))
        return false;

    return true;
}

bool tasy::lua_user::load_level_ok(tasy::engine* engine, const std::string& level)
{
    std::vector<tasy::entity> li;
    sol::table nivel_data;
    try {
        nivel_data = lua_state.value().script_file(level);
    }
    catch (const sol::error& e) {
        std::cout << std::string("[load_level] No se pudo cargar el archivo Lua: '") + level + "'\n"
            + "  Error:             " + e.what();
        return false;
    }

    sol::object config = nivel_data["Environment"];
    if (config.valid() && config.is<sol::table>()) {
        load_lua_configuration(engine, config.as<sol::table>());
    }

    for (int i = 1; i <= (int)nivel_data.size(); i++) {
        sol::object entry_obj = nivel_data[i];
        if (!entry_obj.valid() || !entry_obj.is<sol::table>()) continue;

        #ifdef _DEBUG
        // std::cout << "Loading Entity: " << i << '\n';
        #endif

        sol::table entry = entry_obj.as<sol::table>();

        tasy::entity entity;

        auto prefab = entry.get<sol::optional<std::string>>("prefab");

        if (!prefab) {
            entity = engine->create_entity();
        }
        else {
            auto ent = instantiate_ok(engine, *prefab, 1);

            if (!ent) {
                std::cout << "Prefab: '" << *prefab << "'\n"
                    << "Could not be loaded";
                return false;
            }

            entity = *ent;
        }

        // componentes inline
        //sol::table components_lua = entry["components"];
        std::unordered_set<std::string> parsed_component_names;
        if (auto components = entry.get<sol::optional<sol::table>>("components")) {
            if (!lua_component_registry.parse_lua_components(*components, entity, parsed_component_names, 1)) {
                return false;
            }
        }
        else {
            std::cout << "ERROR: This entity has no components key. "
                "If this entity has no components, or they are all given by a prefab "
                "you may ignore this. Otherwise check if all your entities have "
                "components={comp1,comp2...}, and not only {comp1,comp2...}\n";
        }
        
        //Check if it has any other key (IF SO WE SUSPECT SOMETHING IS WRONG)
        bool has_other_entries =
            std::any_of(entry.begin(), entry.end(), [](auto&& kv) {
            sol::object key = kv.first;
            return key.is<std::string>()
                && key.as<std::string>() != "prefab"
                && key.as<std::string>() != "components";
                });
        if (has_other_entries) {
            std::cout << "ERROR: This entity has more keys than expected. ";
                
            return false;
        }

        if (!check_physics_invariants(parsed_component_names)) {
            return false;
        }

        li.push_back(entity);
    }

    current_level_entities.push(li);
    return true;
}

void tasy::lua_user::unload_all_levels(tasy::engine* engine)
{
    while (unload_level_ok(engine));
}

void tasy::lua_user::unload_level(tasy::engine* engine)
{
    tasy::debugbreak_fail_if(!unload_level_ok(engine), "Scene could not be unloaded, because there was none to begin with");
}

bool tasy::lua_user::unload_level_ok(tasy::engine* engine)
{
    if (!current_level_entities.empty()) {
        std::vector<tasy::panel> panels_to_erase{};
        for (tasy::entity ent : current_level_entities.top()) {
            const auto maybe_panel = engine->find_component_ok<tasy::panel_identifier>(ent);
            if (maybe_panel.has_value()) {
                panels_to_erase.push_back(maybe_panel.value().get().id);
            }
            engine->erase_entity(ent);
        }
        // for (auto pan : panels_to_erase) {
        //     engine->erase_panel(pan);
        // }
        // (void)panels_to_erase; // BUG! We are collecting the panels to erase, but we are not able to erase them.
        // std::cout << "\x1B[33m""[unload_level_ok] warning""\x1B[0m"": Panels are not being erased when unloading a level. This is an issue\n";
        for (const auto pan : panels_to_erase) {
            engine->erase_panel_ok(pan);
        }
        current_level_entities.top().clear();
        current_level_entities.pop();
        return true;
    }
    return false;
}

void tasy::lua_user::load_lua_configuration(tasy::engine* engine, sol::table config_data) {

    // Cargamos el SkyDome (Si existe en el archivo Lua)
    if (config_data["sky_dome"].valid()) {
        sol::table sky_dome = config_data["sky_dome"];
        if (!sky_dome.empty()) {

            // Usamos .get_or() por si a tu amiga se le olvida poner un par�metro, que tenga valores por defecto y no crashee
            std::string textura = sky_dome.get_or("textura", std::string("assets/2D/tiling.png"));
            float curvatura = sky_dome.get_or("curvatura", 30.0f);
            float repeticion = sky_dome.get_or("repeticion", 1.0f);

            engine->set_sky_dome(textura, curvatura, repeticion);
        }

        // FIXME: investigate why `level["Configuration"].sky_plane` is missing in the Lua table.
        auto sky_plane_maybe = config_data.get<std::optional<sol::table>>("sky_plane");
        // sol::table sky_plane = config_data["sky_plane"];
        if (sky_plane_maybe.has_value()) {
            auto sky_plane = sky_plane_maybe.value();
            std::string textura = sky_plane.get_or("textura", std::string("assets/2D/tiling.png"));
            //Entre 0 y 1
            float curvatura = sky_plane.get_or("curvatura", 0.0f);
            float scale = sky_plane.get_or("escala", 1000.0f);
            float distance = sky_plane.get_or("distancia", 4000.0f);
            bool draw_first = sky_plane.get_or("dibujar_primero", true);
            int x_segments = sky_plane.get_or("segmentos_en_x", 1);
            int y_segments = sky_plane.get_or("segmentos_en_y", 1);
            float tiling = sky_plane.get_or("repeticion", 100.0f);

            engine->set_sky_plane(textura, scale, tiling, distance, curvatura, draw_first, x_segments, y_segments);
        }
    }

    // estaria bien para un futuro a�adir aqui gravedad
    // a�adir en Lua 'gravedad = -9.8'
    // if (config_data["gravedad"].valid()) { ... }
}

void tasy::lua_user::destroy() {
    lua_component_registry.destroy();

    lua_state.reset();
}

bool tasy::lua_user::check_physics_invariants(const std::unordered_set<std::string>& c)
{
    const auto has = [&c](const char* name) { return c.count(name) != 0; };

    if (has("rigidbody_dynamic")) {
        if (!has("position") || !has("orientation") || !has("velocity") || !has("acceleration")) {
            std::cout << "ERROR: entity has RigidBody but is missing Position/Orientation/Velocity/Acceleration\n";
            return false;
        }
        // cant have other rigidbody types
        if (has("rigidbody_kinematic") || has("rigidbody_static")) {
            std::cout << "ERROR: entity has RigidBody but has more than one type of RigidBody\n";
            return false;
        }
    }
    else if (has("rigidbody_kinematic")) {
        if (!has("position") || !has("orientation") || !has("velocity") || !has("acceleration")) {
            std::cout << "ERROR: entity has RigidBody but is missing Position/Orientation/Velocity/Acceleration\n";
            return false;
        }
        // cant have other rigidbody types
        if (has("rigidbody_dynamic") || has("rigidbody_static")) {
            std::cout << "ERROR: entity has RigidBody but has more than one type of RigidBody\n";
            return false;
        }
    }
    else if (has("rigidbody_static")) {
        if (!has("position") || !has("orientation")) {
            std::cout << "ERROR: entity has RigidBody but is missing Position/Orientation\n";
            return false;
        }
        else if (has("velocity") || has("acceleration")) {
            std::cout << "ERROR: entity has RigidBody but is not supposed to have Velocity/Acceleration\n";
            return false;
        }
        // cant have other rigidbody types
        if (has("rigidbody_dynamic") || has("rigidbody_kinematic")) {
            std::cout << "ERROR: entity has RigidBody but has more than one type of RigidBody\n";
            return false;
        }
    }

    // if has collider or sensor auto fit must have aabb component
    if (has("collider_autofit") || has("sensor_fit_with_offset")) {
        if (!has("rendering_entity_descriptor_aabb")) {
            std::cout << "ERROR: entity has collider_auto_fit or sensor_auto_fit but is missing AABB\n";
            return false;
        }
        // it should have a collider or a sensor also
        if (!(has("collider_box") || has("collider_sphere") || has("collider_capsule") || has("sensor_box") || has("sensor_sphere") || has("sensor_capsule"))) {
            std::cout << "ERROR: entity has collider_auto_fit or sensor_auto_fit but is missing a collider or a sensor\n";
            return false;
        }
    }

    // cant have different collider types or different sensor types
    if (has("collider_box") && (has("collider_sphere") || has("collider_capsule"))) {
        std::cout << "ERROR: entity has more than one type of collider\n";
        return false;
    }
    else if (has("collider_sphere") && (has("collider_box") || has("collider_capsule"))) {
        std::cout << "ERROR: entity has more than one type of collider\n";
        return false;
    }
    else if (has("collider_capsule") && (has("collider_box") || has("collider_sphere"))) {
        std::cout << "ERROR: entity has more than one type of collider\n";
        return false;
    }

    // same for sensors
    if (has("sensor_box") && (has("sensor_sphere") || has("sensor_capsule"))) {
        std::cout << "ERROR: entity has more than one type of sensor\n";
        return false;
    }
    else if (has("sensor_sphere") && (has("sensor_box") || has("sensor_capsule"))) {
        std::cout << "ERROR: entity has more than one type of sensor\n";
        return false;
    }
    else if (has("sensor_capsule") && (has("sensor_box") || has("sensor_sphere"))) {
        std::cout << "ERROR: entity has more than one type of sensor\n";
        return false;
    }

    // if have a sensor or a collider, must have a rigidbody
    if ((has("collider_box") || has("collider_sphere") || has("collider_capsule") || has("sensor_box") || has("sensor_sphere") || has("sensor_capsule")) &&
        !(has("rigidbody_dynamic") || has("rigidbody_kinematic") || has("rigidbody_static"))) {
        std::cout << "ERROR: entity has a collider or sensor but is missing a RigidBody\n";
        return false;
    }

    return true;
}

bool tasy::lua_user::validate_components_table(const sol::table& components, const std::string& file_path)
{
    std::unordered_set<std::string> names;
    for (auto& pair : components) {
        if (!pair.first.is<std::string>()) continue;
        names.insert(pair.first.as<std::string>());
    }

    if (!check_physics_invariants(names)) {
        std::cout << "ERROR [" << file_path << "]: failed physics invariants\n";
        return false;
    }
    return true;
}

bool tasy::lua_user::validate_lua_assets_ok(const std::string& root_dir)
{
    bool all_ok = true;

    for (const auto& dir_entry : std::filesystem::recursive_directory_iterator(root_dir)) {
        if (!dir_entry.is_regular_file() || dir_entry.path().extension() != ".lua") continue;

        const std::string file_path = dir_entry.path().string();

        // if (!check_no_duplicate_component_keys(file_path)) all_ok = false;

        sol::object result;
        try {
            result = lua_state.value().script_file(file_path);
        }
        catch (const sol::error& e) {
            std::cout << "ERROR [" << file_path << "]: " << e.what() << "\n";
            all_ok = false;
            continue;
        }

        if (!result.valid() || !result.is<sol::table>()) continue; // not entity data, nothing to validate
        sol::table root_table = result.as<sol::table>();

        const bool is_level_array = root_table[1].valid() && root_table[1].is<sol::table>();
        if (is_level_array) {
            for (int i = 1; i <= (int)root_table.size(); ++i) {
                sol::object entry_obj = root_table[i];
                if (!entry_obj.valid() || !entry_obj.is<sol::table>()) continue;

                sol::table entry = entry_obj.as<sol::table>();
                if (auto components = entry.get<sol::optional<sol::table>>("components")) {
                    if (!validate_components_table(*components, file_path)) all_ok = false;
                }
            }
        }
        else {
            const bool looks_like_components = std::any_of(root_table.begin(), root_table.end(), [&](auto&& kv) {
                sol::object key = kv.first;
                return key.is<std::string>() && lua_component_registry.is_registered(key.as<std::string>());
            });
            if (looks_like_components && !validate_components_table(root_table, file_path)) {
                all_ok = false;
            }
        }
    }

    return all_ok;
}

tasy::entity tasy::lua_user::instantiate(tasy::engine* engine, const std::string& path, int level)
{
    for (int i = 0; i < level; ++i) {
        std::cout << "    ";
    }

    #ifdef _DEBUG
    // std::cout << "Loading prefab : \n";
    #endif
    
    sol::table prefab = lua_state.value().script_file(path);
    tasy::entity entity = engine->create_entity();

    std::unordered_set<std::string> parsed_component_names;
    if (!lua_component_registry.parse_lua_components(prefab, entity, parsed_component_names, level+1)) {
		engine->erase_entity(entity);
        throw std::runtime_error("Components could not be parsed correctly");
    }

    return entity;
}

std::optional<tasy::entity> tasy::lua_user::instantiate_ok(tasy::engine* engine, const std::string& path, int level)
{
    try {
        auto inst = instantiate(engine, path, level);
        return inst;
    }
    catch (...) {
        return std::nullopt;
    }
}

