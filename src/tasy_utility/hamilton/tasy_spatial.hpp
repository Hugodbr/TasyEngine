#ifndef TASY_SPATIAL_HPP
#define TASY_SPATIAL_HPP

#include "tasy_quaternion.hpp"
#include "tasy_vec.hpp"

/**
 * Helper functions for the usage of tasy:quaternion and tasy:vec
 */

namespace tasy {
    /**
     * Returns the versor (normlized quaternion) represented by rotation "angle" radians along the "axis".
     */
    template <typename S>
    versor<S> versor_axis_angle(const vec3<S> axis, const S angle);
    /**
     * Returns the quaternion represented by rotation "angle" radians along the "axis".
     */
    template <typename S>
    quaternion<S> quaternion_axis_cos(const vec3<S> axis, const S cos_angle);
    /**
     * 
     */
    template <typename S>
    constexpr vec3<S> versor_rotate(const versor<S> uq, const vec3<S> v);

    /** source: adapted from https://stackoverflow.com/a/11741520
     * Returns the quaternion needed to rotate the vector "from" So that it points the same direction as vector "to"
     */
    template <typename S>
    quaternion<S> quaternion_arc(const vec3<S> to, const vec3<S> from);
    /** source: adapted from https://stackoverflow.com/a/11741520
     * Returns the versor (normalized quaternion) needed to rotate the vector "from" So that it points the same direction as vector "to"
     */
    template <typename S>
    versor<S> versor_arc(const vec3<S> to, const vec3<S> from);

    /**
     * Returns the versor (normalized quaternion) needed to rotate the vector forward, so that it points to the +Z axis
     */
    template <typename S>
    versor<S> versor_look_z(const vec3<S> forward);
    template <typename S>
    versor<S> versor_look_negative_z(const vec3<S> forward);
    /**
     * Returns the versor (normalized quaternion) needed to rotate the vector forward, so that it points to the +Z axis.
     * With the extra condition that upwards will end up being as close as possible to the +Y axis.
     * 
     * This can be used to make objects look towards a point, respecting their normal orientation. For example:
     * Enemies looking towards the player. But handling that they should be standing up.
     */
    template <typename S>
    versor<S> versor_look_negative_z_up(const vec3<S> forward, const vec3<S> upwards);
    /**
     * Returns the quaternion needed to rotate the vector forward, so that it points to the +Z axis.
     * With the extra condition that upwards will end up being as close as possible to the +Y axis.
     * 
     * This can be used to make objects look towards a point, respecting their normal orientation. For example:
     * Enemies looking towards the player. But handling that they should be standing up.
     */
    template <typename S>
    quaternion<S> quaternion_look_z_up(const vec3<S> forward, const vec3<S> upwards);


    template <typename S>
    versor<S> versor_axis_angle(const vec3<S> axis, const S angle) {
        const S half_angle = angle * static_cast<S>(0.5);
        const S s = std::sin(half_angle);
        return versor<S>(
            axis.x() * s,
            axis.y() * s,
            axis.z() * s,
            std::cos(half_angle)
        );
    }

    template <typename S>
    quaternion<S> quaternion_axis_cos(const vec3<S> axis, const S cos_angle) {
        const S sin_angle = std::sqrt(static_cast<S>(1) - cos_angle * cos_angle);
        return quaternion<S>(
            axis.x() * sin_angle,
            axis.y() * sin_angle,
            axis.z() * sin_angle,
            cos_angle + static_cast<S>(1)
        );
    }


    template <typename S>
    inline constexpr vec3<S> versor_rotate(const versor<S> uq, const vec3<S> v) {
        const vec3<S> u = vec3<S>::cross(
            vec3<S>{uq.i, uq.j, uq.k},
            v
        ) + v * uq.r;
        return v + vec3<S>::cross(
            vec3<S>{uq.i, uq.j, uq.k},
            u
        ) * static_cast<S>(2);
    }

    // source: adapted from https://stackoverflow.com/a/11741520
    template <typename S>
    quaternion<S> quaternion_arc(const vec3<S> to, const vec3<S> from) {
        const S k_cos_theta = vec3<S>::dot(from, to);
        const S k = std::sqrt(vec3<S>::dot(from, from) * vec3<S>::dot(to, to));

        const vec3<S> axis = vec3<S>::cross(from, to);
        return quaternion<S>(
            axis.x(),
            axis.y(),
            axis.z(),
            k_cos_theta + k
        );
    }

    template <typename S>
    versor<S> versor_arc(const vec3<S> to, const vec3<S> from) {
        return versor<S>::from(quaternion_arc<S>(to, from));
    }


