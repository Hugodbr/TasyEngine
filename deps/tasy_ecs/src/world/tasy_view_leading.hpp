#ifndef TASY_VIEW_HPP
#define TASY_VIEW_HPP

#include <type_traits>
#include <cstddef>
#include <tuple>
#include <tasy_type_list.hpp>
#include <tasy_type_traits.hpp>
#include "tasy_storage.hpp"

namespace tasy {

    // XXX: NOT THREAD SAFE
    template <typename... Ts>
    struct view_leading {
        using components_list = tasy::type_list<Ts...>;
        template <typename T>
        using storage_ref_t = std::conditional_t<
            std::is_const_v<std::remove_reference_t<T>>,
            std::reference_wrapper<const storage>,
            std::reference_wrapper<storage>
        >;
        using is_const_iterable = std::conjunction<
            std::disjunction<std::negation<std::is_reference<Ts>>, std::is_const<std::remove_reference_t<Ts>>>...
        >;
        inline static constexpr auto is_const_iterable_v = is_const_iterable::value;

        using view_type = std::tuple<storage_ref_t<Ts>...>;
        view_type storages;

        // TODO: consider defaulting to reverse iterator
        struct iterator {
            using index_type = std::ptrdiff_t;
            using key_type = storage::container::key_t;
            inline static constexpr view_leading<Ts...>::iterator::key_type invalid{
                storage::container::UNUSED
            };

            view_type storages;
            index_type current_index;
            
            template <typename T>
            using value_type_single_t = std::conditional_t<
                std::is_const_v<std::remove_reference_t<T>>, const tasy::remove_cvref_t<T>, tasy::remove_cvref_t<T>
            >;
            template <typename T>
            using reference_type_single_t = std::conditional_t<
                std::is_const_v<std::remove_reference_t<T>>, const tasy::remove_cvref_t<T>&, tasy::remove_cvref_t<T>&
            >;
            template <typename T>
            using pointer_type_single_t = std::conditional_t<
                std::is_const_v<std::remove_reference_t<T>>, const tasy::remove_cvref_t<T>*, tasy::remove_cvref_t<T>*
            >;
            template <typename T>
            using deref_type_single_t = std::conditional_t<
                std::is_reference_v<T>, reference_type_single_t<T>, value_type_single_t<T>
            >;
            
            using difference_type = std::ptrdiff_t;
            using pointer_type = std::tuple<const key_type *, pointer_type_single_t<Ts>...>;
            using deref_type = std::tuple<const key_type &, deref_type_single_t<Ts>...>;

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
        struct const_iterator_error : public iterator {
            static_assert(
                is_const_iterable_v,
                "static error: view_leading<Ts...>::const_iterator is only available if all Ts are const or non-reference types"
            );
        };
        using const_iterator = std::conditional_t<
            is_const_iterable_v,
            iterator,
            const_iterator_error
        >;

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
        if ((true && ... && std::get<Is>(partial_result).second)) {
            return std::make_tuple(
                key_ptr,
                &leading_result,
                &std::get<Is>(partial_result).first.get()...
            );
        } else {
            return std::make_tuple(
                nullptr,
                &leading_result,
                (&std::get<Is>(partial_result).first.get())...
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
        if ((true && ... && std::get<Is>(partial_result).second)) {
            return std::make_tuple(
                std::ref(key),
                std::ref(leading_result),
                (std::ref(std::get<Is>(partial_result).first.get()))...
            );
        } else {
            return std::make_tuple(
                std::ref(view_leading<Ts...>::iterator::invalid),
                std::ref(leading_result),
                std::ref((std::get<Is>(partial_result).first.get()))...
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
            const index_type end = std::get<0>(storages).get().components.get_dense_to_index_vector().size();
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
        bool dereferenciable = std::get<const typename iterator::key_type *>(this->operator->()) != nullptr;
        if (offset < 0) {
            const index_type end = std::get<0>(storages).get().components.get_dense_to_index_vector().size();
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
        bool dereferenciable = std::get<const typename iterator::key_type *>(result.operator->()) != nullptr;
        while (!dereferenciable) {
            ++result;
            dereferenciable = std::get<const typename iterator::key_type *>(result.operator->()) != nullptr;
        }
        return result;
    }
    template<typename ...Ts>
    inline view_leading<Ts...>::iterator view_leading<Ts...>::end() {
        return iterator{
            storages,
            typename iterator::index_type(std::get<0>(storages).get().components.get_dense_to_index_vector().size())
        };
    }
    
    template <typename... Ts>
    inline typename view_leading<Ts...>::const_iterator view_leading<Ts...>::begin() const {
        static_assert(
            is_const_iterable_v,
            "error: view_leading<Ts...>::begin() const is only available if all Ts are const or non-reference types"
        );
        // if constexpr (is_const_iterable_v) {
        // }
        const_iterator result{storages, typename const_iterator::index_type{0ull}};
        bool dereferenciable = std::get<const typename const_iterator::key_type *>(result.operator->()) != nullptr;
        while (!dereferenciable) {
            ++result;
            dereferenciable = std::get<const typename const_iterator::key_type *>(result.operator->()) != nullptr;
        }
        return result;
    }
    template <typename... Ts>
    inline typename view_leading<Ts...>::const_iterator view_leading<Ts...>::end() const {
        static_assert(
            is_const_iterable_v,
            "error: view_leading<Ts...>::end() const is only available if all Ts are const or non-reference types"
        );
        // if constexpr (is_const_iterable_v) {
        // }
        return const_iterator{
            storages,
            typename const_iterator::index_type(std::get<0>(storages).get().components.get_dense_to_index_vector().size())
        };
    }
}

#endif
