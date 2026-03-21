#pragma once

#include <hamilton/tasy_vec.hpp>

#include "tasy_physics_geometry.hpp"


namespace tasy {

	// Plane geometry
	class plane_geometry : public geometry
	{
	public:
		/**
		\brief normal vector
		*/
		vec3_f32 normal;

		/**
		\brief distance from origin
		*/
		float distance;

		/**
		\brief Constructor.
		\param normal is the normal vector that defines the plane
		\param distance from origin
		*/
		plane_geometry(vec3_f32 normal_ = {0.0f, 1.0f, 0.0f}, float distance_ = 0);

		/**
		\brief Copy constructor.
		\param[in] that		Other object
		*/
		plane_geometry(const plane_geometry& that);

		/**
		\brief Assignment operator
		*/
		void operator=(const plane_geometry& that);

		/**
		\brief Returns true if the geometry is valid.
		*/
		bool is_valid() const override;
	};

}
