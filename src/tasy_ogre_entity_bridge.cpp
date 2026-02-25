#include "tasy_ogre_entity_bridge.hpp"

namespace tasy{
void ogre_entity_bridge::create_and_attach_entity(Engine& eng, rendering_backend_ogre& rbo, std::string& mesh_name, scene_id_t scene_id){
    entity new_entity_id = eng.create_entity();
    component new_component_id = eng.register_component();

    node_id_t node_id = rbo.create_node(scene_id);
    rbo.createEntity(node_id,scene_id,mesh_name);

    node new_node{node_id};
    
    eng.add_component(new_entity_id,new_component_id,new_node);
};
};