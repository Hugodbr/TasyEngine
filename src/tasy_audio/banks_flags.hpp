#ifndef TASY_BANKS_FLAGS
#define TASY_BANKS_FLAGS

namespace tasy {

    // NOTE: using `uint32_t` instead of `unsingned int`
    // SEE: [`tasy_audio.hpp`](./tasy_audio.hpp:48)
    enum BANK_FLAGS : std::uint32_t {
        BANK_NORMAL = 0x00000000,
        BANK_NONBLOKING = 0x00000001,
        BANK_DECOMPRESS_SAMPLES = 0x00000002,
        BANK_UNENCRYPTED = 0x00000004
    };

}

#endif