#include <hamilton/tasy_spatial.hpp>
#include <iostream>

int main(void) {
    constexpr auto from = tasy::vec3_f32{1.0f, 0.0f, 0.0f};
    constexpr auto to = tasy::vec3_f32{0.0f, 1.0f, 0.0f};

    auto q = tasy::versor_arc(to, from);

    constexpr auto u = tasy::vec3_f32{1.0f, 0.0f, 1.0f};
    auto v = tasy::versor_rotate(q, u);

    std::cout << "from: "   << from.x() << ", " << from.y() << ", " << from.z() << std::endl;
    std::cout << "to: "     << to.x() << ", "   << to.y() << ", "   << to.z() << std::endl;
    std::cout << "u: "      << u.x() << ", "    << u.y() << ", "    << u.z() << std::endl;
    std::cout << "v: "      << v.x() << ", "    << v.y() << ", "    << v.z() << std::endl;

    return 0;
}