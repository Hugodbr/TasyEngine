#ifndef TASY_SPEAKER
#define TASY_SPEAKER

namespace tasy {
	struct speaker {
		char sound_name[32];	//Name of the sound
		bool mute;
		float volumen;
		bool loop;
		bool threeD;


		//3D settings
		float min_dist;
		float max_dist;

	};
}

#endif
