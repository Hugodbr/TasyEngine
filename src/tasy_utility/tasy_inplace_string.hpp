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
#include <algorithm>

namespace tasy {

    template <class CharT, class Traits = std::char_traits<CharT>,
        class Alloc = std::allocator<CharT>>
        std::basic_string<CharT, Traits, Alloc>
        truncate(std::basic_string_view<CharT, Traits> s, std::size_t i,
            const Alloc& alloc = Alloc{})
    {
        const auto n = std::min(i, s.size());
        return { s.data(), n, alloc };
    }

    // std::string / std::basic_string
    template <class CharT, class Traits, class Alloc>
    std::basic_string<CharT, Traits, Alloc>
        truncate(const std::basic_string<CharT, Traits, Alloc>& s, std::size_t i)
    {
        return truncate(std::basic_string_view<CharT, Traits>{s}, i, s.get_allocator());
    }

    // string literal / char array
    template <class CharT, std::size_t N>
    std::basic_string<CharT>
        truncate(const CharT(&literal)[N], std::size_t i)
    {
        // N includes the null terminator for string literals.
        const std::size_t len = N && literal[N - 1] == CharT{} ? N - 1 : N;
        const auto n = std::min(i, len);
        return { literal, n };
    }

    constexpr std::string_view truncate_view(std::string_view view, std::size_t size) {
        return view.substr(0, std::min(view.size(), size));
    }

    template <std::size_t N>
    constexpr std::string_view truncate_literal(const char(&literal)[N], std::size_t size) {
        static_assert(N >= 1u, "Literal must include null terminator");

        constexpr std::size_t literal_size = N - 1u; // exclude '\0'
        const std::size_t count = std::min(literal_size, size);

        return std::string_view{ literal, count };
    }

    template <std::size_t capacity, std::align_val_t alignment = std::align_val_t(alignof(char))>
    struct inplace_string {
        using char_type = char;
        using storage_type = tasy::inplace_vector<char_type, capacity, alignment>;

        using value_type = typename storage_type::value_type;
        using size_type = typename storage_type::size_type;
        using alignment_type = typename storage_type::alignment_type;
        using capacity_type = typename storage_type::capacity_type;

        inline static constexpr auto capacity_v = storage_type::capacity_v;
        inline static constexpr auto alignment_v = storage_type::alignment_v;

        using iterator = typename storage_type::iterator;
        using const_iterator = typename storage_type::const_iterator;

        static_assert(std::is_trivially_default_constructible_v<value_type>, "[tasy_inplace_string] static error: char_type must be trivially default constructible.");
        static_assert(std::is_trivially_copyable_v<value_type>, "[tasy_inplace_string] static error: char_type must be trivially copyable.");
        static_assert(std::is_trivially_destructible_v<value_type>, "[tasy_inplace_string] static error: char_type must be trivially destructible.");

        static_assert(std::is_trivially_default_constructible_v<storage_type>, "[tasy_inplace_string] static error: storage_type must be trivially default constructible.");
        static_assert(std::is_trivially_copyable_v<storage_type>, "[tasy_inplace_string] static error: storage_type must be trivially copyable.");
        static_assert(std::is_trivially_destructible_v<storage_type>, "[tasy_inplace_string] static error: storage_type must be trivially destructible.");
        storage_type buffer;


        inline constexpr inplace_string() = default;
        template <std::size_t N>
        inline constexpr inplace_string(const char_type(&literal)[N]);
        inline constexpr inplace_string(std::string_view view);
        inline constexpr inplace_string(const std::string& str);

        inline constexpr inplace_string(const inplace_string& other) = default;
        inline constexpr inplace_string& operator=(const inplace_string& other) = default;
        inline constexpr inplace_string(inplace_string&& other) = default;
        inline constexpr inplace_string& operator=(inplace_string&& other) = default;

