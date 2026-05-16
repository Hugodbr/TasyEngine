#include "tasy_rendering_backend_ogre.hpp"
#include <tasy_error.hpp>
#include <iostream>
#include <filesystem>
#include <tasy_error.hpp>
#include <OgreNode.h>
#include <tasy_path_utilities.hpp>
#include "utils/tasy_rendering_ogre_path_loading.hpp"
#include <OgrePlugin.h>

#include <string>
#include <iostream>
#include <cassert>

namespace tasy{
    rendering_backend_ogre::rendering_backend_ogre()
    : root{new Ogre::Root()} {}

    LRESULT CALLBACK rendering_backend_ogre::window_procedure(HWND hwnd, UINT msg, WPARAM wparam, LPARAM lparam) {
        auto* data =
            reinterpret_cast<window_procedure_userdata*>(GetWindowLongPtr(hwnd, GWLP_USERDATA));

        if (!data) {
            return DefWindowProc(hwnd, msg, wparam, lparam);
        }

        switch (msg) {
        case WM_CLOSE:
            data->close_requested = true;
            return 0;

        case WM_SIZE:
            if (data->self) {
                data->self->handle_window_resized();
            }
            break;
        }

        return CallWindowProc(data->previous_procedure, hwnd, msg, wparam, lparam);
        /*
        auto* data =
            reinterpret_cast<window_procedure_userdata*>(GetWindowLongPtr(hwnd, GWLP_USERDATA));
        if (msg == WM_CLOSE) {
            data->close_requested = true;
            return 0;
        }
        return CallWindowProc(data->previous_procedure, hwnd, msg, wparam, lparam);
    */
    }
    bool rendering_backend_ogre::init_ogre(){
        std::cout << "Ogre Root: " << static_cast<const void*>(&root) << std::endl;
        // set up resources
        // Load resource paths from config file
        Ogre::ConfigFile configuration_file{};

        if (!std::filesystem::exists("resources.cfg")) {
            std::cerr << "Error cargando resources.cfg:\n";
            return false;
        }

        configuration_file.load("resources.cfg");

        // Go through all sections & settings in the file
        const Ogre::ConfigFile::SettingsBySection_ &grouped_settings = configuration_file.getSettingsBySection();

        for (const auto &settings : grouped_settings) {
            const Ogre::String &section_name = settings.first;
            // std::cout << "[RESOURCE]: Section - " << section_name << '\n';
            for (const auto &it : settings.second) {
                const Ogre::String &type_name = it.first;
                const Ogre::String &architecture_name = it.second;
                // std::cout << "\tLocation Type - " << type_name << '\n';
                // std::cout << "\tArchitecture Name - " << architecture_name << '\n';
                
                Ogre::ResourceGroupManager::getSingleton().addResourceLocation(
                    architecture_name, type_name, section_name
                );
            }
            // std::cout << '\n';
        }

        const auto& renderers = root->getAvailableRenderers();
        // for (const auto &rs : renderers) {
        //     std::cout << "[RENDER SYSTEM]: " << rs->getName() << '\n';
        // }
        const auto renderer = std::find_if(renderers.begin(), renderers.end(), [](const auto &renderer){
            return renderer->getName() == "OpenGL 3+ Rendering Subsystem";
        });
        if (renderer == renderers.end()) tasy_unlikely {
            tasy::debugbreak_fail_message(
                "Error: OpenGL 3+ Rendering Subsystem not found among available renderers in call to rendering_backend_ogre::init_ogre"
            );
            return false;
        }
        root->setRenderSystem(*renderer);
        window = root->initialise(true);
        if (!window) {
            std::cerr << "Error: no se pudo inicializar la ventana de Ogre\n";
            return false;
        }
        std::cout << "Ogre Render Window: " << static_cast<const void*>(window) << std::endl;
        
    #ifdef OGRE_BUILD_COMPONENT_RTSHADERSYSTEM
        if (Ogre::RTShader::ShaderGenerator::initialize()) {
            auto &shader_generator = Ogre::RTShader::ShaderGenerator::getSingleton();
            shader_technique_solver = new OgreSetib::SGTechniqueResolverListener{&shader_generator};
            Ogre::MaterialManager::getSingleton().addListener(shader_technique_solver);
        } else {
            tasy::debugbreak_fail_message(
                "Fatal error: Could not initialize Runtime Shader Generator."
			);
            return false;
        }
    #endif


        window_handler = nullptr;
        window->getCustomAttribute("WINDOW", &window_handler);
        if (!window_handler) {
            std::cerr << "Error: no se pudo obtener el WNDPROC original\n";
            return false;
        }

        data = window_procedure_userdata{
            reinterpret_cast<WNDPROC>(GetWindowLongPtr(window_handler, GWLP_WNDPROC)),
            false,
            this
        };

        SetWindowLongPtr(window_handler, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(&data));
        SetWindowLongPtr(window_handler, GWLP_WNDPROC, reinterpret_cast<LONG_PTR>(window_procedure));

        /*
        if (!SetWindowLongPtr(window_handler, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(&data))) {
            std::cerr << "Error: no se pudo asignar GWLP_USERDATA\n";
            return false;
        }
        if (!SetWindowLongPtr(window_handler, GWLP_WNDPROC, reinterpret_cast<LONG_PTR>(window_procedure))) {
            std::cerr << "Error: no se pudo reemplazar el WNDPROC\n";
            return false;
        }
        */
        Ogre::ResourceGroupManager::getSingleton().initialiseAllResourceGroups();

        //UI----------------------------------------------------
        tasy_ui = new TasyUI();
        tasy_ui->initUI();
        auto size = get_window_size();
        tasy_ui->set_screen_size(size.first, size.second);
        //------------------------------------------------------

        //Initialize storages
        auto* raw_scene = root->createSceneManager();
        if (!raw_scene) {
            std::cerr << "Error: no se pudo crear el SceneManager de Ogre\n";
            return false;
        }

        scene_storage.push_back(raw_scene);
        auto new_scene = scene_storage.at(0);

        new_scene->addRenderQueueListener(tasy_ui->get_overlay_system());
        Ogre::RTShader::ShaderGenerator::getSingleton().addSceneManager(new_scene);

        node_storage.push_back_scene();
        camera_storage.push_back_scene();
        light_storage.push_back_scene();
		particle_generator_storage.push_back_scene();
        entity_storage.push_back_scene();
		world_image_storage.push_back_scene();

        auto* root_node = scene_storage.at(0)->getRootSceneNode();
        if (!root_node) {
            std::cerr << "Error: no se pudo obtener el nodo raíz de la escena\n";
            return false;
        }

        gizmo_node = root_node->createChildSceneNode();
        if (!gizmo_node) {
            std::cerr << "Error: no se pudo crear el gizmo node\n";
            return false;
        }
        
		load_default_resources();
        create_base_plane_mesh();

        return true;
    }

