#pragma once


namespace tasy {

	/**
	Defines tasy geometry types.
	*/
	enum geometry_type {
		BOX,
		SPHERE,
		CAPSULE,
		PLANE
	};

	// Abstract class for geometries
	class geometry 
	{
	protected:
		geometry_type m_type;

		geometry(geometry_type type) : m_type(type) {};

	public:
		geometry_type get_type() const { return m_type; };

		void operator=(const geometry& that) { m_type = that.m_type; }

		virtual bool is_valid() const = 0;
	};

}
