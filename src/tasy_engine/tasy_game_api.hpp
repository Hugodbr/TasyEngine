#pragma once

#include "tasy_api.hpp"
#include <string_view>

namespace tasy {
	TASY_API extern void log(const std::string_view message);
}