    void rendering_backend_ogre::update(){
        root->renderOneFrame();
        //TODO: this should probably be elsewhere
        std::this_thread::sleep_for(std::chrono::milliseconds(16));
        
        queue_message_status = PeekMessage(&queue_message, NULL, 0, 0, PM_REMOVE);
        while (queue_message_status > 0) {
            TranslateMessage(&queue_message);
            DispatchMessage(&queue_message);
            queue_message_status = PeekMessage(&queue_message, NULL, 0, 0, PM_REMOVE);
        }
        data.close_requested |= (queue_message_status == -1);
    }
    void rendering_backend_ogre::end_ogre(){

        //scene_manager->clearScene();
        //root.destroySceneManager(scene_manager);
        //while(!scene_storage.empty()) pop_back_scene();
        
        //DELETE TASY OGRE PTR STORAGES-------------------------------
        debugbreak_fail_if(scene_storage.size() != 1, "There was more than one scene, that should never happen");

        //ERASE SCENE IN OGRE
        Ogre::SceneManager* ogre_scene = scene_storage.at(0);
        scene_storage.pop_back();
        entity_storage.pop_back_scene();
        node_storage.pop_back_scene();
        camera_storage.pop_back_scene();
        light_storage.pop_back_scene();
        world_image_storage.pop_back_scene();
        for (auto pg : particle_generator_storage.nodes_per_scene[0]) {
            delete pg;
        }
        particle_generator_storage.pop_back_scene();

        //if (Ogre::RTShader::ShaderGenerator::getSingletonPtr())
        //{
        //    Ogre::RTShader::ShaderGenerator::destroy();
        //}


        // 1. Stop using RTSS scheme on viewports
        assert(window->getNumViewports() > 0 && "there was no viewport");
        auto viewport = window->getViewport(0);
        if (viewport)
            viewport->setMaterialScheme(Ogre::MaterialManager::DEFAULT_SCHEME_NAME);

        //// 2. Remove the RTSS listener
        //Ogre::MaterialManager::getSingleton().addListener(&shader_technique_solver);
        if (shader_technique_solver)
        {
            Ogre::MaterialManager::getSingleton().removeListener(shader_technique_solver);
            delete shader_technique_solver;
            shader_technique_solver = nullptr;
        }

        // 3. Remove scene managers from RTSS
        if (Ogre::RTShader::ShaderGenerator::getSingletonPtr())
        {
            auto* sg = Ogre::RTShader::ShaderGenerator::getSingletonPtr();

            if (ogre_scene)
                sg->removeSceneManager(ogre_scene);

            sg->flushShaderCache();
            Ogre::RTShader::ShaderGenerator::destroy();
        }

        //NOT WORKING
        //Ogre::TextureManager::getSingleton().removeAll();
        Ogre::TextureManager::getSingleton().unloadAll();

        ogre_scene->removeRenderQueueListener(tasy_ui->get_overlay_system());
        delete tasy_ui;

        ogre_scene->clearScene();
        root->destroySceneManager(ogre_scene);
        //------------------------------------------------------------
        window->destroy();

        auto plugins = root->getInstalledPlugins();

        for (auto* plugin : plugins)
        {
            root->unloadPlugin(plugin->getName());
        }

        delete root;
        if (error) {
            std::cerr << "Error in message loop" << std::endl;
            exit_failure();
        } else {
            std::cout << "Exiting cleanly" << std::endl;
        }
    }

