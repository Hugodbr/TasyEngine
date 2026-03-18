#ifndef TASY_SPEAKER
#define TASY_SPEAKER

namespace tasy {
	struct speaker {
		/// @note consider using `std::array<char, 32> sound_name;`
		char sound_name[32];	//Name of the sound
		/// @note consider reordering the fields of this struct to minimize padding and save memory
		bool mute;
		bool loop;
		bool threeD;
		float volumen;


		//3D settings
		float min_dist;
		float max_dist;

	};
}

#endif
