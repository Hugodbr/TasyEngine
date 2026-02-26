#ifndef TASY_VIEW_LEADING_HPP
#define TASY_VIEW_LEADING_HPP

#include "tasy_view_traits.hpp"
#include "tasy_storage.hpp"

namespace tasy {

    // XXX: NOT THREAD SAFE
    template <typename... Ts>
    struct view_leading {
        using traits = view_traits<storage, view_leading>;
        using view_type = typename traits::view_type;
        view_type storages;

        // TODO: consider defaulting to reverse iterator
        struct iterator {
            using key_type = typename traits::key_type;
            using index_type = typename traits::index_type;
            using difference_type = typename traits::difference_type;
            inline static constexpr key_type invalid{
                storage::container::UNUSED
            };

            using pointer_type = typename traits::template pointer_type<key_type>;
            using deref_type = typename traits::template deref_type<key_type>;

            view_type storages;
            index_type current_index;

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

        using const_iterator = traits::template const_iterator<iterator>;
        iterator begin();
        iterator end();
        const_iterator begin() const;
        const_iterator end() const;
    };

    template <typename Leading, typename... Ts, std::size_t... Is>
    auto view_leading_iterator_at_ptr_ok(
        const typename view_leading<Leading, Ts...>::iterator &it,
        std::ptrdiff_t offset,
        std::index_sequence<Is...>
    ) -> typename view_leading<Leading, Ts...>::iterator::pointer_type {
        using iterator = typename view_leading<Leading, Ts...>::iterator;
        const typename iterator::index_type index =
            std::ptrdiff_t(it.current_index) + offset;
        // TODO: provide API into inner storage (container)
        const typename iterator::key_type *key_ptr =
            &std::get<0>(it.storages).get().components.get_dense_to_index_vector().at(index);
        
        auto &&leading_result = std::get<0>(it.storages).get().components.get_values().template at<
            tasy::remove_cvref_t<Leading>
        >(index);
        auto partial_result = std::make_tuple(
            std::get<Is>(it.storages).get().template find_ok<
                tasy::remove_cvref_t<tasy::parameter_pack_at_t<Is, Ts...>>
            >(*key_ptr)...
        );
        if ((true && ... && std::get<Is>(partial_result).has_value())) {
            return std::make_tuple(
                key_ptr,
                &leading_result,
                &std::get<Is>(partial_result).value().get()...
            );
        } else {
            std::tuple<
                tasy::remove_cvref_t<tasy::parameter_pack_at_t<Is, Ts...>>...
            > dangling{};
            return std::make_tuple(
                nullptr,
                &leading_result,
                (&std::get<Is>(dangling))...
            );
        }
    }
    template <typename Leading, typename ...Ts, std::size_t ...Is>
    auto view_leading_iterator_at_ok(
        const typename view_leading<Leading, Ts...>::iterator &it,
        const std::ptrdiff_t offset,
        std::index_sequence<Is...>
    ) -> typename view_leading<Leading, Ts...>::iterator::deref_type {
        using iterator = typename view_leading<Leading, Ts...>::iterator;
        const typename iterator::index_type index =
            std::ptrdiff_t(it.current_index) + offset;
        const typename iterator::key_type &key =
            std::get<0>(it.storages).get().components.get_dense_to_index_vector().at(index);
        
        auto &&leading_result = std::get<0>(it.storages).get().components.get_values().template at<
            tasy::remove_cvref_t<Leading>
        >(index);
        auto partial_result = std::make_tuple(
            std::get<Is>(it.storages).get().template find_ok<
                tasy::remove_cvref_t<tasy::parameter_pack_at_t<Is, Ts...>>
            >(key)...
        );
        if ((true && ... && std::get<Is>(partial_result).has_value())) {
            return std::make_tuple(
                std::ref(key),
                std::ref(leading_result),
                (std::ref(std::get<Is>(partial_result).value().get()))...
            );
        } else {
            std::tuple<
                tasy::remove_cvref_t<tasy::parameter_pack_at_t<Is, Ts...>>...
            > dangling{};
            return std::make_tuple(
                std::ref(view_leading<Leading, Ts...>::iterator::invalid),
                std::ref(leading_result),
                std::ref(std::get<Is>(dangling))...
            );
        }
    }
    template <typename Leading, typename ...Ts>
    auto view_leading_iterator_at_ptr_ok(const typename view_leading<Leading, Ts...>::iterator &it, std::ptrdiff_t offset) ->
        typename view_leading<Leading, Ts...>::iterator::pointer_type {
        return view_leading_iterator_at_ptr_ok<Leading, Ts...>(it, offset, std::index_sequence_for<Ts...>{});
    }
    template <typename Leading, typename ...Ts>
    auto view_leading_iterator_at_ok(const typename view_leading<Leading, Ts...>::iterator &it, std::ptrdiff_t offset) ->
        typename view_leading<Leading, Ts...>::iterator::deref_type {
        return view_leading_iterator_at_ok<Leading, Ts...>(it, offset, std::index_sequence_for<Ts...>{});
    }
    template <typename Leading, typename ...Ts>
    auto view_leading_iterator_at(const typename view_leading<Leading, Ts...>::iterator &it, std::ptrdiff_t offset) ->
        typename view_leading<Leading, Ts...>::iterator::deref_type {
        auto result = view_leading_iterator_at_ok<Leading, Ts...>(it, offset);
        tasy::debugbreak_fail_unless(
            std::get<0>(result) != view_leading<Leading, Ts...>::iterator::invalid,
            "error: attempt to dereference non-dereferenciable iterator in call to view_iterator_at<Ts...>()"
        );
        return result;
    }
    template <typename Leading, typename ...Ts>
    auto view_leading_iterator_at_ptr(const typename view_leading<Leading, Ts...>::iterator &it, std::ptrdiff_t offset) ->
        typename view_leading<Leading, Ts...>::iterator::pointer_type {
        auto result = view_leading_iterator_at_ptr_ok<Leading, Ts...>(it, offset);
        tasy::debugbreak_fail_unless(
            std::get<0>(result) != nullptr,
            "error: attempt to dereference non-dereferenciable iterator in call to view_iterator_at_ptr<Ts...>()"
        );
        return result;
    }

    
    template <typename ...Ts>
    inline view_leading<Ts...>::iterator::pointer_type view_leading<Ts...>::iterator::operator->() const {
        static_assert(sizeof...(Ts) > 0, "error: view_leading<Ts...>::iterator::operator->() is not defined for empty component list");
        return view_leading_iterator_at_ptr<Ts...>(*this, 0);
    }
    template <typename ...Ts>
    inline view_leading<Ts...>::iterator::deref_type view_leading<Ts...>::iterator::operator*() const {
        static_assert(sizeof...(Ts) > 0, "error: view_leading<Ts...>::iterator::operator*() is not defined for empty component list");
        return view_leading_iterator_at<Ts...>(*this, 0);
    }
    template <typename ...Ts>
    inline view_leading<Ts...>::iterator::deref_type view_leading<Ts...>::iterator::operator[](difference_type offset) const {
        static_assert(sizeof...(Ts) > 0, "error: view_leading<Ts...>::iterator::operator[]() is not defined for empty component list");
        return view_leading_iterator_at<Ts...>(*this, offset);
    }


