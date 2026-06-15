#ifndef TASY_SPATIAL_HPP
#define TASY_SPATIAL_HPP

#pragma message ( \
    "[tasy] note: tasy_spatial.hpp contains functions for spatial manipulation of directions, points and orientations via vectors and quaternions.\n" \
    "[tasy] warning: some of this operations currently assume LEFT-HANDED coordinate system. Verify the handedness of the function you are using.\n" \
    "[tasy] note: to clarify this issue, we will begin marking the functions in this unit with '_lh' for left-handed and '_rh' for right-handed." \
)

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
    /**
     * Returns the quaternion needed to rotate the vector forward, so that it points to the +Z axis.
     * With the extra condition that upwards will end up being as close as possible to the +Y axis.
     * 
     * This can be used to make objects look towards a point, respecting their normal orientation. For example:
     * Enemies looking towards the player. But handling that they should be standing up.
     */
    template <typename S>
    quaternion<S> quaternion_look_z_up_lh(const vec3<S> forward, const vec3<S> upwards);

    /**
     * Returns a versor (unit quaternion) that rotates an object so that its local
     * forward direction points towards the direction `forward`, assuming the object's
     * canonical forward axis is +Z.
     *
     * The resulting orientation also tries to keep the object's local up direction
     * as aligned as possible with the direction `upwards`, reducing unwanted roll.
     *
     * This is the normalized version of `quaternion_look_z_up()` and is appropriate
     * when the result will be used directly as an orientation or for rotating vectors.
     *
     * @param forward Direction the object should face. It does not need to be normalized.
     *                Must be non-zero.
     * @param upwards Reference up direction used to resolve the roll around `forward`.
     *                It does not need to be normalized. It should not be parallel
     *                (or nearly parallel) to `forward`.
     *
     * @return A versor representing the requested orientation.
     */
    template <typename S>
    versor<S> versor_look_z_up_fast_lh(const vec3<S> forward, const vec3<S> upwards);


    template <typename S>
    versor<S> versor_look_z_up_lh(const vec3<S> forward, const vec3<S> upwards);

    template <typename S>
    quaternion<S> quaternion_look_z_up_rh(const vec3<S> forward, const vec3<S> upwards);
    template <typename S>
    versor<S> versor_look_z_up_rh(const vec3<S> forward, const vec3<S> upwards);

    /**
     * Returns a quaternion representing a rotation of `angle` radians around `axis`.
     *
     * The axis is normalized internally before building the quaternion.
     *
     * @param axis Rotation axis. It does not need to be normalized.
     *             Must be non-zero.
     * @param angle Rotation angle in radians.
     *
     * @return A quaternion representing the axis-angle rotation.
     *
     * @note If `axis` has zero length (or is extremely close to zero), the identity
     *       quaternion is returned.
     *
     * @note The returned quaternion is a unit quaternion in normal cases, since it is
     *       built from a normalized axis and the standard axis-angle formula.
     */
    template <typename S>
    quaternion<S> quaternion_from_axis_angle(vec3<S> axis, const S angle);

    /**
     * Returns a versor (unit quaternion) representing the rotation produced by an
     * angular velocity `w` applied during a time step `dt`.
     *
     * The direction of `w` defines the rotation axis, and its magnitude defines the
     * angular speed in radians per unit of time. The rotation angle is:
     *
     *     angle = |w| * dt
     *
     * This is useful for integrating orientation from angular velocity.
     *
     * @param w Angular velocity vector. Its direction is the rotation axis and its
     *          magnitude is the angular speed in radians per unit of time.
     * @param dt Time step duration.
     *
     * @return A versor representing the incremental rotation over the interval `dt`.
     *
     * @note If `w` has zero length (or is extremely close to zero), the identity
     *       versor is returned.
     */
    template <typename S>
    versor<S> versor_from_angular_velocity(const vec3<S>& w, const S dt);

    /**
     * Returns a quaternion representing the rotation produced by an angular velocity `w`
     * applied during a time step `dt`.
     *
     * The direction of `w` defines the rotation axis, and its magnitude defines the
     * angular speed in radians per unit of time. The rotation angle is:
     *
     *     angle = |w| * dt
     *
     * This is the quaternion version of `versor_from_angular_velocity()`.
     *
     * @param w Angular velocity vector. Its direction is the rotation axis and its
     *          magnitude is the angular speed in radians per unit of time.
     * @param dt Time step duration.
     *
     * @return A quaternion representing the incremental rotation over the interval `dt`.
     *
     * @note If `w` has zero length (or is extremely close to zero), the identity
     *       quaternion is returned.
     *
     * @note In normal cases the result is a unit quaternion, since it is obtained from
     *       a versor.
     */
    template <typename S>
    quaternion<S> quaternion_from_angular_velocity(const vec3<S>& w, const S dt);

    template <typename S>
    constexpr vec3<S> inverse_versor_rotate(const versor<S> uq, const vec3<S> v);


    template <typename S>
    versor<S> versor_axis_angle(vec3<S> axis, const S angle) {
        const S axis_norm_sqr = axis.norm_sqr();
        if (axis_norm_sqr <= static_cast<S>(1e-12))
            return versor<S>::identity;

        axis /= std::sqrt(axis_norm_sqr);

        const S half_angle = angle * static_cast<S>(0.5);
        const S s = std::sin(half_angle);

        return versor<S>{
            axis.x() * s,
            axis.y() * s,
            axis.z() * s,
            std::cos(half_angle)
        };
    }

    template <typename S>
    quaternion<S> quaternion_axis_cos(const vec3<S> axis, const S cos_angle) {
        const S sin_angle = std::sqrt(static_cast<S>(1) - cos_angle * cos_angle);
        return quaternion<S>{
            axis.x() * sin_angle,
            axis.y() * sin_angle,
            axis.z() * sin_angle,
            cos_angle + static_cast<S>(1)
        };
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
        return quaternion<S>{
            axis.x(),
            axis.y(),
            axis.z(),
            k_cos_theta + k
        };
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
    versor<S> versor_look_z_up_fast_lh(const vec3<S> forward, const vec3<S> upwards) {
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
    versor<S> versor_look_z_up_lh(const vec3<S> forward, const vec3<S> upwards) {
        constexpr S zero = static_cast<S>(0);
        constexpr S one = static_cast<S>(1);
        //constexpr S half = static_cast<S>(0.5);
        constexpr S qtr = static_cast<S>(0.25);

        vec3<S> front = forward.normalized();

        vec3<S> left = vec3<S>::cross(upwards, front);

        if (left.norm_sqr() <= std::numeric_limits<S>::epsilon()) {
            // forward and upwards are parallel/degenerate.
            // Pick any vector not parallel to front.
            vec3<S> fallback =
                std::abs(front.y()) < static_cast<S>(0.9)
                ? vec3<S>{zero, one, zero}
            : vec3<S>{ one, zero, zero };

            left = vec3<S>::cross(fallback, front);
        }

        left = left.normalized();

        vec3<S> up = vec3<S>::cross(front, left);
        up = up.normalized();

        quaternion<S> q;

        const S trace = left.x() + up.y() + front.z();

        if (trace > zero) {
            const S s = std::sqrt(one + trace) * static_cast<S>(2);
            q = quaternion<S>{
                (up.z() - front.y()) / s,
                (front.x() - left.z()) / s,
                (left.y() - up.x()) / s,
                s * qtr
            };
        }
        else if (left.x() > up.y() && left.x() > front.z()) {
            const S s = std::sqrt(one + left.x() - up.y() - front.z()) * static_cast<S>(2);
            q = quaternion<S>{
                s * qtr,
                (left.y() + up.x()) / s,
                (left.z() + front.x()) / s,
                (up.z() - front.y()) / s
            };
        }
        else if (up.y() > front.z()) {
            const S s = std::sqrt(one - left.x() + up.y() - front.z()) * static_cast<S>(2);
            q = quaternion<S>{
                (left.y() + up.x()) / s,
                s * qtr,
                (up.z() + front.y()) / s,
                (front.x() - left.z()) / s
            };
        }
        else {
            const S s = std::sqrt(one - left.x() - up.y() + front.z()) * static_cast<S>(2);
            q = quaternion<S>{
                (left.z() + front.x()) / s,
                (up.z() + front.y()) / s,
                s * qtr,
                (left.y() - up.x()) / s
            };
        }

        return versor<S>::from(q);
    }
    template <typename S>
    quaternion<S> quaternion_look_z_up_rh(const vec3<S> forward, const vec3<S> upwards) {
        const vec3<S> front = forward.normalized(); 
        const vec3<S> right = vec3<S>::cross(front, upwards).normalized();
        const vec3<S> up = vec3<S>::cross(right, front);
        
        return quaternion<S>{
            (up.z() - front.y()),
            (front.x() - right.z()),
            (right.y() - up.x()),
            (static_cast<S>(1) + right.x() + up.y() + front.z())
        };
    }
    template <typename S>
    versor<S> versor_look_z_up_rh(const vec3<S> forward, const vec3<S> upwards) {
        const vec3<S> front = forward.normalized(); 
        const vec3<S> right = vec3<S>::cross(front, upwards).normalized();
        const vec3<S> up = vec3<S>::cross(right, front);
        
        const S k = std::sqrt(static_cast<S>(1) + right.x() + up.y() + front.z()) * static_cast<S>(0.5);
        const S k4_rcp = static_cast<S>(0.25) / k;
        if (k >= static_cast<S>(std::numeric_limits<S>::epsilon())) {
            return versor<S>{
                (up.z() - front.y()) * k4_rcp,
                (front.x() - right.z()) * k4_rcp,
                (right.y() - up.x()) * k4_rcp,
                k
            };
        } else if ((right.x() > up.y()) && (right.x() > front.z())) {
            const S t = std::sqrt(static_cast<S>(1) + right.x() - up.y() - front.z()) * static_cast<S>(0.5);
            const S t4_rcp = static_cast<S>(0.25) / t;
            return versor<S>{
                t,
                (right.y() + up.x()) * t4_rcp,
                (right.z() + front.x()) * t4_rcp,
                (up.z() - front.y()) * t4_rcp
            };
        } else if (up.y() > front.z()) {
            const S t = std::sqrt(static_cast<S>(1) - right.x() + up.y() - front.z()) * static_cast<S>(0.5);
            const S t4_rcp = static_cast<S>(0.25) / t;
            return versor<S>{
                (right.y() + up.x()) * t4_rcp,
                t,
                (up.z() + front.y()) * t4_rcp,
                (front.x() - right.z()) * t4_rcp
            };
        } else {
            const S t = std::sqrt(static_cast<S>(1) - right.x() - up.y() + front.z()) * static_cast<S>(0.5);
            const S t4_rcp = static_cast<S>(0.25) / t;
            return versor<S>{
                (right.z() + front.x()) * t4_rcp,
                (up.z() + front.y()) * t4_rcp,
                t,
                (right.y() - up.x()) * t4_rcp
            };
        }
    }

    template <typename S>
    quaternion<S> quaternion_look_z_up_lh(const vec3<S> forward, const vec3<S> upwards) {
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
            (static_cast<S>(1) + left.x() + up.y() + front.z())
        };
    }

    template <typename S>
    quaternion<S> quaternion_from_axis_angle(vec3<S> axis, const S angle)
    {
        const S axis_norm_sqr = axis.norm_sqr();
        if (axis_norm_sqr <= static_cast<S>(1e-12))
            return quaternion<S>::identity;

        axis /= std::sqrt(axis_norm_sqr);

        const S half_angle = angle * static_cast<S>(0.5);
        const S s = std::sin(half_angle);

        return quaternion<S>{
            axis.x()* s,
            axis.y()* s,
            axis.z()* s,
            std::cos(half_angle)
        };
    }

    template <typename S>
    versor<S> versor_from_angular_velocity(const vec3<S>& w, const S dt)
    {
        const S w_norm_sqr = w.norm_sqr();
        if (w_norm_sqr <= static_cast<S>(1e-12))
            return versor<S>::identity;

        const S w_norm = std::sqrt(w_norm_sqr);
        const vec3<S> axis = w / w_norm;
        const S angle = w_norm * dt;

        return versor_axis_angle(axis, angle);
    }

    template <typename S>
    quaternion<S> quaternion_from_angular_velocity(const vec3<S>& w, const S dt)
    {
        return versor_from_angular_velocity(w, dt).into();
    }

    template <typename S>
    constexpr vec3<S> inverse_versor_rotate(const versor<S> uq, const vec3<S> v)
    {
        return versor_rotate(
            versor<S>{-uq.i, -uq.j, -uq.k, uq.r},
            v
        );
    }

    constexpr vec3_f32 FORWARD{ 0.0f, 0.0f, 1.0f };
    constexpr vec3_f32 RIGHT{ 1.0f, 0.0f, 0.0f };
    constexpr vec3_f32 UP{ 0.0f, 1.0f, 0.0f };

    template <typename S>
    vec3<S> forward_world_Z(const versor<S>& orientation)
    {
        return versor_rotate(orientation, FORWARD);
    }

    template <typename S>
    vec3<S> right_world_X(const versor<S>& orientation)
    {
        return versor_rotate(orientation, RIGHT);
    }

    template <typename S>
    vec3<S> up_world_Y(const versor<S>& orientation)
    {
        return versor_rotate(orientation, UP);
    }

    template<typename T>
    inline bool almost_equal(const T& a, const T& b)
    {
        return a == b;
    }

    inline bool almost_equal(float a, float b, float tolerance)
    {
        return std::abs(a - b) <= tolerance;
    }

    inline bool almost_equal(double a, double b, double tolerance)
    {
        return std::abs(a - b) <= tolerance;
    }

    template <typename S>
    inline bool almost_equal(const vec3<S>& a, const vec3<S>& b, S tolerance)
    {
        return std::abs(a.x() - b.x()) <= tolerance &&
            std::abs(a.y() - b.y()) <= tolerance &&
            std::abs(a.z() - b.z()) <= tolerance;
    }

    template <typename S>
    inline bool almost_equal(const quaternion<S>& a, const quaternion<S>& b, S tolerance)
    {
        S d = std::abs(a.i * b.i + a.j * b.j + a.k * b.k + a.r * b.r);
        return (S(1) - d) <= tolerance;
    }
    
    inline quaternion_f32 quaternion_f32_from_axis_angle(tasy::vec3_f32 axis, float angle) {
        return quaternion_from_axis_angle(axis, angle);
    }
    inline quaternion_f32 quaternion_f32_look_z_up_lh(tasy::vec3_f32 forward, tasy::vec3_f32 upwards) {
        return quaternion_look_z_up_lh(forward, upwards);
    }
    inline quaternion_f32 quaternion_f32_look_z_up_rh(tasy::vec3_f32 forward, tasy::vec3_f32 upwards) {
        return quaternion_look_z_up_rh(forward, upwards);
    }
}

#endif
