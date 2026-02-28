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
        /**
         * Constructor vacio, crea el nodo root de ogre
         */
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
         * Will throw if the maximum number of scenes (2^6=64) will be reached with the call to this function
         */
        scene_id_t push_back_scene();
        /**
         * Pops scene at the top of the scene stack, returns the id of the scene directly behind the popped scene
         * The entire scene popped is erased, including nodes, (ogre) entities, cameras and lights
         * Will throw and exception if there's no scenes left to pop
         */
        scene_id_t pop_back_scene();
        /**
         * Creates a node in ogre in the corresponding scene, and returns the unique identifier of that node.
         * Will throw if scene does nos exist
         */
        node_id_t create_node(const scene_id_t scene);
        /**
         * Erases a node with given id.
         * Will throw if the node does not exist
         */
        void erase_node(const node_id_t node_id);
        /** Creates an entity with given mesh and attach it to the given Ogre::SceneNode */
        void createEntity(const node_id_t node_id, const std::string& mesh_name);
        /** destroy all objects attached to this node.
         * TODO: This should only destroy the entity, right now destroys all objects (not nodes) that are attached to this object, that includes, cameras and lights as well
        */
        void destroyEntity(const node_id_t node_id);
        /**
         * creates a camera in ogre and attaches it to the node given
         */
        camera_id_t create_camera(const node_id_t node_id);
        /**
         * creates a light in ogre and attaches it to the given node
         */
        light_id_t create_light(const node_id_t node_id);
        /**
         * This function destroys the current viewport and creates another one with the camera given. 
         */
        void set_as_main_camera(const camera_id_t cam_id);
        /**
         * This function returns the vector3 position of the node we asked for
         */
        vec3 get_node_position(const node_id_t node_id);
        /**
         * This functions sets to new_pos the vector3 position of the ogre node given.
         */
        void set_node_position(const vec3 new_pos, const node_id_t node_id);
        /**
         * This function adds the vec3 delta_pos to the current position of the ogre node
         */
        void translate_node(const vec3 delta_pos, const node_id_t node_id);
        /**
         * This function multiplies the current scale of the node by scale_multiplier on each axis
         */
        void scale_node(const vec3 scale_multiplier, const node_id_t node_id);
        /**
         * This function sets the current scale of the node to new_scale
         */
        void set_scale_node(const vec3 new_scale, const node_id_t node_id);
        /**
         * This function sets the quaternion orientation of the ogre node, so that it looks towards the point given in look_at_point. 
         * Specially useful in nodes with cameras.
         */
        void node_look_at(const vec3 look_at_point, const node_id_t node_id);
    private:
        long long unsigned int number_to_add_in_names_so_that_ogre_does_not_implode_cause_it_loves_stringtyping = 0;
        //--------------------------------------------------------------------------------------------------------------------------------------------
        // This functions are needed to initialize ogre, but are no useful to the user
        struct window_procedure_userdata {
            WNDPROC previous_procedure{nullptr};
            bool close_requested{false};
        };
        bool error{false};
        window_procedure_userdata data{};
        static LRESULT CALLBACK window_procedure(HWND hwnd, UINT msg, WPARAM wparam, LPARAM lparam);
        Ogre::Root root{};
        OgreSetib::SGTechniqueResolverListener shader_technique_solver{nullptr};
        //--------------------------------------------------------------------------------------------------------------------------------------------
        //Ogre message queue to get notified of events
        MSG queue_message{};
        //How many messages queue_message has
        int queue_message_status{std::numeric_limits<int>::max()};
        /**
         * Stores the pointers to the ogre::SceneNodes that have been created and are still alive in tasy
         * Its practically a vector<vector<Ogre::SceneNode*>> so that each vector is a scene. And then each element is a node_ptr
         */
        scene_element_storage<Ogre::SceneNode*> node_storage{};
        /**
         * Stores the pointers to the ogre::Cameras that have been created and are still alive in tasy
         * Its practically a vector<vector<Ogre::Camera*>> so that each vector is a scene. And then each element is a camera_ptr
         */
        scene_element_storage<Ogre::Camera*> camera_storage{};
        /**
         * Stores the pointers to the ogre::Light that have been created and are still alive in tasy
         * Its practically a vector<vector<Ogre::SceneNode*>> so that each vector is a scene. And then each element is a node_ptr
         */
        scene_element_storage<Ogre::Light*> light_storage{};
        //Maybe another scene_element_storage is needed for entities
        /**
         * Stores in a stack-like vector the scenes. We may access any of the scenes in this vector. But the only possible public operations are push and pop. 
         * So that only the last added scene can be erased, and new scenes can only go on top
         */
        std::vector<Ogre::SceneManager*> scene_storage{};
        
        /**
         * Return the scene id of the scene "node" lives in
         */
        scene_id_t find_node_scene(node_id_t node);

        // FIXME: RAII!
        // FIXME: provide window via another methods. This is just for testing
        Ogre::RenderWindow* window{nullptr};
    public:
    };
}

#endif