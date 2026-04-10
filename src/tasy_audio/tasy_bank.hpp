#ifndef TASY_BANK
#define TASY_BANK

#include <array>
#include <cstddef>
#include <tasy_inplace_string.hpp>
#include "banks_flags.hpp"

namespace tasy {
	struct bank {

		bank() = default;

        bank(const char* name) {
			bank_name = std::string_view(name);
            bank_flag = tasy::BANK_FLAGS::BANK_NORMAL;
        }

		tasy::BANK_FLAGS bank_flag = tasy::BANK_NORMAL;
		
		inline static constexpr std::size_t bank_name_capacity{32 - sizeof(tasy::BANK_FLAGS)};
		tasy::inplace_string<bank_name_capacity> bank_name;	//Name of the bank
	};
}

#endif