        template <std::size_t other_capacity, std::align_val_t other_alignment = std::align_val_t(alignof(char))>
        inline constexpr inplace_string(const inplace_string<other_capacity, other_alignment>& other)
            : buffer{ other.buffer } {}
        template <std::size_t other_capacity, std::align_val_t other_alignment = std::align_val_t(alignof(char))>
        inline constexpr inplace_string& operator=(const inplace_string<other_capacity, other_alignment>& other) {
            buffer = other.buffer;
            return *this;
        }
        template <std::size_t other_capacity, std::align_val_t other_alignment = std::align_val_t(alignof(char))>
        inline constexpr inplace_string(inplace_string<other_capacity, other_alignment>&& other)
            : buffer{ std::move(other.buffer) } {}
        template <std::size_t other_capacity, std::align_val_t other_alignment = std::align_val_t(alignof(char))>
        inline constexpr inplace_string& operator=(inplace_string<other_capacity, other_alignment>&& other) {
            buffer = std::move(other.buffer);
            return *this;
        }

        template <std::size_t N>
        inline constexpr inplace_string& operator=(const char_type(&literal)[N]);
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
        inline constexpr void append(const char_type(&literal)[N]);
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

    template <std::size_t capacity, std::align_val_t alignment>
    std::string make_string(const inplace_string<capacity, alignment>& str);

    template <std::size_t capacity, std::align_val_t alignment = std::align_val_t(alignof(char))>
    inline constexpr inplace_string<capacity, alignment> make_inplace_string();
} // namespace tasy

// ===== out-of-line definitions =====

namespace tasy {

    //template <std::size_t capacity, std::align_val_t alignment>
    //template <std::size_t N>
    //inline constexpr inplace_string<capacity, alignment>::inplace_string(const char_type(&literal)[N]) : buffer{} {

    //    static_assert(N >= 1u, "Literal string must have at least one character (the null terminator) for inplace_string");
    //    std::string s = truncate(literal, capacity_v);
    //    tasy::debugbreak_fail_unless(s.size() <= capacity_v, "String is too long for inplace_string");
    //    buffer.extend_from_span(std::span<const char_type>{s.data(), s.size()});

    //    //static_assert(N >= 1u, "Literal string must have at least one character (the null terminator) for inplace_string");
    //    //static_assert(N <= capacity_v, "Literal string is too long for inplace_string");
    //    //buffer.extend_from_span(std::span<const char_type>{literal, N - 1u});
    //    //buffer.storage_mut().at_mut(N - 1u) = char_type{'\0'};
    //}
    //template <std::size_t capacity, std::align_val_t alignment>
    //inline constexpr inplace_string<capacity, alignment>::inplace_string(std::string_view view) : buffer{} {
    //    //if (view.size() <= capacity_v) {
    //    //    std::string truncated = 
    //    //}
    //    //tasy::debugbreak_fail_unless(view.size() <= capacity_v, "String view is too long for inplace_string");
    //    //buffer.extend_from_span(std::span<const char_type>{view.data(), view.size()});

    //    std::string s = truncate(view, capacity_v);
    //    tasy::debugbreak_fail_unless(s.size() <= capacity_v, "String is too long for inplace_string");
    //    buffer.extend_from_span(std::span<const char_type>{s.data(), s.size()});
    //}
    //template <std::size_t capacity, std::align_val_t alignment>
    //inline constexpr inplace_string<capacity, alignment>::inplace_string(const std::string& str) : buffer{} {
    //    std::string s = truncate(str, capacity_v);
    //    tasy::debugbreak_fail_unless(s.size() <= capacity_v, "String is too long for inplace_string");
    //    buffer.extend_from_span(std::span<const char_type>{s.data(), s.size()});
    //}


    template <std::size_t capacity, std::align_val_t alignment>
    template <std::size_t N>
    inline constexpr inplace_string<capacity, alignment>::inplace_string(
        const char_type(&literal)[N]
    ) : buffer{} {
        auto view = truncate_literal(literal, capacity_v);

        buffer.extend_from_span(
            std::span<const char_type>{view.data(), view.size()}
        );
    }

    template <std::size_t capacity, std::align_val_t alignment>
    inline constexpr inplace_string<capacity, alignment>::inplace_string(
        std::string_view view
    ) : buffer{} {
        view = truncate_view(view, capacity_v);

        buffer.extend_from_span(
            std::span<const char_type>{view.data(), view.size()}
        );
    }

