#include "tasy_gizmos.hpp"
#include <OgreMaterial.h>
#include <tasy_error.hpp>
namespace tasy {
    void create_line
    (Ogre::SceneManager* scene_manager, const vec3_f32& a, const vec3_f32& b, Ogre::SceneNode* node, Ogre::MaterialPtr mtrl_ptr)
    {
        // Creates the line and its respective node.
        Ogre::ManualObject* line = scene_manager->createManualObject();

        // Creates a line pattern from the given points, attaching the given material.
        line->begin(mtrl_ptr, Ogre::RenderOperation::OT_LINE_LIST);
        line->position(a.x(), a.y(), a.z());
        line->position(b.x(), b.y(), b.z());
        line->end();

        node->attachObject(line);
    }

    void create_line
    (Ogre::SceneManager* sceneManager, const vec3_f32& a, const vec3_f32& b, Ogre::SceneNode* node, Ogre::String mtrl_name)
    {
        // Creates the line and its respective node.
        Ogre::ManualObject* line = sceneManager->createManualObject();

        // Creates a line pattern from the given points, attaching the given material.
        line->begin(mtrl_name, Ogre::RenderOperation::OT_LINE_LIST, "tasy_engine_base_assets");
        line->position(a.x(), a.y(), a.z());
        line->position(b.x(), b.y(), b.z());
        line->end();

        node->attachObject(line);
    }
}