    void rendering_backend_ogre::set_screen_size(tasy::vec2<int> screen_size)
    {
		window->resize(static_cast<unsigned int>(screen_size.x()), static_cast<unsigned int>(screen_size.y()));
        handle_window_resized();
    }

    void rendering_backend_ogre::play_animation(const rendering_entity_id_t ent, const std::string& anim)
    {
        auto entity = entity_storage.get_elem(ent);

        if (!entity->hasAnimationState(anim)) {
            std::cout << "WARNING: La animación que se está buscando (\""+anim+"\") no existe en esta entidad. La animación no se reproducirá\n";
            return;
        }

        auto nmtn = entity->getAnimationState(anim);
        animation_storage[entity][anim] = nmtn;

        nmtn->setLoop(true);
        nmtn->setEnabled(true);
        nmtn->setWeight(1.0f);
    }

    void rendering_backend_ogre::stop_animation(const rendering_entity_id_t ent, const std::string& anim_name)
    {
        auto entity = entity_storage.get_elem(ent);

        auto previous_anim = animation_storage.find(entity);
        if (previous_anim != animation_storage.end()) {
            auto anim = previous_anim->second.find(anim_name);
            if (anim != previous_anim->second.end()) {
                anim->second->setEnabled(false);
                previous_anim->second.erase(anim_name);
            }
            else {
                std::cout << "\nWARNING: This entity has no animation with this name currently running. You sure that call needs to be made?\n";
            }
        }
        else {
            std::cout << "\nWARNING: This entity has no animations. Are you sure this call needs to be made?\n";
        }
    }
    void rendering_backend_ogre::stop_all_entity_animations(const rendering_entity_id_t ent) {
        auto entity = entity_storage.get_elem(ent);
        auto entity_animations = animation_storage.find(entity);
        if (entity_animations == animation_storage.end()) {
            std::cout << "WARNING: Stopping all animations of entity with no animations. You sure, yout should be calling this?\n";
            return;
        }
        for (auto& anim : entity_animations->second) {
            anim.second->setEnabled(false);
        }
        entity_animations->second.clear();
    }

    std::vector<std::string> rendering_backend_ogre::print_all_entity_animations_currently_playing(const rendering_entity_id_t entity_id)
    {
        auto ent = entity_storage.get_elem(entity_id);
        std::vector<std::string> vec{};
        auto ss = animation_storage.find(ent);
        if (ss == animation_storage.end()) {
            std::cout << "This entity has no animations currently playing\n";
        }
        else {
            std::cout << "Anims currently playing:\n";
            for (auto anim : ss->second) {
                std::cout << "   \"" << anim.first << "\"\n";
                vec.push_back(anim.first);
            }
        }

        return vec;
    }

    std::vector<std::string> rendering_backend_ogre::print_all_animations_names_for_entity(const rendering_entity_id_t entity_id)
    {
		auto entity = entity_storage.get_elem(entity_id);

        std::vector<std::string> names = {};

        if (!entity)
            return names;

        Ogre::AnimationStateSet* animSet = entity->getAllAnimationStates();

        if (!animSet)
            return names;

        Ogre::AnimationStateIterator it = animSet->getAnimationStateIterator();
		std::cout << "Printing all animation names for entity with id " << entity_id.value << ":\n";
        while (it.hasMoreElements())
        {
            Ogre::AnimationState* animState = it.getNext();
            if (animState) {
                std::string anim_name = animState->getAnimationName();
                names.push_back(anim_name);
				std::cout << "Anim with name: " << anim_name << '\n';
            }
        }

        return names;
    }

    void rendering_backend_ogre::load_material_for_sky_dome(const std::string& png_path)
    {
		add_path_to_ogre_resource_loading(png_path);
        
        std::string file_name = extract_file_name_from_file_path(png_path);
		std::string file_grp = extract_folder_path_from_file_path(png_path);

        Ogre::TextureManager& tm = Ogre::TextureManager::getSingleton();
        if (tm.resourceExists(file_name)) return;

        Ogre::Image img;
        img.load(file_name, file_grp);

        Ogre::TextureManager::getSingleton().loadImage(
            png_path,
            file_grp,
            img
        );

        Ogre::MaterialPtr mat =
            Ogre::MaterialManager::getSingleton().create(png_path, file_grp);

        Ogre::Technique* tech = mat->getTechnique(0);
        Ogre::Pass* pass = tech->getPass(0);

        pass->setLightingEnabled(false);
        pass->setDepthWriteEnabled(false);
        pass->setDepthCheckEnabled(false);

        Ogre::TextureUnitState* tus = pass->createTextureUnitState(file_name);
        tus->setTextureAddressingMode(Ogre::TextureUnitState::TAM_CLAMP);
    }

