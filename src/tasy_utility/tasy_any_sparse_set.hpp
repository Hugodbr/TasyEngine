#ifndef TASY_ANY_SPARSE_SET_HPP
#define TASY_ANY_SPARSE_SET_HPP

#include <cstdlib>
//#include <memory>
#include <iterator>
#include <vector>
#include <utility>
#include <tuple>
#include <type_traits>
#include <initializer_list>
#include <limits>
#include "tasy_any_vector.hpp"
#include "tasy_export.hpp"

namespace tasy {
struct any_sparse_set{
    using index_t = size_t;
    using key_t = size_t;
    inline static constexpr key_t UNUSED = key_t{
        std::numeric_limits<key_t>::max()
    };
protected:
    any_vector data{};
    /**
     * INDEX ARRAY
     * Array que pasa de posición en el array disperso a posiición en el array denso
     * Its values are set to unused if void
     */
    std::vector<index_t> indices{};
    /**
     * BACKLINK ARRAY
     * Array que pasa de posición en el array denso a ID/posición en el array disperso
     * Its values can contain trash memory. The last element with valid data is (data.used_size-1)
     */
    std::vector<key_t> keys{};
    /**
     * Extend the capacity of this structure to hold totalCapacity elements
     * Asserts that newTotalCapacity is greater than data.allocation_size
     */
    TASY_MODULE_API void extend_to_fit(key_t totalCapacity);
public:
    const any_vector &get_values() const {
        return data;
    }
    any_vector &get_values() {
        return data;
    }
    /**
     * gives you a constant reference to the BACKLINK array
     * In most cases you should NOT be calling this function. And instead should be using iter, find or get_key
     */
    const std::vector<key_t>& get_dense_to_index_vector() const{
        return keys;
    };
    /**
     * gives you a constant reference to the INDEX array
     * In most cases you should NOT be calling this function. And instead should be using iter, find or get_key
     */
    const std::vector<index_t>& get_index_to_dense_vector() const{
        return indices;
    };
    
    any_sparse_set() = default;
    /**
     * Creates an sparse intialized with a list of key,value pairs.
     * For example if this sparse_set stored letters:
     * {
     *  {0, 'a'},
     *  {3, 'l'},
     *  {22,'n'}
     * }
     */
    template <typename T>
    any_sparse_set(std::initializer_list<std::pair<key_t, T>> init_list);

    //ITERATORS---------------------------------------------------------------
    /**
     * There is no need to use this manually, 
     * If you are reading this you should probably use any_sparse_set::iter<T> right below this view struct
     */
    template <typename T>
    struct view {
        using sparse_set_ref = std::conditional_t<
            std::is_const_v<T>,
            const any_sparse_set&,
            any_sparse_set&
        >;
        sparse_set_ref set;
        using iterator = T *;
        using const_iterator = const T *;
        
        iterator begin();
        iterator end();

        const_iterator begin() const;
        const_iterator end() const;
    };
    /**
     * Returns a view, with begin and end functions. this way this can be used in for loops to iterate over all elements in the sparse_set
     * for(auto element : any_sparse_set::iter<element_type>()){}
    */
    template<typename T>
    view<T> iter();
    /**
     * Returns a view, with begin and end functions. this way this can be used in for loops to iterate over all elements in the sparse_set
     * for(const auto element : any_sparse_set::iter<element_type>()){}
    */
    template<typename T>
    view<const T> iter() const;
    //CAPACITY---------------------------------------------------------------
    /**
     * Returns true if the number of elements in this container equals zero
     */
    bool empty() const { return data.size() == 0;}
    /**
     * Returns number of existing elements in this container
     */
    size_t size() const { return data.size(); }
    /**
     * Returns total number of elements that this container could hold
     */
    //size_t max_size(){data.}

    template <typename T>
    void destroy();
    TASY_MODULE_API void destroy_unchecked();