    template <std::size_t capacity, std::align_val_t alignment>
    inline constexpr inplace_string<capacity, alignment>::inplace_string(
        const std::string& str
    ) : inplace_string(std::string_view{ str }) {}

    template <std::size_t capacity, std::align_val_t alignment>
    inline constexpr typename inplace_string<capacity, alignment>::char_type&
        inplace_string<capacity, alignment>::front_mut() noexcept {
        return buffer.at_mut(0);
    }

    template <std::size_t capacity, std::align_val_t alignment>
    template <std::size_t N>
    inline constexpr inplace_string<capacity, alignment>&
        inplace_string<capacity, alignment>::operator=(const char_type(&literal)[N]) {
        static_assert(N >= 1u, "[tasy_inplace_string] Literal string must have at least one character (the null terminator) for inplace_string.");
        static_assert(N <= capacity_v, "[tasy_inplace_string] Literal string is too long for inplace_string.");
        buffer.destroy();
        buffer.extend_from_span(std::span<const char_type>{literal, N - 1u});
        buffer.storage_mut().at_mut(N - 1u) = char_type{ '\0' };
        return *this;
    }
    template <std::size_t capacity, std::align_val_t alignment>
    inline constexpr inplace_string<capacity, alignment>&
        inplace_string<capacity, alignment>::operator=(std::string_view view) {
        tasy::debugbreak_fail_unless(view.size() <= capacity_v, "[tasy_inplace_string] String view is too long for inplace_string.");
        buffer.destroy();
        buffer.extend_from_span(std::span<const char_type>{view.data(), view.size()});
        return *this;
    }
    template <std::size_t capacity, std::align_val_t alignment>
    inline constexpr inplace_string<capacity, alignment>&
        inplace_string<capacity, alignment>::operator=(const std::string& str) {
        tasy::debugbreak_fail_unless(str.size() <= capacity_v, "[tasy_inplace_string] String is too long for inplace_string.");
        buffer.destroy();
        buffer.extend_from_span(std::span<const char_type>{str.data(), str.size()});
        return *this;
    }

    template <std::size_t capacity, std::align_val_t alignment>
    inline constexpr typename inplace_string<capacity, alignment>::capacity_type
        inplace_string<capacity, alignment>::capacity() noexcept {
        return capacity_v;
    }
    template <std::size_t capacity, std::align_val_t alignment>
    inline constexpr typename inplace_string<capacity, alignment>::size_type
        inplace_string<capacity, alignment>::size() const noexcept {
        return buffer.size();
    }
    template <std::size_t capacity, std::align_val_t alignment>
    inline constexpr const typename inplace_string<capacity, alignment>::char_type*
        inplace_string<capacity, alignment>::data() const noexcept {
        return buffer.data();
    }
    template <std::size_t capacity, std::align_val_t alignment>
    inline constexpr typename inplace_string<capacity, alignment>::char_type*
        inplace_string<capacity, alignment>::data_mut() noexcept {
        return buffer.data_mut();
    }

    template <std::size_t capacity, std::align_val_t alignment>
    inline constexpr void inplace_string<capacity, alignment>::clear() {
        buffer.clear();
    }

    template <std::size_t capacity, std::align_val_t alignment>
    inline constexpr std::string_view inplace_string<capacity, alignment>::view() const noexcept {
        return std::string_view{ data(), size() };
    }

    template <std::size_t capacity, std::align_val_t alignment>
    inline constexpr typename inplace_string<capacity, alignment>::char_type&
        inplace_string<capacity, alignment>::at_mut(size_type idx) noexcept {
        return buffer.at_mut(idx);
    }
    template <std::size_t capacity, std::align_val_t alignment>
    inline constexpr const typename inplace_string<capacity, alignment>::char_type&
        inplace_string<capacity, alignment>::at(size_type idx) const noexcept {
        return buffer.at(idx);
    }

