#ifndef TASY_INPLACE_STRING_HPP
#define TASY_INPLACE_STRING_HPP

#include <cstddef>
#include <string>
#include <string_view>
#include <span>
#include <memory>
#include <utility>
#include <type_traits>
#include "tasy_inplace_vector.hpp"
#include "tasy_type_traits.hpp"

namespace tasy {
    template <std::size_t Capacity, std::align_val_t Alignment = std::align_val_t(alignof(char))>
    struct inplace_string {
        using char_type = char;
        using storage_type = tasy::inplace_vector<char_type, Capacity, Alignment>;

        using value_type = typename storage_type::value_type;
        using size_type = typename storage_type::size_type;
        using alignment_type = typename storage_type::alignment_type;
        using capacity_type = typename storage_type::capacity_type;

        inline static constexpr auto capacity_v = storage_type::capacity_v;
        inline static constexpr auto alignment_v = storage_type::alignment_v;

        using iterator = typename storage_type::iterator;
        using const_iterator = typename storage_type::const_iterator;

        static_assert(std::is_trivially_default_constructible_v<value_type>, "static error: char_type must be trivially default constructible");
        static_assert(std::is_trivially_copyable_v<value_type>, "static error: char_type must be trivially copyable");
        static_assert(std::is_trivially_destructible_v<value_type>, "static error: char_type must be trivially destructible");

        static_assert(std::is_trivially_default_constructible_v<storage_type>, "static error: storage_type must be trivially default constructible");
        static_assert(std::is_trivially_copyable_v<storage_type>, "static error: storage_type must be trivially copyable");
        static_assert(std::is_trivially_destructible_v<storage_type>, "static error: storage_type must be trivially destructible");
        storage_type buffer;


        inline constexpr inplace_string() = default;
        template <std::size_t N>
        inline constexpr inplace_string(const char_type (&literal)[N]);
        inline constexpr inplace_string(std::string_view view);
        inline constexpr inplace_string(const std::string& str);

        inline constexpr inplace_string(const inplace_string& other) = default;
        inline constexpr inplace_string& operator=(const inplace_string& other) = default;
        inline constexpr inplace_string(inplace_string&& other) = default;
        inline constexpr inplace_string& operator=(inplace_string&& other) = default;

        template <std::size_t OtherCapacity, std::align_val_t OtherAlignment = std::align_val_t(alignof(char))>
        inline constexpr inplace_string(const inplace_string<OtherCapacity, OtherAlignment>& other)
            : buffer{other.buffer} { }
        template <std::size_t OtherCapacity, std::align_val_t OtherAlignment = std::align_val_t(alignof(char))>
        inline constexpr inplace_string& operator=(const inplace_string<OtherCapacity, OtherAlignment>& other) {
            buffer = other.buffer;
            return *this;
        }
        template <std::size_t OtherCapacity, std::align_val_t OtherAlignment = std::align_val_t(alignof(char))>
        inline constexpr inplace_string(inplace_string<OtherCapacity, OtherAlignment>&& other)
            : buffer{std::move(other.buffer)} { }
        template <std::size_t OtherCapacity, std::align_val_t OtherAlignment = std::align_val_t(alignof(char))>
        inline constexpr inplace_string& operator=(inplace_string<OtherCapacity, OtherAlignment>&& other) {
            buffer = std::move(other.buffer);
            return *this;
        }

        template <std::size_t N>
        inline constexpr inplace_string& operator=(const char_type (&literal)[N]);
        inline constexpr inplace_string& operator=(std::string_view view);
        inline constexpr inplace_string& operator=(const std::string& str);

        inline static constexpr capacity_type capacity() noexcept;
        inline constexpr size_type size() const noexcept;

        inline constexpr const char_type* data() const noexcept;
        inline constexpr char_type* data_mut() noexcept;

        inline constexpr void clear();
        inline constexpr std::string_view view() const noexcept;

        inline constexpr char_type& at_mut(size_type idx) noexcept;
        inline constexpr const char_type& at(size_type idx) const noexcept;
        inline constexpr auto operator[](size_type idx) noexcept -> char_type&;
        inline constexpr auto operator[](size_type idx) const noexcept -> const char_type&;