    //MODIFIERS---------------------------------------------------
    /**
     * Erase all elements from the container
     * After this call, size() returns zero.
     **/
    template<typename T>
    void clear();
    /**
     * Insert element if its not already contained, otherwise or if the key is not valid this function will throw
     * Returns an iterator to the inserted element.
     * // FIXME: stronger insert guarantees
    **/
    template<typename T>
    typename view<T>::iterator insert(const any_sparse_set::key_t key, T&& value);
    /**
     * Insert element if its not already contained, otherwise or if the key is not valid this function will throw
     * Returns an iterator to the inserted element.
     * // FIXME: stronger insert guarantees
    **/
    template<typename T>
    typename view<T>::iterator insert(const any_sparse_set::key_t key, const T& value);
    /**
     * Insert element if its not already contained, otherwise the second element of the pair will return false
     * Returns a pair with an iterator to the inserted element (or the element that prevented insertion) and true if and only if the insertion took place.
     * // FIXME: stronger insert guarantees
    **/
    template<typename T>
    std::pair<typename view<T>::iterator, bool> insert_ok(const any_sparse_set::key_t key, T&& value);
    /**
     * Insert element if its not already contained, otherwise the second element of the pair will return false
     * Returns a pair with an iterator to the inserted element (or the element that prevented insertion) and true if and only if the insertion took place.
     * // FIXME: stronger insert guarantees
    **/
    template<typename T>
    std::pair<typename view<T>::iterator, bool> insert_ok(const any_sparse_set::key_t key, const T& value);
    /**
     * If there was already an element at position key assigns value to that element
     * Otherwise inserts the element as if by insert
     * Returns true if the insertion took place and false if the assignment took place. The iterator component is pointing at the element that was inserted or updated.
     */
    template<typename T>
    std::pair<typename view<T>::iterator,bool> insert_or_assign(const any_sparse_set::key_t key, T&& value);
    /**
     * If there was already an element at position key assigns value to that element
     * Otherwise inserts the element as if by insert
     * Returns true if the insertion took place and false if the assignment took place. The iterator component is pointing at the element that was inserted or updated.
     */
    template<typename T>
    std::pair<typename view<T>::iterator,bool> insert_or_assign(const any_sparse_set::key_t, const T &value);

    /**
     * Inserts a new element into the container constructed in place with the given args only if there is no element with the key in the container. 
     * The constructor of the element is called with the arguments given in args
     * Returns a pair consisting of an iterator to the inserted element (or to the element that prevented the insertion) and a bool value set to true if and only if the insertion took place.
     */
    template<class T, class... Args>
    std::pair<typename view<T>::iterator,bool>  emplace(const any_sparse_set::key_t key, Args&&... args);

    /**
     * Remove element with index key from container. This does not call its destructor.
     * This will throw if it was not possible to erase an element at that key
     */
    template <class T>
    void erase(const any_sparse_set::key_t key);
    /**
     * Remove element with index key from container. This does not call its destructor.
     * Returns true if the element was erased, false if there was not an element to erase with that key
     */
    template <class T>
    bool erase_ok(const any_sparse_set::key_t key);

    TASY_MODULE_API void erase_raw(const any_sparse_set::key_t key, const std::size_t size);
    TASY_MODULE_API bool erase_raw_ok(const any_sparse_set::key_t key, const std::size_t size);

    /**
     * Exchanges the contents of the container with those of other. Does not invoke any move, copy, or swap operations on individual elements.
     */
    /*
    template <class T>
    void swap(sparse_set& other);
    */
    /**
     * Eliminates from the container element in position key and returns it
     * This will throw if no such element exists
     */
    template <class T>
    T extract(const any_sparse_set::key_t key);

    // Does it make sense to merge two sparseSets?
    //void merge(sparse_set& other);

    /** 
     * Returns a reference to the value of the element with specified key. 
     * If no such element exists, an exception is thrown.
    */
    template <class T>
    T& at(const any_sparse_set::key_t key);
    /** 
     * Returns a reference to the value of the element with specified key. 
     * If no such element exists, an exception of is thrown.
    */
    template <class T>
    const T& at(const any_sparse_set::key_t key) const;

