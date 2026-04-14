#include "tasy_any_sparse_set.hpp"

namespace tasy {
    void any_sparse_set::extend_to_fit(any_sparse_set::key_t new_size) {
        if (new_size < indices.size()) {
            tasy::debugbreak_fail_message("error: new size less than current reserved_size in call to extend_to_fit()");
        }
        tasy::expect_never(new_size < indices.size());

        size_t indices_size_anterior = indices.size();

        indices.resize(new_size, UNUSED);
        for (any_sparse_set::key_t i = indices_size_anterior; i < new_size; ++i) {
            indices[i] = UNUSED;
        }
    }

    void any_sparse_set::destroy_unchecked() {
        data.destroy_unchecked();
        indices.clear();
        keys.clear();
    }

    void any_sparse_set::erase_raw(const any_sparse_set::key_t key, const std::size_t size) {
        const auto ok = erase_raw_ok(key, size);
        tasy::debugbreak_fail_unless(ok, "error: element could not be erased with this key in call to erase_raw()"); 
    }
    bool any_sparse_set::erase_raw_ok(const any_sparse_set::key_t key, const std::size_t size) {
        const auto &index_from_key = get_index_to_dense_vector();
        // tasy::debugbreak_fail_unless(key < index_from_key.size(), "error: key out of range in call to erase_raw()");
        if (key >= index_from_key.size()) {
            return false;
        }
        const auto erased_index = index_from_key.at(key);
        // tasy::debugbreak_fail_unless(erased_index != UNUSED, "error: key is not valid in call to erase_raw()");
        if (erased_index == UNUSED) {
            return false;
        }
        tasy::debugbreak_fail_unless(erased_index < this->size(), "fatal error: stored index is out of range in call to erase_raw()");
        
        char *const raw = get_values().data<char>();
        char *const erased = raw + erased_index * size;
        char *const last = raw + (this->size() - 1u) * size;
        if (erased != last) {
            std::memcpy(erased, last, size);
        }
        --data.used_size;
        keys.at(erased_index) = keys.at(data.used_size);
        indices.at(keys.at(data.used_size)) = erased_index;
        indices.at(key) = UNUSED;
        keys.pop_back();
        return true;
    }

    bool any_sparse_set::contains(const any_sparse_set::key_t key) const {
        return key < indices.size() && indices[key] != UNUSED;
    }
}
//TODO