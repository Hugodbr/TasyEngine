#pragma once

#include "tasy_physics_box_geometry.hpp"


namespace tasy {

	box_geometry::box_geometry(float hx, float hy, float hz)
		: geometry(geometry_type::BOX)
		, half_extents({ hx, hy, hz })
	{}

	box_geometry::box_geometry(vec3_f32 half_extents_)
		: geometry(geometry_type::BOX)
		, half_extents(half_extents_)
	{}

	box_geometry::box_geometry(const box_geometry& that)
		: geometry(that)
		, half_extents(that.half_extents)
	{}

	void box_geometry::operator=(const box_geometry & that)
	{
		m_type = that.m_type;
		half_extents = that.half_extents;
	}

	bool box_geometry::is_valid() const
	{
		if (m_type != geometry_type::BOX)
			return false;
		if (half_extents.x() <= 0.0f || half_extents.y() <= 0.0f || half_extents.z() <= 0.0f)
			return false;

		return true;
	}

}