    /**
     * Returns a reference to the value stored in index key, performing an insertion if such key does not already exist
       Sintaxis necesaria: set.operator[]<int>(2)
     */
    template <typename T>
    T& operator[](const any_sparse_set::key_t key);

    /**X
     * Returns the number of elements with key that compares equal to the specified argument key, which is either ​0​ or 1 since this container does not allow duplicates.
     */
    template <typename T>
    int count(const any_sparse_set::key_t key);

    /**
     * Finds an element with index equal to key and returns its iterator
     * If the element in that key does not exist or the index is greater than the number of elements this function will throw
     */
    template <typename T>
    typename any_sparse_set::view<T>::iterator find(const key_t key);
    /**
     * Finds an element with index equal to key and returns its iterator
     * If the element in that key does not exist or the index is greater than the number of elements this function returns sparse_set.end()
     */
    template <typename T>
    typename any_sparse_set::view<T>::iterator find_ok(const key_t key);
    /**
     * Finds an element with index equal to key and returns its iterator
     * If the element in that key does not exist or the index is greater than the number of elements this function will throw
     */
    template <typename T>
    typename any_sparse_set::view<T>::const_iterator find(const key_t key) const;
    /**
     * Finds an element with index equal to key and returns its iterator
     * If the element in that key does not exist or the index is greater than the number of elements this function returns sparse_set.end()
     */
    template <typename T>
    typename any_sparse_set::view<T>::const_iterator find_ok(const key_t key) const;

    /**
     * returns key of given iterator
     */
    template <typename T>
    key_t get_key(typename any_sparse_set::view<T>::iterator);

