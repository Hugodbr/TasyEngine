#include <Ogre.h>
#include <OgreRoot.h>
#include <OgreResource.h>
#include <OgreFileSystemLayer.h>
#include <OgreConfigPaths.h>
#include <OgreRTShaderSystem.h>
#include <OgreOverlaySystem.h>
#include <OgreSGTechniqueResolverListener.hpp>

#include <tasy_rendering_backend_ogre.hpp>
#include <tasy_ui.hpp>

#include <iostream>
#include <memory>
#include <thread>
#include <chrono>
#include <windows.h>

// #include <OgreRTShaderExports.h>

// XXX: source -> https://wiki.ogre3d.org/Ogre+Wiki+Tutorial+Framework#TinyOgre

struct window_procedure_userdata {
    WNDPROC previous_procedure{nullptr};
    bool close_requested{false};
};

LRESULT CALLBACK window_procedure(HWND hwnd, UINT msg, WPARAM wparam, LPARAM lparam) {
    auto* data =
        reinterpret_cast<window_procedure_userdata*>(GetWindowLongPtr(hwnd, GWLP_USERDATA));
    if (msg == WM_CLOSE) {
        data->close_requested = true;
        return 0;
    }
    return CallWindowProc(data->previous_procedure, hwnd, msg, wparam, lparam);
}

int main(void) {
    // OgreBites::ApplicationContext app_context;
    auto root = Ogre::Root("plugins.cfg");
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


//     const auto& mediaDir = Ogre::FileSystemLayer::resolveBundlePath(OGRE_MEDIA_DIR);
//     auto &resource_group_manager = Ogre::ResourceGroupManager::getSingleton();
//     resource_group_manager.addResourceLocation(mediaDir + "/Main", "FileSystem", Ogre::RGN_INTERNAL);
// #ifdef OGRE_BUILD_COMPONENT_RTSHADERSYSTEM
//     resource_group_manager.addResourceLocation(mediaDir + "/RTShaderLib/GLSL", "FileSystem", Ogre::RGN_INTERNAL);
//     resource_group_manager.addResourceLocation(mediaDir + "/RTShaderLib/HLSL_Cg", "FileSystem", Ogre::RGN_INTERNAL);
// #endif


    const auto& renderers = root.getAvailableRenderers();
    // for (const auto &rs : renderers) {
    //     std::cout << "[RENDER SYSTEM]: " << rs->getName() << '\n';
    // }
    root.setRenderSystem(*std::find_if(renderers.begin(), renderers.end(), [](const auto &renderer){
        return renderer->getName() == "OpenGL 3+ Rendering Subsystem";
    }));
    static constexpr auto window_deleter = [](Ogre::RenderWindow* win) {
        win->destroy();
    };
    auto window = std::unique_ptr<Ogre::RenderWindow, decltype(window_deleter)>(
        root.initialise(true),
        window_deleter
    );
    std::cout << "Ogre Render Window: " << static_cast<const void*>(window.get()) << std::endl;
    
    
    OgreSetib::SGTechniqueResolverListener shader_technique_solver{nullptr};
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
    window_procedure_userdata data{
        reinterpret_cast<WNDPROC>(GetWindowLongPtr(window_handle, GWLP_WNDPROC)),
        false
    };
    SetWindowLongPtr(window_handle, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(&data));
    SetWindowLongPtr(window_handle, GWLP_WNDPROC, reinterpret_cast<LONG_PTR>(window_procedure));
    Ogre::ResourceGroupManager::getSingleton().initialiseAllResourceGroups();


    auto scene_manager_deleter = [&root](Ogre::SceneManager* manager) {
        manager->clearScene();
        root.destroySceneManager(manager);
    };
    auto scene_manager = std::unique_ptr<Ogre::SceneManager, decltype(scene_manager_deleter)>(
        root.createSceneManager(),
        scene_manager_deleter
    );
    Ogre::RTShader::ShaderGenerator::getSingleton().addSceneManager(scene_manager.get());


    static constexpr Ogre::Vector3 node_position{0.0, 0.0, -500.0};
    auto camera_node = scene_manager->getRootSceneNode()->createChildSceneNode();
    auto camera = scene_manager->createCamera("main_camera");
    camera_node->attachObject(camera);
    camera_node->setPosition(Ogre::Vector3{-300.0, 300.0, 300.0});
    camera_node->lookAt(node_position, Ogre::Node::TransformSpace::TS_WORLD);

    auto viewport = window->addViewport(camera);
    viewport->setMaterialScheme(Ogre::RTShader::ShaderGenerator::DEFAULT_SCHEME_NAME);

    // auto ogre_scene_node_deleter = [&scene_manager](Ogre::SceneNode *node) {
    //     scene_manager->destroySceneNode(node);
    // };
    auto mesh_node = scene_manager->getRootSceneNode()->createChildSceneNode();
    auto mesh = scene_manager->createEntity("ogrehead.mesh");
    mesh_node->attachObject(mesh);
    mesh_node->translate(node_position);

    auto light_node = scene_manager->getRootSceneNode()->createChildSceneNode();
    auto light = scene_manager->createLight(Ogre::Light::LightTypes::LT_DIRECTIONAL);
    light_node->attachObject(light);

    scene_manager->setAmbientLight(Ogre::ColourValue{0.35f, 0.35f, 0.55f});

    // TASY_UI
    
    // Inicializamos el OverlaySystem
    auto overlay_system = std::make_unique<Ogre::OverlaySystem>();
    scene_manager->addRenderQueueListener(overlay_system.get());

    // Creamos una UI
    TasyUI ui = TasyUI(window->getWidth(), window->getHeight());
    ui.initUI("MenuPrincipal");

    // Le añadimos una imagen
    
    // Opcion 1, añadir componente image2d
    //tasy::image2d img1{ "pantalla.png", {0, 0}, {1920 / 2, 1080 / 2} };
    //tasy::image2d img1{ "1d_debug.png", {0, 0}, {1920 / 2, 1080 / 2} };
    //ui.addImage(img1);

    // Opcion 2, añadir por parametros
    // ui.addImage("../../../src/samples/ogre_main_loop/assets/pantalla.png", 0, 0, 1920 / 2, 1080 / 2);
    // ui.addImage("../assets/pantalla.png", 0, 0, 1920 / 2, 1080 / 2);
    ui.addImage("1d_debug.png", 0.5, 0.5, 0.3, 0.3, true);


    // TODO: @Eric11195 Here add sample logic to allocate a couple of render objects back in `tasy_rendering` storage
    // tasy::rendering_backend_ogre rendering_backend{};
    // auto scene_id = rendering_backend.push_back_scene();
    // (void)scene_id;

    MSG queue_message;
    int queue_message_status;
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
}