#include "tasy_engine.hpp"
#include "engine_utils/tasy_ogre_entity_bridge.hpp"
#include <string>
#include <iostream>

/**
 * Este main es solo un ejemplo. El real debería contener solo:
    * tasy::engine engine{};
    * engine.init();
    * while(engine.update());
    * engine.cleanup();
 */

int main() {
    tasy::engine engine{};
    engine.init();

    

    while(engine.update()){}

    engine.cleanup();
}