#include <stdlib.h>
#include <crtdbg.h>

#include <backend/tasy_physics_engine.hpp>


int main() {
	_CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);

	tasy::physics_engine pe = tasy::physics_engine();

	pe.init();
	pe.cleanup();
}
