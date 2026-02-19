#include <tasy_identifier_allocator.hpp>
#include <tasy_identifier.hpp>
// #include <tasy_registrable_identifier.hpp>

#include <cstddef>
#include <vector>
#include <iostream>
#include <algorithm>
// #include <bitset>

using entity_id = tasy::identifier<std::size_t, tasy::identifier_traits>;
using entity = entity_id::value_type;

int main(void) {
    tasy::identifier_allocator<entity_id> entity_allocator{};
    
    const entity single = entity_allocator.allocate().raw();
    std::vector<entity> batch{};
    static constexpr std::size_t batch_size{14};
    batch.reserve(batch_size);

    for (std::size_t i{0}; i < batch_size; ++i) {
        batch.push_back(entity_allocator.allocate().raw());
    }
    const entity last = entity_allocator.allocate().raw();

    std::cout << "Entity (Single): " << single << '\n';
    for (const entity &e : batch) {
        std::cout << "Entity (Batch): " << e << '\n';
    }
    std::cout << "Entity (Last): " << last << '\n';
    
    
    std::cout << "Freeing Entity (Single): " << single << '\n';
    entity_allocator.free(tasy::make_identifier_from_valid<entity_id>(single));
    const auto next_free = std::partition(batch.begin(), batch.end(), [](const entity &e) {
        return ((e & 1ull) == 0ull);
    });
    for (auto it{next_free}; it < batch.end(); ++it) {
        std::cout << "Freeing Entity (Batch): " << *it << '\n';
        entity_allocator.free(tasy::make_identifier_from_valid<entity_id>(*it));
    }
    for (auto it{next_free}; it < batch.end(); ++it) {
        *it = entity_allocator.allocate().raw();
        std::cout << "Entity (Batch): " << *it << '\n';
    }

    const entity first = entity_allocator.allocate().raw();

    std::cout << "Entity (First): " << first << '\n';
    for (const entity &e : batch) {
        std::cout << "Entity (Batch): " << e << '\n';
    }
    std::cout << "Entity (Last): " << last << '\n';
    
    // std::cout << "Id meta bits: " << entity_id::traits::bits_meta_type::value << '\n';
    // std::cout << "Reg meta bits: " << tasy::registrable_identifier_traits<entity>::bits_meta_type::value << '\n';

    // tasy::registrable_identifier<std::size_t> id{};
    // id.set_invalid();
    // id.set_unregistered();
    // std::cout << std::bitset<decltype(id)::traits::value_type_bits::value>{id.raw()};
    return 0;
}