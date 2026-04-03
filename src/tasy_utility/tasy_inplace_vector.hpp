#ifndef TASY_INPLACE_VECTOR_HPP
#define TASY_INPLACE_VECTOR_HPP

#include <cstddef>
#include <utility>
#include <type_traits>
#include <span>
#include <array>
#include <new>
#include <memory>
#include "tasy_type_traits.hpp"
#include "tasy_error.hpp"

namespace tasy {
    template <
        typename T,
        std::size_t Capacity,
        std::align_val_t Alignment = static_cast<std::align_val_t>(alignof(T)),
        typename = void
    >
    struct aligned_storage;

    template<typename T, std::size_t Capacity, std::align_val_t Alignment>
    struct aligned_storage<T, Capacity, Alignment, std::enable_if_t<std::is_trivially_default_constructible_v<T>>> {
        using value_type = T;
        using size_type = std::size_t;
        using alignment_type = std::align_val_t;

        using size_value_t = std::integral_constant<size_type, Capacity>;
        using alignment_value_t = std::integral_constant<alignment_type, Alignment>;

        inline static constexpr auto capacity_v = size_value_t::value;
        inline static constexpr auto alignment_v = alignment_value_t::value;

        alignas(static_cast<std::size_t>(alignment_v)) std::array<value_type, capacity_v> buffer;

        static inline constexpr std::size_t size() noexcept {
            return capacity_v;
        }

        inline constexpr value_type* data_mut() noexcept {
            return buffer.data();
        }
        inline constexpr const value_type* data() const noexcept {
            return buffer.data();
        }

        inline constexpr value_type& at_mut(const std::size_t idx) noexcept {
            tasy::debugbreak_fail_unless(idx < size(), "Index out of bounds in call to aligned_storage::at");
            return (data_mut())[idx];
        }
        inline constexpr const value_type& at(const std::size_t idx) const noexcept {
            tasy::debugbreak_fail_unless(idx < size(), "Index out of bounds in call to aligned_storage::at");
            return (data())[idx];
        }
    };
    template <typename T, std::size_t Capacity, std::align_val_t Alignment>
    struct aligned_storage<T, Capacity, Alignment, std::enable_if_t<!std::is_trivially_default_constructible_v<T>>> {
        using value_type = T;
        using size_type = std::size_t;
        using alignment_type = std::align_val_t;

        using size_value_t = std::integral_constant<size_type, Capacity>;
        using alignment_value_t = std::integral_constant<alignment_type, Alignment>;

        inline static constexpr auto capacity_v = size_value_t::value;
        inline static constexpr auto alignment_v = alignment_value_t::value;

        
        tasy::uninit_t<value_type, capacity_v, alignment_v> buffer;

        static inline constexpr std::size_t size() noexcept {
            return capacity_v;
        }

        inline value_type* data_mut() noexcept {
            return buffer.ptr_mut();
        }
        inline const value_type* data() const noexcept {
            return buffer.ptr();
        }

        inline value_type& at_mut(const std::size_t idx) noexcept {
            tasy::debugbreak_fail_unless(idx < size(), "Index out of bounds in call to aligned_storage::at");
            return (data_mut())[idx];
        }
        inline const value_type& at(const std::size_t idx) const noexcept {
            tasy::debugbreak_fail_unless(idx < size(), "Index out of bounds in call to aligned_storage::at");
            return (data())[idx];
        }
    };

    // TODO: reserve API
    template<typename T, std::size_t Capacity, std::align_val_t Alignment = std::align_val_t(alignof(T))>
    struct inplace_vector {
        using storage_type = tasy::aligned_storage<T, Capacity, Alignment>;
        using value_type = typename storage_type::value_type;
        using capacity_type = typename storage_type::size_type;
        using alignment_type = typename storage_type::alignment_type;

        using capacity_value_t = typename storage_type::size_value_t;
        using alignment_value_t = typename storage_type::alignment_value_t;

        inline static constexpr auto capacity_v = storage_type::capacity_v;
        inline static constexpr auto alignment_v = storage_type::alignment_v;
        
        
        using size_type = typename tasy::uint_value_t<capacity_v>::least;
        storage_type values;
        size_type used;


