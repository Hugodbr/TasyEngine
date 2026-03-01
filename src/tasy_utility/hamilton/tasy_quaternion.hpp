#ifndef TASY_QUATERNION_HPP
#define TASY_QUATERNION_HPP

#include <cmath>

namespace tasy {
    // source: https://github.com/ChichoRD/cecs/blob/dev-graphics/cecs_math/cecs_math/algebra/complex/cecs_quaternion.h
    template <typename S>
    struct quaternion {
        static_assert(std::is_arithmetic_v<S>, "static error: S in quaternion<S> must be an arithmetic type");
        S i;
        S j;
        S k;
        S r;

        constexpr quaternion(const S i, const S j, const S k, const S r);

        constexpr quaternion conjugate() const;

        constexpr S norm_sqr() const;
        S norm() const;

        constexpr quaternion reciprocal_from(const S norm_sqr) const;
        quaternion reciprocal() const;
        static constexpr quaternion reciprocal_from(const quaternion &q, const S norm_sqr);
        static quaternion reciprocal(const quaternion &q);
        
        constexpr quaternion &operator+=(const quaternion &h);
        constexpr quaternion &operator-=(const quaternion &h);
        constexpr quaternion &operator*=(const S s);
        constexpr quaternion &operator/=(const S s);

        constexpr quaternion &operator*=(const quaternion &h);

        friend quaternion operator+(quaternion p, const quaternion &q) {
            p += q;
            return p;
        }
        friend quaternion operator-(quaternion p, const quaternion &q) {
            p -= q;
            return p;
        }
        friend quaternion operator*(quaternion p, const S s) {
            p *= s;
            return p;
        }
        friend quaternion operator*(const S s, quaternion p) {
            p *= s;
            return p;
        }
        friend quaternion operator/(quaternion p, const S s) {
            p /= s;
            return p;
        }

        friend quaternion operator*(quaternion p, const quaternion &q) {
            p *= q;
            return p;
        }
    };


    template <typename S>
    struct versor {
        static_assert(std::is_arithmetic_v<S>, "static error: S in versor<S> must be an arithmetic type");
        S i;
        S j;
        S k;
        S r;

        constexpr versor(const S i, const S j, const S k, const S r);
        static constexpr versor from_norm(const quaternion<S> &q, const S norm);
        static versor from(const quaternion<S> &q);

        constexpr quaternion<S> into() const;
    };

    using quaternion_f32 = quaternion<float>;
    using quaternion_f64 = quaternion<double>;

    using versor_f32 = versor<float>;
    using versor_f64 = versor<double>;

    template <typename S>
    inline constexpr quaternion<S>::quaternion(const S i, const S j, const S k, const S r)
        : i{i}, j{j}, k{k}, r{r} { }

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
    inline constexpr versor<S>::versor(const S i, const S j, const S k, const S r)
        : i{i}, j{j}, k{k}, r{r} { }

    template <typename S>
    inline constexpr versor<S> versor<S>::from_norm(const quaternion<S> &q, const S norm)
    {
        return versor<S>(
            q.i / norm,
            q.j / norm,
            q.k / norm,
            q.r / norm
        );
    }
    template <typename S>
    inline versor<S> versor<S>::from(const quaternion<S> &q)  {
        return from_norm(q, q.norm());
    }
    template <typename S>
    inline constexpr quaternion<S> versor<S>::into() const {
        return quaternion<S>{i, j, k, r};
    }
}

#endif
