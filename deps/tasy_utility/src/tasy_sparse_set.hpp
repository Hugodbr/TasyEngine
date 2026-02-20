#ifndef TASY_SPARSE_SET_HPP
#define TASY_SPARSE_SET_HPP

#include <cstddef>
#include <initializer_list>
#include <iterator>
#include <tuple>
#include <type_traits>
#include <utility>
#include <vector>
#include <stdexcept>

namespace tasy {

// NOTE:
// This implementation is adapted to use `std::vector<T>` as the dense storage.

template <typename T>
struct tasy_sparse_set {
    using index_t = std::size_t;
    using key_t = std::size_t;
    using value_type = T;

protected:
    static constexpr key_t UNUSED = key_t(~0ull);

    // Dense storage.
    std::vector<T> data{};

    // INDEX ARRAY: sparse index -> dense index
    std::vector<index_t> indices{};

    // BACKLINK ARRAY: dense index -> sparse key
    std::vector<key_t> keys{};

    // Extend capacity so that `indices` can address [0, totalCapacity).
    // (Does not depend on T.)
    void extendToFit(key_t totalCapacity);

public:
    // Gives a constant reference to the BACKLINK array.
    const std::vector<key_t>& get_dense_to_index_vector() const { return keys; }

    // Gives a constant reference to the INDEX array.
    const std::vector<index_t>& get_index_to_dense_vector() const { return indices; }

    tasy_sparse_set() = default;
    tasy_sparse_set(std::initializer_list<std::pair<key_t, T>> init_list);

    // ITERATION -------------------------------------------------------------
    struct view {
        tasy_sparse_set& set;
        using iterator = typename std::vector<T>::iterator;
        using const_iterator = typename std::vector<T>::const_iterator;

        iterator begin();
        iterator end();

        const_iterator begin() const;
        const_iterator end() const;
    };

    struct const_view {
        const tasy_sparse_set& set;
        using iterator = typename std::vector<T>::const_iterator;

        iterator begin() const;
        iterator end() const;
    };

    view iter() { return view{*this}; }
    const_view iter() const { return const_view{*this}; }

    // CAPACITY --------------------------------------------------------------
    bool empty() const { return data.empty(); }
    std::size_t size() const { return data.size(); }

    // MODIFIERS -------------------------------------------------------------
    void clear();

    std::pair<typename view::iterator, bool> insert(key_t key, T&& value);
    std::pair<typename view::iterator, bool> insert(key_t key, const T& value);

    std::pair<typename view::iterator, bool> insert_or_assign(key_t key, T&& value);
    std::pair<typename view::iterator, bool> insert_or_assign(key_t key, const T& value);

    template <class... Args>
    std::pair<typename view::iterator, bool> emplace(key_t key, Args&&... args);

    bool erase(key_t key);
    T extract(key_t key);

    // ELEMENT ACCESS --------------------------------------------------------
    T& at(key_t key);
    const T& at(key_t key) const;

    // Inserts default element if missing.
    T& operator[](key_t key);

