#ifndef TASY_BANK
#define TASY_BANK

#include <array>
#include "banks_flags.hpp"

namespace tasy {
	struct bank {
		char bank_name[32];	//Name of the bank
		
		tasy::BANK_FLAGS bank_flag = tasy::BANK_NORMAL;

	};
}

#endif