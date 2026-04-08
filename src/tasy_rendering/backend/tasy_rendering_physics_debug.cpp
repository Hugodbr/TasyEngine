#include "tasy_rendering_physics_debug.hpp"
#include "utils/tasy_gizmos.hpp"
namespace tasy {
	void rendering_physics_debug::reset_gizmos(Ogre::SceneNode* node)
	{
		node->destroyAllObjects();
	}

	void rendering_physics_debug::draw_gizmos(Ogre::SceneManager* mng, Ogre::SceneNode* node, const physics_debug_data& data)
	{
		//int i = 0;
		for (const debug_data_line& line : data.debug_data_lines_buffer) {
			//// Creates a material to use when rendering lines.
			//Ogre::MaterialPtr line_mat = Ogre::MaterialManager::getSingleton().create("mat_line_" + i, "Lines");
			//line_mat->setReceiveShadows(false);
			////line_mat->setLightingEnabled(false);
			//line_mat->getTechnique(0)->getPass(0)->setDiffuse(1, 1, 1, 0);
			//line_mat->getTechnique(0)->getPass(0)->setAmbient(1, 1, 1);
			//line_mat->getTechnique(0)->getPass(0)->setSelfIllumination(line.color.r(), line.color.g(),line.color.b());
			//// FIXME: The following method seems to not be included in any headers. Is it necessary?
			////line_mat->dispose(); 
			create_line(mng, line.pos0, line.pos1, node, debug_material_keys[line.mtrl]);
		}
	}
}
