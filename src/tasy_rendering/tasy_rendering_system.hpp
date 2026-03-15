#ifndef TASY_RENDERING
#define TASY_RENDERING
#include "frontend/tasy_rendering_frontend.hpp"
namespace tasy {
	rendering_frontend frontend;
	struct rendering_system {
		void init();
		void update();
	};
}
#endif // !TASY_RENDERING
