
#ifndef SPARSE_SET_HPP
#define SPARSE_SET_HPP

#include <cstddef>
#include <initializer_list>
#include <iterator>
#include <tuple>
#include <type_traits>
#include <utility>
#include <vector>
#include <stdexcept>
#include <limits>

namespace tasy {

/**
 * sparse_set<T>
 *
 * Sparse-set container that stores values densely while allowing lookup by an external
 * integer key (`key_t`).
 *
 * Internally it keeps:
 *  - a dense array (`data`) with the actual values, packed in [0, size).
 *  - an index array (`indices`) mapping sparse key -> dense index.
 *  - a backlink array (`keys`) mapping dense index -> sparse key.
 *
 * Invariants (when the key is present):
 *  - indices[key] != UNUSED.
 *  - data[ indices[key] ] is the value for `key`.
 *  - keys[ indices[key] ] == key.
 *
 * Removal is O(1) by swapping the last dense element into the removed slot.
 *
 * NOTE: This implementation uses `std::vector<T>` as dense storage.
 */
template <typename T>
struct sparse_set {
    using index_t = std::size_t;
    using key_t = std::size_t;
    using value_type = T;

protected:
    /**
     * Marker value for `indices[key]` meaning: "key not present".
     * We use an all-ones value which is never a valid dense index.
     */
    static constexpr key_t UNUSED = key_t{
        std::numeric_limits<key_t>::max()
    };

    /**
     * DENSE ARRAY
     * Holds all stored values contiguously (packed) in the range [0, data.size()).
     * The element order is not stable across erases.
     */
    std::vector<T> data{};

    /**
     * INDEX ARRAY
     * Array that maps: sparse key -> dense index.
     * For a missing key, the value is set to UNUSED.
     *
     * If key >= indices.size(), the key is also considered missing.
     */
    std::vector<index_t> indices{};

    /**
     * BACKLINK ARRAY
     * Array that maps: dense index -> sparse key.
     * Its size always matches `data.size()`.
     *
     * For a dense index i:
     *  - keys[i] is the key associated with data[i].
     */
    std::vector<key_t> keys{};

    /**
     * Extend capacity so that `indices` can address the range [0, totalCapacity).
     * Newly created entries are initialized to UNUSED.
     *
     * This does NOT depend on T and does not move/resize the dense data directly.
     */
    void extend_to_fit(key_t totalCapacity);

public:
    /**
     * Gives a constant reference to the BACKLINK array (dense index -> key).
     *
     * In most cases you should NOT be calling this function directly.
     * Prefer iterating (iter), searching (find) or getting the key from an iterator (get_key).
     */
    const std::vector<key_t>& get_dense_to_index_vector() const { return keys; }

    /**
     * Gives a constant reference to the INDEX array (key -> dense index).
     *
     * In most cases you should NOT be calling this function directly.
     * Prefer iterating (iter) and checking membership (contains/count/find).
     */
    const std::vector<index_t>& get_index_to_dense_vector() const { return indices; }

    /**
     * Default constructor. Creates an empty set.
     */
    sparse_set() = default;

    /**
     * Constructs a set from an initializer list of (key, value) pairs.
     * If the list contains duplicate keys, later inserts will behave like `insert`:
     * the first occurrence wins and the others are ignored (no overwrite).
     */
    sparse_set(std::initializer_list<std::pair<key_t, T>> init_list);

    // ITERATION -------------------------------------------------------------

    /**
     * Non-const "view" for iterating over dense values.
     * Iteration order corresponds to the internal dense storage order.
     * This order is not stable across erase operations.
     */
    struct view {
        sparse_set& set;
        using iterator = typename std::vector<T>::iterator;
        using const_iterator = typename std::vector<T>::const_iterator;

        iterator begin();
        iterator end();

        const_iterator begin() const;
        const_iterator end() const;
    };

    /**
     * Const view for iterating over dense values.
     */
    struct const_view {
        const sparse_set& set;
        using iterator = typename std::vector<T>::const_iterator;

        iterator begin() const;
        iterator end() const;
    };

    /**
     * Returns a lightweight iterable view over the dense values.
     */
    view iter() { return view{*this}; }

    /**
     * Returns a lightweight iterable view over the dense values (const).
     */
    const_view iter() const { return const_view{*this}; }

    // CAPACITY --------------------------------------------------------------

    /**
     * Returns true if the set contains no elements.
     */
    bool empty() const { return data.empty(); }

    /**
     * Returns the number of elements in the set.
     */
    std::size_t size() const { return data.size(); }

    // MODIFIERS -------------------------------------------------------------