        inline constexpr void push(char_type value);
        inline constexpr void pop();
        inline constexpr void swap_last_pop(size_type idx);
        inline constexpr void truncate(size_type new_size);

        template <std::size_t N>
        inline constexpr void append(const char_type (&literal)[N]);
        inline constexpr void append(std::string_view view);
        inline constexpr void append(const std::string& str);

        inline constexpr char_type& front_mut() noexcept;
        inline constexpr const char_type& front() const noexcept;
        inline constexpr char_type& back_mut() noexcept;
        inline constexpr const char_type& back() const noexcept;

        inline constexpr char_type* cstr_mut() noexcept;
        inline constexpr const char_type* cstr() const noexcept;

        inline constexpr iterator begin();
        inline constexpr iterator end();
        inline constexpr const_iterator begin() const;
        inline constexpr const_iterator end() const;
    };

    template <std::size_t Capacity, std::align_val_t Alignment>
    std::string make_string(const inplace_string<Capacity, Alignment>& str);

    template <std::size_t Capacity, std::align_val_t Alignment = std::align_val_t(alignof(char))>
    inline constexpr inplace_string<Capacity, Alignment> make_inplace_string();
} // namespace tasy

// ===== out-of-line definitions =====

namespace tasy {
    template <std::size_t Capacity, std::align_val_t Alignment>
    template <std::size_t N>
    inline constexpr inplace_string<Capacity, Alignment>::inplace_string(const char_type (&literal)[N]) : buffer{} {
        static_assert(N >= 1u, "Literal string must have at least one character (the null terminator) for inplace_string");
        static_assert(N <= capacity_v, "Literal string is too long for inplace_string");
        buffer.extend_from_span(std::span<const char_type>{literal, N - 1u});
        buffer.storage_mut().at_mut(N - 1u) = char_type{'\0'};
    }
    template <std::size_t Capacity, std::align_val_t Alignment>
    inline constexpr inplace_string<Capacity, Alignment>::inplace_string(std::string_view view) : buffer{} {
        tasy::debugbreak_fail_unless(view.size() <= capacity_v, "String view is too long for inplace_string");
        buffer.extend_from_span(std::span<const char_type>{view.data(), view.size()});
    }
    template <std::size_t Capacity, std::align_val_t Alignment>
    inline constexpr inplace_string<Capacity, Alignment>::inplace_string(const std::string& str) : buffer{} {
        tasy::debugbreak_fail_unless(str.size() <= capacity_v, "String is too long for inplace_string");
        buffer.extend_from_span(std::span<const char_type>{str.data(), str.size()});
    }

    template <std::size_t Capacity, std::align_val_t Alignment>
    template <std::size_t N>
    inline constexpr inplace_string<Capacity, Alignment>&
    inplace_string<Capacity, Alignment>::operator=(const char_type (&literal)[N]) {
        static_assert(N >= 1u, "Literal string must have at least one character (the null terminator) for inplace_string");
        static_assert(N <= capacity_v, "Literal string is too long for inplace_string");
        buffer.destroy();
        buffer.extend_from_span(std::span<const char_type>{literal, N - 1u});
        buffer.storage_mut().at_mut(N - 1u) = char_type{'\0'};
        return *this;
    }
    template <std::size_t Capacity, std::align_val_t Alignment>
    inline constexpr inplace_string<Capacity, Alignment>&
    inplace_string<Capacity, Alignment>::operator=(std::string_view view) {
        tasy::debugbreak_fail_unless(view.size() <= capacity_v, "String view is too long for inplace_string");
        buffer.destroy();
        buffer.extend_from_span(std::span<const char_type>{view.data(), view.size()});
        return *this;
    }
    template <std::size_t Capacity, std::align_val_t Alignment>
    inline constexpr inplace_string<Capacity, Alignment>&
    inplace_string<Capacity, Alignment>::operator=(const std::string& str) {
        tasy::debugbreak_fail_unless(str.size() <= capacity_v, "String is too long for inplace_string");
        buffer.destroy();
        buffer.extend_from_span(std::span<const char_type>{str.data(), str.size()});
        return *this;
    }

