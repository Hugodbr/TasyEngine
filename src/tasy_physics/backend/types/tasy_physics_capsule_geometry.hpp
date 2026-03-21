#pragma once

#include "tasy_physics_geometry.hpp"


namespace tasy {

	// Capsule geometry defined by a radius and a half height that is the distance between the hemispherical ends
	class capsule_geometry : public geometry
	{
	public:
		/**
		\brief The radius of the capsule.
		*/
		float radius;

		/**
		\brief half of the capsule's height, measured between the centers of the hemispherical ends.
		*/
		float half_height;

		/**
		\brief Constructor, initializes to a capsule with passed radius and half height.
		*/
		capsule_geometry(float radius_ = 0.0f, float half_height_ = 0.0f);

		/**
		\brief Copy constructor.
		\param[in] that		Other object
		*/
		capsule_geometry(const capsule_geometry& that);

		/**
		\brief Assignment operator
		*/
		void operator=(const capsule_geometry& that);

		/**
		\brief Returns true if the geometry is valid.
		\return True if the current settings are valid.
		\note A valid capsule has radius > 0, halfHeight >= 0.
		It is illegal a capsule that has zero radius or height.
		*/
		bool is_valid() const override;
	};

}
