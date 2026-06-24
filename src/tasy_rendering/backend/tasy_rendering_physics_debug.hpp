#ifndef TASY_RENDERING_PHYSICS_DEBUG
#define TASY_RENDERING_PHYSICS_DEBUG
#include <tasy_physics_debug_data.hpp>
#include <Ogre.h>
#include <unordered_map>
namespace tasy {
	struct rendering_physics_debug {

		void reset_gizmos(Ogre::SceneNode*);
		void draw_gizmos(Ogre::SceneManager*, Ogre::SceneNode*, const physics_debug_data&);

	private:
		struct ColorBatch {
			Ogre::ManualObject* mo;
			size_t allocated;
		};
		std::unordered_map<uint32_t, ColorBatch> batches;
	};
}
#endif // !TASY_RENDERING_PHYSICS_DEBUG
