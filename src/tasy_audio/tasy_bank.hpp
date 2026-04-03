#ifndef TASY_BANK
#define TASY_BANK

#include <array>
#include <cstddef>
#include "banks_flags.hpp"

namespace tasy {
	struct bank {
		tasy::BANK_FLAGS bank_flag = tasy::BANK_NORMAL;
		
		inline static constexpr std::size_t bank_name_capacity{32 - sizeof(tasy::BANK_FLAGS)};
		std::array<char, bank_name_capacity> bank_name{'\0'};	//Name of the bank
	};
}

#endif