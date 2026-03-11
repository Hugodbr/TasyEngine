#ifdef TASY_SPEAKER
#define TASY_SPEAKER

namespace tasy {
	struct speaker3D {
		char sound[32];	//Name of the sound
		float volumen;
		bool loop;


	};
}

#endif