    /**
     * Removes all elements and clears internal arrays.
     */
    void clear();

    /**
     * Inserts the (key, value) pair if the key is not already contained.
     * If the key exists, returns an iterator to the existing element and `false`.
     *
     * Returns:
     *  - iterator to the element in dense storage.
     *  - bool indicating whether insertion happened.
     */
    std::pair<typename view::iterator, bool> insert(key_t key, T&& value);

    /**
     * Copy-insert overload.
     */
    std::pair<typename view::iterator, bool> insert(key_t key, const T& value);

    /**
     * Insert-or-assign:
     *  - if key is missing: inserts and returns (it, true).
     *  - if key exists: assigns into the existing element and returns (it, false).
     */
    std::pair<typename view::iterator, bool> insert_or_assign(key_t key, T&& value);

    /**
     * Copy insert-or-assign overload.
     */
    std::pair<typename view::iterator, bool> insert_or_assign(key_t key, const T& value);

    /**
     * Constructs a value in-place for `key` if missing.
     * If key already exists, does nothing and returns (iterator_to_existing, false).
     */
    template <class... Args>
    std::pair<typename view::iterator, bool> emplace(key_t key, Args&&... args);

    /**
     * Erases the element with the given key (if present).
     *
     * Returns true if an element was erased, false otherwise.
     *
     * Complexity: O(1)
     * NOTE: may reorder dense storage by swapping the last element.
     */
    bool erase(key_t key);

    /**
     * Extracts and removes the element for `key`.
     *
     * Throws std::out_of_range if the key is not present.
     *
     * Complexity: O(1) (plus move/copy cost of T)
     */
    T extract(key_t key);

    // ELEMENT ACCESS --------------------------------------------------------

    /**
     * Returns a reference to the element for `key`.
     *
     * Throws std::out_of_range if the key is not present.
     */
    T& at(key_t key);

    /**
     * Const overload of at().
     */
    const T& at(key_t key) const;

    /**
     * Like std::unordered_map::operator[]:
     * If `key` is missing, inserts a default-constructed T and returns a reference to it.
     * If present, returns a reference to the existing value.
     */
    T& operator[](key_t key);

    // LOOKUP ----------------------------------------------------------------

    /**
     * Returns 1 if the key is present, 0 otherwise.
     */
    int count(key_t key) const;

    /**
     * Returns an iterator to the element for `key`, or data.end() if missing.
     */
    typename view::iterator find(key_t key);

    /**
     * Returns the key associated with a dense iterator.
     *
     * Throws std::out_of_range if the iterator is not within [data.begin(), data.end()).
     */
    key_t get_key(typename view::iterator it);

