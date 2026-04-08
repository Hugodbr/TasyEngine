#ifndef TASY_QUATERNION_HPP
#define TASY_QUATERNION_HPP

#include <cmath>
#include <iostream>
#include <cassert>


namespace tasy {

    // source: https://github.com/ChichoRD/cecs/blob/dev-graphics/cecs_math/cecs_math/algebra/complex/cecs_quaternion.h
    template <typename S>
    struct quaternion {
        static_assert(std::is_arithmetic_v<S>, "static error: S in quaternion<S> must be an arithmetic type");
        S i;
        S j;
        S k;
        S r;
        
        static const quaternion identity;
        
        /**Returns the queaternion {-i,-j,-k, r}
         * Effectively inversing the rotation this quaternion would apply, only if the quaternion has length==1
         * Otherwise use reciprocal()
        */
        constexpr quaternion conjugate() const;
        /** Returns the sum of all its components squared
         *  i*i + j*j + k*k + r*r
        */
        constexpr S norm_sqr() const;
        /** Returns square root of norm_sqr() function.
         * Effectively getting the module of the quaternion
        */
        S norm() const;
        /** Returns the inverse of this quaternion "q":
         *  q^-1 = q.conjugate / norm_sqr
         * norm_sqr should be equal to the value returned by norm_sqr() in most cases
        */
        constexpr quaternion reciprocal_from(const S norm_sqr) const;
        /** Returns the inverse of this quaternion "q":
         *  q^-1 = q.conjugate / |q|^2
        */
        quaternion reciprocal() const;
        /** Returns the inverse of the quaternion "q":
         *  q^-1 = q.conjugate / norm_sqr
         * norm_sqr should be equal to the value returned by norm_sqr() in most cases
        */
        static constexpr quaternion reciprocal_from(const quaternion &q, const S norm_sqr);
        /** Returns the inverse of the quaternion "q":
         *  q^-1 = q.conjugate / norm_sqr
         * norm_sqr should be equal to the value returned by norm_sqr() in most cases
        */
        static quaternion reciprocal(const quaternion &q);
        /**
         * Return a quaternion with the sum of the components of both quaternions.
         * i = q1.i + q2.i
         * j = q1.j + q2.j
         * k = q1.k + q2.k
         * r = q1.r + q2.r
         */
        constexpr quaternion &operator+=(const quaternion &h);
        /**
         * Return a quaternion with the difference of the components of both quaternions.
         * i = q1.i - q2.i
         * j = q1.j - q2.j
         * k = q1.k - q2.k
         * r = q1.r - q2.r
         */
        constexpr quaternion &operator-=(const quaternion &h);
        /**
         * Return a quaternion with the multiplication of its components by a scalar.
         * i = q1.i * s
         * j = q1.j * s
         * k = q1.k * s
         * r = q1.r * s
         */
        constexpr quaternion &operator*=(const S s);
        /**
         * Return a quaternion with the division of the components by a scalar.
         * i = q1.i /s
         * j = q1.j /s
         * k = q1.k /s
         * r = q1.r /s
         */
        constexpr quaternion &operator/=(const S s);
        /**
         * Return the multiplication of both quaternions, 
         * on doing so the result will be the combination of the rotations of both quaternions
         */
        constexpr quaternion &operator*=(const quaternion &h);
                /**
         * Return a quaternion with the sum of the components of both quaternions.
         * i = q1.i + q2.i
         * j = q1.j + q2.j
         * k = q1.k + q2.k
         * r = q1.r + q2.r
         */
        friend quaternion operator+(quaternion p, const quaternion &q) {
            p += q;
            return p;
        }
                /**
         * Return a quaternion with the difference of the components of both quaternions.
         * i = q1.i - q2.i
         * j = q1.j - q2.j
         * k = q1.k - q2.k
         * r = q1.r - q2.r
         */
        friend quaternion operator-(quaternion p, const quaternion &q) {
            p -= q;
            return p;
        }
                /**
         * Return a quaternion with the multiplication of its components by a scalar.
         * i = q1.i * s
         * j = q1.j * s
         * k = q1.k * s
         * r = q1.r * s
         */
        friend quaternion operator*(quaternion p, const S s) {
            p *= s;
            return p;
        }
                        /**
         * Return a quaternion with the multiplication of its components by a scalar.
         * i = q1.i * s
         * j = q1.j * s
         * k = q1.k * s
         * r = q1.r * s
         */
        friend quaternion operator*(const S s, quaternion p) {
            p *= s;
            return p;
        }
                /**
         * Return a quaternion with the division of the components by a scalar.
         * i = q1.i /s
         * j = q1.j /s
         * k = q1.k /s
         * r = q1.r /s
         */
        friend quaternion operator/(quaternion p, const S s) {
            p /= s;
            return p;
        }
                /**
         * Return a quaternion with the sum of the components of both quaternions.
         * i = q1.i + q2.i
         * j = q1.j + q2.j
         * k = q1.k + q2.k
         * r = q1.r + q2.r
         */
        friend quaternion operator*(quaternion p, const quaternion &q) {
            p *= q;
            return p;
        }

