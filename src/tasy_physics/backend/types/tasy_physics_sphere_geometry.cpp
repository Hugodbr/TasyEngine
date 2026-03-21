#pragma once

#include "tasy_physics_sphere_geometry.hpp"


namespace tasy {

	sphere_geometry::sphere_geometry(float radius_)
		: geometry(geometry_type::SPHERE)
		, radius(radius_)
	{}

	sphere_geometry::sphere_geometry(const sphere_geometry& that)
		: geometry(that)
		, radius(that.radius) 
	{}

	void sphere_geometry::operator=(const sphere_geometry & that)
	{
		m_type = that.m_type;
		radius = that.radius;
	}

	bool sphere_geometry::is_valid() const
	{
		if (m_type != geometry_type::SPHERE)
			return false;
		if (radius <= 0.0f)
			return false;

		return true;
	}

}