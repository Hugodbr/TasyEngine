#pragma once

#include "tasy_physics_plane_geometry.hpp"


namespace tasy {

	plane_geometry::plane_geometry(vec3_f32 normal_, float distance_)
		: geometry(geometry_type::PLANE)
		, normal(normal_)
		, distance(distance_)
	{}

	plane_geometry::plane_geometry(const plane_geometry& that)
		: geometry(geometry_type::PLANE)
		, normal(that.normal)
		, distance(that.distance)
	{}

	void plane_geometry::operator=(const plane_geometry & that)
	{
		m_type = that.m_type;
		normal = that.normal;
		distance = that.distance;
	}

	bool plane_geometry::is_valid() const
	{
		if (m_type != geometry_type::PLANE)
			return false;

		return true;
	}

}