    void rendering_backend_ogre::set_sky_dome(const std::string& png_path, float curvature, float tiling, float distance, bool draw_first)
    {
		load_material_for_sky_dome(png_path);

		scene_storage.at(0)->setSkyDome(true, png_path, curvature, tiling, distance, draw_first);
    }
    void rendering_backend_ogre::set_sky_plane(const std::string& png_path, float scale, float tiling, float distance, float bow, bool draw_first, int x_segments, int y_segments)
    {
        load_material_for_sky_dome(png_path);

        Ogre::Plane plane;
        plane.d = distance;
        plane.normal = Ogre::Vector3::NEGATIVE_UNIT_Y;

        scene_storage.at(0)->setSkyPlane(true, plane, png_path, scale, tiling, draw_first, bow, x_segments, y_segments);
    }

    //NODES AND ENTITIES =============================================================================================================
        node_id_t rendering_backend_ogre::create_node(bool visible){
            //CREATE NODE IN OGRE SCENE
            Ogre::SceneNode* ogre_node = scene_storage.at(0)->getRootSceneNode()->createChildSceneNode();
            ogre_node->setVisible(visible);
#ifdef _DEBUG
			ogre_node->showBoundingBox(false);
#endif // _DEBUG
            return node_storage.insert_element(ogre_node, 0);
        }
        world_image rendering_backend_ogre::create_world_image(const node_id_t node_id, const std::string& texture_name)
        {
            world_image img;
            img.image_name = texture_name;

			load_material_for_sky_dome(texture_name);

            scene_id_t scene_id = find_node_scene(node_id);
            if (scene_id >= scene_storage.size()) {
                assert(false && "Error: Trying to create a node in an scene with id greater than the number of actual scenes in call to rendering_backend_ogre::create_node");
                exit(EXIT_FAILURE);
            }

			Ogre::Entity* ent= scene_storage.at(scene_id)->createEntity(base_plane_mesh_name);
			ent->setMaterialName(texture_name);

			img.world_image_id = world_image_storage.insert_element(ent, scene_id);

			node_storage.get_elem(node_id)->attachObject(ent);

            return img;
        }
        void rendering_backend_ogre::destroy_world_image(const node_id_t node_id, const world_image_id_t img_id)
        {
            Ogre::Entity* ent = world_image_storage.get_elem(img_id);

            //add here what the unimplemented fail says, that is, check if the entity we are destroying is the main entity of a viewport, and if that's the case, erase the viewport as well. If not, just destroy the entity as normal

            node_storage.get_elem(node_id)->detachObject(ent);
            Ogre::SceneManager* scene = scene_storage.at(find_node_scene(node_id));
            scene->destroyEntity(ent);
            world_image_storage.erase_elem(img_id);
        }
        void rendering_backend_ogre::destroy_node(const node_id_t node_id){
            scene_id_t scene_id = find_node_scene(node_id);
            if(scene_id >= scene_storage.size()) tasy_unlikely{
                tasy::debugbreak_fail_message("Error: Trying to erase a node in an scene with id greater than the number of actual scenes in call to rendering_backend_ogre::erase_node");
            }
            scene_storage.at(scene_id)->destroySceneNode(node_storage.get_elem(node_id));
            node_storage.erase_elem(node_id);
        }
        rendering_entity rendering_backend_ogre::create_entity(const node_id_t node_id, const std::string& mesh_name){
            tasy::add_path_to_ogre_resource_loading(mesh_name);

            scene_id_t scene_id = find_node_scene(node_id);
            if (scene_id >= scene_storage.size()) {
                assert(false && "Error: Trying to create a node in an scene with id greater than the number of actual scenes in call to rendering_backend_ogre::create_node");
                exit(EXIT_FAILURE);
            }
            Ogre::Entity* ent = scene_storage.at(scene_id)->createEntity(extract_file_name_from_file_path(mesh_name));
            node_storage.get_elem(node_id)->attachObject(ent);

            rendering_entity render_ent_cmp{
                mesh_name,
                entity_storage.insert_element(ent, scene_id),
				//get_mesh_size_multiplier_to_convert_to_normalized_cube(ent)
            };
            //set_node_scale(tasy::vec3_f32{1.0,1.0,1.0}, render_ent_cmp.rendering_entity_id, render_ent_cmp.convert_to_normalized_cube_size_multiplier);
            return render_ent_cmp;
        }
        void rendering_backend_ogre::destroy_entity(const node_id_t node_id, const rendering_entity_id_t render_ent_id){
            Ogre::Entity* ent = entity_storage.get_elem(render_ent_id);
            
			//add here what the unimplemented fail says, that is, check if the entity we are destroying is the main entity of a viewport, and if that's the case, erase the viewport as well. If not, just destroy the entity as normal
            
            stop_all_entity_animations(render_ent_id);
            animation_storage.erase(ent);

            node_storage.get_elem(node_id)->detachObject(ent);
            Ogre::SceneManager* scene = scene_storage.at(find_node_scene(node_id));
            scene->destroyEntity(ent);
            entity_storage.erase_elem(render_ent_id);
        }
        void rendering_backend_ogre::destroy_particle_generator(const node_id_t node_id, const particle_generator_id_t p_gen_id)
        {
			Ogre::SceneNode* node = node_storage.get_elem(node_id);
            
			auto* pgdata = particle_generator_storage.get_elem(p_gen_id);

            node->detachObject(pgdata->ogre_particle_system);
            Ogre::SceneManager* scene = scene_storage.at(find_node_scene(node_id));
			scene->destroyParticleSystem(pgdata->ogre_particle_system);

            particle_generator_storage.erase_elem(p_gen_id);
            delete pgdata;
        }
        camera_id_t rendering_backend_ogre::create_camera(const node_id_t node_id, float fov, float near_plane_dist, float far_plane_dist){
            scene_id_t scene_id = find_node_scene(node_id);
            if(scene_id >= scene_storage.size()){
                assert(false && "Error: Trying to create a node in an scene with id greater than the number of actual scenes in call to rendering_backend_ogre::create_node");
                exit(EXIT_FAILURE);
            }
            Ogre::Camera* cam = scene_storage.at(scene_id)->createCamera(std::to_string(number_to_add_in_names_so_that_ogre_does_not_implode_cause_it_loves_stringtyping));
            ++number_to_add_in_names_so_that_ogre_does_not_implode_cause_it_loves_stringtyping;
			cam->setFarClipDistance(far_plane_dist);
			cam->setNearClipDistance(near_plane_dist);
            cam->setFOVy(Ogre::Radian(Ogre::Degree(fov)));
            node_storage.get_elem(node_id)->attachObject(cam);
            return camera_storage.insert_element(cam, scene_id);
        }
        void rendering_backend_ogre::destroy_camera(const node_id_t node_id, const camera_id_t camera_id)
        {
            Ogre::Camera* camera = camera_storage.get_elem(camera_id);

			//Add here what the unimplemented fail says, that is, check if the camera we are destroying is the main camera, and if that's the case, erase the viewport as well. If not, just destroy the camera as normal
            if(camera == main_camera){
                window->removeAllViewports();
                main_camera = nullptr;
			}

            node_storage.get_elem(node_id)->detachObject(camera);
            Ogre::SceneManager* scene = scene_storage.at(find_node_scene(node_id));
            scene->destroyCamera(camera);
			camera_storage.erase_elem(camera_id);

//            tasy::unimplemented_fail("Should check if it's the main camera, and erase the viewport if that's the case");
        }
        light_id_t rendering_backend_ogre::create_light(const node_id_t node_id, const tasy::light::types type, const vec3_f32 light_color, const float range){
            scene_id_t scene_id = find_node_scene(node_id);
            if(scene_id >= scene_storage.size()){
                assert(false && "Error: Trying to create a node in an scene with id greater than the number of actual scenes in call to rendering_backend_ogre::create_node");
                exit(EXIT_FAILURE);
            }
            Ogre::Light* light = scene_storage.at(scene_id)->createLight(Ogre::Light::LightTypes(type));
            (void)range;//light->setAttenuation(range, 1, 1, 0);
			light->setDiffuseColour(light_color.x(), light_color.y(), light_color.z());
            node_storage.get_elem(node_id)->attachObject(light);
            return light_storage.insert_element(light,scene_id);
        }
        void rendering_backend_ogre::destroy_light(const node_id_t node_id, const light_id_t light_id)
        {
            Ogre::Light* my_light = light_storage.get_elem(light_id);
            node_storage.get_elem(node_id)->detachObject(my_light);
            Ogre::SceneManager* scene = scene_storage.at(find_node_scene(node_id));
            scene->destroyLight(my_light);
			light_storage.erase_elem(light_id);
        }
        tasy::particle_generator rendering_backend_ogre::create_particle_generator(const node_id_t node_id, const particle_generator_descriptor& generator) {
            scene_id_t scene_id = find_node_scene(node_id);
            if (scene_id >= scene_storage.size()) {
                assert(false && "Error: Trying to create a node in an scene with id greater than the number of actual scenes in call to rendering_backend_ogre::create_node");
                exit(EXIT_FAILURE);
            }

            Ogre::MaterialPtr mat =
                Ogre::MaterialManager::getSingleton().getByName(tasy::particle_generator::particle_type_name[generator.type_particle], default_tasy_ogre_grp);
            if (!mat && mat->isLoaded())
                debugbreak_fail_message("Error: could not be loaded the material for this particle generator");
			mat->getTechnique(0)->getPass(0)->setVertexColourTracking(Ogre::TVC_DIFFUSE);


			particle_generator_data* pgdata = new particle_generator_data;
			pgdata->ogre_particle_system = scene_storage.at(scene_id)->createParticleSystem(std::to_string(++number_to_add_in_names_so_that_ogre_does_not_implode_cause_it_loves_stringtyping), generator.quota);
            pgdata->ogre_particle_system->setVisible(true);
            pgdata->ogre_particle_system->setCullIndividually(false);
            
			pgdata->ogre_particle_system->setMaterialName(mat->getName());
            //pgdata->ogre_particle_system->

            pgdata->ogre_emitter = pgdata->ogre_particle_system->addEmitter(particle_generator::emitter_type_name[generator.type_emitter]);
            pgdata->ogre_emitter->setPosition(Ogre::Vector3(0, 0, 0));

			pgdata->color_affector = pgdata->ogre_particle_system->addAffector("ColourFader");

			pgdata->force_affector = pgdata->ogre_particle_system->addAffector("LinearForce");
            pgdata->force_affector->setParameter("force_application", "add");

			pgdata->scale_affector = pgdata->ogre_particle_system->addAffector("Scaler");

			pgdata->rotation_affector = pgdata->ogre_particle_system->addAffector("Rotator");
            pgdata->rotation_affector->setParameter("rotation_range_start", "0");

            node_storage.get_elem(node_id)->attachObject(pgdata->ogre_particle_system);
            
            tasy::particle_generator result = {
                .type = generator.type_emitter,
                .particle_type = generator.type_particle,
                .active = generator.active,
                .quota = generator.quota,
                .particle_size = generator.particle_size,
                .emision_direction = generator.emision_direction,
                .particles_initial_velocity = generator.particles_initial_velocity,
                .angle = generator.angle,
                .particles_per_second = generator.particles_per_second,
                .time_to_live = generator.time_to_live,
                .start_spectrum_initial_color = generator.start_spectrum_initial_color,
                .end_spectrum_initial_color = generator.end_spectrum_initial_color,
                .force_for_particles_per_second = generator.force_for_particles_per_second,
                .colour_change_per_second = generator.colour_change_per_second,
                .particle_min_initial_size = generator.particle_min_initial_size,
                .particle_max_initial_size = generator.particle_max_initial_size,
                .particle_scale_per_second = generator.particle_scale_per_second,
                .particle_min_rotation_speed = generator.particle_min_rotation_speed,
                .particle_max_rotation_speed = generator.particle_max_rotation_speed,
                .particle_generates_with_random_rotation = generator.particle_generates_with_random_rotation,
                .particle_generator_id{particle_generator_storage.insert_element(pgdata, scene_id)},
                .last_frame_active = true
            };
            update_particle_generator_data(result);
            return result;
        }
        void rendering_backend_ogre::set_as_main_camera(const camera_id_t cam_id){
            window->removeAllViewports();
			auto camera = camera_storage.get_elem(cam_id);
            window->addViewport(camera)->setMaterialScheme(Ogre::RTShader::ShaderGenerator::DEFAULT_SCHEME_NAME);
            main_camera = camera;
            handle_window_resized();
        }
        vec3_f32 rendering_backend_ogre::get_node_position(const node_id_t node_id){
            Ogre::Node* on = node_storage.get_elem(node_id);
            return ogre_to_tasy_vector(on->getPosition());
        }
        void rendering_backend_ogre::set_node_orientation(const tasy::quaternion_f32 new_orientation, const node_id_t node_id)
        {
			Ogre::Node* on = node_storage.get_elem(node_id);
			on->setOrientation(tasy_to_ogre_quaternion(new_orientation));
        }
        void rendering_backend_ogre::set_entity_visibility(const node_id_t node_id, const bool set_as_visible)
        {
            Ogre::SceneNode* oc = node_storage.get_elem(node_id);
            oc->setVisible(set_as_visible);
        }
        void rendering_backend_ogre::set_node_position(const vec3_f32 new_pos, const node_id_t node_id){
            Ogre::Node* on = node_storage.get_elem(node_id);
            on->setPosition(tasy_to_ogre_vector(new_pos));
        }
        void rendering_backend_ogre::translate_node(const vec3_f32 delta_pos, const node_id_t node_id){
            Ogre::Node* on = node_storage.get_elem(node_id);
            on->setPosition(on->getPosition()+tasy_to_ogre_vector(delta_pos));
        }
        
