#include "tasy_rendering_backend_ogre.hpp"
#include <tasy_error.hpp>
#include <iostream>
#include <filesystem>
#include <tasy_error.hpp>
#include <OgreNode.h>

namespace tasy{
    rendering_backend_ogre::rendering_backend_ogre()
    : root{"plugins.cfg"} { }



    LRESULT CALLBACK rendering_backend_ogre::window_procedure(HWND hwnd, UINT msg, WPARAM wparam, LPARAM lparam) {
        auto* data =
            reinterpret_cast<window_procedure_userdata*>(GetWindowLongPtr(hwnd, GWLP_USERDATA));
        if (msg == WM_CLOSE) {
            data->close_requested = true;
            return 0;
        }
        return CallWindowProc(data->previous_procedure, hwnd, msg, wparam, lparam);
    }
    bool rendering_backend_ogre::init_ogre(){
        std::cout << "Ogre Root: " << static_cast<const void*>(&root) << std::endl;
        // set up resources
        // Load resource paths from config file
        Ogre::ConfigFile configuration_file{};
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

        const auto& renderers = root.getAvailableRenderers();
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
        root.setRenderSystem(*renderer);
        window = root.initialise(true);
        std::cout << "Ogre Render Window: " << static_cast<const void*>(window) << std::endl;
        
    #ifdef OGRE_BUILD_COMPONENT_RTSHADERSYSTEM
        if (Ogre::RTShader::ShaderGenerator::initialize()) {
            auto &shader_generator = Ogre::RTShader::ShaderGenerator::getSingleton();
            shader_technique_solver = OgreSetib::SGTechniqueResolverListener{&shader_generator};
            Ogre::MaterialManager::getSingleton().addListener(&shader_technique_solver);
        } else {
            std::cerr << "Fatal error: Could not initialize Runtime Shader Generator.";
            return EXIT_FAILURE;
        }
    #endif


        HWND window_handle = nullptr;
        window->getCustomAttribute("WINDOW", &window_handle);
        data = window_procedure_userdata{
            reinterpret_cast<WNDPROC>(GetWindowLongPtr(window_handle, GWLP_WNDPROC)),
            false
        };
        SetWindowLongPtr(window_handle, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(&data));
        SetWindowLongPtr(window_handle, GWLP_WNDPROC, reinterpret_cast<LONG_PTR>(window_procedure));
        Ogre::ResourceGroupManager::getSingleton().initialiseAllResourceGroups();

        /*
        scene_manager = root.createSceneManager();
        Ogre::RTShader::ShaderGenerator::getSingleton().addSceneManager(scene_manager);


        static constexpr Ogre::Vector3 node_position{0.0, 0.0, -500.0};
        camera_node = scene_manager->getRootSceneNode()->createChildSceneNode();
        auto camera = scene_manager->createCamera("main_camera");
        camera_node->attachObject(camera);
        camera_node->setPosition(Ogre::Vector3{-150.0, 150.0, 150.0});
        camera_node->lookAt(node_position, Ogre::Node::TransformSpace::TS_WORLD);

        auto viewport = window->addViewport(camera);
        viewport->setMaterialScheme(Ogre::RTShader::ShaderGenerator::DEFAULT_SCHEME_NAME);

        // auto ogre_scene_node_deleter = [&scene_manager](Ogre::SceneNode *node) {
        //     scene_manager->destroySceneNode(node);
        // };
        auto mesh_node = scene_manager->getRootSceneNode()->createChildSceneNode();
        auto mesh = scene_manager->createEntity("Sinbad.mesh");
        mesh_node->attachObject(mesh);
        mesh_node->translate(node_position);
        mesh_node->scale(20.0f, 20.0f, 20.0f);

        Ogre::MeshManager::getSingleton().createPlane(
            "plane.mesh",
            Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME,
            Ogre::Plane{Ogre::Vector3::UNIT_Y, 0.0f},
            200.0f, 200.0f,
            1, 1, true, 1, 5.0f, 5.0f, Ogre::Vector3::UNIT_Z
        );

        // three planes creating half of a box around the origin, to better visualize the 3D space
        auto plane_bottom_node = scene_manager->getRootSceneNode()->createChildSceneNode();
        auto plane_bottom = scene_manager->createEntity("plane.mesh");
        plane_bottom_node->attachObject(plane_bottom);
        plane_bottom_node->translate(Ogre::Vector3{0.0, -75.0, 0.0} + node_position);
        plane_bottom->getSubEntity(0)->getTechnique()->setShininess(64.0f);
        plane_bottom->getSubEntity(0)->getTechnique()->setSpecular(Ogre::ColourValue{0.5f, 0.5f, 0.5f, 1.0f});

        auto plane_left_node = scene_manager->getRootSceneNode()->createChildSceneNode();
        auto plane_left = scene_manager->createEntity("plane.mesh");
        plane_left_node->attachObject(plane_left);
        plane_left_node->pitch(Ogre::Radian{Ogre::Math::PI / 2.0f});
        plane_left_node->translate(Ogre::Vector3{0.0, 0.0, -75.0} + node_position);
        plane_left->getSubEntity(0)->getTechnique()->setShininess(64.0f);
        plane_left->getSubEntity(0)->getTechnique()->setSpecular(Ogre::ColourValue{0.5f, 0.5f, 0.5f, 1.0f});

        auto plane_right_node = scene_manager->getRootSceneNode()->createChildSceneNode();
        auto plane_right = scene_manager->createEntity("plane.mesh");
        plane_right_node->attachObject(plane_right);
        plane_right_node->pitch(Ogre::Radian{Ogre::Math::PI / 2.0f});
        plane_right_node->roll(Ogre::Radian{Ogre::Math::PI / 2.0f});
        plane_right_node->translate(Ogre::Vector3{75.0, 0.0, 0.0} + node_position);
        plane_right->getSubEntity(0)->getTechnique()->setShininess(64.0f);
        plane_right->getSubEntity(0)->getTechnique()->setSpecular(Ogre::ColourValue{0.5f, 0.5f, 0.5f, 1.0f});


        auto light_node = scene_manager->getRootSceneNode()->createChildSceneNode();
        auto light = scene_manager->createLight(Ogre::Light::LightTypes::LT_DIRECTIONAL);
        light_node->attachObject(light);

        // static_assert(std::is_move_constructible_v<Ogre::Root>);
        scene_manager->setAmbientLight(Ogre::ColourValue{0.35f, 0.35f, 0.55f});
*/
        
        // TODO: @Eric11195 Here add sample logic to allocate a couple of render objects back in `tasy_rendering` storage
        // tasy::rendering_backend_ogre rendering_backend{};
        // auto scene_id = rendering_backend.push_back_scene();
        // (void)scene_id;

/*
        bool done = false;
        bool error = false;
        while (!done) {
            root.renderOneFrame();
            std::this_thread::sleep_for(std::chrono::milliseconds(16));
            
            // TODO: @Eric11195 Here add sample logic to test with objects returned by `tasy_rendering`

            // extern void game_update(Ogre::Root& root);
            // game_update(root);

            queue_message_status = PeekMessage(&queue_message, NULL, 0, 0, PM_REMOVE);
            while (queue_message_status > 0) {
                TranslateMessage(&queue_message);
                DispatchMessage(&queue_message);
                queue_message_status = PeekMessage(&queue_message, NULL, 0, 0, PM_REMOVE);
            }

            error |= (queue_message_status == -1);
            done = data.close_requested || error;
        }


        if (error) {
            std::cerr << "Error in message loop" << std::endl;
            return 1;
        } else {
            std::cout << "Exiting cleanly" << std::endl;
            return 0;
        }
  */          
        // tasy::unimplemented_fail("Error: unimplemented function rendering_backend_ogre::init_ogre");
        return true;
    }

