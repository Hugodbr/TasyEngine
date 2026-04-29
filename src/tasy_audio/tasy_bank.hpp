#ifndef TASY_BANK
#define TASY_BANK

#include <array>
#include <cstddef>
#include <tasy_inplace_string.hpp>
#include "banks_flags.hpp"

namespace tasy {
	struct bank {

		tasy::BANK_FLAGS bank_flag;
		
		inline static constexpr std::size_t bank_name_capacity{32ull - sizeof(tasy::BANK_FLAGS) - 1ull};
		tasy::inplace_string<bank_name_capacity> bank_name;	//Name of the bank
	};

	inline constexpr tasy::bank make_bank(const tasy::BANK_FLAGS flags, const std::string_view name) {
		return bank{flags, {name}};
	}
}

#endif