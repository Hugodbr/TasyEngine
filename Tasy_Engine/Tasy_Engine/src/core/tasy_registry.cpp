#include "tasy_registry.hpp"

template <typename I>
extern inline constexpr typename I::value_type tasy::make_identifier_from_external_unchecked(const typename I::value_type external_id);
template <typename I>
extern inline constexpr typename I::value_type tasy::make_identifier_from_external(const typename I::value_type external_id);