    bool rendering_backend_ogre::update(){
        root.renderOneFrame();
        std::this_thread::sleep_for(std::chrono::milliseconds(16));
        
        // TODO: test swaying camera again when we have a valid one 
        // camera_node->setPosition(
        //     Ogre::Vector3{
        //         std::cos(0.016f) * camera_node->getPosition().x - std::sin(0.016f) * camera_node->getPosition().z,
        //         camera_node->getPosition().y,
        //         std::sin(0.016f) * camera_node->getPosition().x + std::cos(0.016f) * camera_node->getPosition().z
        //     }
        // );
        // camera_node->lookAt(Ogre::Vector3{0.0, 0.0, -500.0}, Ogre::Node::TransformSpace::TS_WORLD);

        // TODO: @Eric11195 Here add sample logic to test with objects returned by `tasy_rendering`
        // extern void game_update(Ogre::Root& root);
        // game_update(root);
        queue_message_status = PeekMessage(&queue_message, NULL, 0, 0, PM_REMOVE);
        while (queue_message_status > 0) {
            TranslateMessage(&queue_message);
            DispatchMessage(&queue_message);
            queue_message_status = PeekMessage(&queue_message, NULL, 0, 0, PM_REMOVE);
        }
        error |= (queue_message_status == -1);
        bool done = data.close_requested || error;
        return !done;
    }
    void rendering_backend_ogre::end_ogre(){
        window->destroy();

        //scene_manager->clearScene();
        //root.destroySceneManager(scene_manager);
        while(!scene_storage.empty()) pop_back_scene();
        
        if (error) {
            std::cerr << "Error in message loop" << std::endl;
            exit_failure();
        } else {
            std::cout << "Exiting cleanly" << std::endl;
        }
    }

