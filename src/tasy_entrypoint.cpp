#include "tasy_entrypoint.hpp"
#include <iostream>

TASY_API void tasy::engine_hello(engine &engine) {
    (void)engine;
    std::cout << "Hello from TASY engine!" << std::endl;
}