    /**
     * Returns true if an element with the given key exists in the container
     */
    TASY_MODULE_API bool contains(const key_t key) const;
};

template <typename T>
typename any_sparse_set::view<T>::iterator any_sparse_set::view<T>::begin() {
    return set.data.template iter<T>().begin();
}
template <typename T>
typename any_sparse_set::view<T>::iterator any_sparse_set::view<T>::end() {
    return set.data.template iter<T>().end();
}

template <typename T>
typename any_sparse_set::view<T>::const_iterator any_sparse_set::view<T>::begin() const {
    return set.data.template iter<T>().begin();
}
template <typename T>
typename any_sparse_set::view<T>::const_iterator any_sparse_set::view<T>::end() const {
    return set.data.template iter<T>().end();
}

template <class T>
inline any_sparse_set::view<T> any_sparse_set::iter() {
    return view<T>{*this};
}
template <class T>
inline any_sparse_set::view<const T> any_sparse_set::iter() const {
    return view<const T>{*this};
}

template <typename T>
inline void any_sparse_set::destroy() {
    data.destroy<T>();
    indices.clear();
    keys.clear();
}

// METHOD DECLARATION-----------------------------------------------------------------
template <typename T>
void any_sparse_set::clear(){
    data.clear<T>();
    indices.clear();
    keys.clear();
    data.allocation_size = 0;
    data.used_size = 0;
}


template<typename T>
any_sparse_set::view<T>::iterator any_sparse_set::insert(const any_sparse_set::key_t key, T&& value){
    std::pair<typename any_sparse_set::view<T>::iterator,bool> result = insert_ok(key,std::move(value));
    if(!result.second)tasy_unlikely{
        tasy::debugbreak_fail_message("error: element could not be inserted with this key in call to insert<T>()");
    }
    return result.first;
}
template<typename T>
any_sparse_set::view<T>::iterator any_sparse_set::insert(const any_sparse_set::key_t key, const T& value){
    std::pair<typename any_sparse_set::view<T>::iterator,bool> result = insert_ok(key,T{value});
    if(!result.second)tasy_unlikely{
        tasy::debugbreak_fail_message("error: element could not be inserted with this key in call to insert<T>()");
    }
    return result.first;
}
template<typename T>
std::pair<typename any_sparse_set::view<T>::iterator,bool> any_sparse_set::insert_ok(const any_sparse_set::key_t key, T&& value){
    if(key >= indices.size()){
        extend_to_fit(key+1);
    }
    else if(indices[key]!=UNUSED){
        return std::make_pair(std::next(data.template iter<T>().begin(), indices[key]) ,false);
    }
    indices[key] = data.used_size;
    keys.push_back(key);
    data.push<T>(std::move(value));
    return std::make_pair(std::next(data.template iter<T>().begin(), indices[key]) ,true);
}
template<typename T>
std::pair<typename any_sparse_set::view<T>::iterator,bool> any_sparse_set::insert_ok(const any_sparse_set::key_t key, const T& value){
    if(key >= indices.size()){
        extend_to_fit(key+1);
    }
    else if(indices[key]!=UNUSED){
        return std::make_pair(std::next(data.template iter<T>().begin(), indices[key]) ,false);
    }
    indices[key] = data.used_size;
    keys.push_back(key);
    data.push<T>(value);
    return std::make_pair(std::next(data.template iter<T>().begin(), indices[key]) ,true);
}
template<typename T>
std::pair<typename any_sparse_set::view<T>::iterator,bool> any_sparse_set::insert_or_assign(const any_sparse_set::key_t key, T&& value){
    if(key >= indices.size()){
        extend_to_fit(key+1);
    }
    else if(indices[key]!=UNUSED){
        data.at<T>(indices[key]) = value;
        return std::make_pair(std::next(data.template iter<T>().begin(), indices[key]) ,false);
    }
    indices[key] = data.used_size;
    keys.push_back(key);
    data.push<T>(std::move(value));
    return std::make_pair(std::next(data.template iter<T>().begin(), indices[key]) ,true);
}
template <typename T>
std::pair<typename any_sparse_set::view<T>::iterator,bool> any_sparse_set::insert_or_assign(const any_sparse_set::key_t key, const T &value){
    return insert_or_assign<T>(key, T{value});
}
template<class T, class... Args>
std::pair<typename any_sparse_set::view<T>::iterator,bool> any_sparse_set::emplace(const any_sparse_set::key_t key, Args&&... args){
    if(key >= indices.size()){
        extend_to_fit(key+1);
    }
    else if(indices[key]!=UNUSED){
        return std::make_pair(std::next(data.template iter<T>().begin(), indices[key]) ,false);
    }
    indices[key] = data.used_size;
    keys.push_back(key);
    data.emplace<T>(std::forward<Args>(args)...);
    return std::make_pair(std::next(data.template iter<T>().begin(), indices[key]) ,true);
}
template <class T>
void any_sparse_set::erase(const any_sparse_set::key_t key){
    if(!erase_ok<T>(key)) tasy_unlikely{
        tasy::debugbreak_fail_message("error: there is no valid element to erase with this key in call to erase<T>()");
    }
}
template <class T>
bool any_sparse_set::erase_ok(const any_sparse_set::key_t key){
    if(key >= indices.size() || indices[key]==UNUSED) return false;
    //swap data array
    data.swap_last_pop<T>(indices[key]);
    //swap key array
    keys[indices[key]] = keys[data.used_size];
    //swap indice array
    indices[keys[data.used_size]] = indices[key];

    keys.pop_back();
    //mark erased element as unused
    indices[key] = UNUSED;
    return true;
}
/*
template <class T>
void sparse_set::swap(sparse_set& other){

}
*/
template <class T>
T any_sparse_set::extract(const any_sparse_set::key_t key){
    if(key >= indices.size() || indices[key] == UNUSED) tasy_unlikely{
        tasy::debugbreak_fail_message("error: there is no valid element to return with this key in call to extract<T>()");
    }
    tasy::expect_never(key >= indices.size() || indices[key] == UNUSED);
    //Copy value
    T extracted_elem = data.at<T>(indices[key]);
    const bool erased = erase<T>(key);
    if(!erased) tasy_unlikely {
        tasy::debugbreak_fail_message("error: no element was erased, but an element to be erased was created at the beginning of the function in call to extract<T>()");
    }
    tasy::expect_never(!erased);
    return extracted_elem;
}
template <class T>
T& any_sparse_set::at(const any_sparse_set::key_t key){
    if(key >= indices.size() || indices[key] == UNUSED) tasy_unlikely {
        tasy::debugbreak_fail_message("error: there is no valid element to return with this key in call to at<T>()");
    }
    tasy::expect_never(key >= indices.size() || indices[key] == UNUSED);
    return data.at<T>(indices[key]);

}
template <class T>
const T& any_sparse_set::at(const any_sparse_set::key_t key) const {
    if(key >= indices.size() || indices[key] == UNUSED) tasy_unlikely {
        tasy::debugbreak_fail_message("error: there is no valid element to return with this key in call to at<T>()");
    }
    tasy::expect_never(key >= indices.size() || indices[key] == UNUSED);
    return data.at<T>(indices[key]);
}
template <typename T>
T& any_sparse_set::operator[](const any_sparse_set::key_t key){
    //If the position is greater that the current reserved elements we create a new element at the specified position
    if(key >= indices.size() || indices[key] == UNUSED){
        const auto [it, inserted] = insert_ok<T>(key, T{});
        if(!inserted) tasy_unlikely {
            tasy::debugbreak_fail_message("error: an element was not inserted, but it should have been in call to operator[]<T>()");
        }
        tasy::expect_never(!inserted);
        // a new element was inserted, therefore we can return it
        return *it;
    } else {
        return at<T>(key);
    }
}
template <typename T>
int any_sparse_set::count(const any_sparse_set::key_t key){
    return indices[key]==UNUSED ? 0 : 1;
}

template <typename T>
typename any_sparse_set::view<T>::iterator any_sparse_set::find(const any_sparse_set::key_t key){
    if(key >= indices.size() || indices[key]==UNUSED) tasy_unlikely{
        tasy::debugbreak_fail_message("error: key to non-valid element in call to find<T>()");
    }
    return std::next(data.template iter<T>().begin(), indices[key]);
}
template <typename T>
typename any_sparse_set::view<T>::iterator any_sparse_set::find_ok(const any_sparse_set::key_t key){
    if(key >= indices.size() || indices[key]==UNUSED) return data.template iter<T>().end();
    return std::next(data.template iter<T>().begin(), indices[key]);
}

template <typename T>
inline typename any_sparse_set::view<T>::const_iterator any_sparse_set::find(const key_t key) const {
    if(key >= indices.size() || indices[key]==UNUSED) tasy_unlikely{
        tasy::debugbreak_fail_message("error: key to non-valid element in call to find<T>() const");
    }
    return std::next(data.template iter<T>().begin(), indices[key]);
}
template <typename T>
inline typename any_sparse_set::view<T>::const_iterator any_sparse_set::find_ok(const key_t key) const {
    if(key >= indices.size() || indices[key]==UNUSED) return data.template iter<T>().end();
    return std::next(data.template iter<T>().begin(), indices[key]);
}

template <typename T>
any_sparse_set::key_t any_sparse_set::get_key(typename any_sparse_set::view<T>::iterator it){
    if(it < data.iter<T>().begin() || it >= data.iter<T>().end()){
        tasy::debugbreak_fail_message("error: iterator out of range in call to get_key<T>()");
    }
    tasy::expect_never(it < data.iter<T>().begin() || it >= data.iter<T>().end());
    return keys[std::distance(data.iter<T>().begin(), it)];
}
//template <typename T>


template <typename T>
inline any_sparse_set::any_sparse_set(std::initializer_list<std::pair<key_t, T>> init_list) {
    data.reserve_exact<T>(init_list.size());
    for (const auto &value : init_list) {
        insert<T>(value.first, value.second);
    }
}

}
#endif