    //NODES AND ENTITIES =============================================================================================================
        scene_id_t rendering_backend_ogre::push_back_scene(){
            //CREATE SCENE IN OGRE
            //push back scene to scene_storage
            //TODO: create scene and add it to scene_storage
            scene_storage.push_back(root.createSceneManager());
<<<<<<< HEAD
            Ogre::RTShader::ShaderGenerator::getSingleton().addSceneManager(scene_storage.at(scene_storage.size()-1));
            node_storage.push_back_scene();
            camera_storage.push_back_scene();

            tasy::unimplemented_fail("Error: unimplemented function rendering_backend_ogre::push_back_scene");
            // return scene_id_t{};
=======
            auto new_scene = scene_storage.at(scene_storage.size()-1);
            Ogre::RTShader::ShaderGenerator::getSingleton().addSceneManager(new_scene);

            // TODO: 
            // auto camera_node = new_scene->getRootSceneNode()->createChildSceneNode();
            // auto camera = new_scene->createCamera(/*TODO*/);
            // camera_node->attachObject(camera);

            // auto viewport = window->addViewport(camera);
            // viewport->setMaterialScheme(Ogre::RTShader::ShaderGenerator::DEFAULT_SCHEME_NAME);

            node_storage.push_back_scene();
            camera_storage.push_back_scene();

            // XXX: 何!?　なぜIDが分からない？　チェックしたほうがいいよ。
            return make_identifier_from_unchecked<scene_id_t>(scene_storage.size()-1);
>>>>>>> 7975097712e1c7fa953cac053f7b235cb169a031
        }
        void rendering_backend_ogre::pop_back_scene(){
            //ERASE SCENE IN OGRE
            Ogre::SceneManager* ogre_scene = scene_storage.at(scene_storage.size()-1);
            //(void)ogre_scene;
            scene_storage.pop_back();
            node_storage.pop_back_scene();
            camera_storage.pop_back_scene();

            ogre_scene->clearScene();
            root.destroySceneManager(ogre_scene);
            
        }
        node_id_t rendering_backend_ogre::create_node(const scene_id_t scene_id){
            //CREATE NODE IN OGRE SCENE
            const auto scene_index = scene_id.read_index();
            if(scene_index >= scene_storage.size()){
                assert(false && "Error: Trying to create a node in an scene with id greater than the number of actual scenes in call to rendering_backend_ogre::create_node");
                exit(EXIT_FAILURE);
            }
            Ogre::SceneNode* ogre_node = scene_storage.at(scene_index)->getRootSceneNode()->createChildSceneNode();
            return node_storage.insert_element(ogre_node, scene_id);
        }
        void rendering_backend_ogre::erase_node(const node_id_t node_id, const scene_id_t scene_id){
            const auto scene_index = scene_id.read_index();
            if(scene_index >= scene_storage.size()){
                assert(false && "Error: Trying to erase a node in an scene with id greater than the number of actual scenes in call to rendering_backend_ogre::erase_node");
                exit(EXIT_FAILURE);
            }
            scene_storage.at(scene_index)->destroySceneNode(node_storage.get_elem(node_id,scene_id));
            node_storage.erase_elem(node_id,scene_id);
        }
        void rendering_backend_ogre::createEntity(const node_id_t node_id, const scene_id_t scene_id, const std::string& mesh_name){
            Ogre::Entity* ogre_entity = scene_storage.at(scene_id.read_index())->createEntity(mesh_name);
            node_storage.get_elem(node_id, scene_id)->attachObject(ogre_entity);
        }
        void rendering_backend_ogre::destroyEntity(const node_id_t node_id, const scene_id_t scene_id){
            node_storage.get_elem(node_id,scene_id)->destroyAllObjects();
        }
        camera_id_t rendering_backend_ogre::create_camera(const node_id_t node_id, const scene_id_t scene_id){
            const auto scene_index = scene_id.read_index();
            if(scene_index >= scene_storage.size()){
                assert(false && "Error: Trying to create a node in an scene with id greater than the number of actual scenes in call to rendering_backend_ogre::create_node");
                exit(EXIT_FAILURE);
            }
            Ogre::Camera* cam = scene_storage.at(scene_id.read_index())->createCamera(std::to_string(number_to_add_in_names_so_that_ogre_does_not_implode_cause_it_loves_stringtyping));
            ++number_to_add_in_names_so_that_ogre_does_not_implode_cause_it_loves_stringtyping;
            node_storage.get_elem(node_id,scene_id)->attachObject(cam);
            return camera_storage.insert_element(cam, scene_id);
        }
        void rendering_backend_ogre::create_light(const node_id_t node_id, const scene_id_t scene_id){
            const auto scene_index = scene_id.read_index();
            if(scene_index >= scene_storage.size()){
                assert(false && "Error: Trying to create a node in an scene with id greater than the number of actual scenes in call to rendering_backend_ogre::create_node");
                exit(EXIT_FAILURE);
            }
            Ogre::Light* light = scene_storage.at(scene_id.read_index())->createLight(Ogre::Light::LightTypes::LT_POINT);
            node_storage.get_elem(node_id,scene_id)->attachObject(light);
        }
        void rendering_backend_ogre::set_as_main_camera(const camera_id_t cam_id, const scene_id_t scene_id){
            window->removeAllViewports();
            window->addViewport(camera_storage.get_elem(cam_id,scene_id))->setMaterialScheme(Ogre::RTShader::ShaderGenerator::DEFAULT_SCHEME_NAME);
        }
        vec3 rendering_backend_ogre::get_node_position(const node_id_t node_id, const scene_id_t scene_id){
            Ogre::Node* on = node_storage.get_elem(node_id, scene_id);
            return on->getPosition();
        }
        void rendering_backend_ogre::set_node_position(const vec3 new_pos, const node_id_t node_id, const scene_id_t scene_id){
            Ogre::Node* on = node_storage.get_elem(node_id, scene_id);
            on->setPosition(new_pos);
        }
        void rendering_backend_ogre::translate_node(const vec3 delta_pos, const node_id_t node_id, const scene_id_t scene_id){
            Ogre::Node* on = node_storage.get_elem(node_id, scene_id);
            on->setPosition(on->getPosition()+delta_pos);
        }
        
        void rendering_backend_ogre::node_look_at(const vec3 look_at_point, const node_id_t node_id, const scene_id_t scene_id){
            Ogre::SceneNode* oc = node_storage.get_elem(node_id, scene_id);
            oc->lookAt(look_at_point, Ogre::Node::TransformSpace::TS_LOCAL);
        }
        void rendering_backend_ogre::scale_node(const vec3 scale_multiplier, const node_id_t node_id, const scene_id_t scene_id){
            Ogre::SceneNode* oc = node_storage.get_elem(node_id, scene_id);
            oc->scale(scale_multiplier);
        }
        void rendering_backend_ogre::set_scale_node(const vec3 new_scale, const node_id_t node_id, const scene_id_t scene_id){
            Ogre::SceneNode* oc = node_storage.get_elem(node_id, scene_id);
            oc->setScale(new_scale);
        }
}