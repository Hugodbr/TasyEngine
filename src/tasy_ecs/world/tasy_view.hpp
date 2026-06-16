#ifndef TASY_VIEW_HPP
#define TASY_VIEW_HPP

#include <array>
#include "tasy_view_traits.hpp"
#include "tasy_storage.hpp"


/**
 * ------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * IMPORTANTE:
 * Ver tasy_world.hpp. Tiene una capa de abstracción sobre todo esto, es posible que no necesites acceder aquí.
 * Ver tasy_world::iter_leading y tasy_world::iter
 * ------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 */

namespace tasy {
    template <typename... Ts>
    struct view {
        using traits = view_traits<storage, view>;
        using view_type = typename traits::view_type;
        using storage_type = typename traits::storage_type;
        view_type storages;
        
        struct iterator {
            using index_type = typename traits::index_type;
            using key_type = typename traits::key_type;
            using difference_type = typename traits::difference_type;
            inline static constexpr key_type invalid_key{
                storage_type::container::UNUSED
            };
            
            using pointer_type = typename traits::template pointer_type<key_type>;
            using deref_type = typename traits::template deref_type<key_type>;
            using deref_wrap_type = typename traits::template deref_wrap_type<key_type>;
            

            view_type storages;
            index_type current_index;
            std::size_t leading_storage;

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
                return current_index <=> other.current_index;
            }
            friend difference_type operator-(const iterator &a, const iterator &b) {
                return difference_type{a.current_index} - difference_type{b.current_index};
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

        using const_iterator = typename traits::template const_iterator<iterator>;
        iterator begin();
        iterator end();
        const_iterator begin() const;
        const_iterator end() const;
    };

    template <typename ...Ts>
    auto view_iterator_gather_dyn_ptr_ok(
        const typename view<Ts...>::iterator &it,
        const typename view<Ts...>::iterator::difference_type offset
    ) -> typename view<Ts...>::iterator::pointer_type {
        using iterator = typename view<Ts...>::iterator;
        using difference_type = typename iterator::difference_type;
        using pointer_type = typename iterator::pointer_type;
        static constexpr auto gather_if_leading = []<std::size_t I>(const iterator &it, const difference_type offset, pointer_type &destination) -> bool {
            if (I == it.leading_storage) {
                destination = view_iterator_gather_ptr_ok<view, I, Ts...>(it, offset);
                return true;
            } else {
                return false;
            }
        };
        static constexpr auto gather = []<std::size_t ...Is>(const iterator &it, const difference_type offset, pointer_type &destination, std::index_sequence<Is...>) -> bool {
            return ((false
                || ...
                || gather_if_leading.template operator()<Is>(it, offset, destination)
            ));
        };

        pointer_type result{};
        const bool gather_ok = gather(it, offset, result, std::index_sequence_for<Ts...>{});
        if (gather_ok) tasy_likely {
            tasy::expect_always(gather_ok);
            return result;
        } else {
            tasy::debugbreak_fail_message("error: attempt to dereference non-dereferenciable iterator in call to view_iterator_gather_dyn_ptr_ok<Ts...>()");
            tasy::unreachable();
        }
    }
    template <typename ...Ts>
    auto view_iterator_gather_dyn_ok(
        const typename view<Ts...>::iterator &it,
        const typename view<Ts...>::iterator::difference_type offset
    ) -> typename view<Ts...>::iterator::deref_type {
        using iterator = typename view<Ts...>::iterator;
        using difference_type = typename iterator::difference_type;
        using deref_wrap_type = typename iterator::deref_wrap_type;
        static constexpr auto gather_if_leading = []<std::size_t I>(const iterator &it, const difference_type offset, deref_wrap_type &destination) -> bool {
            if (I == it.leading_storage) {
                view_iterator_gather_wrap_ok<view, I, Ts...>(destination, it, offset);
                return true;
            } else {
                return false;
            }
        };
        static constexpr auto gather = []<std::size_t ...Is>(const iterator &it, const difference_type offset, deref_wrap_type &destination, std::index_sequence<Is...>) -> bool {
            return ((false
                || ...
                || gather_if_leading.template operator()<Is>(it, offset, destination)
            ));
        };

        deref_wrap_type result{
            std::cref(iterator::invalid_key),
            std::ref(tasy::dangling_mut<tasy::remove_cvref_t<Ts>>())...
        };
        const bool gather_ok = gather(it, offset, result, std::index_sequence_for<Ts...>{});
        if (gather_ok) tasy_likely {
            tasy::expect_always(gather_ok);
            return[]<std::size_t ...Is>(deref_wrap_type && wrapped, std::index_sequence<Is...>) {
                return std::make_tuple(
                    std::cref(std::get<0>(wrapped)),
                    std::ref(std::get<Is + 1ull>(wrapped))...
                );
            }(std::move(result), std::index_sequence_for<Ts...>{});
        } else {
            tasy::debugbreak_fail_message("error: attempt to dereference non-dereferenciable iterator in call to view_iterator_gather_dyn_ok<Ts...>()");
            tasy::unreachable();
        }

    }
    template <typename ...Ts>
    auto view_iterator_gather_dyn(const typename view<Ts...>::iterator &it, std::ptrdiff_t offset) ->
        typename view<Ts...>::iterator::deref_type {
        auto result = view_iterator_gather_dyn_ok<Ts...>(it, offset);
        tasy::debugbreak_fail_unless(
            std::get<0>(result) != view<Ts...>::iterator::invalid_key,
            "error: attempt to dereference non-dereferenciable iterator in call to view_iterator_gather_dyn<Ts...>()"
        );
        return result;
    }
    template <typename ...Ts>
    auto view_iterator_gather_dyn_ptr(const typename view<Ts...>::iterator &it, std::ptrdiff_t offset) ->
        typename view<Ts...>::iterator::pointer_type {
        auto result = view_iterator_gather_ptr_ok<Ts...>(it, offset);
        tasy::debugbreak_fail_unless(
            std::get<0>(result) != nullptr,
            "error: attempt to dereference non-dereferenciable iterator in call to view_iterator_gather_ptr<Ts...>()"
        );
        return result;
    }

    
    template <typename ...Ts>
    inline view<Ts...>::iterator::pointer_type view<Ts...>::iterator::operator->() const {
        static_assert(sizeof...(Ts) > 0, "error: view<Ts...>::iterator::operator->() is not defined for empty component list");
        return view_iterator_gather_dyn_ptr<Ts...>(*this, 0);
    }
    template <typename ...Ts>
    inline view<Ts...>::iterator::deref_type view<Ts...>::iterator::operator*() const {
        static_assert(sizeof...(Ts) > 0, "error: view<Ts...>::iterator::operator*() is not defined for empty component list");
        return view_iterator_gather_dyn<Ts...>(*this, 0);
    }
    template <typename ...Ts>
    inline view<Ts...>::iterator::deref_type view<Ts...>::iterator::operator[](difference_type offset) const {
        static_assert(sizeof...(Ts) > 0, "error: view<Ts...>::iterator::operator[]() is not defined for empty component list");
        return view_iterator_gather_dyn<Ts...>(*this, offset);
    }


