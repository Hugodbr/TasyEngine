#include <tasy_rendering_backend_ogre.hpp>
#include <component/tasy_node.hpp>
#include <tasy_entity.hpp>
#include "../tasy_engine.hpp"
#include <tasy_node_storage.hpp>
#include <string>
namespace tasy{
    
void engine::create_and_attach_entity(entity entity_id, scene scene_id, const std::string& mesh_name){
    // OGRE node creation.
    node_id_t node_id = engine_rendering.create_node(scene_id);

    // OGRE entity creation
    engine_rendering.create_entity(node_id,mesh_name);

    // tasy::node creation
    node new_node{node_id};
    
    // Adds the tasy::node component to the entity.
    add_component(get_engine_cmp_id(NODE_CMP_ID), entity_id, new_node);
};

};