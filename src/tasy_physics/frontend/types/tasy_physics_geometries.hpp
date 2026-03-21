#pragma once


namespace tasy {

	/**
	Defines tasy geometry types.
	*/
	enum class geometry_type {
		BOX,
		SPHERE,
		CAPSULE,
		PLANE
	};

	struct box_geometry_desc {
		float hx, hy, hz;
	};

	struct sphere_geometry_desc {
		float radius;
	};

	struct capsule_geometry_desc {
		float radius;
		float half_height;
	};

	struct plane_geometry_desc {
		vec3_f32 normal;
		float distance;
	};

	/**
	* Use example:
	* 
		geometry_desc geo;
		geo.type = geometry_type::box;
		geo.box = {1.0f, 2.0f, 3.0f};

	*/
	struct geometry_desc {
		geometry_type type;
		union {
			box_geometry_desc box;
			sphere_geometry_desc sphere;
			capsule_geometry_desc capsule;
			plane_geometry_desc plane;
		};
	};

}
