#ifndef TASY_BANK
#define TASY_BANK

#include <array>
#include <cstddef>
#include "banks_flags.hpp"

namespace tasy {
	struct bank {
		// NOTE: the fields have been REORDERED.
		// A good rule of thumb is to order them from most strict alignment (higher alignment) to least strict (lower alignment)
		// alignof(tasy::BANK_FLAGS) == 4 and alignof(std::array<char, bank_name_capacity>) == alignof(char) == 1
		tasy::BANK_FLAGS bank_flag = tasy::BANK_NORMAL;
		
		// NOTE: we instroduce a static variable to avoid the magic number 32 all around
		inline static constexpr std::size_t bank_name_capacity{32 - sizeof(tasy::BANK_FLAGS)};
		std::array<char, bank_name_capacity> bank_name{'\0'};	//Name of the bank
	};
}

#endif