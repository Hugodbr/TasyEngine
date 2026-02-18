#include "tasy_rendering_backend_ogre.hpp"
#include <tasy_error.hpp>
#include <iostream>
#include <filesystem>

namespace tasy{
    std::string get_exe_directory()
    {
        char path[MAX_PATH];
        GetModuleFileNameA(NULL, path, MAX_PATH);

        return std::filesystem::path(path).parent_path().string();
    }
    rendering_backend_ogre::rendering_backend_ogre()
        : ogre_root(Ogre::Root("plugins.cfg")) {
            std::cout << "directory: "<< get_exe_directory()+ "\\" +"plugins.cfg"<<'\n';
        }

    void rendering_backend_ogre::load_configuration_file(std::string&& file_name){
        // set up resources
        // Load resource paths from config file
        Ogre::ConfigFile configuration_file{};
        configuration_file.load(file_name);

        // Go through all sections & settings in the file
        const Ogre::ConfigFile::SettingsBySection_ &grouped_settings = configuration_file.getSettingsBySection();

        for (const auto &settings : grouped_settings) {
            const Ogre::String &section_name = settings.first;
            // std::cout << "[RESOURCE]: Section - " << section_name << '\n';
            for (const auto it : settings.second) {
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
    }
    void rendering_backend_ogre::setup_renderer(){
        const auto& renderers = ogre_root.getAvailableRenderers();
        // for (const auto &rs : renderers) {
        //     std::cout << "[RENDER SYSTEM]: " << rs->getName() << '\n';
        // }
        ogre_root.setRenderSystem(*std::find_if(renderers.begin(), renderers.end(), [](const auto &renderer){
            return renderer->getName() == "OpenGL 3+ Rendering Subsystem";
        }));
    }
    void rendering_backend_ogre::initialize_shader_generator(){
        OgreSetib::SGTechniqueResolverListener shader_technique_solver{nullptr};
    #ifdef OGRE_BUILD_COMPONENT_RTSHADERSYSTEM
        if (Ogre::RTShader::ShaderGenerator::initialize()) {
            auto &shader_generator = Ogre::RTShader::ShaderGenerator::getSingleton();
            shader_technique_solver = OgreSetib::SGTechniqueResolverListener{&shader_generator};
            Ogre::MaterialManager::getSingleton().addListener(&shader_technique_solver);
        } else {
            std::cerr << "Fatal error: Could not initialize Runtime Shader Generator.";
            exit(EXIT_FAILURE);
        }
    #endif
    }
    LRESULT CALLBACK rendering_backend_ogre::window_procedure(HWND hwnd, UINT msg, WPARAM wparam, LPARAM lparam) {
        auto* mdata = 
            reinterpret_cast<window_procedure_userdata*>(GetWindowLongPtr(hwnd, GWLP_USERDATA));
        if (msg == WM_CLOSE) {
            mdata->close_requested = true;
            return 0;
        }
        return CallWindowProc(mdata->previous_procedure, hwnd, msg, wparam, lparam);
    }
    void rendering_backend_ogre::setup_window_handler(){
//SETUP WINDOW HANDLE
        HWND window_handle = nullptr;
        ogre_window->getCustomAttribute("WINDOW", &window_handle);
        data = window_procedure_userdata{
            reinterpret_cast<WNDPROC>(GetWindowLongPtr(window_handle, GWLP_WNDPROC)),
            false
        };
        SetWindowLongPtr(window_handle, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(&data));
        SetWindowLongPtr(window_handle, GWLP_WNDPROC, reinterpret_cast<LONG_PTR>(window_procedure));
    }

    bool rendering_backend_ogre::init_ogre(){
        std::cout << "Ogre Root: " << static_cast<const void*>(&ogre_root) << std::endl;
        load_configuration_file("resources.cfg");
        setup_renderer();

        //SETUP WINDOW
        ogre_window = ogre_root.initialise(true);
        initialize_shader_generator();
        setup_window_handler();

        Ogre::ResourceGroupManager::getSingleton().initialiseAllResourceGroups();
        ogre_scene_mngr = ogre_root.createSceneManager();
        Ogre::RTShader::ShaderGenerator::getSingleton().addSceneManager(ogre_scene_mngr);
        
        static constexpr Ogre::Vector3 node_position{0.0, 0.0, -500.0};
        auto camera_node = ogre_scene_mngr->getRootSceneNode()->createChildSceneNode();
        auto camera = ogre_scene_mngr->createCamera("main_camera");
        camera_node->attachObject(camera);
        camera_node->setPosition(Ogre::Vector3{-300.0, 300.0, 300.0});
        camera_node->lookAt(node_position, Ogre::Node::TransformSpace::TS_WORLD);

        auto viewport = ogre_window->addViewport(camera);
        viewport->setMaterialScheme(Ogre::RTShader::ShaderGenerator::DEFAULT_SCHEME_NAME);

        // auto ogre_scene_node_deleter = [&scene_manager](Ogre::SceneNode *node) {
        //     scene_manager->destroySceneNode(node);
        // };
        auto mesh_node = ogre_scene_mngr->getRootSceneNode()->createChildSceneNode();
        auto mesh = ogre_scene_mngr->createEntity("ogrehead.mesh");
        mesh_node->attachObject(mesh);
        mesh_node->translate(node_position);

        auto light_node = ogre_scene_mngr->getRootSceneNode()->createChildSceneNode();
        auto light = ogre_scene_mngr->createLight(Ogre::Light::LightTypes::LT_DIRECTIONAL);
        light_node->attachObject(light);

        ogre_scene_mngr->setAmbientLight(Ogre::ColourValue{0.35f, 0.35f, 0.55f});

        
        // TODO: @Eric11195 Here add sample logic to allocate a couple of render objects back in `tasy_rendering` storage
        

        MSG queue_message;
        int queue_message_status;
        bool done = false;
        bool error = false;
        while (!done) {
            ogre_root.renderOneFrame();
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
    }

    //NODES AND ENTITIES =============================================================================================================
        scene_id_t rendering_backend_ogre::push_back_scene(){
            //CREATE SCENE IN OGRE
            //push back scene to scene_storage
            //TODO: create scene and add it to scene_storage
            node_storage.push_back_scene();

            tasy::unimplemented_fail("Error: unimplemented function rendering_backend_ogre::push_back_scene");
            return scene_id_t{};
        }
        void rendering_backend_ogre::pop_back_scene(){
            //ERASE SCENE IN OGRE
            Ogre::SceneManager* ogre_scene = scene_storage.at(scene_storage.size()-1);
            (void)ogre_scene;
            //TODO: ITERATE OVER ALL OBJECTS IN THIS SCENE detach from node, and then delete
            //ogre_scene->destroyAllParticleSystems();ogre_scene->destroyAllEntities();ogre_scene->destroyAllCameras();
            scene_storage.pop_back();
            node_storage.pop_back_scene();
        }
        node_id_t rendering_backend_ogre::create_node(scene_id_t scene_id){
            //CREATE NODE IN OGRE SCENE
            const auto scene_index = scene_id.read_index();
            if(scene_index >= scene_storage.size()){
                assert(false && "Error: Trying to create a node in an scene with id greater than the number of actual scenes in call to rendering_backend_ogre::create_node");
                exit(EXIT_FAILURE);
            }
            Ogre::SceneNode* ogre_node = scene_storage.at(scene_index)->getRootSceneNode()->createChildSceneNode();
            return node_storage.insert_scene_node(ogre_node, scene_id);
        }
        node_id_t rendering_backend_ogre::erase_node(node_id_t node_id, scene_id_t scene_id){
            const auto scene_index = scene_id.read_index();
            if(scene_index >= scene_storage.size()){
                assert(false && "Error: Trying to erase a node in an scene with id greater than the number of actual scenes in call to rendering_backend_ogre::erase_node");
                exit(EXIT_FAILURE);
            }
            scene_storage.at(scene_index)->destroySceneNode(node_storage.get_ogre_node(node_id,scene_id));
            node_storage.erase_scene_node(node_id,scene_id);
        
            tasy::unimplemented_fail("Error: unimplemented function rendering_backend_ogre::erase_node");
            return node_id_t{};
        }
        void rendering_backend_ogre::createEntity(node_id_t node_id, scene_id_t scene_id, std::string mesh_name){
            Ogre::Entity* ogre_entity = scene_storage.at(scene_id.read_index())->createEntity(mesh_name);
            node_storage.get_ogre_node(node_id, scene_id)->attachObject(ogre_entity);
        }
        void rendering_backend_ogre::destroyEntity(node_id_t node_id, scene_id_t scene_id){
            node_storage.get_ogre_node(node_id,scene_id)->destroyAllObjects();
        }
}