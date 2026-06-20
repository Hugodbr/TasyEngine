#include "tasy_any_vector.hpp"

namespace tasy {
    /// @brief Destructor. Frees the allocated buffer. Asserts that the vector is empty (used_size == 0) before destruction.
    any_vector::~any_vector() {
        if (used_size > 0) tasy_unlikely {
            tasy::debugbreak_fail_message(
                "[tasy_any_vector] error: destroying any_vector with non-zero size. "
                "any_vector needs to ensure there are no elements contained before destruction. "
                "Try calling destroy<T>(), clear<T>() or truncate<T>(0) before the destructor is run."
            );
        }
        tasy::expect_never(used_size > 0);
        destroy_unchecked();
    }
    /// @brief Destroys all elements and frees the allocated buffer without checking size. Leaves the vector in an empty state.
    void any_vector::destroy_unchecked() {
        if (allocation_size > 0) {
            std::free(values);
        }
        values = nullptr;
        used_size = 0;
        allocation_size = 0;
    }
    /// @brief Move assignment operator. Transfers ownership of the buffer from other to this. Asserts that this is empty before assignment.
    /// @param other The other any_vector to move from. After the move, other will be left in an empty state.
    /// @return Reference to this any_vector after the move assignment.
    any_vector &any_vector::operator=(any_vector &&other) {
        if (used_size > 0) tasy_unlikely {
            tasy::debugbreak_fail_message(
                "[tasy_any_vector] error: move-assigning to any_vector with non-zero size. "
                "any_vector needs to ensure there are no elements contained before move-assignment. "
                "Try calling destroy<T>(), clear<T>() or truncate<T>(0) before the move-assignment is run."
            );
        }
        tasy::expect_never(used_size > 0);
        if (this != &other) {
            if (allocation_size > 0) {
                std::free(values);
            }
            values = std::exchange(other.values, nullptr);
            used_size = std::exchange(other.used_size, 0);
            allocation_size = std::exchange(other.allocation_size, 0);
        }
        return *this;
    }
    /// @brief Move constructor. Transfers ownership of the buffer from other to this. Asserts that this is empty before construction.
    /// @param other The other any_vector to move from. After the move, other will be left in an empty state.
    any_vector::any_vector(any_vector &&other) noexcept
        : values(other.values), used_size(other.used_size), allocation_size(other.allocation_size) {
        other.values = nullptr;
        other.used_size = 0;
        other.allocation_size = 0;
    }
}