        tasy::quaternion_f32 rendering_backend_ogre::node_look_at(const vec3_f32 look_at_point, const node_id_t node_id){
            Ogre::SceneNode* oc = node_storage.get_elem(node_id);
            oc->lookAt(tasy_to_ogre_vector(look_at_point), Ogre::Node::TransformSpace::TS_LOCAL);
            return ogre_to_tasy_quaternion(oc->getOrientation());
        }
        /*
        void rendering_backend_ogre::scale_node(const vec3_f32 scale_multiplier, const node_id_t node_id){
            Ogre::SceneNode* oc = node_storage.get_elem(node_id);
            oc->scale(tasy_to_ogre_vector(scale_multiplier));
        }*/
        void rendering_backend_ogre::set_node_scale(const vec3_f32 new_scale, const node_id_t node_id/*, const vec3_f32& normalized_scale_this_entity*/ ) {
            Ogre::SceneNode* oc = node_storage.get_elem(node_id);
   //         tasy::vec3_f32 final_scale = normalized_scale_this_entity;
			//final_scale.x() *= new_scale.x();
			//final_scale.y() *= new_scale.y();
			//final_scale.z() *= new_scale.z();
            //oc->setScale(tasy_to_ogre_vector(final_scale));
            oc->setScale(tasy_to_ogre_vector(new_scale));
        }
        scene_id_t rendering_backend_ogre::find_node_scene(node_id_t node){
            return scene_id_t(node.read_meta<scene_id_trait>());
        }
        std::pair<int, int> rendering_backend_ogre::get_window_size() {
            RECT window_rect;
            GetClientRect(window_handler, &window_rect);
            int window_width = (int)window_rect.right - window_rect.left;
            int window_height = (int)window_rect.bottom - window_rect.top;
            return { window_width, window_height };
        }
        void rendering_backend_ogre::handle_window_resized()
        {
            if (!window) return;

            // Tell OGRE the native window changed size/position
            window->windowMovedOrResized();

            // Use client size, not outer window size
            RECT client_rect{};
            GetClientRect(window_handler, &client_rect);

            const auto width = std::max(1l, client_rect.right - client_rect.left);
            const auto height = std::max(1l, client_rect.bottom - client_rect.top);

            if (main_camera) {
                main_camera->setAspectRatio(static_cast<float>(width) / static_cast<float>(height));
            }

            tasy_ui->set_screen_size(width, height);
        }
        void rendering_backend_ogre::set_image_visibility_as(image2d img, bool is_visible)
        {
            tasy_ui->show_image(img, is_visible);
        }
        void rendering_backend_ogre::erase_image(image2d img)
        {
            tasy_ui->erase_image(img);
        }
        tasy::image2d rendering_backend_ogre::add_image(const panel image_scene, const std::string& texture_name, const tasy::rect& rect, const bool visible)
        {
            //std::string dir = tasy::extract_folder_path_from_file_path(texture_name);
			//add_path_to_ogre_resource_loading(dir);
            return tasy_ui->add_image(image_scene, texture_name, rect.position.x(), rect.position.y(), rect.scale.x(), rect.scale.y(), visible, rect.center);
        }
        void rendering_backend_ogre::update_image_pos(const tasy::image2d& img, const tasy::rect& the_rect) {
            tasy_ui->update_image_pos_n_scale(img, the_rect.position, the_rect.scale, the_rect.center);
        }

