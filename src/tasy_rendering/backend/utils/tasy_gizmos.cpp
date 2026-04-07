#include "tasy_gizmos.hpp"
#include <OgreMaterial.h>
#include <tasy_error.hpp>
namespace tasy {
    bool create_line
    (Ogre::SceneManager* sceneManager, const vec3_f32& a, const vec3_f32& b, const char* name, Ogre::SceneNode* node, const char* mtrl_name)
    {
        // Creates the line and its respective node.
        Ogre::ManualObject* line = sceneManager->createManualObject(name);

        // TODO: Move to debug render interface
        //// Creates a material to use when rendering lines.
        //Ogre::MaterialPtr line_mat = Ogre::MaterialManager::getSingleton().create(name,"Lines");
        //line_mat->setReceiveShadows(false);
        //line_mat->getTechnique(0)->getPass(0)->setDiffuse(1, 1, 1, 0);
        //line_mat->getTechnique(0)->getPass(0)->setAmbient(1, 1, 1);
        //line_mat->getTechnique(0)->getPass(0)->setSelfIllumination(1, 1, 1);
        //// FIXME: The following method seems to not be included in any headers. Is it necessary?
        ////line_mat->dispose(); 

        // Creates a line pattern from the given points, attaching the given material.
        line->begin(mtrl_name, Ogre::RenderOperation::OT_LINE_LIST);
        line->position(a.x(), a.y(), a.z());
        line->position(b.x(), b.y(), b.z());
        line->end();

        node->attachObject(line);
        return true;
    }
}
