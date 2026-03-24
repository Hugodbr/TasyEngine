#pragma once

#include "tasy_physics_capsule_geometry.hpp"


namespace tasy {

	capsule_geometry::capsule_geometry(float radius_, float half_height_) 
		: geometry(geometry_type::CAPSULE)
		, radius(radius_)
		, half_height(half_height_)
	{}

	capsule_geometry::capsule_geometry(const capsule_geometry & that)
		: geometry(that)
		, radius(that.radius)
		, half_height(that.half_height)
	{}

	void capsule_geometry::operator=(const capsule_geometry & that)
	{
		m_type = that.m_type;
		radius = that.radius;
		half_height = that.half_height;
	}

	bool capsule_geometry::is_valid() const
	{
		if (m_type != geometry_type::CAPSULE)
			return false;
		if (radius <= 0.0f || half_height < 0.0f)
			return false;

		return true;
	}

}