    template <typename ...Ts>
    inline view<Ts...>::iterator& view<Ts...>::iterator::operator++() {
        (*this) += 1;
        return *this;
    }
    template <typename ...Ts>
    inline view<Ts...>::iterator view<Ts...>::iterator::operator++(int) {
        iterator old = *this;
        (*this) += 1;
        return old;
    }
    template <typename ...Ts>
    inline view<Ts...>::iterator& view<Ts...>::iterator::operator--() {
        (*this) -= 1;
        return *this;
    }
    template <typename ...Ts>
    inline view<Ts...>::iterator view<Ts...>::iterator::operator--(int) {
        iterator old = *this;
        (*this) -= 1;
        return old;
    }

    template <typename ...Ts>
    inline view<Ts...>::iterator& view<Ts...>::iterator::operator+=(difference_type offset) {
        current_index += offset;
        bool dereferenciable = false;
        if (offset > 0) {
            const index_type end = view_iterator_mut_storages<tasy::view, Ts...>(*this).at(leading_storage).get().size();
            while (current_index < end) {
                dereferenciable = std::get<const typename iterator::key_type *>(
                    view_iterator_gather_dyn_ptr_ok<Ts...>(*this, 0)
                ) != nullptr;
                if (!dereferenciable) {
                    ++current_index;
                } else {
                    break;
                }
            };
        } else if (offset < 0) {
            const index_type begin = 0;
            while (current_index > begin) {
                dereferenciable = std::get<const typename iterator::key_type *>(
                    view_iterator_gather_dyn_ptr_ok<Ts...>(*this, 0)
                ) != nullptr;
                if (!dereferenciable) {
                    --current_index;
                } else {
                    break;
                }
            };
        }
        return *this;
    }
    template <typename ...Ts>
    inline view<Ts...>::iterator& view<Ts...>::iterator::operator-=(difference_type offset) {
        current_index -= offset;
        bool dereferenciable = false;
        if (offset < 0) {
            const index_type end = view_iterator_mut_storages<view, Ts...>(*this).at(leading_storage).get().size();
            while (current_index < end) {
                dereferenciable = std::get<const typename iterator::key_type *>(
                    view_iterator_gather_dyn_ptr_ok<view, Ts...>(*this, 0)
                ) != nullptr;
                if (!dereferenciable) {
                    ++current_index;
                } else {
                    break;
                }
            };
        } else if (offset > 0) {
            const index_type begin = 0;
            while (current_index > begin) {
                dereferenciable = std::get<const typename iterator::key_type *>(
                    view_iterator_gather_dyn_ptr_ok<view, Ts...>(*this, 0)
                ) != nullptr;
                if (!dereferenciable) {
                    --current_index;
                } else {
                    break;
                }
            };
        }
        return *this;
    }


