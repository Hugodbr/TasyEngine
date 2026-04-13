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

    bool any_sparse_set::contains(const any_sparse_set::key_t key) const {
        return key < indices.size() && indices[key] != UNUSED;
    }
}
//TODO