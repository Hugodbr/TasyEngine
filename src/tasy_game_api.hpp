#pragma once

#include <cstdint>
#include "tasy_engine.hpp"

namespace tasy
{
    struct GameContext
    {
        // --- INPUT FUNCTIONS ---

        /**
         * Keyboard key held pressed
        */
        bool (*get_key)(tasy::input::Key key);
        /**
         * Keyboard key pressed once in a frame
        */
        bool (*get_key_down)(tasy::input::Key key);
        /**
         * Keyboard key released once in a frame
        */
        bool (*get_key_up)(tasy::input::Key key);
        /**
         * Mouse button held pressed
        */
        bool (*get_mouse)(uint8_t button);
        /**
         * Mouse button pressed once in a frame
        */
        bool (*get_mouse_down)(uint8_t button);
        /**
         * Mouse button released once in a frame
        */
        bool (*get_mouse_up)(uint8_t button);
        /**
         * Mouse position in this frame
        */
        tasy::input::screen_position (*get_mouse_position)();
        /**
         * Mouse difference in position since last frame
        */
        tasy::input::screen_position (*get_mouse_delta)();

        // --- AUDIO FUNCTIONS ---

        /**
         * Plays the sound in the path we give it.
        */
        bool (*playSound)(const std::string& path);

        // --- ECS FUNCTIONS ---

        /**
         * Creates a new entity and returns its id
        */
        tasy::entity (*create_entity)();
        /**
         * Deletes an entity
        */
        void (*erase_entity)(tasy::entity ent);
        /**
         * Adds a component of type T to an entity
        */
        void (*add_component)(tasy::component cmp_id, tasy::entity ent_id, void* component_ptr);
        /**
         * Returns pointer to component T. Must cast the correct type
        */
        void* (*find_component)(tasy::component cmp_id, tasy::entity ent_id);
        /**
         * Erases a component of type T to an entity
        */
        void (*erase_component)(tasy::component cmp_id, tasy::entity ent_id);

        // --- RENDERING FUNCTIONS ---

        /**
         * Creates a node with an id
        */
        node_id_t (*create_node)(scene_id_t scene_id);
        /**
         * Erases a node given its id
        */
        void (*erase_node)(node_id_t node_id);
        /**
         * Setter and Getter for the node position with the given id
        */
        void (*set_node_position)(vec3 pos, node_id_t node_id);
        vec3 (*get_node_position)(node_id_t node_id);
        /**
         * Translates the node position 
        */
        void (*translate_node)(vec3 delta_pos, node_id_t node_id);
        /**
         * Scales the node a certain scale_multiplier quantity 
        */
        void (*scale_node)(vec3 scale_multiplier, node_id_t node_id);
        /**
         * Setter for the node scale with the given id
        */
        void (*set_scale_node)(vec3 new_scale, node_id_t node_id);
        /**
         * Setter for the node orientation with the given id
        */
        void (*node_look_at)(vec3 look_at_point, node_id_t node_id);
        /**
         * Creates a mesh for a node
        */
        void (*create_entity_mesh)(node_id_t node_id, const char* mesh_name);
        /**
         * Destroys a mesh from a node
        */
        void (*destroy_entity_mesh)(node_id_t node_id);
        /**
         * Creates a camera 
        */
        camera_id_t (*create_camera)(node_id_t node_id);
        /**
         * Chooses the main camera with the given id
        */
        void (*set_main_camera)(camera_id_t cam_id);
        /**
         * Creates a light
        */
        light_id_t (*create_light)(node_id_t node_id);
        /**
         * Creates a new scene
        */
        scene_id_t (*push_scene)();
        /**
         * Deletes a scene
        */
        scene_id_t (*pop_scene)();
    
    };

    /**
     * Called at the beginning of the game, before the first update
     */
    void initGame(GameContext& ctx);
    /**
     * Called in every frame
     */
    void updateGame(GameContext& ctx, float deltaTime);
    /**
     * Called at the end, to release all the game data
     */
    void exitGame(GameContext& ctx);
}
