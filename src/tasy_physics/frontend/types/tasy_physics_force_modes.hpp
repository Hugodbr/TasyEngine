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
}
