#pragma once

#include "tasy_physics_geometry.hpp"


namespace tasy {

	// Sphere geometry defined by its radius
	class sphere_geometry : public geometry
	{
	public:
		/**
		\brief The radius of the sphere.
		*/
		float radius;

		/**
		\brief Constructor.
		*/
		sphere_geometry(float radius_ = 0.0f);

		/**
		\brief Copy constructor.
		\param[in] that		Other object
		*/
		sphere_geometry(const sphere_geometry& that);

		/**
		\brief Assignment operator
		*/
		void operator=(const sphere_geometry& that);

		/**
		\brief Returns true if the geometry is valid.
		\return True if the current settings are valid
		\note A valid sphere has radius > 0.
		It is illegal a sphere that has zero radius.
		*/
		bool is_valid() const override;
	};
}
