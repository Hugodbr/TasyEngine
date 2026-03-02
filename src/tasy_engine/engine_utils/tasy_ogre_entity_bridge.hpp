#ifndef OGRE_ENTITY_BRIDGE
#define OGRE_ENTITY_BRIDGE
#include "backends/tasy_rendering_backend_ogre.hpp"
#include "components/tasy_node.hpp"
#include "tasy_entity.hpp"
#include "../tasy_engine.hpp"
#include "backends/tasy_node_storage.hpp"
#include <string>

namespace tasy{
    /**
     * Creates a new OGRE entity, and applies its corresponding `tasy::node` to an entity.
     * @param eng The main ECStasy engine to manage node and entity creation.
     * @param entity_id The identifier of the entity to attach the newly created OGRE entity to.
     * @param scene_id The identifier of the scene to create the OGRE entity in.
     * @param mesh_name The key to load the OGRE entity's mesh from.
     */
    void create_and_attach_entity(engine& eng, entity entity_id, scene scene_id, const std::string& mesh_name);
};

#endif