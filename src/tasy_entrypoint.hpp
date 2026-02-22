#ifndef TASY_ENTRYPOINT_HPP
#define TASY_ENTRYPOINT_HPP

#include "tasy_api.hpp"
#include "tasy_engine.hpp"

namespace tasy {
    extern "C++" {
        TASY_API void engine_hello(Engine &engine);
    }
}


#endif