        template <typename S>
        vec<3ull, S> rotate(const vec<3ull, S>& v) const
        {
            const vec<3ull, S> u{ i, j, k };
            const vec<3ull, S> t = static_cast<S>(2) * u.cross(v);
            return v + r * t + u.cross(t);
        }
    };

    /**
     * A versor is a quaternion of module 1.
     * So building a quaternion from a versor will result in its norm()==1
     * 
     * In most cases this class will be used to build a normalized quaternion. That can be done like this:
        * quaternion normalized_quat = versor::from(quat).into();
     */
    template <typename S>
    struct versor {
        static_assert(std::is_arithmetic_v<S>, "static error: S in versor<S> must be an arithmetic type");
        S i;
        S j;
        S k;
        S r;

        static const versor identity;

        /**
         * norm should be equal to q.norm()
         * In most cases you'd want to use function versor::from() instead
         */
        static constexpr versor from_norm(const quaternion<S> &q, const S norm);
        /**
         * Builds a versor from a quaternion
         */
        static versor from(const quaternion<S> &q);
        /**
         * Returns a quaternion from this versor
         */
        constexpr quaternion<S> into() const;

        versor& operator*=(const versor& h);

        friend versor operator*(versor p, const versor& q) {
            p *= q;
            return p;
        }
    };

    using quaternion_f32 = quaternion<float>;
    using quaternion_f64 = quaternion<double>;

    using versor_f32 = versor<float>;
    using versor_f64 = versor<double>;


    template <typename S>
    consteval quaternion<S> define_identity_quaternion() {
        constexpr quaternion<S> identity{
            static_cast<S>(0.0),
            static_cast<S>(0.0),
            static_cast<S>(0.0),
            static_cast<S>(1.0)
        };
        static_assert(
            identity.norm_sqr() == static_cast<S>(1.0),
            "static error: the identity quaternion should have norm_sqr() equal to 1"
        );
        return identity;
    }
    template <typename S>
    inline constexpr quaternion<S> tasy::quaternion<S>::identity{
        define_identity_quaternion<S>()
    };

    template <typename S>
    consteval versor<S> define_identity_versor() {
        constexpr versor<S> identity{
            static_cast<S>(0.0),
            static_cast<S>(0.0),
            static_cast<S>(0.0),
            static_cast<S>(1.0)
        };
        static_assert(
            identity.into().norm_sqr() == static_cast<S>(1.0),
            "static error: the identity versor should have norm_sqr() equal to 1"
        );
        return identity;
    }
    template <typename S>
    inline constexpr versor<S> versor<S>::identity{
        define_identity_versor<S>()
    };