        constexpr inplace_vector() = default;
        explicit constexpr inplace_vector(const size_type initial_size, const value_type& default_value) : values{}, used{0u} {
            extend_with(initial_size, default_value);
        }
        explicit constexpr inplace_vector(const std::span<const value_type> initial_values) : values{}, used{0u} {
            extend_from_span(initial_values);
        }
        inline constexpr inplace_vector(std::initializer_list<value_type> init_list) : values{}, used{0u} {
            const std::size_t init_size = init_list.size();
            tasy::debugbreak_fail_unless(init_size <= capacity(), "Initializer list size exceeds inplace_vector capacity");
            std::size_t i = 0;
            for (const value_type& value : init_list) {
                std::construct_at(std::addressof(values.at_mut(i)), value);
                ++i;
            }
            used = init_size;
        }

        template <
            capacity_type OtherCapacity,
            alignment_type OtherAlignment = static_cast<alignment_type>(alignof(T))
        >
        inline constexpr inplace_vector(const inplace_vector<T, OtherCapacity, OtherAlignment>& other) : values{}, used{0u} {
            static_assert(OtherCapacity >= capacity_v, "Cannot construct inplace_vector from another with smaller capacity");
            static_assert(std::size_t(OtherAlignment) % std::size_t(alignment_v) == 0, "Cannot construct inplace_vector from another with incompatible alignment");

            for (size_type i = 0; i < other.size(); ++i) {
                std::construct_at(std::addressof(values.at_mut(i)), other.at(i));
            }
            used = other.size();
        }
        template <
            capacity_type OtherCapacity,
            alignment_type OtherAlignment = static_cast<alignment_type>(alignof(T))
        >
        inline constexpr inplace_vector &operator=(const inplace_vector<T, OtherCapacity, OtherAlignment>& other) {
            static_assert(OtherCapacity >= capacity_v, "Cannot assign to inplace_vector from another with smaller capacity");
            static_assert(std::size_t(OtherAlignment) % std::size_t(alignment_v) == 0, "Cannot assign to inplace_vector from another with incompatible alignment");

            destroy();
            for (size_type i = 0; i < other.size(); ++i) {
                std::construct_at(std::addressof(values.at_mut(i)), other.at(i));
            }
            used = other.size();
            return *this;
        }

        template <
            capacity_type OtherCapacity,
            alignment_type OtherAlignment = static_cast<alignment_type>(alignof(T))
        >
        inline constexpr inplace_vector(inplace_vector<T, OtherCapacity, OtherAlignment>&& other) : values{}, used{0u} {
            static_assert(OtherCapacity >= capacity_v, "Cannot construct inplace_vector from another with smaller capacity");
            static_assert(std::size_t(OtherAlignment) % std::size_t(alignment_v) == 0, "Cannot construct inplace_vector from another with incompatible alignment");

            for (size_type i = 0; i < other.size(); ++i) {
                std::construct_at(std::addressof(values.at_mut(i)), std::move(other.at(i)));
            }
            used = other.size();
            other.destroy();
        }
        template <
            capacity_type OtherCapacity,
            alignment_type OtherAlignment = static_cast<alignment_type>(alignof(T))
        >
        inline constexpr inplace_vector &operator=(inplace_vector<T, OtherCapacity, OtherAlignment>&& other) {
            static_assert(OtherCapacity >= capacity_v, "Cannot assign to inplace_vector from another with smaller capacity");
            static_assert(std::size_t(OtherAlignment) % std::size_t(alignment_v) == 0, "Cannot assign to inplace_vector from another with incompatible alignment");

            destroy();
            for (size_type i = 0; i < other.size(); ++i) {
                std::construct_at(std::addressof(values.at_mut(i)), std::move(other.at(i)));
            }
            used = other.size();
            other.destroy();
            return *this;
        }

        inline constexpr ~inplace_vector() requires (std::is_trivially_destructible_v<T>) = default;
        inline constexpr ~inplace_vector() requires (!std::is_trivially_destructible_v<T>) {
            destroy();
        }

        inline static constexpr capacity_type capacity() noexcept {
            return Capacity;
        }
        inline constexpr size_type size() const noexcept {
            return used;
        }


