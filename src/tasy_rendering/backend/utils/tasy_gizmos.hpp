#ifndef TASY_GIZMOS
#define TASY_GIZMOS
#include <Ogre.h>
#include <hamilton/tasy_vec.hpp>
namespace tasy {
	/**
	* Procedurally creates an OGRE mesh representing a line that goes from one point to another.
	*
	* @param scene_manager: Ogre::SceneManager pointer to create objects in.
	* @param a: Start point for the line mesh.
	* @param b: End point for the line mesh.
	* @param node: Node to attach the line to.
	* @param mtrl_ptr: Ogre::MaterialPtr to apply to the line.
	*/
	void create_line( Ogre::SceneManager*, const vec3_f32&, const vec3_f32&, Ogre::SceneNode*, Ogre::MaterialPtr);
	/**
	* Procedurally creates an OGRE mesh representing a line that goes from one point to another.
	*
	* @param scene_manager: Ogre::SceneManager pointer to create objects in.
	* @param a: Start point for the line mesh.
	* @param b: End point for the line mesh.
	* @param node: Node to attach the line to.
	* @param mtrl_name: Ogre::String to fetch the material from.
	*/
	void create_line( Ogre::SceneManager*, const vec3_f32&, const vec3_f32&, Ogre::SceneNode*, Ogre::String);
}
#endif // !TASY_GIZMOS
