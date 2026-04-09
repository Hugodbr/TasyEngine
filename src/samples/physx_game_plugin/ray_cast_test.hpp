#include <hamilton/tasy_spatial.hpp>

namespace ray_cast_test 
{
    tasy::entity ogre_ent;

    void init_raycast_test(tasy::engine* engine)
    {
        engine->create_physical_world();

        //This is a box that falls
        ogre_ent = engine->create_entity_with_transform();
        tasy::rigidbody_dynamic rbd;
        engine->add_component<tasy::rigidbody_dynamic>(ogre_ent, rbd);
        tasy::collider_box cb;
        cb.half_extends = { 0.5f, 0.5f, 0.5f };
        engine->add_component<tasy::collider_box>(ogre_ent, cb);

        auto pos = engine->find_component_ok<tasy::position>(tasy::ecs::POSITION_CMP_ID, ogre_ent);
        pos.value().get().pos.y() = 20.0f;
        pos.value().get().pos.x() = 1.0f;

        //This is a static sphere
        tasy::entity ent2 = engine->create_entity_with_transform();
        tasy::rigidbody_static rbs;
        engine->add_component<tasy::rigidbody_static>(ent2, rbs);

        tasy::collider_sphere cb3;
        cb3.radius = 5.0f;
        engine->add_component<tasy::collider_sphere>(ent2, cb3);
    }

    void fixed_update_raycast_test(tasy::engine* engine)
    {
        auto pos = engine->find_component_ok<tasy::position>(tasy::ecs::POSITION_CMP_ID, ogre_ent);
        std::cout << "y= " << pos.value().get().pos.y() << std::endl;

        auto vel = engine->find_component_ok<tasy::velocity>(tasy::ecs::VELOCITY_CMP_ID, ogre_ent);
        std::cout << "Vy= " << vel.value().get().linear.y() << std::endl;

        auto& p = pos.value().get().pos;

        // RAYCAST (hacia abajo)
        tasy::entity hitEntity;
        float hitDistance = 0.0f;
        tasy::vec3<float> origin = p;
        tasy::vec3<float> dir = { 0.0f, -1.0f, 0.0f };

        bool hit = engine->check_raycast(origin, dir, 100.0f, hitEntity, hitDistance);

        if (hit) 
        {
            //std::cout << "[RAYCAST] Hit entity: " << hitEntity << " distance: " << hitDistance << std::endl;
        }

        // BOX OVERLAP
        std::vector<tasy::entity> overlaps;

        tasy::vec3<float> halfSide = {5.0f, 5.0f, 5.0f};

        bool overlap = engine->check_box_overlap(p, halfSide, overlaps);

        if (overlap) {
            //std::cout << "[/*OVERLAP*/] Entities inside:\n";

            for (auto e : overlaps) {

                // Con esto no te detectas a ti mismo
                if (e == ogre_ent) continue;

                std::cout << " Entity: " << e << std::endl;
            }
        }
    }

}