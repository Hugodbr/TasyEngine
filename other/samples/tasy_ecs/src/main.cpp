#include <tasy_world.hpp>
#include <iostream>
#include <chrono>

int main(void) {
    tasy::world world{};

    const auto e0 = world.allocate_entity();
    const auto e1 = world.allocate_entity();

    world.register_entity(e0);
    world.register_entity(e1);

    const auto external_e0 = tasy::make_identifier_from_external<tasy::entity_id>(6);
    const auto external_e1 = tasy::make_identifier_from_external<tasy::entity_id>(5);
    const auto external_e3 = tasy::make_identifier_from_external<tasy::entity_id>(7);

    world.register_entity(external_e0);
    world.register_entity(external_e1);
    world.register_entity(external_e3);


    struct position {
        float x{};
        float y{};
    };
    struct velocity {
        float x{};
        float y{};
    };
    struct damage {
        std::uint16_t amount{};
    };
    const static tasy::component component_position = world.allocate_component();
    const static tasy::component component_velocity = world.allocate_component();
    const static tasy::component component_damage = tasy::make_identifier_from_external<tasy::component_id>(9);
    world.register_component(component_position);
    world.register_component(component_velocity);
    world.register_component(component_damage);
    std::cout << "component position id: " << component_position << "\n";
    std::cout << "component velocity id: " << component_velocity << "\n";
    std::cout << "component damage id: " << component_damage << "\n";


    struct global_points {
        std::uint64_t points{};
    };
    struct global_time {
        using seconds = std::chrono::duration<float, std::chrono::seconds::period>;
        seconds time{};
    };
    const static tasy::resource resource_global_points = world.allocate_resource();
    const static tasy::resource resource_global_time = tasy::make_identifier_from_external<tasy::resource_id>(8);
    world.register_resource(resource_global_points);
    world.register_resource(resource_global_time);
    world.emplace_resource<global_points>(resource_global_points, global_points{1000});
    world.emplace_resource<global_time>(resource_global_time, global_time{global_time::seconds(1.5f)});
    std::cout << "resource global points id: " << resource_global_points << "\n";
    std::cout << "resource global time id: " << resource_global_time << "\n";

    
    world.insert(component_position, e0, position{1.f, 2.f});
    world.insert(component_velocity, e0, velocity{0.5f, 0.5f});
    world.insert(component_position, e1, position{3.f, 4.f});
    world.insert(component_velocity, e1, velocity{1.f, 1.f});
    world.insert(component_position, external_e0, position{5.f, 6.f});
    world.insert(component_velocity, external_e0, velocity{1.5f, 1.5f});
    world.insert(component_position, external_e1, position{7.f, 8.f});
    world.insert(component_velocity, external_e1, velocity{2.f, 2.f});
    world.insert(component_position, external_e3, position{9.f, 10.f});
    world.insert(component_velocity, external_e3, velocity{2.5f, 2.5f});

    world.insert(component_damage, e0, damage{10});
    world.insert(component_damage, e1, damage{20});
    world.insert(component_damage, external_e1, damage{40});

    world.erase<position>(component_position, e1);
    world.erase<position>(component_position, external_e3);
    world.erase_ok<velocity>(component_velocity, e1);
    world.erase_ok<velocity>(component_velocity, e1); // already erased, should return false.

    world.find<position>(component_position, e0);
    world.find<velocity>(component_velocity, e0);
    world.find_ok<position>(component_position, e1);
    world.find_ok<velocity>(component_velocity, e1);
    world.find_ok<position>(component_position, external_e1);

    std::cout << "[VIEW ITER] ==== ==== ==== ====\n";
    auto view = world.iter<const velocity &, const position &>(component_velocity, component_position);
    for (auto [entity, vel, pos] : view) {
        std::cout << "entity: " << entity << "\n";
        std::cout << "\tposition: " << pos.x << ", " << pos.y << "\n";
        std::cout << "\tvelocity: " << vel.x << ", " << vel.y << "\n";
        // std::cout << "\tdamage: " << dam.amount << "\n";
    }
    std::cout << "[VIEW LEADING ITER] ==== ==== ==== ====\n";
    auto view_leading = world.iter_leading<position &, const velocity>(component_position, component_velocity);
    static constexpr std::size_t iterations{2};
    for (std::size_t i{0}; i < iterations; ++i) {
        for (auto [entity, pos, vel] : view_leading) {
            std::cout << "entity: " << entity << "\n";
            std::cout << "\tposition: " << pos.x << ", " << pos.y << "\n";
            std::cout << "\tvelocity: " << vel.x << ", " << vel.y << "\n";
            // std::cout << "\tdamage: " << dam.amount << "\n";
            pos.x += vel.x;
            pos.y += vel.y;

            if (std::hypot(vel.x, vel.y) > 5.0f) {
                world.find_resource<global_points>(resource_global_points).points += 100;
            }
        }
        world.find_resource<global_time>(resource_global_time).time += global_time::seconds(1.0f);
    }
    std::cout << "global points: " << world.find_resource<global_points>(resource_global_points).points << "\n";
    std::cout << "global time: " << world.find_resource<global_time>(resource_global_time).time.count() << "\n";
    
    // TODO: think api for cleaning
    world.storages.at(world.components.get_identifier_registered_expect(component_damage).read_index()).components.clear<damage>();
    world.storages.at(world.components.get_identifier_registered_expect(component_velocity).read_index()).components.clear<velocity>();
    world.storages.at(world.components.get_identifier_registered_expect(component_position).read_index()).components.clear<position>();

    world.unregister_resource(resource_global_time);
    world.unregister_resource(resource_global_points);

    world.unregister_component(component_damage);
    world.unregister_component(component_velocity);
    world.unregister_component(component_position);

    // world.free_component(component_damage);
    world.free_component(component_velocity);
    world.free_component(component_position);


    world.unregister_entity(external_e3);
    world.unregister_entity(external_e1);
    world.unregister_entity(external_e0);

    world.unregister_entity(e1);
    world.unregister_entity(e0);

    world.free_entity(e1);
    world.free_entity(e0);
    return 0;
}