        void rendering_backend_ogre::erase_text(uitext text_cmp) {
            tasy_ui->erase_text(text_cmp);
        }

        tasy::uitext rendering_backend_ogre::add_text(const panel image_scene, const uitext_descriptor& text, const tasy::rect& r) {
            add_path_to_ogre_resource_loading(make_string(text.font_path));
            tasy_ui->load_font(tasy::make_string(text.font_path));
            return tasy_ui->add_text(image_scene, text, r.position.x(), r.position.y(), r.scale.x(), r.scale.y(), r.center);
        }

        void rendering_backend_ogre::update_text_pos(tasy::uitext& text, const tasy::rect& the_rect)
        {
            add_path_to_ogre_resource_loading(make_string(text.font_path));
            tasy_ui->load_font(tasy::make_string(text.font_path));
            tasy_ui->update_text_pos_n_scale(text, the_rect.position, the_rect.scale, the_rect.center);
        }

        //PARTICLE GENERATORS--------------------------------------------------------------------------------------------------------------------------------
        void rendering_backend_ogre::update_particle_generator_data(particle_generator& component_data) {
			const auto& pgdata = *particle_generator_storage.get_elem(component_data.particle_generator_id);
            pgdata.ogre_particle_system->setDefaultDimensions(component_data.particle_size.x(), component_data.particle_size.y());
            update_particle_generator_emitter_data(pgdata.ogre_emitter, component_data);
			update_particle_generator_color_affector_data(pgdata.color_affector, component_data);
			update_particle_generator_force_affector_data(pgdata.force_affector, component_data);
			update_particle_generator_scale_affector_data(pgdata.scale_affector, component_data);
			update_particle_generator_rotation_affector_data(pgdata.rotation_affector, component_data);
        }
        void rendering_backend_ogre::update_camera_data(const camera& cam)
        {
            auto ogre_cam = camera_storage.get_elem(cam.camera_id);
			ogre_cam->setNearClipDistance(cam.near_plane_distance);
			ogre_cam->setFarClipDistance(cam.far_plane_distance);
            ogre_cam->setFOVy(Ogre::Radian(Ogre::Degree(cam.fov)));   
        }
        tasy::vec3_f32 rendering_backend_ogre::get_bounding_box_size(const tasy::rendering_entity_id_t& render_ent_id) const {
			auto ent = entity_storage.get_elem(render_ent_id);
            return get_bounding_box_size(ent);
        }
        tasy::vec3_f32 rendering_backend_ogre::get_bounding_box_size(const Ogre::Entity* ent) const
        {
            const Ogre::AxisAlignedBox& box = ent->getBoundingBox();
            return ogre_to_tasy_vector(box.getSize());
        }
        void rendering_backend_ogre::render_gizmos(const physics_debug_data& debug_data)
        {
            debug_renderer.reset_gizmos(gizmo_node);
            debug_renderer.draw_gizmos(scene_storage.at(0), gizmo_node, debug_data);
        }
   //     vec3_f32 rendering_backend_ogre::get_mesh_size_multiplier_to_convert_to_normalized_cube(Ogre::Entity* ent)
   //     {
			//tasy::vec3_f32 box_size = get_bounding_box_size(ent);
   //         return tasy::vec3_f32{1/box_size.x(), 1 / box_size.y(), 1 / box_size.z()};
   //     }
        void rendering_backend_ogre::update_particle_generator_emitter_data(Ogre::ParticleEmitter* emitter, particle_generator& component_data) {
            emitter->setEmissionRate(component_data.particles_per_second);
            emitter->setDirection(tasy_to_ogre_vector(component_data.emision_direction));
            emitter->setAngle(Ogre::Radian(Ogre::Degree(component_data.angle)));
			emitter->setTimeToLive(component_data.time_to_live);
			emitter->setParticleVelocity(component_data.particles_initial_velocity);
			emitter->setColour(
                Ogre::ColourValue(component_data.start_spectrum_initial_color.x(), component_data.start_spectrum_initial_color.y(), component_data.start_spectrum_initial_color.z(), component_data.start_spectrum_initial_color.w()),
                Ogre::ColourValue(component_data.end_spectrum_initial_color.x(), component_data.end_spectrum_initial_color.y(), component_data.end_spectrum_initial_color.z(), component_data.end_spectrum_initial_color.w())
            );
            if(component_data.last_frame_active != component_data.active){
				emitter->setEnabled(component_data.active);
				component_data.last_frame_active = component_data.active;
            }
            /*
            debugbreak_fail_if(component_data.emission_interval_min_duration > component_data.emission_interval_max_duration, "min_duration is greater than max duration");
			emitter->setMinDuration(component_data.emission_interval_min_duration);
			emitter->setMaxDuration(component_data.emission_interval_max_duration);

            debugbreak_fail_if(component_data.idle_interval_min_duration > component_data.idle_interval_max_duration, "min_duration is greater than max duration");
			emitter->setMinRepeatDelay(component_data.idle_interval_min_duration);
			emitter->setMaxRepeatDelay(component_data.idle_interval_max_duration);
            */
        }
        void rendering_backend_ogre::update_particle_generator_scale_affector_data(Ogre::ParticleAffector* scale, const particle_generator& component_data) {
			scale->setParameter("rate", std::to_string(component_data.particle_scale_per_second));
			scale->setParameter("scale_range", std::to_string(component_data.particle_min_initial_size)+" "+ std::to_string(component_data.particle_max_initial_size));
        }
        void rendering_backend_ogre::update_particle_generator_force_affector_data(Ogre::ParticleAffector* force, const particle_generator& component_data) {
            auto& force_mod = component_data.force_for_particles_per_second;
            force->setParameter(
                "force_vector", 
                std::to_string(force_mod.x())+" "+
                std::to_string(force_mod.y())+" "+
                std::to_string(force_mod.z())
            );
        }
        void rendering_backend_ogre::update_particle_generator_color_affector_data(Ogre::ParticleAffector* color, const particle_generator& component_data) {
			auto& color_mod = component_data.colour_change_per_second;
            color->setParameter("red", std::to_string(color_mod.x()));
            color->setParameter("green", std::to_string(color_mod.y()));
            color->setParameter("blue", std::to_string(color_mod.z()));
            color->setParameter("alpha", std::to_string(color_mod.w()));
        }
        void rendering_backend_ogre::update_particle_generator_rotation_affector_data(Ogre::ParticleAffector* rotation, const particle_generator& component_data)
        {
			rotation->setParameter("rotation_speed_range_start", std::to_string(component_data.particle_min_rotation_speed));
			rotation->setParameter("rotation_speed_range_end", std::to_string(component_data.particle_max_rotation_speed));
            if (component_data.particle_generates_with_random_rotation) {
                rotation->setParameter("rotation_range_end", "360");
            }
            else {
                rotation->setParameter("rotation_range_end", "0");
            }
        }

        void rendering_backend_ogre::create_base_plane_mesh() {
            auto& mm = Ogre::MeshManager::getSingleton();
            debugbreak_fail_if(mm.resourceExists(base_plane_mesh_name), "This function is being called twice. That should never happen");
            Ogre::Plane plane(Ogre::Vector3::NEGATIVE_UNIT_Z, 0);
            
            mm.createPlane(
                base_plane_mesh_name,
				default_tasy_ogre_grp,
                plane,
				1.0f, 1.0f
            );
        }
}