    template <std::size_t Capacity, std::align_val_t Alignment>
    inline constexpr typename inplace_string<Capacity, Alignment>::capacity_type
    inplace_string<Capacity, Alignment>::capacity() noexcept {
        return capacity_v;
    }
    template <std::size_t Capacity, std::align_val_t Alignment>
    inline constexpr typename inplace_string<Capacity, Alignment>::size_type
    inplace_string<Capacity, Alignment>::size() const noexcept {
        return buffer.size();
    }
    template <std::size_t Capacity, std::align_val_t Alignment>
    inline constexpr const typename inplace_string<Capacity, Alignment>::char_type*
    inplace_string<Capacity, Alignment>::data() const noexcept {
        return buffer.data();
    }
    template <std::size_t Capacity, std::align_val_t Alignment>
    inline constexpr typename inplace_string<Capacity, Alignment>::char_type*
    inplace_string<Capacity, Alignment>::data_mut() noexcept {
        return buffer.data_mut();
    }

    template <std::size_t Capacity, std::align_val_t Alignment>
    inline constexpr void inplace_string<Capacity, Alignment>::clear() {
        buffer.clear();
    }

    template <std::size_t Capacity, std::align_val_t Alignment>
    inline constexpr std::string_view inplace_string<Capacity, Alignment>::view() const noexcept {
        return std::string_view{data(), size()};
    }

    template <std::size_t Capacity, std::align_val_t Alignment>
    inline constexpr typename inplace_string<Capacity, Alignment>::char_type&
    inplace_string<Capacity, Alignment>::at_mut(size_type idx) noexcept {
        return buffer.at_mut(idx);
    }
    template <std::size_t Capacity, std::align_val_t Alignment>
    inline constexpr const typename inplace_string<Capacity, Alignment>::char_type&
    inplace_string<Capacity, Alignment>::at(size_type idx) const noexcept {
        return buffer.at(idx);
    }

    template <std::size_t Capacity, std::align_val_t Alignment>
    inline constexpr auto inplace_string<Capacity, Alignment>::operator[](size_type idx) noexcept -> char_type& {
        return buffer[idx];
    }
    template <std::size_t Capacity, std::align_val_t Alignment>
    inline constexpr auto inplace_string<Capacity, Alignment>::operator[](size_type idx) const noexcept -> const char_type& {
        return buffer[idx];
    }

    template <std::size_t Capacity, std::align_val_t Alignment>
    inline constexpr void inplace_string<Capacity, Alignment>::push(char_type value) {
        buffer.push(value);
    }
    template <std::size_t Capacity, std::align_val_t Alignment>
    inline constexpr void inplace_string<Capacity, Alignment>::pop() {
        buffer.pop();
    }
    template <std::size_t Capacity, std::align_val_t Alignment>
    inline constexpr void inplace_string<Capacity, Alignment>::swap_last_pop(size_type idx) {
        buffer.swap_last_pop(idx);
    }
    template <std::size_t Capacity, std::align_val_t Alignment>
    inline constexpr void inplace_string<Capacity, Alignment>::truncate(size_type new_size) {
        buffer.truncate(new_size);
    }

    template <std::size_t Capacity, std::align_val_t Alignment>
    template <std::size_t N>
    inline constexpr void inplace_string<Capacity, Alignment>::append(const char_type (&literal)[N]) {
        static_assert(N >= 1u, "Literal string must have at least one character (the null terminator) for inplace_string");
        static_assert(N <= capacity_v, "Literal string is too long to append to inplace_string");
        tasy::debugbreak_fail_unless(size() + N <= capacity(), "Literal string is too long to append to inplace_string");
        buffer.extend_from_span(std::span<const char_type>{literal, N - 1u});
        buffer.storage_mut().at_mut(size()) = char_type{'\0'};
    }
    template <std::size_t Capacity, std::align_val_t Alignment>
    inline constexpr void inplace_string<Capacity, Alignment>::append(std::string_view view) {
        tasy::debugbreak_fail_unless(size() + view.size() <= capacity(), "String view is too long to append to inplace_string");
        buffer.extend_from_span(std::span<const char_type>{view.data(), view.size()});
    }
    template <std::size_t Capacity, std::align_val_t Alignment>
    inline constexpr void inplace_string<Capacity, Alignment>::append(const std::string& str) {
        tasy::debugbreak_fail_unless(size() + str.size() <= capacity(), "String is too long to append to inplace_string");
        buffer.extend_from_span(std::span<const char_type>{str.data(), str.size()});
    }