    template <typename S>
    versor<S> versor_look_z(const vec3<S> forward) {
        // k_cos_theta = forward.z
        const S z_sqr = forward.z() * forward.z();
        const vec3<S> axis_xy = vec3<S>{
            -forward.y(),
            forward.x(),
            static_cast<S>(0)
        };

        const S axis_xy_sqr = axis_xy.x() * axis_xy.x() + axis_xy.y() * axis_xy.y();
        const S k_sqr = axis_xy_sqr + z_sqr;

        // cecs_versor_f32_of_norm(
        //     (cecs_quaternion_f32){
        //         .i = axis.x,         -> -forward.y
        //         .j = axis.y,         -> forward.x
        //         .k = axis.z,         -> 0.0f
        //         .r = k_cos_theta     -> forward.z
        //     },
        //     k                        -> cecs_vec3_f32_length(forward)
        // );

        // const cecs_quaternion_f32 q = {
        //     .i = axis_xy.x,
        //     .j = axis_xy.y,
        //     .k = 0.0f,
        //     .r = forward.z + k
        // };

        // |q|^2 = axis_xy.x^2 + axis_xy.y^2 + (forward.z + k)^2
        // |q|^2 = axis_xy.x^2 + axis_xy.y^2 + forward.z^2 + 2 * forward.z * k + k^2
        const S k = std::sqrt(k_sqr);
        const S norm_rcp = static_cast<S>(1) / std::sqrt(axis_xy_sqr + z_sqr + static_cast<S>(2) * forward.z() * k + k_sqr);
        return versor<S>{
            axis_xy.x() * norm_rcp,
            axis_xy.y() * norm_rcp,
            static_cast<S>(0),
            (forward.z() + k) * norm_rcp
        };
    }
    template <typename S>
    versor<S> versor_look_negative_z(const vec3<S> forward) {
        // k_cos_theta = forward.z
        const vec3<S> backwards = vec3<S>{ -forward.x(),-forward.y(), -forward.z() };
		const S z_sqr = backwards.get<2>() * backwards.get<2>();
        const vec3<S> axis_xy = vec3<S>{
            -backwards.y(),
            backwards.x(),
            static_cast<S>(0)
        };

        const S axis_xy_sqr = axis_xy.get<0>() * axis_xy.get<0>() + axis_xy.get<1>() * axis_xy.get<1>();
        const S k_sqr = axis_xy_sqr + z_sqr;
        const S k = std::sqrt(k_sqr);
        const S norm_rcp = static_cast<S>(1) / std::sqrt(axis_xy_sqr + z_sqr + static_cast<S>(2) * backwards.z() * k + k_sqr);
        return versor<S>{
            axis_xy.x()* norm_rcp,
                axis_xy.y()* norm_rcp,
                static_cast<S>(0),
                (backwards.z() + k)* norm_rcp
        };
    }

    template <typename S>
    versor<S> versor_look_z_up(const vec3<S> forward, const vec3<S> upwards) {
        const vec3<S> front = forward.normalized(); 
        const vec3<S> left = vec3<S>::cross(upwards, front).normalized();
        const vec3<S> up = vec3<S>::cross(front, left);
        
        const S k = std::sqrt(static_cast<S>(1) + left.x() + up.y() + front.z()) * static_cast<S>(0.5);
        const S k4_rcp = static_cast<S>(0.25) / k;
        return versor<S>{
            (up.z() - front.y()) * k4_rcp,
            (front.x() - left.z()) * k4_rcp,
            (left.y() - up.x()) * k4_rcp,
            k
        };
    }
    template <typename S>
    versor<S> versor_look_negative_z_up(const vec3<S> forward, const vec3<S> upwards) {
        const vec3<S> backwards = vec3<S>{-forward.x(),-forward.y(), -forward.z()};
        const vec3<S> front = backwards.normalized();
        const vec3<S> left = vec3<S>::cross(upwards, front).normalized();
        const vec3<S> up = vec3<S>::cross(front, left);

        const S k = std::sqrt(static_cast<S>(1) + left.x() + up.y() + front.z()) * static_cast<S>(0.5);
        const S k4_rcp = static_cast<S>(0.25) / k;
        return versor<S>{
            (up.z() - front.y())* k4_rcp,
                (front.x() - left.z())* k4_rcp,
                (left.y() - up.x())* k4_rcp,
                k
        };
    }

    template <typename S>
    quaternion<S> quaternion_look_z_up(const vec3<S> forward, const vec3<S> upwards) {
        const vec3<S> front = forward.normalized(); 
        const vec3<S> left = vec3<S>::cross(upwards, front).normalized();
        const vec3<S> up = vec3<S>::cross(front, left);
        
        // const float k = sqrtf(1.0f + left.x + up.y + front.z) * 0.5f;
        // const float k4_rcp = 0.25f / k;
        // return (cecs_versor_f32){
        //     .r = k,
        //     .i = (up.z - front.y) * k4_rcp,
        //     .j = (front.x - left.z) * k4_rcp,
        //     .k = (left.y - up.x) * k4_rcp,
        // };

        // *= k / 0.25
        return quaternion<S>{
            (up.z() - front.y()),
            (front.x() - left.z()),
            (left.y() - up.x()),
            (1.0f + left.x() + up.y() + front.z())
        };
    }
}

#endif