    /**
     * Returns true if the key is present.
     */
    bool contains(key_t key) const;
};

// ------------------------ view impl ---------------------------------------

template <typename T>
inline typename sparse_set<T>::view::iterator sparse_set<T>::view::begin() {
    return set.data.begin();
}

template <typename T>
inline typename sparse_set<T>::view::iterator sparse_set<T>::view::end() {
    return set.data.end();
}

template <typename T>
inline typename sparse_set<T>::view::const_iterator sparse_set<T>::view::begin() const {
    return set.data.begin();
}

template <typename T>
inline typename sparse_set<T>::view::const_iterator sparse_set<T>::view::end() const {
    return set.data.end();
}

template <typename T>
inline typename sparse_set<T>::const_view::iterator sparse_set<T>::const_view::begin() const {
    return set.data.begin();
}

template <typename T>
inline typename sparse_set<T>::const_view::iterator sparse_set<T>::const_view::end() const {
    return set.data.end();
}

// --------------------- sparse_set impl ------------------------------------

template <typename T>
inline void sparse_set<T>::clear() {
    data.clear();
    indices.clear();
    keys.clear();
}

template <typename T>
inline std::pair<typename sparse_set<T>::view::iterator, bool>
sparse_set<T>::insert(const key_t key, T&& value) {
    // Ensure the index array can address this key.
    if (key >= indices.size()) {
        extend_to_fit(key + 1);
    } else if (indices[key] != UNUSED) {
        // Already present: return iterator to existing element.
        return {std::next(data.begin(), static_cast<std::ptrdiff_t>(indices[key])), false};
    }

    // Insert into dense storage at the end.
    indices[key] = data.size();
    keys.push_back(key);
    data.push_back(std::move(value));
    return {std::next(data.begin(), static_cast<std::ptrdiff_t>(indices[key])), true};
}

template <typename T>
inline std::pair<typename sparse_set<T>::view::iterator, bool>
sparse_set<T>::insert(const key_t key, const T& value) {
    // Delegate to rvalue overload by copying.
    return insert(key, T{value});
}

template <typename T>
inline std::pair<typename sparse_set<T>::view::iterator, bool>
sparse_set<T>::insert_or_assign(const key_t key, T&& value) {
    if (key >= indices.size()) {
        extend_to_fit(key + 1);
    } else if (indices[key] != UNUSED) {
        // Present: assign into existing dense element.
        data.at(indices[key]) = std::forward<T>(value);
        return {std::next(data.begin(), static_cast<std::ptrdiff_t>(indices[key])), false};
    }

    indices[key] = data.size();
    keys.push_back(key);
    data.push_back(std::move(value));
    return {std::next(data.begin(), static_cast<std::ptrdiff_t>(indices[key])), true};
}

template <typename T>
inline std::pair<typename sparse_set<T>::view::iterator, bool>
sparse_set<T>::insert_or_assign(const key_t key, const T& value) {
    return insert_or_assign(key, T{value});
}

template <typename T>
template <class... Args>
inline std::pair<typename sparse_set<T>::view::iterator, bool>
sparse_set<T>::emplace(const key_t key, Args&&... args) {
    if (key >= indices.size()) {
        extend_to_fit(key + 1);
    } else if (indices[key] != UNUSED) {
        return {std::next(data.begin(), static_cast<std::ptrdiff_t>(indices[key])), false};
    }

    indices[key] = data.size();
    keys.push_back(key);
    data.emplace_back(std::forward<Args>(args)...);
    return {std::next(data.begin(), static_cast<std::ptrdiff_t>(indices[key])), true};
}

template <typename T>
inline bool sparse_set<T>::erase(const key_t key) {
    if (key >= indices.size() || indices[key] == UNUSED) return false;

    const index_t dense = indices[key];
    const index_t last = data.size() - 1;

    if (dense != last) {
        /**
         * Swap-remove:
         * Move last element into the erased slot, then fix backlinks.
         */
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
inline T sparse_set<T>::extract(const key_t key) {
    if (key >= indices.size() || indices[key] == UNUSED) {
        throw std::out_of_range("sparse_set::extract: key not present");
    }

    // Move the value out before erasing.
    T extracted = std::move(data[indices[key]]);
    (void)erase(key);
    return extracted;
}

template <typename T>
inline T& sparse_set<T>::at(const key_t key) {
    if (key >= indices.size() || indices[key] == UNUSED) {
        throw std::out_of_range("sparse_set::at: key not present");
    }
    return data.at(indices[key]);
}

template <typename T>
inline const T& sparse_set<T>::at(const key_t key) const {
    if (key >= indices.size() || indices[key] == UNUSED) {
        throw std::out_of_range("sparse_set::at: key not present");
    }
    return data.at(indices[key]);
}

template <typename T>
inline T& sparse_set<T>::operator[](const key_t key) {
    // Insert a default element if missing.
    if (key >= indices.size() || indices[key] == UNUSED) {
        const auto [it, inserted] = insert(key, T{});
        (void)inserted;
        return *it;
    }
    return data[indices[key]];
}

template <typename T>
inline int sparse_set<T>::count(const key_t key) const {
    if (key >= indices.size()) return 0;
    return indices[key] == UNUSED ? 0 : 1;
}

template <typename T>
inline typename sparse_set<T>::view::iterator sparse_set<T>::find(const key_t key) {
    if (key >= indices.size() || indices[key] == UNUSED) return data.end();
    return std::next(data.begin(), static_cast<std::ptrdiff_t>(indices[key]));
}

template <typename T>
inline typename sparse_set<T>::key_t
sparse_set<T>::get_key(typename view::iterator it) {
    if (it < data.begin() || it >= data.end()) {
        throw std::out_of_range("[tasy_sparse_set] error: iterator out of range in get_key");
    }
    return keys[static_cast<std::size_t>(std::distance(data.begin(), it))];
}

template <typename T>
inline bool sparse_set<T>::contains(const key_t key) const {
    if (key >= indices.size()) return false;
    return indices[key] != UNUSED;
}

template <typename T>
inline void sparse_set<T>::extend_to_fit(const key_t new_size) {
    if (new_size <= indices.size()) return;
    indices.resize(new_size, UNUSED);
}

template <typename T>
inline sparse_set<T>::sparse_set(
    std::initializer_list<std::pair<key_t, T>> init_list
) {
    data.reserve(init_list.size());
    for (const auto& value : init_list) {
        insert(value.first, value.second);
    }
}

} // namespace tasy

#endif