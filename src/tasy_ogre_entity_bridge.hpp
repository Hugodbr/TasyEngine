#ifndef OGRE_ENTITY_BRIDGE
#define OGRE_ENTITY_BRIDGE
#include "tasy_rendering_backend_ogre.hpp"
#include "../../tasy_component/src/tasy_node.hpp"
#include "tasy_engine.hpp"
#include "tasy_node_storage.hpp"

namespace tasy{
    struct ogre_entity_bridge{
        void create_and_attach_entity(engine&, std::string&, scene_id_t);
        void attach_entity(engine&, std::string&, entity);
    };
};

#endif