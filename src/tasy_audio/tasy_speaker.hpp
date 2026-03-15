#ifdef TASY_SPEAKER
#define TASY_SPEAKER

namespace tasy {
	struct speaker {
		char sound[32];	//Name of the sound
		float volumen;
		bool loop;
	};
}

#endif
