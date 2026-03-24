#pragma once

#include <hamilton/tasy_vec.hpp>

#include "tasy_physics_geometry.hpp"


namespace tasy {

	// Box geometry defined by its half extents
	class box_geometry : public geometry
	{
	public:
		/**
		\brief Half of the width, height, and depth of the box.
		*/
		vec3_f32 half_extents;

		/**
		\brief Constructor to initialize half extents from scalar parameters.
		\param hx Initial half extents' x component.
		\param hy Initial half extents' y component.
		\param hz Initial half extents' z component.
		*/
		box_geometry(float hx = 0.0f, float hy = 0.0f, float hz = 0.0f);
		
		/**
		\brief Constructor to initialize half extents from vector parameter.
		\param halfExtents_ Initial half extents.
		*/
		box_geometry(vec3_f32 half_extents_);

		/**
		\brief Copy constructor.
		\param[in] that		Other object
		*/
		box_geometry(const box_geometry& that);

		/**
		\brief Assignment operator
		*/
		void operator=(const box_geometry& that);

		/**
		\brief Returns true if the geometry is valid.
		\return True if the current settings are valid
		\note A valid box has a positive extent in each direction (halfExtents.x > 0, halfExtents.y > 0, halfExtents.z > 0).
		It is illegal a box that has zero extent in any direction.
		*/
		bool is_valid() const override;
	};
}