    template <std::size_t Capacity, std::align_val_t Alignment>
    inline constexpr typename inplace_string<Capacity, Alignment>::char_type&
    inplace_string<Capacity, Alignment>::front_mut() noexcept {
        return buffer.at_mut(0);
    }
    template <std::size_t Capacity, std::align_val_t Alignment>
    inline constexpr const typename inplace_string<Capacity, Alignment>::char_type&
    inplace_string<Capacity, Alignment>::front() const noexcept {
        return buffer.at(0);
    }
    template <std::size_t Capacity, std::align_val_t Alignment>
    inline constexpr typename inplace_string<Capacity, Alignment>::char_type&
    inplace_string<Capacity, Alignment>::back_mut() noexcept {
        return buffer.at_mut(size() - 1);
    }
    template <std::size_t Capacity, std::align_val_t Alignment>
    inline constexpr const typename inplace_string<Capacity, Alignment>::char_type&
    inplace_string<Capacity, Alignment>::back() const noexcept {
        return buffer.at(size() - 1);
    }

    template <std::size_t Capacity, std::align_val_t Alignment>
    inline constexpr typename inplace_string<Capacity, Alignment>::char_type*
    inplace_string<Capacity, Alignment>::cstr_mut() noexcept {
        tasy::debugbreak_fail_unless(size() < capacity(), "Cannot get mutable C string from inplace_string: no space for null terminator");
        buffer.storage_mut().at_mut(size()) = char_type{0};
        return data_mut();
    }
    template <std::size_t Capacity, std::align_val_t Alignment>
    inline constexpr const typename inplace_string<Capacity, Alignment>::char_type*
    inplace_string<Capacity, Alignment>::cstr() const noexcept {
        tasy::debugbreak_fail_unless(size() < capacity(), "Cannot get C string from inplace_string: no space for null terminator");
        tasy::debugbreak_fail_unless(buffer.storage().at(size()) == char_type{0}, "Cannot get C string from inplace_string: no null terminator at end of string");
        return data();
    }

    template <std::size_t Capacity, std::align_val_t Alignment>
    inline constexpr inplace_string<Capacity, Alignment>::iterator
    inplace_string<Capacity, Alignment>::begin() {
        return buffer.begin();
    }
    template <std::size_t Capacity, std::align_val_t Alignment>
    inline constexpr inplace_string<Capacity, Alignment>::iterator
    inplace_string<Capacity, Alignment>::end() {
        return buffer.end();
    }
    template <std::size_t Capacity, std::align_val_t Alignment>
    inline constexpr inplace_string<Capacity, Alignment>::const_iterator
    inplace_string<Capacity, Alignment>::begin() const {
        return buffer.begin();
    }
    template <std::size_t Capacity, std::align_val_t Alignment>
    inline constexpr inplace_string<Capacity, Alignment>::const_iterator
    inplace_string<Capacity, Alignment>::end() const {
        return buffer.end();
    }

    template <std::size_t Capacity, std::align_val_t Alignment>
    std::string make_string(const inplace_string<Capacity, Alignment>& str) {
        return std::string{str.data(), str.size()};
    }
    template <std::size_t Capacity, std::align_val_t Alignment>
    inline constexpr inplace_string<Capacity, Alignment> make_inplace_string() {
        return inplace_string<Capacity, Alignment>{};
    }
} // namespace tasy

#endif