    template <typename ...Ts>
    inline view_leading<Ts...>::iterator& view_leading<Ts...>::iterator::operator++() {
        (*this) += 1;
        return *this;
    }
    template <typename ...Ts>
    inline view_leading<Ts...>::iterator view_leading<Ts...>::iterator::operator++(int) {
        iterator old = *this;
        (*this) += 1;
        return old;
    }
    template <typename ...Ts>
    inline view_leading<Ts...>::iterator& view_leading<Ts...>::iterator::operator--() {
        (*this) -= 1;
        return *this;
    }
    template <typename ...Ts>
    inline view_leading<Ts...>::iterator view_leading<Ts...>::iterator::operator--(int) {
        iterator old = *this;
        (*this) -= 1;
        return old;
    }

    template <typename ...Ts>
    inline view_leading<Ts...>::iterator& view_leading<Ts...>::iterator::operator+=(difference_type offset) {
        current_index += offset;
        bool dereferenciable = false;
        if (offset > 0) {
            const index_type end = std::get<0>(storages).get().size();
            while (current_index < end) {
                dereferenciable = std::get<const typename iterator::key_type *>(
                    view_leading_iterator_at_ptr_ok<Ts...>(*this, 0)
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
                    view_leading_iterator_at_ptr_ok<Ts...>(*this, 0)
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
    inline view_leading<Ts...>::iterator& view_leading<Ts...>::iterator::operator-=(difference_type offset) {
        current_index -= offset;
        bool dereferenciable = false;
        if (offset < 0) {
            const index_type end = std::get<0>(storages).get().size();
            while (current_index < end) {
                dereferenciable = std::get<const typename iterator::key_type *>(
                    view_leading_iterator_at_ptr_ok<Ts...>(*this, 0)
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
                    view_leading_iterator_at_ptr_ok<Ts...>(*this, 0)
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
    inline bool view_leading<Ts...>::iterator::operator==(const iterator &other) const {
        return current_index == other.current_index;
    }
    template <typename ...Ts>
    inline bool view_leading<Ts...>::iterator::operator!=(const iterator &other) const {
        return !(*this == other);
    }


    template<typename ...Ts>
    inline view_leading<Ts...>::iterator view_leading<Ts...>::begin() {
        iterator result{storages, typename iterator::index_type{0ull}};
        typename iterator::index_type end = std::get<0>(storages).get().size();
        if (result.current_index < end) {
            bool dereferenciable = std::get<const typename iterator::key_type *>(
                view_leading_iterator_at_ptr_ok<Ts...>(result, 0)
            ) != nullptr;
            while (!dereferenciable && result.current_index < end) {
                ++result;
                dereferenciable = std::get<const typename iterator::key_type *>(
                    view_leading_iterator_at_ptr_ok<Ts...>(result, 0)
                ) != nullptr;
            }
        }
        return result;
    }
    template<typename ...Ts>
    inline view_leading<Ts...>::iterator view_leading<Ts...>::end() {
        return iterator{
            storages,
            typename iterator::index_type(std::get<0>(storages).get().size())
        };
    }
    
    template <typename... Ts>
    inline typename view_leading<Ts...>::const_iterator view_leading<Ts...>::begin() const {
        static_assert(
            traits::is_const_iterable_v,
            "error: view_leading<Ts...>::begin() const is only available if all Ts are const or non-reference types"
        );
        // if constexpr (is_const_iterable_v) {
        // }
        const_iterator result{storages, typename const_iterator::index_type{0ull}};
        const typename const_iterator::index_type end = std::get<0>(storages).get().size();

        if (result.current_index < end) {
            bool dereferenciable = std::get<const typename const_iterator::key_type *>(
                view_leading_iterator_at_ptr_ok<Ts...>(result, 0)
            ) != nullptr;
            while (!dereferenciable && result.current_index < end) {
                ++result;
                dereferenciable = std::get<const typename const_iterator::key_type *>(
                    view_leading_iterator_at_ptr_ok<Ts...>(result, 0)
                ) != nullptr;
            }
        }
        return result;
    }
    template <typename... Ts>
    inline typename view_leading<Ts...>::const_iterator view_leading<Ts...>::end() const {
        static_assert(
            traits::is_const_iterable_v,
            "error: view_leading<Ts...>::end() const is only available if all Ts are const or non-reference types"
        );
        // if constexpr (is_const_iterable_v) {
        // }
        return const_iterator{
            storages,
            typename const_iterator::index_type(std::get<0>(storages).get().size())
        };
    }
}

#endif