    template <std::size_t capacity, std::align_val_t alignment>
    inline constexpr auto inplace_string<capacity, alignment>::operator[](size_type idx) noexcept -> char_type& {
        return buffer[idx];
    }
    template <std::size_t capacity, std::align_val_t alignment>
    inline constexpr auto inplace_string<capacity, alignment>::operator[](size_type idx) const noexcept -> const char_type& {
        return buffer[idx];
    }

    template <std::size_t capacity, std::align_val_t alignment>
    inline constexpr void inplace_string<capacity, alignment>::push(char_type value) {
        buffer.push(value);
    }
    template <std::size_t capacity, std::align_val_t alignment>
    inline constexpr void inplace_string<capacity, alignment>::pop() {
        buffer.pop();
    }
    template <std::size_t capacity, std::align_val_t alignment>
    inline constexpr void inplace_string<capacity, alignment>::swap_last_pop(size_type idx) {
        buffer.swap_last_pop(idx);
    }
    template <std::size_t capacity, std::align_val_t alignment>
    inline constexpr void inplace_string<capacity, alignment>::truncate(size_type new_size) {
        buffer.truncate(new_size);
    }

    template <std::size_t capacity, std::align_val_t alignment>
    inline constexpr const typename inplace_string<capacity, alignment>::char_type&
        inplace_string<capacity, alignment>::front() const noexcept {
        return buffer.at(0);
    }
    template <std::size_t capacity, std::align_val_t alignment>
    inline constexpr typename inplace_string<capacity, alignment>::char_type&
        inplace_string<capacity, alignment>::back_mut() noexcept {
        return buffer.at_mut(size() - 1);
    }
    template <std::size_t capacity, std::align_val_t alignment>
    inline constexpr const typename inplace_string<capacity, alignment>::char_type&
        inplace_string<capacity, alignment>::back() const noexcept {
        return buffer.at(size() - 1);
    }

    template <std::size_t capacity, std::align_val_t alignment>
    inline constexpr typename inplace_string<capacity, alignment>::char_type*
        inplace_string<capacity, alignment>::cstr_mut() noexcept {
        tasy::debugbreak_fail_unless(size() < capacity(), "[tasy_inplace_string] Cannot get mutable C string from inplace_string: no space for null terminator.");
        buffer.storage_mut().at_mut(size()) = char_type{ 0 };
        return data_mut();
    }
    template <std::size_t capacity, std::align_val_t alignment>
    inline constexpr const typename inplace_string<capacity, alignment>::char_type*
        inplace_string<capacity, alignment>::cstr() const noexcept {
        tasy::debugbreak_fail_unless(size() < capacity(), "[tasy_inplace_string] Cannot get C string from inplace_string: no space for null terminator.");
        tasy::debugbreak_fail_unless(buffer.storage().at(size()) == char_type{ 0 }, "[tasy_inplace_string] Cannot get C string from inplace_string: no null terminator at end of string.");
        return data();
    }

    template <std::size_t capacity, std::align_val_t alignment>
    inline constexpr inplace_string<capacity, alignment>::iterator
        inplace_string<capacity, alignment>::begin() {
        return buffer.begin();
    }
    template <std::size_t capacity, std::align_val_t alignment>
    inline constexpr inplace_string<capacity, alignment>::iterator
        inplace_string<capacity, alignment>::end() {
        return buffer.end();
    }
    template <std::size_t capacity, std::align_val_t alignment>
    inline constexpr inplace_string<capacity, alignment>::const_iterator
        inplace_string<capacity, alignment>::begin() const {
        return buffer.begin();
    }
    template <std::size_t capacity, std::align_val_t alignment>
    inline constexpr inplace_string<capacity, alignment>::const_iterator
        inplace_string<capacity, alignment>::end() const {
        return buffer.end();
    }

    template <std::size_t capacity, std::align_val_t alignment>
    std::string make_string(const inplace_string<capacity, alignment>& str) {
        return std::string{ str.data(), str.size() };
    }
    template <std::size_t capacity, std::align_val_t alignment>
    inline constexpr inplace_string<capacity, alignment> make_inplace_string() {
        return inplace_string<capacity, alignment>{};
    }
} // namespace tasy

#endif
