#ifndef TASY_IDENTIFIER_ALLOCATOR_HPP
#define TASY_IDENTIFIER_ALLOCATOR_HPP

#include <vector>
#include <limits>
#include <cassert>
#include <cstdlib>

#include "tasy_type_list.hpp"
#include "tasy_error.hpp"

/**-------------------------------------------------------------------------------------------------------------------------------------------------
 * This class allows to manage valid identifiers of <Identifier> type
 * If you are using unique identifiers consider using this class to simplify your job.
 * Will give optimized identifiers (continuous and compact) as long as is possible. And when one is free will try to reutilize it before creating other new unused identifiers
 * -------------------------------------------------------------------------------------------------------------------------------------------------
 * How to use.
    * identifier_allocator<identifier_type> id_allocator;
    * int id1 = id_allocator.allocate(). //Get a new valid identifier
    * id_allocator.deallocate(id1). //Free the identifier when is no longer useful
 * -------------------------------------------------------------------------------------------------------------------------------------------------
*/

namespace tasy {
    //open this file to read through explanation
    template <typename Identifier>
    struct identifier_allocator {
        using identifier_type = Identifier;
        std::vector<identifier_type> identifiers{};
        std::size_t free_count{0ul};
        std::size_t free_next{(std::numeric_limits<std::size_t>::max)()};
        
        identifier_allocator() 
            : free_next(-1+tasy::type_list_back_t<typename identifier_type::traits_list>::mask_index_type::value)
        {
        }

        /**
         * Returns a new valid identifier of the <Identifier> type.
         * Cannot return the same identifier twice while the first one has not been freed with a call to tasy::identifier_allocator::free() function.
         * 
         * Will throw if all possible identifiers are already in use  
         */
        identifier_type allocate();
        /**
         * Marks as unused an identifier previously returned by tasy::identifier_allocator::allocate()
         * After a call to this function allocate will be able to return that id again.
         *
         * Will throw if id is not in use
         */
        void deallocate(const identifier_type id);
    };
    
    template <typename Identifier>
    inline identifier_allocator<Identifier>::identifier_type identifier_allocator<Identifier>::allocate() {
        static_assert(
            !tasy::type_list_empty_v<typename identifier_type::traits_list>,
            "static error: identifier type must have at least one trait"
        );
        static constexpr typename identifier_type::value_type max_index{
            tasy::type_list_back_t<typename identifier_type::traits_list>::mask_index_type::value
        };
        if (free_count == 0) {
            const std::size_t first_raw = identifiers.size();
            tasy::debugbreak_fail_unless(
                first_raw <= static_cast<std::size_t>(max_index),
                "fatal error: all possible identifiers of this type are already in use, cannot allocate more."
            );

            const identifier_type first{static_cast<identifier_type::value_type>(first_raw)};
            identifiers.push_back(first);
            return first;
        } else {
            identifier_type &first = identifiers.at(free_next);
            if (is_identifier_invalid(first)) {
                const typename identifier_type::value_type next_index = first.read_index();
                tasy::debugbreak_fail_unless(
                    free_next <= static_cast<std::size_t>(max_index),
                    "fatal error: free identifier pointed by `free_next`, in call to allocate<Identifier>(), has an index that exceeds the maximum allowed for this identifier type."
                );
                
                first.write_index(static_cast<typename identifier_type::value_type>(free_next));
                unset_identifier_invalid(first);
                
                free_next = next_index;
                --free_count;
                return identifier_type{first};
            } else tasy_unlikely {
                tasy::debugbreak_fail_message(
                    "fatal error: free identifier pointed by `free_next`, in call to allocate<Identifier>(), "
                    "is a valid identifier instead of a freed one."
                );
                //return identifier_type{};
            }
        }
    }
    template <typename Identifier>
    inline void identifier_allocator<Identifier>::deallocate(const identifier_type id) {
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

        static_assert(
            !tasy::type_list_empty_v<typename identifier_type::traits_list>,
            "static error: identifier type must have at least one trait"
        );
        static constexpr typename identifier_type::value_type max_index{
            tasy::type_list_back_t<typename identifier_type::traits_list>::mask_index_type::value
        };
        tasy::debugbreak_fail_unless(
            free_next <= static_cast<std::size_t>(max_index),
            "fatal error: free identifier pointed by `free_next`, in call to free<Identifier>(), has an index that exceeds the maximum allowed for this identifier type."
        );

        first.write_index(static_cast<typename identifier_type::value_type>(free_next));
        set_identifier_invalid(first);
        free_next = std::size_t{index};
        ++free_count;
    }
}

#endif
