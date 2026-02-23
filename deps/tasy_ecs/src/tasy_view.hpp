#ifndef TASY_VIEW_HPP
#define TASY_VIEW_HPP

#include <type_traits>
#include "tasy_storage.hpp"

namespace tasy {

    // XXX: NOT THREAD SAFE
    template <typename... Ts>
    struct view {
        template <typename T>
        using storage_ref_t = std::conditional_t<
            std::is_const_v<std::remove_reference_t<T>>,
            std::reference_wrapper<const storage>,
            std::reference_wrapper<storage>
        >;
        using view_type = std::tuple<storage_ref_t<Ts>...>;
        view_type storages;

        struct iterator {
            const view_type storages;
            // const index
            
            template <typename T>
            using value_type_single_t = std::conditional_t<
                std::is_const_v<std::remove_reference_t<T>>, const std::remove_cvref_t<T>, std::remove_cvref_t<T>
            >;
            template <typename T>
            using reference_type_single_t = std::conditional_t<
                std::is_const_v<std::remove_reference_t<T>>, const std::remove_cvref_t<T>&, std::remove_cvref_t<T>&
            >;
            template <typename T>
            using pointer_type_single_t = std::conditional_t<
                std::is_const_v<std::remove_reference_t<T>>, const std::remove_cvref_t<T>*, std::remove_cvref_t<T>*
            >;
            template <typename T>
            using deref_type_single_t = std::conditional_t<
                std::is_reference_v<T>, reference_type_single_t<T>, value_type_single_t<T>
            >;
            
            using index_type = storage::container::key_t;
            using difference_type = std::ptrdiff_t;
            using pointer_type = std::tuple<const index_type *, pointer_type_single_t<Ts>...>;
            using deref_type = std::tuple<const index_type &, deref_type_single_t<Ts>...>;

            pointer_type operator->() const;
            deref_type operator*() const;
            deref_type operator[](difference_type) const;
            iterator& operator++();
            iterator operator++(int);
            iterator& operator--();
            iterator operator--(int);
            iterator& operator+=(difference_type);
            iterator& operator-=(difference_type);
            bool operator==(const iterator &other) const;
            bool operator!=(const iterator &other) const;
            auto operator<=>(const iterator &other) const {
                return std::get<0>(current_value) <=> std::get<0>(other.current_value);
            }
            friend difference_type operator-(const iterator &a, const iterator &b) {
                (void)a;
                (void)b;
                // FIXME
                // return std::get<0>(a.current_value).get().raw() - std::get<0>(b.current_value).get().raw();
                tasy::unimplemented_fail(
                    "operator- for world::view::iterator is not implemented yet. This is required for the iterator to be a random access iterator."
                );
            }
            friend iterator operator+(iterator it, difference_type offset) {
                it += offset;
                return it;
            }
            friend iterator operator-(iterator it, difference_type offset) {
                it -= offset;
                return it;
            }
            friend iterator operator+(difference_type offset, iterator it) {
                it += offset;
                return it;
            }

        };
    };
}

#endif
