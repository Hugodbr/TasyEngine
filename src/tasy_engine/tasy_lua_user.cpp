#include "tasy_lua_user.hpp"

#include <tasy_lua_binder.hpp>
#include "tasy_engine.hpp"



bool tasy::lua_user::init() {
    if (!tasy::LuaBinder::init_lua(lua_state.value()))
        return false;

    return true;
}

void tasy::lua_user::load_level(tasy::engine* engine, const std::string& level)
{
    std::vector<tasy::entity> li;
    sol::table nivel_data;
    try {
        nivel_data = lua_state.value().script_file(level);
    }
    catch (const sol::error& e) {
        tasy::debugbreak_fail_message(
            std::string("[load_level] No se pudo cargar el archivo Lua: '") + level + "'\n"
            + "  Error:             " + e.what()
        );
    }

    sol::object config = nivel_data["Configuracion"];
    if (config.valid() && config.is<sol::table>()) {
        load_lua_configuration(engine, config.as<sol::table>());
    }

    for (int i = 1; i <= (int)nivel_data.size(); i++) {
        sol::object entry_obj = nivel_data[i];
        if (!entry_obj.valid() || !entry_obj.is<sol::table>()) continue;

        sol::table entry = entry_obj.as<sol::table>();

        tasy::entity entity;

        // prefab
        sol::object prefab = entry["prefab"];
        if (prefab.valid() && prefab.is<std::string>()) {
            entity = instantiate(engine, prefab.as<std::string>());
        }
        else {
            entity = engine->create_entity();
        }

        // componentes inline
        sol::table components_lua = entry["components"];
        if (components_lua.valid()) {
            lua_component_registry.parse_lua_components(components_lua, entity);
        }
        li.push_back(entity);
    }

    current_level_entities.push(li);
}

void tasy::lua_user::unload_level(tasy::engine* engine)
{
    for (tasy::entity ent : current_level_entities.top()) {
        engine->erase_entity(ent);
    }
    current_level_entities.top().clear();
    current_level_entities.pop();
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

tasy::entity tasy::lua_user::instantiate(tasy::engine* engine, const std::string& path)
{
    sol::table prefab = lua_state.value().script_file(path);
    tasy::entity entity = engine->create_entity();

    lua_component_registry.parse_lua_components(prefab, entity);

    return entity;
}