    // LOOKUP ----------------------------------------------------------------
    int count(key_t key) const;
    typename view::iterator find(key_t key);
    key_t getKey(typename view::iterator it);
    bool contains(key_t key) const;
};

// Backwards compatibility with the old name.
template <typename T>
using sparse_set = tasy_sparse_set<T>;

// ------------------------ view impl ---------------------------------------

template <typename T>
inline typename tasy_sparse_set<T>::view::iterator tasy_sparse_set<T>::view::begin() {
    return set.data.begin();
}

template <typename T>
inline typename tasy_sparse_set<T>::view::iterator tasy_sparse_set<T>::view::end() {
    return set.data.end();
}

template <typename T>
inline typename tasy_sparse_set<T>::view::const_iterator tasy_sparse_set<T>::view::begin() const {
    return set.data.begin();
}

template <typename T>
inline typename tasy_sparse_set<T>::view::const_iterator tasy_sparse_set<T>::view::end() const {
    return set.data.end();
}

template <typename T>
inline typename tasy_sparse_set<T>::const_view::iterator tasy_sparse_set<T>::const_view::begin() const {
    return set.data.begin();
}

template <typename T>
inline typename tasy_sparse_set<T>::const_view::iterator tasy_sparse_set<T>::const_view::end() const {
    return set.data.end();
}

// --------------------- tasy_sparse_set impl -------------------------------

template <typename T>
inline void tasy_sparse_set<T>::clear() {
    data.clear();
    indices.clear();
    keys.clear();
}

template <typename T>
inline std::pair<typename tasy_sparse_set<T>::view::iterator, bool>
tasy_sparse_set<T>::insert(const key_t key, T&& value) {
    if (key >= indices.size()) {
        extendToFit(key + 1);
    } else if (indices[key] != UNUSED) {
        return {std::next(data.begin(), static_cast<std::ptrdiff_t>(indices[key])), false};
    }

    indices[key] = data.size();
    keys.push_back(key);
    data.push_back(std::move(value));
    return {std::next(data.begin(), static_cast<std::ptrdiff_t>(indices[key])), true};
}

template <typename T>
inline std::pair<typename tasy_sparse_set<T>::view::iterator, bool>
tasy_sparse_set<T>::insert(const key_t key, const T& value) {
    return insert(key, T{value});
}

template <typename T>
inline std::pair<typename tasy_sparse_set<T>::view::iterator, bool>
tasy_sparse_set<T>::insert_or_assign(const key_t key, T&& value) {
    if (key >= indices.size()) {
        extendToFit(key + 1);
    } else if (indices[key] != UNUSED) {
        data.at(indices[key]) = std::forward<T>(value);
        return {std::next(data.begin(), static_cast<std::ptrdiff_t>(indices[key])), false};
    }

    indices[key] = data.size();
    keys.push_back(key);
    data.push_back(std::move(value));
    return {std::next(data.begin(), static_cast<std::ptrdiff_t>(indices[key])), true};
}

template <typename T>
inline std::pair<typename tasy_sparse_set<T>::view::iterator, bool>
tasy_sparse_set<T>::insert_or_assign(const key_t key, const T& value) {
    return insert_or_assign(key, T{value});
}

template <typename T>
template <class... Args>
inline std::pair<typename tasy_sparse_set<T>::view::iterator, bool>
tasy_sparse_set<T>::emplace(const key_t key, Args&&... args) {
    if (key >= indices.size()) {
        extendToFit(key + 1);
    } else if (indices[key] != UNUSED) {
        return {std::next(data.begin(), static_cast<std::ptrdiff_t>(indices[key])), false};
    }

    indices[key] = data.size();
    keys.push_back(key);
    data.emplace_back(std::forward<Args>(args)...);
    return {std::next(data.begin(), static_cast<std::ptrdiff_t>(indices[key])), true};
}

template <typename T>
inline bool tasy_sparse_set<T>::erase(const key_t key) {
    if (key >= indices.size() || indices[key] == UNUSED) return false;

    const index_t dense = indices[key];
    const index_t last = data.size() - 1;

    if (dense != last) {
        // Move last element into the erased slot.
        data[dense] = std::move(data[last]);
        const key_t moved_key = keys[last];
        keys[dense] = moved_key;
        indices[moved_key] = dense;
    }

    data.pop_back();
    keys.pop_back();
    indices[key] = UNUSED;
    return true;
}

template <typename T>
inline T tasy_sparse_set<T>::extract(const key_t key) {
    if (key >= indices.size() || indices[key] == UNUSED) {
        throw std::out_of_range("tasy_sparse_set::extract: key not present");
    }

    T extracted = std::move(data[indices[key]]);
    (void)erase(key);
    return extracted;
}

template <typename T>
inline T& tasy_sparse_set<T>::at(const key_t key) {
    if (key >= indices.size() || indices[key] == UNUSED) {
        throw std::out_of_range("tasy_sparse_set::at: key not present");
    }
    return data.at(indices[key]);
}

template <typename T>
inline const T& tasy_sparse_set<T>::at(const key_t key) const {
    if (key >= indices.size() || indices[key] == UNUSED) {
        throw std::out_of_range("tasy_sparse_set::at: key not present");
    }
    return data.at(indices[key]);
}

template <typename T>
inline T& tasy_sparse_set<T>::operator[](const key_t key) {
    if (key >= indices.size() || indices[key] == UNUSED) {
        const auto [it, inserted] = insert(key, T{});
        (void)inserted;
        return *it;
    }
    return data[indices[key]];
}

template <typename T>
inline int tasy_sparse_set<T>::count(const key_t key) const {
    if (key >= indices.size()) return 0;
    return indices[key] == UNUSED ? 0 : 1;
}

template <typename T>
inline typename tasy_sparse_set<T>::view::iterator tasy_sparse_set<T>::find(const key_t key) {
    if (key >= indices.size() || indices[key] == UNUSED) return data.end();
    return std::next(data.begin(), static_cast<std::ptrdiff_t>(indices[key]));
}

template <typename T>
inline typename tasy_sparse_set<T>::key_t
tasy_sparse_set<T>::getKey(typename view::iterator it) {
    if (it < data.begin() || it >= data.end()) {
        throw std::out_of_range("tasy_sparse_set::getKey: iterator out of range");
    }
    return keys[static_cast<std::size_t>(std::distance(data.begin(), it))];
}

template <typename T>
inline bool tasy_sparse_set<T>::contains(const key_t key) const {
    if (key >= indices.size()) return false;
    return indices[key] != UNUSED;
}

template <typename T>
inline void tasy_sparse_set<T>::extendToFit(const key_t new_size) {
    if (new_size <= indices.size()) return;
    indices.resize(new_size, UNUSED);
}

template <typename T>
inline tasy_sparse_set<T>::tasy_sparse_set(
    std::initializer_list<std::pair<key_t, T>> init_list
) {
    data.reserve(init_list.size());
    for (const auto& value : init_list) {
        insert(value.first, value.second);
    }
}

} // namespace tasy

#endif
