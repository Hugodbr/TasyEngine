#pragma once

namespace tasy {
	/**
	Defines the force modes.
	*/
	enum force_mode {
		FORCE,
		IMPULSE,// Jump, explosions, shooting
		VELOCITY,
		ACCELERATION
	};

	enum class Axis_Lock {
		LOCK_LINEAR_X,
		LOCK_LINEAR_Y,
		LOCK_LINEAR_Z,
		LOCK_ANGULAR_X,
		LOCK_ANGULAR_Y,
		LOCK_ANGULAR_Z
	};
}
