#ifndef TASY_RENDERING_PHYSICS_DEBUG
#define TASY_RENDERING_PHYSICS_DEBUG
#include <tasy_physics_debug_data.hpp>
#include <Ogre.h>
namespace tasy {
	struct rendering_physics_debug {
		void reset_gizmos(Ogre::SceneNode*);
		void draw_gizmos(Ogre::SceneManager*, Ogre::SceneNode*, const physics_debug_data&);
	};
}
#endif // !TASY_RENDERING_PHYSICS_DEBUG
