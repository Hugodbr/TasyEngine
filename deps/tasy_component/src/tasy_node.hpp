#ifndef TASY_NODE   
#define TASY_NODE

#include <stdint.h>
#include <tasy_identifier.hpp>
#include "tasy_rendering_backend_ogre.hpp"

namespace tasy{
struct tasy_node{
    /**
     * Stores the unique identifier of the OGRE node the entity is associated with. 
     * Will be accessed during the Game Loop End stage to convey Transform information to OGRE.
     */
    node_id_t ogre_node_ID;
};
}

#endif