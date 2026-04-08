#ifndef TASY_BANK
#define TASY_BANK

#include <array>
#include <cstddef>
#include <tasy_inplace_string.hpp>
#include "banks_flags.hpp"

namespace tasy {
	struct bank {
		tasy::BANK_FLAGS bank_flag = tasy::BANK_NORMAL;
		
		inline static constexpr std::size_t bank_name_capacity{32 - sizeof(tasy::BANK_FLAGS)};
		tasy::inplace_string<bank_name_capacity> bank_name;	//Name of the bank
	};
}

#endif