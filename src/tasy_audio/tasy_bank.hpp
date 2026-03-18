#ifndef TASY_BANK
#define TASY_BANK

#include <array>
#include "banks_flags.hpp"

namespace tasy {
	struct bank {
		/// @note consider using `std::array<char, 32> sound_name;`
		char bank_name[32];	//Name of the bank
		
		tasy::BANK_FLAGS bank_flag;

	};
}

#endif