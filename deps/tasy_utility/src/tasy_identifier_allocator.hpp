#ifndef TASY_IDENTIFIER_ALLOCATOR_HPP
#define TASY_IDENTIFIER_ALLOCATOR_HPP

#include <vector>
#include <limits>
#include <cassert>
#include <cstdlib>

#include "tasy_error.hpp"

namespace tasy {
    template <typename Identifier>
    struct identifier_allocator {
        using identifier_type = Identifier;
        std::vector<identifier_type> identifiers{};
        std::size_t free_count{0ull};
        std::size_t free_next{(std::numeric_limits<std::size_t>::max)()};
        
        identifier_type allocate();
        void free(const identifier_type id);
    };
    
    template <typename Identifier>
    inline identifier_allocator<Identifier>::identifier_type identifier_allocator<Identifier>::allocate() {
        if (free_count == 0) {
            const identifier_type first{identifiers.size()};
            identifiers.push_back(first);
            return first;
        } else {
            identifier_type &first = identifiers.at(free_next);
            if (is_identifier_invalid(first)) {
                const typename identifier_type::value_type next_index = first.read_index();
                first.write_index(free_next);
                unset_identifier_invalid(first);
                
                free_next = next_index;
                --free_count;
                return identifier_type{first};
            } else tasy_unlikely {
                tasy::debugbreak_fail_message(
                    "fatal error: free identifier pointed by `free_next`, in call to allocate<Identifier>(), "
                    "is a valid identifier instead of a freed one."
                );
                // return identifier_type{};
            }
        }
    }
    template <typename Identifier>
    inline void identifier_allocator<Identifier>::free(const identifier_type id) {
        const typename identifier_type::value_type index = id.read_index();
        identifier_type &first = identifiers.at(index);
        if (is_identifier_invalid(first)) tasy_unlikely {
            tasy::debugbreak_fail_message(
                "error: called free<Identifier>() on a identifier that has already been freed."
            );
        } else if (first.raw() != id.raw()) tasy_unlikely {
            tasy::debugbreak_fail_message(
                "error: mismatch, in call to free<Identifier>(), on the argument `id` with the stored value."
            );
        }

        first.write_index(free_next);
        set_identifier_invalid(first);
        free_next = std::size_t{index};
        ++free_count;
    }
}

#endif
