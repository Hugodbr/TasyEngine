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

        inline size_t get_scene_stack_size() {
            return scene_storage.size();
        };

        //NODES AND ENTITIES
        /**
         * Pushes scene to the top of the scene stack, returns the id of the scene just created
         */
        scene_id_t push_back_scene();
        /**
         * Pops scene at the top of the scene stack, returns the id of the scene directly behind the popped scene
         */
        scene_id_t pop_back_scene();
        node_id_t create_node(const scene_id_t scene);
        void erase_node(const node_id_t node_id, const scene_id_t scene_id);
        /** Creates an entity with given mesh and attach it to the given Ogre::SceneNode */
        void createEntity(const node_id_t node_id, const scene_id_t scene_id, const std::string& mesh_name);
        void destroyEntity(const node_id_t node_id, const scene_id_t scene_id);
        camera_id_t create_camera(const node_id_t node_id, const scene_id_t scene_id);
        light_id_t create_light(const node_id_t node_id, const scene_id_t scene_id);
        void set_as_main_camera(const camera_id_t cam_id, const scene_id_t scene_id);
        vec3 get_node_position(const node_id_t node_id, const scene_id_t scene_id);
        void set_node_position(const vec3 new_pos, const node_id_t node_id, const scene_id_t scene_id);
        void translate_node(const vec3 delta_pos, const node_id_t node_id, const scene_id_t scene_id);
        void scale_node(const vec3 scale_multiplier, const node_id_t node_id, const scene_id_t scene_id);
        void set_scale_node(const vec3 new_scale, const node_id_t node_id, const scene_id_t scene_id);
        void node_look_at(const vec3 look_at_point, const node_id_t node_id, const scene_id_t scene_id);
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
        scene_element_storage<Ogre::Light*> light_storage{};
        std::vector<Ogre::SceneManager*> scene_storage{};
        
        // FIXME: provide camera via another methods. This is just for testing
        Ogre::SceneNode *camera_node{nullptr};

        // FIXME: std::unique_ptr
        Ogre::SceneManager* scene_manager{nullptr};
    public:
        // FIXME: RAII!
        // FIXME: provide window via another methods. This is just for testing
        Ogre::RenderWindow* window{nullptr};
    };
}

#endif