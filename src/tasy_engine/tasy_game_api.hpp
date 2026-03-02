#pragma once

#include <cstdint>
#include "tasy_engine.hpp"
#include "tasy_api.hpp"

//namespace tasy
//{
//
//    // --- INPUT FUNCTIONS ---
//
//    /**
//     * Keyboard key held pressed
//    */
//    TASY_API::bool (*get_key)(tasy::input::Key key);
//    /**
//     * Keyboard key pressed once in a frame
//    */
//    TASY_API::bool (*get_key_down)(tasy::input::Key key);
//    /**
//     * Keyboard key released once in a frame
//    */
//    TASY_API::bool (*get_key_up)(tasy::input::Key key);
//    /**
//     * Mouse button held pressed
//    */
//    TASY_API::bool (*get_mouse)(uint8_t button);
//    /**
//     * Mouse button pressed once in a frame
//    */
//    TASY_API::bool (*get_mouse_down)(uint8_t button);
//    /**
//     * Mouse button released once in a frame
//    */
//    TASY_API::bool (*get_mouse_up)(uint8_t button);
//    /**
//     * Mouse position in this frame
//    */
//    TASY_API::tasy::input::screen_position (*get_mouse_position)();
//    /**
//     * Mouse difference in position since last frame
//    */
//    TASY_API::tasy::input::screen_position (*get_mouse_delta)();
//
//    // --- AUDIO FUNCTIONS ---
//
//    /**
//     * Plays the sound in the path we give it.
//    */
//    TASY_API::bool (*playSound)(const std::string& path);
//
//    // --- ECS FUNCTIONS ---
//
//    /**
//     * Creates a new entity and returns its id
//    */
//    TASY_API::tasy::entity (*create_entity)();
//    /**
//     * Deletes an entity
//    */
//    TASY_API::void (*erase_entity)(tasy::entity ent);
//    /**
//     * Adds a component of type T to an entity
//    */
//    TASY_API::void (*add_component)(tasy::component cmp_id, tasy::entity ent_id, void* component_ptr);
//    /**
//     * Returns pointer to component T. Must cast the correct type
//    */
//    TASY_API::void* (*find_component)(tasy::component cmp_id, tasy::entity ent_id);
//    /**
//     * Erases a component of type T to an entity
//    */
//    TASY_API::void (*erase_component)(tasy::component cmp_id, tasy::entity ent_id);
//
//    // --- RENDERING FUNCTIONS ---
//
//    /**
//     * Creates a node with an id
//    */
//    TASY_API::node_id_t (*create_node)(scene_id_t scene_id);
//    /**
//     * Erases a node given its id
//    */
//    TASY_API::void (*erase_node)(node_id_t node_id);
//    /**
//     * Setter and Getter for the node position with the given id
//    */
//    TASY_API::void (*set_node_position)(vec3 pos, node_id_t node_id);
//    TASY_API::vec3 (*get_node_position)(node_id_t node_id);
//    /**
//     * Translates the node position 
//    */
//    TASY_API::void (*translate_node)(vec3 delta_pos, node_id_t node_id);
//    /**
//     * Scales the node a certain scale_multiplier quantity 
//    */
//    TASY_API::void (*scale_node)(vec3 scale_multiplier, node_id_t node_id);
//    /**
//     * Setter for the node scale with the given id
//    */
//    TASY_API::void (*set_scale_node)(vec3 new_scale, node_id_t node_id);
//    /**
//     * Setter for the node orientation with the given id
//    */
//    TASY_API::void (*node_look_at)(vec3 look_at_point, node_id_t node_id);
//    /**
//     * Creates a mesh for a node
//    */
//    TASY_API::void (*create_entity_mesh)(node_id_t node_id, const char* mesh_name);
//    /**
//     * Destroys a mesh from a node
//    */
//    TASY_API::void (*destroy_entity_mesh)(node_id_t node_id);
//    /**
//     * Creates a camera 
//    */
//    TASY_API::camera_id_t (*create_camera)(node_id_t node_id);
//    /**
//     * Chooses the main camera with the given id
//    */
//    TASY_API::void (*set_main_camera)(camera_id_t cam_id);
//    /**
//     * Creates a light
//    */
//    TASY_API::light_id_t (*create_light)(node_id_t node_id);
//    /**
//     * Creates a new scene
//    */
//    TASY_API::scene_id_t (*push_scene)();
//    /**
//     * Deletes a scene
//    */
//    TASY_API::scene_id_t (*pop_scene)();
//
//
//    /**
//     * Called at the beginning of the game, before the first update
//     */
//    void initGame(GameContext& ctx);
//    /**
//     * Called in every frame
//     */
//    void updateGame(GameContext& ctx, float deltaTime);
//    /**
//     * Called at the end, to release all the game data
//     */
//    void exitGame(GameContext& ctx);
//}