    template <typename S>
    inline constexpr quaternion<S> quaternion<S>::conjugate() const {
        return quaternion{-i, -j, -k, r};
    }
    template <typename S>
    inline constexpr S quaternion<S>::norm_sqr() const{
        return i * i + j * j + k * k + r * r;
    }
    template <typename S>
    inline S quaternion<S>::norm() const {
        return std::sqrt(norm_sqr());
    }
    template <typename S>
    inline constexpr quaternion<S> quaternion<S>::reciprocal_from(const S norm_sqr) const {
        // for debug
        assert(norm_sqr != S(0) && "Trying to invert a quaternion with zero norm");
        // fallback on release
        if (norm_sqr == S(0))
            return versor<S>::identity;
        return conjugate() / norm_sqr;
    }
    template <typename S>
    inline quaternion<S> quaternion<S>::reciprocal() const {
        return reciprocal_from(norm_sqr());
    }
    template <typename S>
    inline constexpr quaternion<S> quaternion<S>::reciprocal_from(const quaternion<S> &q, const S norm_sqr) {
        return q.reciprocal_from(norm_sqr);
    }
    template <typename S>
    inline quaternion<S> quaternion<S>::reciprocal(const quaternion<S> &q) {
        return q.reciprocal();
    }

    template <typename S>
    inline constexpr quaternion<S> &quaternion<S>::operator+=(const quaternion &h) {
        i += h.i;
        j += h.j;
        k += h.k;
        r += h.r;
        return *this;
    }
    template <typename S>
    inline constexpr quaternion<S> &quaternion<S>::operator-=(const quaternion &h) {
        i -= h.i;
        j -= h.j;
        k -= h.k;
        r -= h.r;
        return *this;
    }
    template <typename S>
    inline constexpr quaternion<S> &quaternion<S>::operator*=(const S s) {
        i *= s;
        j *= s;
        k *= s;
        r *= s;
        return *this;
    }
    template <typename S>
    inline constexpr quaternion<S> &quaternion<S>::operator/=(const S s) {
        i /= s;
        j /= s;
        k /= s;
        r /= s;
        return *this;
    }
    template <typename S>
    inline constexpr quaternion<S> &quaternion<S>::operator*=(const quaternion &h) {
        const S ni = r * h.i + i * h.r + j * h.k - k * h.j;
        const S nj = r * h.j - i * h.k + j * h.r + k * h.i;
        const S nk = r * h.k + i * h.j - j * h.i + k * h.r;
        const S nr = r * h.r - i * h.i - j * h.j - k * h.k;
        i = ni;
        j = nj;
        k = nk;
        r = nr;
        return *this;
    }

    template <typename S>
    inline constexpr versor<S> versor<S>::from_norm(const quaternion<S> &q, const S norm)
    {
        // For debug
        assert(norm != S(0) && "Trying to normalize a quaternion with zero norm");

        // fallback on release
        if (norm == S(0))
            return versor<S>::identity;

        return versor<S>{
            q.i / norm,
            q.j / norm,
            q.k / norm,
            q.r / norm
        };
    }
    template <typename S>
    inline versor<S> versor<S>::from(const quaternion<S> &q)  {
        return from_norm(q, q.norm());
    }
    template <typename S>
    inline constexpr quaternion<S> versor<S>::into() const {
        return quaternion<S>{i, j, k, r};
    }
    template <typename S>
    inline versor<S>& versor<S>::operator*=(const versor& h)
    {
        quaternion<S> q = this->into() * h.into();
        *this = versor<S>::from(q);
        return *this;
    }

    template <typename S>
    std::ostream& operator<<(std::ostream& os, const quaternion<S>& q) {
        os << "quat(" << q.i << ", " << q.j << ", " << q.k << ", " << q.r << ')';
        return os;
    }

    template <typename S>
    std::ostream& operator<<(std::ostream& os, const versor<S>& q) {
        os << "versor(" << q.i << ", " << q.j << ", " << q.k << ", " << q.r << ')';
        return os;
    }

}

#endif
