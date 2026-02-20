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
        rendering_backend_ogre();
        bool init_ogre();
        bool update();
        void end_ogre();

        //NODES AND ENTITIES
        scene_id_t push_back_scene();
        void pop_back_scene();
        node_id_t create_node(scene_id_t scene);
        void erase_node(node_id_t node_id, scene_id_t scene_id);
        /** Creates an entity with given mesh and attach it to the given Ogre::SceneNode */
        void createEntity(node_id_t node_id, scene_id_t scene_id, std::string mesh_name);
        void destroyEntity(node_id_t node_id, scene_id_t scene_id);
        camera_id_t create_camera(node_id_t node_id, scene_id_t scene_id);
        void create_light(node_id_t node_id, scene_id_t scene_id);
        void set_as_main_camera(camera_id_t cam_id, scene_id_t scene_id);
        vec3 get_node_position(node_id_t node_id, scene_id_t scene_id);
        void set_node_position(vec3 new_pos, node_id_t node_id, scene_id_t scene_id);
        void add_to_node_position(vec3 delta_pos, node_id_t node_id, scene_id_t scene_id);
    private:
        long long unsigned int number_to_add_in_names_so_that_ogre_does_not_implode_cause_it_loves_stringtyping = 0;
        struct window_procedure_userdata {
            WNDPROC previous_procedure{nullptr};
            bool close_requested{false};
        };
        bool error{false};
        window_procedure_userdata data{};
        static LRESULT CALLBACK window_procedure(HWND hwnd, UINT msg, WPARAM wparam, LPARAM lparam);
        Ogre::Root root{};
        OgreSetib::SGTechniqueResolverListener shader_technique_solver{nullptr};
        MSG queue_message{};
        int queue_message_status{std::numeric_limits<int>::max()};
        scene_element_storage<Ogre::SceneNode*> node_storage{};
        scene_element_storage<Ogre::Camera*> camera_storage{};
        std::vector<Ogre::SceneManager*> scene_storage{};

        // FIXME: provide camera via another methods. This is just for testing
        Ogre::SceneNode *camera_node{nullptr};

        // FIXME: std::unique_ptr
        Ogre::SceneManager* scene_manager{nullptr};
    public:
        // FIXME: provide window via another methods. This is just for testing
        Ogre::RenderWindow* window{nullptr};
    };
}

#endif