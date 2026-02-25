#include "tasy_engine.hpp"
#include <iostream>

int main() {
    tasy::engine engine{};
    engine.init();
    
    tasy::entity e = engine.create_entity();
    const tasy::component c_int = engine.register_component();
    const tasy::component c_float = engine.register_component();

    engine.add_component<int>(c_int, e, 5);
    engine.add_component<float>(c_float, e, 3.14f);

    engine.find_component<int>(c_int, e) = 10;
    engine.find_component<float>(c_float, e) = 6.28f;

    engine.erase_component<int>(c_int, e);
    tasy::debugbreak_fail_if(!engine.erase_component_ok<float>(c_float, e));
    
    while(engine.update()){}
    engine.cleanup();
}