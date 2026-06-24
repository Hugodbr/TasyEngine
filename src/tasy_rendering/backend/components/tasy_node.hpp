#ifndef TASY_NODE   
#define TASY_NODE

#include "../tasy_rendering_types.hpp"

namespace tasy{
    using node_id_t = rendering_scene_object_identifier;

struct node{
    /**
     * Stores the unique identifier of the tasy node the entity is associated with. 
     * Will be accessed during the Game Loop End stage to convey Transform information to tasy rendering system.
     */
    node_id_t node_id;
    bool visible;
};
}

#endif