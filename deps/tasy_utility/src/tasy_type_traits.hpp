#ifndef TASY_TYPE_TRAITS_HPP
#define TASY_TYPE_TRAITS_HPP

#include <type_traits>

namespace tasy {
    template <typename T>
    struct remove_cvref {
        using type = std::remove_cv_t<std::remove_reference_t<T>>;
    };
    template <typename T>
    using remove_cvref_t = typename remove_cvref<T>::type;

    // template <typename T, auto V = std::false_type::value>
    // struct static_error : T {
    //     static_assert(V, "error: static assertion failed in instantiation of tasy::static_error<T>");
    //     using type = static_error;
    // };
    // template <typename T, auto V = std::false_type::value>
    // using static_error_t = typename static_error<T, V>::type;
}
#endif