        inline constexpr T* data_mut() noexcept {
            return values.data_mut();
        }
        inline constexpr const T* data() const noexcept {
            return values.data();
        }

        inline constexpr T& at_mut(const size_type idx) noexcept {
            tasy::debugbreak_fail_unless(idx < size(), "Index out of bounds in call to inplace_vector::at");
            return values.at_mut(idx);
        }
        inline constexpr const T& at(const size_type idx) const noexcept {
            tasy::debugbreak_fail_unless(idx < size(), "Index out of bounds in call to inplace_vector::at");
            return values.at(idx);
        }


        inline constexpr void push(const value_type& value) {
            tasy::debugbreak_fail_unless(size() < capacity(), "Cannot push_back to inplace_vector: capacity exceeded");
            std::construct_at(std::addressof(values.at_mut(size())), value);
            ++used;
        }
        inline constexpr void push(value_type&& value) {
            tasy::debugbreak_fail_unless(size() < capacity(), "Cannot push_back to inplace_vector: capacity exceeded");
            std::construct_at(std::addressof(values.at_mut(size())), std::move(value));
            ++used;
        }
        template <typename... Args>
        inline constexpr void emplace(Args&&... args) {
            tasy::debugbreak_fail_unless(size() < capacity(), "Cannot emplace_back to inplace_vector: capacity exceeded");
            std::construct_at(std::addressof(values.at_mut(size())), std::forward<Args>(args)...);
            ++used;
        }

        inline constexpr void pop() {
            tasy::debugbreak_fail_unless(size() > 0, "Cannot pop_back from inplace_vector: vector is empty");
            --used;
            std::destroy_at(std::addressof(values.at_mut(size())));
        }
        inline constexpr void swap_last_pop(const size_type idx) {
            tasy::debugbreak_fail_unless(idx < size(), "Index out of bounds in call to inplace_vector::swap_last_pop");
            value_type* const ptr = std::addressof(values.at_mut(idx));
            value_type* const last_ptr = std::addressof(values.at_mut(size() - 1));

            std::destroy_at(ptr);
            if (ptr != last_ptr) {
                std::construct_at(ptr, std::move(*last_ptr));
                std::destroy_at(last_ptr);
            }
            --used;
        }

        inline constexpr void extend_with(const size_type count, const value_type& value) {
            tasy::debugbreak_fail_unless(size() + count <= capacity(), "Cannot extend inplace_vector: capacity exceeded");
            for (size_type i = 0; i < count; ++i) {
                std::construct_at(std::addressof(values.at_mut(size() + i)), value);
            }
            used += count;
        }
        inline constexpr void extend_from_span(const std::span<const value_type> span) {
            tasy::debugbreak_fail_unless(size() + span.size() <= capacity(), "Cannot extend inplace_vector: capacity exceeded");
            for (size_type i = 0; i < span.size(); ++i) {
                std::construct_at(std::addressof(values.at_mut(size() + i)), span[i]);
            }
            used += static_cast<size_type>(span.size());
        }
        inline constexpr void truncate(const size_type new_size) {
            tasy::debugbreak_fail_unless(new_size <= size(), "New size exceeds current size in call to inplace_vector::truncate");
            for (size_type i = new_size; i < size(); ++i) {
                std::destroy_at(std::addressof(values.at_mut(i)));
            }
            used = new_size;
        }
        inline constexpr void clear() {
            for (size_type i = 0; i < size(); ++i) {
                std::destroy_at(std::addressof(values.at_mut(i)));
            }
            used = 0;
        }
        inline constexpr void destroy() {
            clear();
        }

        inline constexpr value_type& front_mut() noexcept {
            return at_mut(0u);
        }
        inline constexpr const value_type& front() const noexcept {
            return at(0u);
        }

        inline constexpr value_type& back_mut() noexcept {
            return at_mut(size() - 1u);
        }
        inline constexpr const value_type& back() const noexcept {
            return at(size() - 1u);
        }
    };

    template <
        typename T,
        std::size_t Capacity,
        std::align_val_t Alignment = static_cast<std::align_val_t>(alignof(T))
    >
    inline constexpr inplace_vector<T, Capacity, Alignment> make_inplace_vector() {
        return inplace_vector<T, Capacity, Alignment>{};
    }

} // namespace tasy


#endif
