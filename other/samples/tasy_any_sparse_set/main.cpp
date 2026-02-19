#include <tasy_any_sparse_set.hpp>
#include <tuple>
#include <iostream>
#include <string>

int main(){
    tasy::any_sparse_set set{};
    const int a = 5;
    set.insert<int>(2, 10);
    set.insert<int>(5, a);
    set.insert<int>(10, 3);
    set.emplace<int>(0,2);
    set.insert_or_assign<int>(1,10);
    std::string output = "";
    set.operator[]<int>(5) = 5;
    for (int& P : set.iter<int>()) {
        output += std::to_string(P) + ", ";
    }
    tasy::any_sparse_set::view<int>::iterator ss = set.find<int>(5);
    output += std::to_string(set.getKey<int>(ss)) + ", ";
    set.clear<int>();

    std::cout << output << std::endl;

    struct custom {
        int a;
        float b;
    };
    tasy::any_sparse_set set_pair_init{
        std::pair{tasy::any_sparse_set::key_t{0u}, custom{1, 2.0f}},
        {tasy::any_sparse_set::key_t{7u}, custom{3, 4.0f}},
        {tasy::any_sparse_set::key_t{2u}, custom{-1, 3.14f}}
    };
    std::string output_tuple = "";
    for (custom& P : set_pair_init.iter<custom>()) {
        output_tuple += "{" + std::to_string(P.a) + ", " + std::to_string(P.b) + "}, ";
    }
    set_pair_init.clear<custom>();
    std::cout << output_tuple << std::endl;
    // #include <unordered_map>
    // std::unordered_map<size_t, custom> map{
    //     {0u, {1, 2.0f}},
    //     {7u, {3, 4.0f}},
    //     {2u, {-1, 3.14f}}
    // };
}