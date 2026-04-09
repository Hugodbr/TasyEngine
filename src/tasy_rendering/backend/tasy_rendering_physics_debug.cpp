#include "tasy_rendering_physics_debug.hpp"
#include "utils/tasy_gizmos.hpp"
namespace tasy {
	void rendering_physics_debug::reset_gizmos(Ogre::SceneNode* node)
	{
		node->destroyAllObjects();
	}

	void rendering_physics_debug::draw_gizmos(Ogre::SceneManager* mng, Ogre::SceneNode* node, const physics_debug_data& data)
	{
		for (const debug_data_line& line : data.debug_data_lines_buffer) {

			// Creates a material to use when rendering lines, or uses an existing one.
			Ogre::String color_name = std::to_string(line.color);

			if (!Ogre::MaterialManager::getSingleton().resourceExists(color_name, "tasy_engine_base_assets")) {

				Ogre::MaterialPtr line_mat = Ogre::MaterialManager::getSingleton().create(color_name, "tasy_engine_base_assets");

				uint8_t r0 = (line.color >> 16) & 0xFF;
				uint8_t g0 = (line.color >> 8) & 0xFF;
				uint8_t b0 = (line.color) & 0xFF;

				line_mat->setSceneBlending(Ogre::SBT_TRANSPARENT_ALPHA);
				line_mat->setCullingMode(Ogre::CULL_NONE);
				line_mat->setDepthCheckEnabled(false);
				line_mat->setDiffuse(r0, g0, b0, 1);
				line_mat->setSelfIllumination(r0, g0, b0);
			}
				
			create_line(mng, line.pos0, line.pos1, node, color_name);
		}
	}
}
