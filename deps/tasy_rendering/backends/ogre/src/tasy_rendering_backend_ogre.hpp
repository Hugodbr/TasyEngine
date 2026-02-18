#ifndef TASY_RENDERING_BACKEND_HPP
#define TASY_RENDERING_BACKEND_HPP

#include "tasy_node_storage.hpp"
#include <Ogre.h>
#include <OgreRoot.h>
#include <OgreResource.h>
#include <OgreFileSystemLayer.h>
#include <OgreConfigPaths.h>
#include <OgreRTShaderSystem.h>
#include <OgreSGTechniqueResolverListener.hpp>

#include <iostream>
#include <memory>
#include <thread>
#include <chrono>
#include <windows.h>

namespace tasy{
    struct rendering_backend_ogre{        
        //OGRE MAIN LOOP
        rendering_backend_ogre();
        bool init_ogre();

        //NODES AND ENTITIES
        scene_id_t push_back_scene();
        void pop_back_scene();
        node_id_t create_node(scene_id_t scene);
        node_id_t erase_node(node_id_t node_id, scene_id_t scene_id);
        /** Creates an entity with given mesh and attach it to the given Ogre::SceneNode */
        void createEntity(node_id_t node_id, scene_id_t scene_id, std::string mesh_name);
        void destroyEntity(node_id_t node_id, scene_id_t scene_id);
    
    private:    
        Ogre::Root ogre_root;
        Ogre::RenderWindow* ogre_window;
        Ogre::SceneManager* ogre_scene_mngr;
        node_storage node_storage{};
        std::vector<Ogre::SceneManager*> scene_storage{};
        struct window_procedure_userdata {
            WNDPROC previous_procedure{nullptr};
            bool close_requested{false};
        };
        window_procedure_userdata data;
        static LRESULT CALLBACK window_procedure(HWND hwnd, UINT msg, WPARAM wparam, LPARAM lparam);
        
        void load_configuration_file(std::string&& file_name);
        void setup_renderer();
        void initialize_shader_generator();
        void setup_window_handler();
    };
}

#endif