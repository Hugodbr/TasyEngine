#ifndef TASY_GIZMOS
#define TASY_GIZMOS
#include <Ogre.h>
#include <hamilton/tasy_vec.hpp>
namespace tasy {
	/**
	* Procedurally creates an OGRE mesh representing a line that goes from one point to another.
	*
	* @param a: Start point for the line mesh.
	* @param b: End point for the line mesh.
	*
	* @returns Whether the mesh was created correctly.
	*/
	bool create_line( Ogre::SceneManager*, const vec3_f32&, const vec3_f32&, const char*, Ogre::SceneNode*, const char*);
}
#endif // !TASY_GIZMOS