    template <typename ...Ts>
    inline bool view<Ts...>::iterator::operator==(const iterator &other) const {
        return current_index == other.current_index;
    }
    template <typename ...Ts>
    inline bool view<Ts...>::iterator::operator!=(const iterator &other) const {
        return !(*this == other);
    }

    template<typename ...Ts, std::size_t ...Is>
    std::size_t view_get_leading_storage(const view<Ts...> &v, std::index_sequence<Is...>) {
        const std::array<std::size_t, sizeof...(Ts)> sizes{std::get<Is>(v.storages).get().size()...};
        return std::min_element(sizes.begin(), sizes.end()) - sizes.begin();
    }
    template<typename ...Ts>
    std::size_t view_get_leading_storage(const view<Ts...> &v) {
        return view_get_leading_storage<Ts...>(v, std::index_sequence_for<Ts...>{});
    }
    template<typename ...Ts>
    inline view<Ts...>::iterator view<Ts...>::begin() {
        iterator result{storages, typename iterator::index_type{0ll}, view_get_leading_storage<Ts...>(*this)};
        
        const typename iterator::index_type end = view_iterator_mut_storages<view, Ts...>(result).at(result.leading_storage).get().size();
        if (result.current_index < end) {
            bool dereferenciable = std::get<const typename iterator::key_type *>(
                view_iterator_gather_dyn_ptr_ok<Ts...>(result, 0)
            ) != nullptr;
            while (!dereferenciable && result.current_index < end) {
                ++result;
                dereferenciable = result.current_index < end && std::get<const typename iterator::key_type *>(
                    view_iterator_gather_dyn_ptr_ok<Ts...>(result, 0)
                ) != nullptr;
            }
        }
        return result;
    }
    template<typename ...Ts>
    inline view<Ts...>::iterator view<Ts...>::end() {
        iterator end{
            storages,
            typename iterator::index_type{0ll},
            view_get_leading_storage<Ts...>(*this)
        };
        end.current_index = view_iterator_mut_storages<view, Ts...>(end).at(end.leading_storage).get().size();
        return end;
    }
    
    template <typename... Ts>
    inline typename view<Ts...>::const_iterator view<Ts...>::begin() const {
        static_assert(
            traits::is_const_iterable_v,
            "error: view<Ts...>::begin() const is only available if all Ts are const or non-reference types"
        );
        // if constexpr (is_const_iterable_v) {
        // }
        const_iterator result{storages, typename const_iterator::index_type{0ll}, view_get_leading_storage<Ts...>(*this)};
        const typename const_iterator::index_type end = view_iterator_storages<tasy::view, Ts...>(result).at(result.leading_storage).get().size();
        if (result.current_index < end) {
            bool dereferenciable = std::get<const typename const_iterator::key_type *>(
                view_iterator_gather_dyn_ptr_ok<Ts...>(result, 0)
            ) != nullptr;
            
            while (!dereferenciable && result.current_index < end) {
                ++result;
                dereferenciable = result.current_index < end && std::get<const typename const_iterator::key_type *>(
                    view_iterator_gather_dyn_ptr_ok<Ts...>(result, 0)
                ) != nullptr;
            }
        }
        return result;
    }
    template <typename... Ts>
    inline typename view<Ts...>::const_iterator view<Ts...>::end() const {
        static_assert(
            traits::is_const_iterable_v,
            "error: view<Ts...>::end() const is only available if all Ts are const or non-reference types"
        );
        // if constexpr (is_const_iterable_v) {
        // }
        const_iterator end{
            storages,
            typename const_iterator::index_type{0ll},
            view_get_leading_storage<Ts...>(*this)
        };
        end.current_index = view_iterator_storages<tasy::view, Ts...>(end).at(end.leading_storage).get().size();
        return end;
    }
}

#endif
