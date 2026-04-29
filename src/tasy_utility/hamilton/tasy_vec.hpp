#ifndef TASY_VEC_HPP
#define TASY_VEC_HPP

#include <cmath>
#include <cstddef>
#include <tuple>
#include <array>
#include <utility>
#include <type_traits>
#include <iostream>
#include <compare>
#include "../tasy_tuple.hpp"


namespace tasy {
    template <std::size_t Dim, typename S>
    struct vec {
        static_assert(std::is_arithmetic_v<S>, "static error: S in vec<Dim, S> must be an arithmetic type");
        using type = vec;
        using vec_type = vec<Dim, S>;
        using scalar_type = S;
        using dimension_type = std::integral_constant<std::size_t, Dim>;
        inline static constexpr auto dimension_type_v = dimension_type::value;
        using array_type = std::array<scalar_type, dimension_type_v>;

        static const vec_type zero;
        static const vec_type one;

        array_type components;

        /**
         * Creates a vector with as many dimensions as parameters passed in the constructor
         */
        // template <typename ...Ts>
        // constexpr vec(Ts &&...ts);

        /**
         * Returns a reference to the value of a dimension of the vector by index.
         * This way in a vector with 3 dimensions (x,y,z)
         * We can get each value with:
         * get<0>() //x
         * get<1>() //y
         * get<2>() //z
         * 
         * Its recommended to not use this function directly, and instead rely on x(), y(), z() functions while your vector has 4 or less dimensions
         */
        template <std::size_t I>
        constexpr scalar_type &get();
        /**
         * Returns a reference to the value of a dimension of the vector by index.
         * This way in a vector with 3 dimensions (x,y,z)
         * We can get each value with:
         * get<0>() //x
         * get<1>() //y
         * get<2>() //z
         * 
         * Its recommended to not use this function directly, and instead rely on x(), y(), z() functions while your vector has 4 or less dimensions
         */
        template <std::size_t I>
        constexpr const scalar_type &get() const;

        /**
         * In most cases you should probably look at the other overload of this method.
         */
        template <std::size_t ...Is>
        constexpr scalar_type dot(const vec_type &v, std::index_sequence<Is...>) const;
        /**
         * Returns an scalar, result of the dot_product between this vector and v
         * Remember the dot product can be used to get angles between two vectors if they are both normalized like this:
            * angle_between_v1_n_v2 = arcos(v1.dot(v2))
         */
        constexpr scalar_type dot(const vec_type &v) const;
        /**
         * Returns a vec3, result of the cross_product.
         * Remember cross product returns a perpendicular vector to both given.
         */
        constexpr vec<3ull, scalar_type> cross(const vec_type &v) const;
        
        /**
         * Returns an scalar, result of the dot_product between this vector and v
         * Remember the dot product can be used to get angles between two vectors if they are both normalized like this:
            * angle_between_v1_n_v2 = arcos(v1.dot(v2))
         */
        static constexpr scalar_type dot(const vec_type &u, const vec_type &v);
        /**
         * Returns a vec3, result of the cross_product.
         * Remember cross product returns a perpendicular vector to both given.
         */
        static constexpr vec<3ull, scalar_type> cross(const vec_type &u, const vec_type &v);

        /**
         * Returns the magnitude of the vector, square elevated.
         * norm_sqr = |v|^2
         */
        constexpr scalar_type norm_sqr() const;
        /**
         * Returns the magnitude of the vector
         */
        scalar_type norm() const;

        /**
         * Returns the vector after dividing all its componentes by norm.
         * 
         * You should probably be using the other overload of this method:
            * normalized_from(const scalar_type norm)
         */
        template <std::size_t ...Is>
        constexpr vec_type normalized_from(const scalar_type norm, std::index_sequence<Is...>) const;
        /**
         * Returns the vector after dividing all its componentes by norm.
        */
        constexpr vec_type normalized_from(const scalar_type norm) const;
        /**
         * Returns the vector after being normalized. This way the vector returned norm function will return 1
         */
        vec_type normalized() const;
        /**
         * Returns a vector. Result of dividing all its components by norm
         */
        static constexpr vec_type normalized_from(const vec_type &v, const scalar_type norm);
        /**
         * Returns the vector v, normalized.
         */
        static vec_type normalized(const vec_type &v);
        
        /**
         * Returns the sum of all the components of the vector
         */
        template <std::size_t ...Is>
        constexpr vec_type &add(const vec_type &v, std::index_sequence<Is...>);
        /**
         * Adds v to this vector (component-wise) and returns *this.
         *
         * Equivalent to calling add(v, make_index_sequence<Dim>{}).
         */
        constexpr vec_type &operator+=(const vec_type &v);
        /**
         * Returns the rest of all the components of the vector
         */
        template <std::size_t ...Is>
        constexpr vec_type &sub(const vec_type &v, std::index_sequence<Is...>);
        /**
         * Subtracts v from this vector (component-wise) and returns *this.
         */
        constexpr vec_type &operator-=(const vec_type &v);

        /**
         * Returns the multiplication of all the component of the vector
         */
        template <std::size_t ...Is>
        constexpr vec_type &mul(const scalar_type s, std::index_sequence<Is...>);
        /**
         * Multiplies every component of this vector by s and returns *this.
         */
        constexpr vec_type &operator*=(const scalar_type s);

        /**
         * Returns the division of all component of the vector
         */
        template <std::size_t ...Is>
        constexpr vec_type &div(const scalar_type s, std::index_sequence<Is...>);
        /**
         * Divides every component of this vector by s and returns *this.
         */
        constexpr vec_type &operator/=(const scalar_type s);

        template <std::size_t ...Is>
        constexpr vec_type &neg(std::index_sequence<Is...>);
        constexpr vec_type &neg();

        template <std::size_t ...Is>
        constexpr bool eq(const vec_type &v, std::index_sequence<Is...>) const;
        constexpr bool eq(const vec_type &v) const;

        // template <std::size_t ...Is>
        // constexpr auto spaceship(const vec_type &v, std::index_sequence<Is...>) const;
        // constexpr auto spaceship(const vec_type &v) const;


        constexpr bool operator==(const vec_type &other) const;
        constexpr bool operator!=(const vec_type &other) const;
        // constexpr auto operator<=>(const vec_type &other) const;



        //returns the first component of the vector
        constexpr scalar_type &x() & { return get<0>(); }
        //returns the second component of the vector 
        constexpr scalar_type &y() & { return get<1>(); } 
        //returns the third component of the vector
        constexpr scalar_type &z() & { return get<2>(); } 
        //returns the fourth component of the vector
        constexpr scalar_type &w() & { return get<3>(); }
        //returns a vector of 1 dimension with the value of the first dimension
        constexpr const scalar_type &x() const & { return get<0>(); } 
        constexpr const scalar_type &y() const & { return get<1>(); } 
        constexpr const scalar_type &z() const & { return get<2>(); } 
        constexpr const scalar_type &w() const & { return get<3>(); }
        constexpr scalar_type x() && { return get<0>(); } 
        constexpr scalar_type y() && { return get<1>(); }
        constexpr scalar_type z() && { return get<2>(); }
        constexpr scalar_type w() && { return get<3>(); }

        /**
         * Swizzle helpers.
         *
         * The following methods build new vectors by re-ordering and/or duplicating
         * components of this vector (similar to GLSL swizzling). For example:
         *  - xy() returns vec2 { x, y }
         *  - zyx() returns vec3 { z, y, x }
         *
         * Note: These are only meaningful for vectors with enough dimensions.
         */
        constexpr vec<2ull, scalar_type> xx() const { return {get<0>(), get<0>()}; } 
        constexpr vec<2ull, scalar_type> xy() const { return {get<0>(), get<1>()}; } 
        constexpr vec<2ull, scalar_type> xz() const { return {get<0>(), get<2>()}; } 
        constexpr vec<2ull, scalar_type> xw() const { return {get<0>(), get<3>()}; }

        constexpr vec<2ull, scalar_type> yx() const { return {get<1>(), get<0>()}; } 
        constexpr vec<2ull, scalar_type> yy() const { return {get<1>(), get<1>()}; } 
        constexpr vec<2ull, scalar_type> yz() const { return {get<1>(), get<2>()}; } 
        constexpr vec<2ull, scalar_type> yw() const { return {get<1>(), get<3>()}; }

        constexpr vec<2ull, scalar_type> zx() const { return {get<2>(), get<0>()}; } 
        constexpr vec<2ull, scalar_type> zy() const { return {get<2>(), get<1>()}; } 
        constexpr vec<2ull, scalar_type> zz() const { return {get<2>(), get<2>()}; } 
        constexpr vec<2ull, scalar_type> zw() const { return {get<2>(), get<3>()}; }

        constexpr vec<2ull, scalar_type> wx() const { return {get<3>(), get<0>()}; }
        constexpr vec<2ull, scalar_type> wy() const { return {get<3>(), get<1>()}; } 
        constexpr vec<2ull, scalar_type> wz() const { return {get<3>(), get<2>()}; } 
        constexpr vec<2ull, scalar_type> ww() const { return {get<3>(), get<3>()}; }

        constexpr vec<3ull, scalar_type> xxx() const { return {get<0>(), get<0>(), get<0>()}; } 
        constexpr vec<3ull, scalar_type> xxy() const { return {get<0>(), get<0>(), get<1>()}; } 
        constexpr vec<3ull, scalar_type> xxz() const { return {get<0>(), get<0>(), get<2>()}; } 
        constexpr vec<3ull, scalar_type> xxw() const { return {get<0>(), get<0>(), get<3>()}; } 
        
        constexpr vec<3ull, scalar_type> xyx() const { return {get<0>(), get<1>(), get<0>()}; } 
        constexpr vec<3ull, scalar_type> xyy() const { return {get<0>(), get<1>(), get<1>()}; } 
        constexpr vec<3ull, scalar_type> xyz() const { return {get<0>(), get<1>(), get<2>()}; } 
        constexpr vec<3ull, scalar_type> xyw() const { return {get<0>(), get<1>(), get<3>()}; } 

        constexpr vec<3ull, scalar_type> xzx() const { return {get<0>(), get<2>(), get<0>()}; }
        constexpr vec<3ull, scalar_type> xzy() const { return {get<0>(), get<2>(), get<1>()}; }
        constexpr vec<3ull, scalar_type> xzz() const { return {get<0>(), get<2>(), get<2>()}; } 
        constexpr vec<3ull, scalar_type> xzw() const { return {get<0>(), get<2>(), get<3>()}; }

        constexpr vec<3ull, scalar_type> xwx() const { return {get<0>(), get<3>(), get<0>()}; }
        constexpr vec<3ull, scalar_type> xwy() const { return {get<0>(), get<3>(), get<1>()}; }
        constexpr vec<3ull, scalar_type> xwz() const { return {get<0>(), get<3>(), get<2>()}; }
        constexpr vec<3ull, scalar_type> xww() const { return {get<0>(), get<3>(), get<3>()}; }

        constexpr vec<3ull, scalar_type> yxx() const { return {get<1>(), get<0>(), get<0>()}; }
        constexpr vec<3ull, scalar_type> yxy() const { return {get<1>(), get<0>(), get<1>()}; }
        constexpr vec<3ull, scalar_type> yxz() const { return {get<1>(), get<0>(), get<2>()}; }
        constexpr vec<3ull, scalar_type> yxw() const { return {get<1>(), get<0>(), get<3>()}; }

        constexpr vec<3ull, scalar_type> yyx() const { return {get<1>(), get<1>(), get<0>()}; }
        constexpr vec<3ull, scalar_type> yyy() const { return {get<1>(), get<1>(), get<1>()}; }
        constexpr vec<3ull, scalar_type> yyz() const { return {get<1>(), get<1>(), get<2>()}; }
        constexpr vec<3ull, scalar_type> yyw() const { return {get<1>(), get<1>(), get<3>()}; }

        constexpr vec<3ull, scalar_type> yzx() const { return {get<1>(), get<2>(), get<0>()}; }
        constexpr vec<3ull, scalar_type> yzy() const { return {get<1>(), get<2>(), get<1>()}; }
        constexpr vec<3ull, scalar_type> yzz() const { return {get<1>(), get<2>(), get<2>()}; }
        constexpr vec<3ull, scalar_type> yzw() const { return {get<1>(), get<2>(), get<3>()}; }

        constexpr vec<3ull, scalar_type> ywx() const { return {get<1>(), get<3>(), get<0>()}; }
        constexpr vec<3ull, scalar_type> ywy() const { return {get<1>(), get<3>(), get<1>()}; }
        constexpr vec<3ull, scalar_type> ywz() const { return {get<1>(), get<3>(), get<2>()}; }
        constexpr vec<3ull, scalar_type> yww() const { return {get<1>(), get<3>(), get<3>()}; }

        constexpr vec<3ull, scalar_type> zxx() const { return {get<2>(), get<0>(), get<0>()}; }
        constexpr vec<3ull, scalar_type> zxy() const { return {get<2>(), get<0>(), get<1>()}; }
        constexpr vec<3ull, scalar_type> zxz() const { return {get<2>(), get<0>(), get<2>()}; }
        constexpr vec<3ull, scalar_type> zxw() const { return {get<2>(), get<0>(), get<3>()}; }

        constexpr vec<3ull, scalar_type> zyx() const { return {get<2>(), get<1>(), get<0>()}; }
        constexpr vec<3ull, scalar_type> zyy() const { return {get<2>(), get<1>(), get<1>()}; }
        constexpr vec<3ull, scalar_type> zyz() const { return {get<2>(), get<1>(), get<2>()}; }
        constexpr vec<3ull, scalar_type> zyw() const { return {get<2>(), get<1>(), get<3>()}; }

        constexpr vec<3ull, scalar_type> zzx() const { return {get<2>(), get<2>(), get<0>()}; }
        constexpr vec<3ull, scalar_type> zzy() const { return {get<2>(), get<2>(), get<1>()}; }
        constexpr vec<3ull, scalar_type> zzz() const { return {get<2>(), get<2>(), get<2>()}; }
        constexpr vec<3ull, scalar_type> zzw() const { return {get<2>(), get<2>(), get<3>()}; }

        constexpr vec<3ull, scalar_type> zwx() const { return {get<2>(), get<3>(), get<0>()}; }
        constexpr vec<3ull, scalar_type> zwy() const { return {get<2>(), get<3>(), get<1>()}; }
        constexpr vec<3ull, scalar_type> zwz() const { return {get<2>(), get<3>(), get<2>()}; }
        constexpr vec<3ull, scalar_type> zww() const { return {get<2>(), get<3>(), get<3>()}; }

        constexpr vec<3ull, scalar_type> wxx() const { return {get<3>(), get<0>(), get<0>()}; }
        constexpr vec<3ull, scalar_type> wxy() const { return {get<3>(), get<0>(), get<1>()}; }
        constexpr vec<3ull, scalar_type> wxz() const { return {get<3>(), get<0>(), get<2>()}; }
        constexpr vec<3ull, scalar_type> wxw() const { return {get<3>(), get<0>(), get<3>()}; }

        constexpr vec<3ull, scalar_type> wyx() const { return {get<3>(), get<1>(), get<0>()}; }
        constexpr vec<3ull, scalar_type> wyy() const { return {get<3>(), get<1>(), get<1>()}; }
        constexpr vec<3ull, scalar_type> wyz() const { return {get<3>(), get<1>(), get<2>()}; }
        constexpr vec<3ull, scalar_type> wyw() const { return {get<3>(), get<1>(), get<3>()}; }
        
        constexpr vec<3ull, scalar_type> wzx() const { return {get<3>(), get<2>(), get<0>()}; }
        constexpr vec<3ull, scalar_type> wzy() const { return {get<3>(), get<2>(), get<1>()}; }
        constexpr vec<3ull, scalar_type> wzz() const { return {get<3>(), get<2>(), get<2>()}; }
        constexpr vec<3ull, scalar_type> wzw() const { return {get<3>(), get<2>(), get<3>()}; }

        constexpr vec<3ull, scalar_type> wwx() const { return {get<3>(), get<3>(), get<0>()}; }
        constexpr vec<3ull, scalar_type> wwy() const { return {get<3>(), get<3>(), get<1>()}; }
        constexpr vec<3ull, scalar_type> wwz() const { return {get<3>(), get<3>(), get<2>()}; }
        constexpr vec<3ull, scalar_type> www() const { return {get<3>(), get<3>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> xxxx() const { return {get<0>(), get<0>(), get<0>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> xxxy() const { return {get<0>(), get<0>(), get<0>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> xxxz() const { return {get<0>(), get<0>(), get<0>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> xxxw() const { return {get<0>(), get<0>(), get<0>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> xxyx() const { return {get<0>(), get<0>(), get<1>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> xxyy() const { return {get<0>(), get<0>(), get<1>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> xxyz() const { return {get<0>(), get<0>(), get<1>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> xxyw() const { return {get<0>(), get<0>(), get<1>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> xxzx() const { return {get<0>(), get<0>(), get<2>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> xxzy() const { return {get<0>(), get<0>(), get<2>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> xxzz() const { return {get<0>(), get<0>(), get<2>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> xxzw() const { return {get<0>(), get<0>(), get<2>(), get<3>()}; }
        
        constexpr vec<4ull, scalar_type> xxwx() const { return {get<0>(), get<0>(), get<3>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> xxwy() const { return {get<0>(), get<0>(), get<3>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> xxwz() const { return {get<0>(), get<0>(), get<3>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> xxww() const { return {get<0>(), get<0>(), get<3>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> xyxx() const { return {get<0>(), get<1>(), get<0>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> xyxy() const { return {get<0>(), get<1>(), get<0>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> xyxz() const { return {get<0>(), get<1>(), get<0>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> xyxw() const { return {get<0>(), get<1>(), get<0>(), get<3>()}; }
        
        constexpr vec<4ull, scalar_type> xyyx() const { return {get<0>(), get<1>(), get<1>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> xyyy() const { return {get<0>(), get<1>(), get<1>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> xyyz() const { return {get<0>(), get<1>(), get<1>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> xyyw() const { return {get<0>(), get<1>(), get<1>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> xyzx() const { return {get<0>(), get<1>(), get<2>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> xyzy() const { return {get<0>(), get<1>(), get<2>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> xyzz() const { return {get<0>(), get<1>(), get<2>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> xyzw() const { return {get<0>(), get<1>(), get<2>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> xywx() const { return {get<0>(), get<1>(), get<3>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> xywy() const { return {get<0>(), get<1>(), get<3>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> xywz() const { return {get<0>(), get<1>(), get<3>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> xyww() const { return {get<0>(), get<1>(), get<3>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> xzxx() const { return {get<0>(), get<2>(), get<0>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> xzxy() const { return {get<0>(), get<2>(), get<0>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> xzxz() const { return {get<0>(), get<2>(), get<0>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> xzxw() const { return {get<0>(), get<2>(), get<0>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> xzyx() const { return {get<0>(), get<2>(), get<1>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> xzyy() const { return {get<0>(), get<2>(), get<1>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> xzyz() const { return {get<0>(), get<2>(), get<1>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> xzyw() const { return {get<0>(), get<2>(), get<1>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> xzzx() const { return {get<0>(), get<2>(), get<2>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> xzzy() const { return {get<0>(), get<2>(), get<2>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> xzzz() const { return {get<0>(), get<2>(), get<2>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> xzzw() const { return {get<0>(), get<2>(), get<2>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> xzwx() const { return {get<0>(), get<2>(), get<3>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> xzwy() const { return {get<0>(), get<2>(), get<3>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> xzwz() const { return {get<0>(), get<2>(), get<3>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> xzww() const { return {get<0>(), get<2>(), get<3>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> xwxx() const { return {get<0>(), get<3>(), get<0>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> xwxy() const { return {get<0>(), get<3>(), get<0>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> xwxz() const { return {get<0>(), get<3>(), get<0>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> xwxw() const { return {get<0>(), get<3>(), get<0>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> xwyx() const { return {get<0>(), get<3>(), get<1>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> xwyy() const { return {get<0>(), get<3>(), get<1>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> xwyz() const { return {get<0>(), get<3>(), get<1>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> xwyw() const { return {get<0>(), get<3>(), get<1>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> xwzx() const { return {get<0>(), get<3>(), get<2>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> xwzy() const { return {get<0>(), get<3>(), get<2>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> xwzz() const { return {get<0>(), get<3>(), get<2>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> xwzw() const { return {get<0>(), get<3>(), get<2>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> xwwx() const { return {get<0>(), get<3>(), get<3>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> xwwy() const { return {get<0>(), get<3>(), get<3>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> xwwz() const { return {get<0>(), get<3>(), get<3>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> xwww() const { return {get<0>(), get<3>(), get<3>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> yxxx() const { return {get<1>(), get<0>(), get<0>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> yxxy() const { return {get<1>(), get<0>(), get<0>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> yxxz() const { return {get<1>(), get<0>(), get<0>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> yxxw() const { return {get<1>(), get<0>(), get<0>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> yxyx() const { return {get<1>(), get<0>(), get<1>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> yxyy() const { return {get<1>(), get<0>(), get<1>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> yxyz() const { return {get<1>(), get<0>(), get<1>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> yxyw() const { return {get<1>(), get<0>(), get<1>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> yxzx() const { return {get<1>(), get<0>(), get<2>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> yxzy() const { return {get<1>(), get<0>(), get<2>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> yxzz() const { return {get<1>(), get<0>(), get<2>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> yxzw() const { return {get<1>(), get<0>(), get<2>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> yxwx() const { return {get<1>(), get<0>(), get<3>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> yxwy() const { return {get<1>(), get<0>(), get<3>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> yxwz() const { return {get<1>(), get<0>(), get<3>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> yxww() const { return {get<1>(), get<0>(), get<3>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> yyxx() const { return {get<1>(), get<1>(), get<0>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> yyxy() const { return {get<1>(), get<1>(), get<0>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> yyxz() const { return {get<1>(), get<1>(), get<0>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> yyxw() const { return {get<1>(), get<1>(), get<0>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> yyyx() const { return {get<1>(), get<1>(), get<1>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> yyyy() const { return {get<1>(), get<1>(), get<1>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> yyyz() const { return {get<1>(), get<1>(), get<1>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> yyyw() const { return {get<1>(), get<1>(), get<1>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> yyzx() const { return {get<1>(), get<1>(), get<2>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> yyzy() const { return {get<1>(), get<1>(), get<2>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> yyzz() const { return {get<1>(), get<1>(), get<2>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> yyzw() const { return {get<1>(), get<1>(), get<2>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> yywx() const { return {get<1>(), get<1>(), get<3>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> yywy() const { return {get<1>(), get<1>(), get<3>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> yywz() const { return {get<1>(), get<1>(), get<3>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> yyww() const { return {get<1>(), get<1>(), get<3>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> yzxx() const { return {get<1>(), get<2>(), get<0>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> yzxy() const { return {get<1>(), get<2>(), get<0>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> yzxz() const { return {get<1>(), get<2>(), get<0>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> yzxw() const { return {get<1>(), get<2>(), get<0>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> yzyx() const { return {get<1>(), get<2>(), get<1>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> yzyy() const { return {get<1>(), get<2>(), get<1>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> yzyz() const { return {get<1>(), get<2>(), get<1>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> yzyw() const { return {get<1>(), get<2>(), get<1>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> yzzx() const { return {get<1>(), get<2>(), get<2>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> yzzy() const { return {get<1>(), get<2>(), get<2>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> yzzz() const { return {get<1>(), get<2>(), get<2>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> yzzw() const { return {get<1>(), get<2>(), get<2>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> yzwx() const { return {get<1>(), get<2>(), get<3>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> yzwy() const { return {get<1>(), get<2>(), get<3>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> yzwz() const { return {get<1>(), get<2>(), get<3>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> yzww() const { return {get<1>(), get<2>(), get<3>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> ywxx() const { return {get<1>(), get<3>(), get<0>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> ywxy() const { return {get<1>(), get<3>(), get<0>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> ywxz() const { return {get<1>(), get<3>(), get<0>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> ywxw() const { return {get<1>(), get<3>(), get<0>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> ywyx() const { return {get<1>(), get<3>(), get<1>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> ywyy() const { return {get<1>(), get<3>(), get<1>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> ywyz() const { return {get<1>(), get<3>(), get<1>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> ywyw() const { return {get<1>(), get<3>(), get<1>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> ywzx() const { return {get<1>(), get<3>(), get<2>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> ywzy() const { return {get<1>(), get<3>(), get<2>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> ywzz() const { return {get<1>(), get<3>(), get<2>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> ywzw() const { return {get<1>(), get<3>(), get<2>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> ywwx() const { return {get<1>(), get<3>(), get<3>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> ywwy() const { return {get<1>(), get<3>(), get<3>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> ywwz() const { return {get<1>(), get<3>(), get<3>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> ywww() const { return {get<1>(), get<3>(), get<3>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> zxxx() const { return {get<2>(), get<0>(), get<0>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> zxxy() const { return {get<2>(), get<0>(), get<0>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> zxxz() const { return {get<2>(), get<0>(), get<0>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> zxxw() const { return {get<2>(), get<0>(), get<0>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> zxyx() const { return {get<2>(), get<0>(), get<1>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> zxyy() const { return {get<2>(), get<0>(), get<1>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> zxyz() const { return {get<2>(), get<0>(), get<1>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> zxyw() const { return {get<2>(), get<0>(), get<1>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> zxzx() const { return {get<2>(), get<0>(), get<2>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> zxzy() const { return {get<2>(), get<0>(), get<2>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> zxzz() const { return {get<2>(), get<0>(), get<2>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> zxzw() const { return {get<2>(), get<0>(), get<2>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> zxwx() const { return {get<2>(), get<0>(), get<3>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> zxwy() const { return {get<2>(), get<0>(), get<3>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> zxwz() const { return {get<2>(), get<0>(), get<3>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> zxww() const { return {get<2>(), get<0>(), get<3>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> zyxx() const { return {get<2>(), get<1>(), get<0>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> zyxy() const { return {get<2>(), get<1>(), get<0>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> zyxz() const { return {get<2>(), get<1>(), get<0>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> zyxw() const { return {get<2>(), get<1>(), get<0>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> zyyx() const { return {get<2>(), get<1>(), get<1>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> zyyy() const { return {get<2>(), get<1>(), get<1>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> zyyz() const { return {get<2>(), get<1>(), get<1>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> zyyw() const { return {get<2>(), get<1>(), get<1>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> zyzx() const { return {get<2>(), get<1>(), get<2>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> zyzy() const { return {get<2>(), get<1>(), get<2>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> zyzz() const { return {get<2>(), get<1>(), get<2>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> zyzw() const { return {get<2>(), get<1>(), get<2>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> zywx() const { return {get<2>(), get<1>(), get<3>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> zywy() const { return {get<2>(), get<1>(), get<3>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> zywz() const { return {get<2>(), get<1>(), get<3>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> zyww() const { return {get<2>(), get<1>(), get<3>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> zzxx() const { return {get<2>(), get<2>(), get<0>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> zzxy() const { return {get<2>(), get<2>(), get<0>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> zzxz() const { return {get<2>(), get<2>(), get<0>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> zzxw() const { return {get<2>(), get<2>(), get<0>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> zzyx() const { return {get<2>(), get<2>(), get<1>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> zzyy() const { return {get<2>(), get<2>(), get<1>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> zzyz() const { return {get<2>(), get<2>(), get<1>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> zzyw() const { return {get<2>(), get<2>(), get<1>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> zzzx() const { return {get<2>(), get<2>(), get<2>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> zzzy() const { return {get<2>(), get<2>(), get<2>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> zzzz() const { return {get<2>(), get<2>(), get<2>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> zzzw() const { return {get<2>(), get<2>(), get<2>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> zzwx() const { return {get<2>(), get<2>(), get<3>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> zzwy() const { return {get<2>(), get<2>(), get<3>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> zzwz() const { return {get<2>(), get<2>(), get<3>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> zzww() const { return {get<2>(), get<2>(), get<3>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> zwxx() const { return {get<2>(), get<3>(), get<0>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> zwxy() const { return {get<2>(), get<3>(), get<0>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> zwxz() const { return {get<2>(), get<3>(), get<0>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> zwxw() const { return {get<2>(), get<3>(), get<0>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> zwyx() const { return {get<2>(), get<3>(), get<1>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> zwyy() const { return {get<2>(), get<3>(), get<1>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> zwyz() const { return {get<2>(), get<3>(), get<1>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> zwyw() const { return {get<2>(), get<3>(), get<1>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> zwzx() const { return {get<2>(), get<3>(), get<2>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> zwzy() const { return {get<2>(), get<3>(), get<2>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> zwzz() const { return {get<2>(), get<3>(), get<2>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> zwzw() const { return {get<2>(), get<3>(), get<2>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> zwwx() const { return {get<2>(), get<3>(), get<3>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> zwwy() const { return {get<2>(), get<3>(), get<3>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> zwwz() const { return {get<2>(), get<3>(), get<3>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> zwww() const { return {get<2>(), get<3>(), get<3>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> wxxx() const { return {get<3>(), get<0>(), get<0>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> wxxy() const { return {get<3>(), get<0>(), get<0>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> wxxz() const { return {get<3>(), get<0>(), get<0>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> wxxw() const { return {get<3>(), get<0>(), get<0>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> wxyx() const { return {get<3>(), get<0>(), get<1>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> wxyy() const { return {get<3>(), get<0>(), get<1>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> wxyz() const { return {get<3>(), get<0>(), get<1>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> wxyw() const { return {get<3>(), get<0>(), get<1>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> wxzx() const { return {get<3>(), get<0>(), get<2>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> wxzy() const { return {get<3>(), get<0>(), get<2>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> wxzz() const { return {get<3>(), get<0>(), get<2>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> wxzw() const { return {get<3>(), get<0>(), get<2>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> wxwx() const { return {get<3>(), get<0>(), get<3>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> wxwy() const { return {get<3>(), get<0>(), get<3>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> wxwz() const { return {get<3>(), get<0>(), get<3>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> wxww() const { return {get<3>(), get<0>(), get<3>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> wyxx() const { return {get<3>(), get<1>(), get<0>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> wyxy() const { return {get<3>(), get<1>(), get<0>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> wyxz() const { return {get<3>(), get<1>(), get<0>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> wyxw() const { return {get<3>(), get<1>(), get<0>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> wyyx() const { return {get<3>(), get<1>(), get<1>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> wyyy() const { return {get<3>(), get<1>(), get<1>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> wyyz() const { return {get<3>(), get<1>(), get<1>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> wyyw() const { return {get<3>(), get<1>(), get<1>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> wyzx() const { return {get<3>(), get<1>(), get<2>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> wyzy() const { return {get<3>(), get<1>(), get<2>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> wyzz() const { return {get<3>(), get<1>(), get<2>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> wyzw() const { return {get<3>(), get<1>(), get<2>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> wywx() const { return {get<3>(), get<1>(), get<3>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> wywy() const { return {get<3>(), get<1>(), get<3>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> wywz() const { return {get<3>(), get<1>(), get<3>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> wyww() const { return {get<3>(), get<1>(), get<3>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> wzxx() const { return {get<3>(), get<2>(), get<0>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> wzxy() const { return {get<3>(), get<2>(), get<0>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> wzxz() const { return {get<3>(), get<2>(), get<0>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> wzxw() const { return {get<3>(), get<2>(), get<0>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> wzyx() const { return {get<3>(), get<2>(), get<1>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> wzyy() const { return {get<3>(), get<2>(), get<1>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> wzyz() const { return {get<3>(), get<2>(), get<1>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> wzyw() const { return {get<3>(), get<2>(), get<1>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> wzzx() const { return {get<3>(), get<2>(), get<2>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> wzzy() const { return {get<3>(), get<2>(), get<2>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> wzzz() const { return {get<3>(), get<2>(), get<2>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> wzzw() const { return {get<3>(), get<2>(), get<2>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> wzwx() const { return {get<3>(), get<2>(), get<3>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> wzwy() const { return {get<3>(), get<2>(), get<3>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> wzwz() const { return {get<3>(), get<2>(), get<3>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> wzww() const { return {get<3>(), get<2>(), get<3>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> wwxx() const { return {get<3>(), get<3>(), get<0>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> wwxy() const { return {get<3>(), get<3>(), get<0>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> wwxz() const { return {get<3>(), get<3>(), get<0>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> wwxw() const { return {get<3>(), get<3>(), get<0>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> wwyx() const { return {get<3>(), get<3>(), get<1>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> wwyy() const { return {get<3>(), get<3>(), get<1>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> wwyz() const { return {get<3>(), get<3>(), get<1>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> wwyw() const { return {get<3>(), get<3>(), get<1>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> wwzx() const { return {get<3>(), get<3>(), get<2>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> wwzy() const { return {get<3>(), get<3>(), get<2>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> wwzz() const { return {get<3>(), get<3>(), get<2>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> wwzw() const { return {get<3>(), get<3>(), get<2>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> wwwx() const { return {get<3>(), get<3>(), get<3>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> wwwy() const { return {get<3>(), get<3>(), get<3>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> wwwz() const { return {get<3>(), get<3>(), get<3>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> wwww() const { return {get<3>(), get<3>(), get<3>(), get<3>()}; }
        

        constexpr scalar_type &r() & { return get<0>(); } 
        constexpr scalar_type &g() & { return get<1>(); } 
        constexpr scalar_type &b() & { return get<2>(); } 
        constexpr scalar_type &a() & { return get<3>(); }
        constexpr const scalar_type &r() const & { return get<0>(); } 
        constexpr const scalar_type &g() const & { return get<1>(); } 
        constexpr const scalar_type &b() const & { return get<2>(); } 
        constexpr const scalar_type &a() const & { return get<3>(); }
        constexpr scalar_type r()&& { return get<0>(); }
        constexpr scalar_type g()&& { return get<1>(); }
        constexpr scalar_type b()&& { return get<2>(); }
        constexpr scalar_type a()&& { return get<3>(); }

        constexpr vec<2ull, scalar_type> rr() const { return {get<0>(), get<0>()}; } 
        constexpr vec<2ull, scalar_type> rg() const { return {get<0>(), get<1>()}; } 
        constexpr vec<2ull, scalar_type> rb() const { return {get<0>(), get<2>()}; } 
        constexpr vec<2ull, scalar_type> ra() const { return {get<0>(), get<3>()}; }

        constexpr vec<2ull, scalar_type> gr() const { return {get<1>(), get<0>()}; } 
        constexpr vec<2ull, scalar_type> gg() const { return {get<1>(), get<1>()}; } 
        constexpr vec<2ull, scalar_type> gb() const { return {get<1>(), get<2>()}; } 
        constexpr vec<2ull, scalar_type> ga() const { return {get<1>(), get<3>()}; }

        constexpr vec<2ull, scalar_type> br() const { return {get<2>(), get<0>()}; } 
        constexpr vec<2ull, scalar_type> bg() const { return {get<2>(), get<1>()}; } 
        constexpr vec<2ull, scalar_type> bb() const { return {get<2>(), get<2>()}; } 
        constexpr vec<2ull, scalar_type> ba() const { return {get<2>(), get<3>()}; }

        constexpr vec<2ull, scalar_type> ar() const { return {get<3>(), get<0>()}; }
        constexpr vec<2ull, scalar_type> ag() const { return {get<3>(), get<1>()}; } 
        constexpr vec<2ull, scalar_type> ab() const { return {get<3>(), get<2>()}; } 
        constexpr vec<2ull, scalar_type> aa() const { return {get<3>(), get<3>()}; }

        constexpr vec<3ull, scalar_type> rrr() const { return {get<0>(), get<0>(), get<0>()}; } 
        constexpr vec<3ull, scalar_type> rrg() const { return {get<0>(), get<0>(), get<1>()}; } 
        constexpr vec<3ull, scalar_type> rrb() const { return {get<0>(), get<0>(), get<2>()}; } 
        constexpr vec<3ull, scalar_type> rra() const { return {get<0>(), get<0>(), get<3>()}; } 
        
        constexpr vec<3ull, scalar_type> rgr() const { return {get<0>(), get<1>(), get<0>()}; } 
        constexpr vec<3ull, scalar_type> rgg() const { return {get<0>(), get<1>(), get<1>()}; } 
        constexpr vec<3ull, scalar_type> rgb() const { return {get<0>(), get<1>(), get<2>()}; } 
        constexpr vec<3ull, scalar_type> rga() const { return {get<0>(), get<1>(), get<3>()}; } 

        constexpr vec<3ull, scalar_type> rbr() const { return {get<0>(), get<2>(), get<0>()}; }
        constexpr vec<3ull, scalar_type> rbg() const { return {get<0>(), get<2>(), get<1>()}; }
        constexpr vec<3ull, scalar_type> rbb() const { return {get<0>(), get<2>(), get<2>()}; } 
        constexpr vec<3ull, scalar_type> rba() const { return {get<0>(), get<2>(), get<3>()}; }

        constexpr vec<3ull, scalar_type> rar() const { return {get<0>(), get<3>(), get<0>()}; }
        constexpr vec<3ull, scalar_type> rag() const { return {get<0>(), get<3>(), get<1>()}; }
        constexpr vec<3ull, scalar_type> rab() const { return {get<0>(), get<3>(), get<2>()}; }
        constexpr vec<3ull, scalar_type> raa() const { return {get<0>(), get<3>(), get<3>()}; }

        constexpr vec<3ull, scalar_type> grr() const { return {get<1>(), get<0>(), get<0>()}; }
        constexpr vec<3ull, scalar_type> grg() const { return {get<1>(), get<0>(), get<1>()}; }
        constexpr vec<3ull, scalar_type> grb() const { return {get<1>(), get<0>(), get<2>()}; }
        constexpr vec<3ull, scalar_type> gra() const { return {get<1>(), get<0>(), get<3>()}; }

        constexpr vec<3ull, scalar_type> ggr() const { return {get<1>(), get<1>(), get<0>()}; }
        constexpr vec<3ull, scalar_type> ggg() const { return {get<1>(), get<1>(), get<1>()}; }
        constexpr vec<3ull, scalar_type> ggb() const { return {get<1>(), get<1>(), get<2>()}; }
        constexpr vec<3ull, scalar_type> gga() const { return {get<1>(), get<1>(), get<3>()}; }

        constexpr vec<3ull, scalar_type> gbr() const { return {get<1>(), get<2>(), get<0>()}; }
        constexpr vec<3ull, scalar_type> gbg() const { return {get<1>(), get<2>(), get<1>()}; }
        constexpr vec<3ull, scalar_type> gbb() const { return {get<1>(), get<2>(), get<2>()}; }
        constexpr vec<3ull, scalar_type> gba() const { return {get<1>(), get<2>(), get<3>()}; }

        constexpr vec<3ull, scalar_type> gar() const { return {get<1>(), get<3>(), get<0>()}; }
        constexpr vec<3ull, scalar_type> gag() const { return {get<1>(), get<3>(), get<1>()}; }
        constexpr vec<3ull, scalar_type> gab() const { return {get<1>(), get<3>(), get<2>()}; }
        constexpr vec<3ull, scalar_type> gaa() const { return {get<1>(), get<3>(), get<3>()}; }

        constexpr vec<3ull, scalar_type> brr() const { return {get<2>(), get<0>(), get<0>()}; }
        constexpr vec<3ull, scalar_type> brg() const { return {get<2>(), get<0>(), get<1>()}; }
        constexpr vec<3ull, scalar_type> brb() const { return {get<2>(), get<0>(), get<2>()}; }
        constexpr vec<3ull, scalar_type> bra() const { return {get<2>(), get<0>(), get<3>()}; }

        constexpr vec<3ull, scalar_type> bgr() const { return {get<2>(), get<1>(), get<0>()}; }
        constexpr vec<3ull, scalar_type> bgg() const { return {get<2>(), get<1>(), get<1>()}; }
        constexpr vec<3ull, scalar_type> bgb() const { return {get<2>(), get<1>(), get<2>()}; }
        constexpr vec<3ull, scalar_type> bga() const { return {get<2>(), get<1>(), get<3>()}; }

        constexpr vec<3ull, scalar_type> bbr() const { return {get<2>(), get<2>(), get<0>()}; }
        constexpr vec<3ull, scalar_type> bbg() const { return {get<2>(), get<2>(), get<1>()}; }
        constexpr vec<3ull, scalar_type> bbb() const { return {get<2>(), get<2>(), get<2>()}; }
        constexpr vec<3ull, scalar_type> bba() const { return {get<2>(), get<2>(), get<3>()}; }

        constexpr vec<3ull, scalar_type> bar() const { return {get<2>(), get<3>(), get<0>()}; }
        constexpr vec<3ull, scalar_type> bag() const { return {get<2>(), get<3>(), get<1>()}; }
        constexpr vec<3ull, scalar_type> bab() const { return {get<2>(), get<3>(), get<2>()}; }
        constexpr vec<3ull, scalar_type> baa() const { return {get<2>(), get<3>(), get<3>()}; }

        constexpr vec<3ull, scalar_type> arr() const { return {get<3>(), get<0>(), get<0>()}; }
        constexpr vec<3ull, scalar_type> arg() const { return {get<3>(), get<0>(), get<1>()}; }
        constexpr vec<3ull, scalar_type> arb() const { return {get<3>(), get<0>(), get<2>()}; }
        constexpr vec<3ull, scalar_type> ara() const { return {get<3>(), get<0>(), get<3>()}; }

        constexpr vec<3ull, scalar_type> agr() const { return {get<3>(), get<1>(), get<0>()}; }
        constexpr vec<3ull, scalar_type> agg() const { return {get<3>(), get<1>(), get<1>()}; }
        constexpr vec<3ull, scalar_type> agb() const { return {get<3>(), get<1>(), get<2>()}; }
        constexpr vec<3ull, scalar_type> aga() const { return {get<3>(), get<1>(), get<3>()}; }
        
        constexpr vec<3ull, scalar_type> abr() const { return {get<3>(), get<2>(), get<0>()}; }
        constexpr vec<3ull, scalar_type> abg() const { return {get<3>(), get<2>(), get<1>()}; }
        constexpr vec<3ull, scalar_type> abb() const { return {get<3>(), get<2>(), get<2>()}; }
        constexpr vec<3ull, scalar_type> aba() const { return {get<3>(), get<2>(), get<3>()}; }

        constexpr vec<3ull, scalar_type> aar() const { return {get<3>(), get<3>(), get<0>()}; }
        constexpr vec<3ull, scalar_type> aag() const { return {get<3>(), get<3>(), get<1>()}; }
        constexpr vec<3ull, scalar_type> aab() const { return {get<3>(), get<3>(), get<2>()}; }
        constexpr vec<3ull, scalar_type> aaa() const { return {get<3>(), get<3>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> rrrr() const { return {get<0>(), get<0>(), get<0>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> rrrg() const { return {get<0>(), get<0>(), get<0>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> rrrb() const { return {get<0>(), get<0>(), get<0>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> rrra() const { return {get<0>(), get<0>(), get<0>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> rrgr() const { return {get<0>(), get<0>(), get<1>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> rrgg() const { return {get<0>(), get<0>(), get<1>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> rrgb() const { return {get<0>(), get<0>(), get<1>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> rrga() const { return {get<0>(), get<0>(), get<1>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> rrbr() const { return {get<0>(), get<0>(), get<2>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> rrbg() const { return {get<0>(), get<0>(), get<2>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> rrbb() const { return {get<0>(), get<0>(), get<2>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> rrba() const { return {get<0>(), get<0>(), get<2>(), get<3>()}; }
        
        constexpr vec<4ull, scalar_type> rrar() const { return {get<0>(), get<0>(), get<3>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> rrag() const { return {get<0>(), get<0>(), get<3>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> rrab() const { return {get<0>(), get<0>(), get<3>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> rraa() const { return {get<0>(), get<0>(), get<3>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> rgrr() const { return {get<0>(), get<1>(), get<0>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> rgrg() const { return {get<0>(), get<1>(), get<0>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> rgrb() const { return {get<0>(), get<1>(), get<0>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> rgra() const { return {get<0>(), get<1>(), get<0>(), get<3>()}; }
        
        constexpr vec<4ull, scalar_type> rggr() const { return {get<0>(), get<1>(), get<1>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> rggg() const { return {get<0>(), get<1>(), get<1>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> rggb() const { return {get<0>(), get<1>(), get<1>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> rgga() const { return {get<0>(), get<1>(), get<1>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> rgbr() const { return {get<0>(), get<1>(), get<2>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> rgbg() const { return {get<0>(), get<1>(), get<2>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> rgbb() const { return {get<0>(), get<1>(), get<2>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> rgba() const { return {get<0>(), get<1>(), get<2>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> rgar() const { return {get<0>(), get<1>(), get<3>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> rgag() const { return {get<0>(), get<1>(), get<3>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> rgab() const { return {get<0>(), get<1>(), get<3>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> rgaa() const { return {get<0>(), get<1>(), get<3>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> rbrr() const { return {get<0>(), get<2>(), get<0>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> rbrg() const { return {get<0>(), get<2>(), get<0>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> rbrb() const { return {get<0>(), get<2>(), get<0>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> rbra() const { return {get<0>(), get<2>(), get<0>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> rbgr() const { return {get<0>(), get<2>(), get<1>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> rbgg() const { return {get<0>(), get<2>(), get<1>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> rbgb() const { return {get<0>(), get<2>(), get<1>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> rbga() const { return {get<0>(), get<2>(), get<1>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> rbbr() const { return {get<0>(), get<2>(), get<2>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> rbbg() const { return {get<0>(), get<2>(), get<2>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> rbbb() const { return {get<0>(), get<2>(), get<2>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> rbba() const { return {get<0>(), get<2>(), get<2>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> rbar() const { return {get<0>(), get<2>(), get<3>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> rbag() const { return {get<0>(), get<2>(), get<3>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> rbab() const { return {get<0>(), get<2>(), get<3>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> rbaa() const { return {get<0>(), get<2>(), get<3>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> rarr() const { return {get<0>(), get<3>(), get<0>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> rarg() const { return {get<0>(), get<3>(), get<0>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> rarb() const { return {get<0>(), get<3>(), get<0>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> rara() const { return {get<0>(), get<3>(), get<0>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> ragr() const { return {get<0>(), get<3>(), get<1>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> ragg() const { return {get<0>(), get<3>(), get<1>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> ragb() const { return {get<0>(), get<3>(), get<1>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> raga() const { return {get<0>(), get<3>(), get<1>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> rabr() const { return {get<0>(), get<3>(), get<2>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> rabg() const { return {get<0>(), get<3>(), get<2>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> rabb() const { return {get<0>(), get<3>(), get<2>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> raba() const { return {get<0>(), get<3>(), get<2>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> raar() const { return {get<0>(), get<3>(), get<3>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> raag() const { return {get<0>(), get<3>(), get<3>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> raab() const { return {get<0>(), get<3>(), get<3>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> raaa() const { return {get<0>(), get<3>(), get<3>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> grrr() const { return {get<1>(), get<0>(), get<0>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> grrg() const { return {get<1>(), get<0>(), get<0>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> grrb() const { return {get<1>(), get<0>(), get<0>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> grra() const { return {get<1>(), get<0>(), get<0>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> grgr() const { return {get<1>(), get<0>(), get<1>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> grgg() const { return {get<1>(), get<0>(), get<1>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> grgb() const { return {get<1>(), get<0>(), get<1>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> grga() const { return {get<1>(), get<0>(), get<1>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> grbr() const { return {get<1>(), get<0>(), get<2>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> grbg() const { return {get<1>(), get<0>(), get<2>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> grbb() const { return {get<1>(), get<0>(), get<2>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> grba() const { return {get<1>(), get<0>(), get<2>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> grar() const { return {get<1>(), get<0>(), get<3>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> grag() const { return {get<1>(), get<0>(), get<3>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> grab() const { return {get<1>(), get<0>(), get<3>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> graa() const { return {get<1>(), get<0>(), get<3>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> ggrr() const { return {get<1>(), get<1>(), get<0>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> ggrg() const { return {get<1>(), get<1>(), get<0>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> ggrb() const { return {get<1>(), get<1>(), get<0>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> ggra() const { return {get<1>(), get<1>(), get<0>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> gggr() const { return {get<1>(), get<1>(), get<1>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> gggg() const { return {get<1>(), get<1>(), get<1>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> gggb() const { return {get<1>(), get<1>(), get<1>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> ggga() const { return {get<1>(), get<1>(), get<1>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> ggbr() const { return {get<1>(), get<1>(), get<2>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> ggbg() const { return {get<1>(), get<1>(), get<2>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> ggbb() const { return {get<1>(), get<1>(), get<2>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> ggba() const { return {get<1>(), get<1>(), get<2>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> ggar() const { return {get<1>(), get<1>(), get<3>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> ggag() const { return {get<1>(), get<1>(), get<3>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> ggab() const { return {get<1>(), get<1>(), get<3>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> ggaa() const { return {get<1>(), get<1>(), get<3>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> gbrr() const { return {get<1>(), get<2>(), get<0>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> gbrg() const { return {get<1>(), get<2>(), get<0>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> gbrb() const { return {get<1>(), get<2>(), get<0>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> gbra() const { return {get<1>(), get<2>(), get<0>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> gbgr() const { return {get<1>(), get<2>(), get<1>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> gbgg() const { return {get<1>(), get<2>(), get<1>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> gbgb() const { return {get<1>(), get<2>(), get<1>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> gbga() const { return {get<1>(), get<2>(), get<1>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> gbbr() const { return {get<1>(), get<2>(), get<2>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> gbbg() const { return {get<1>(), get<2>(), get<2>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> gbbb() const { return {get<1>(), get<2>(), get<2>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> gbba() const { return {get<1>(), get<2>(), get<2>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> gbar() const { return {get<1>(), get<2>(), get<3>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> gbag() const { return {get<1>(), get<2>(), get<3>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> gbab() const { return {get<1>(), get<2>(), get<3>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> gbaa() const { return {get<1>(), get<2>(), get<3>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> garr() const { return {get<1>(), get<3>(), get<0>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> garg() const { return {get<1>(), get<3>(), get<0>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> garb() const { return {get<1>(), get<3>(), get<0>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> gara() const { return {get<1>(), get<3>(), get<0>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> gagr() const { return {get<1>(), get<3>(), get<1>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> gagg() const { return {get<1>(), get<3>(), get<1>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> gagb() const { return {get<1>(), get<3>(), get<1>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> gaga() const { return {get<1>(), get<3>(), get<1>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> gabr() const { return {get<1>(), get<3>(), get<2>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> gabg() const { return {get<1>(), get<3>(), get<2>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> gabb() const { return {get<1>(), get<3>(), get<2>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> gaba() const { return {get<1>(), get<3>(), get<2>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> gaar() const { return {get<1>(), get<3>(), get<3>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> gaag() const { return {get<1>(), get<3>(), get<3>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> gaab() const { return {get<1>(), get<3>(), get<3>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> gaaa() const { return {get<1>(), get<3>(), get<3>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> brrr() const { return {get<2>(), get<0>(), get<0>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> brrg() const { return {get<2>(), get<0>(), get<0>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> brrb() const { return {get<2>(), get<0>(), get<0>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> brra() const { return {get<2>(), get<0>(), get<0>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> brgr() const { return {get<2>(), get<0>(), get<1>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> brgg() const { return {get<2>(), get<0>(), get<1>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> brgb() const { return {get<2>(), get<0>(), get<1>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> brga() const { return {get<2>(), get<0>(), get<1>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> brbr() const { return {get<2>(), get<0>(), get<2>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> brbg() const { return {get<2>(), get<0>(), get<2>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> brbb() const { return {get<2>(), get<0>(), get<2>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> brba() const { return {get<2>(), get<0>(), get<2>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> brar() const { return {get<2>(), get<0>(), get<3>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> brag() const { return {get<2>(), get<0>(), get<3>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> brab() const { return {get<2>(), get<0>(), get<3>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> braa() const { return {get<2>(), get<0>(), get<3>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> bgrr() const { return {get<2>(), get<1>(), get<0>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> bgrg() const { return {get<2>(), get<1>(), get<0>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> bgrb() const { return {get<2>(), get<1>(), get<0>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> bgra() const { return {get<2>(), get<1>(), get<0>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> bggr() const { return {get<2>(), get<1>(), get<1>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> bggg() const { return {get<2>(), get<1>(), get<1>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> bggb() const { return {get<2>(), get<1>(), get<1>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> bgga() const { return {get<2>(), get<1>(), get<1>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> bgbr() const { return {get<2>(), get<1>(), get<2>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> bgbg() const { return {get<2>(), get<1>(), get<2>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> bgbb() const { return {get<2>(), get<1>(), get<2>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> bgba() const { return {get<2>(), get<1>(), get<2>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> bgar() const { return {get<2>(), get<1>(), get<3>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> bgag() const { return {get<2>(), get<1>(), get<3>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> bgab() const { return {get<2>(), get<1>(), get<3>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> bgaa() const { return {get<2>(), get<1>(), get<3>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> bbrr() const { return {get<2>(), get<2>(), get<0>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> bbrg() const { return {get<2>(), get<2>(), get<0>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> bbrb() const { return {get<2>(), get<2>(), get<0>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> bbra() const { return {get<2>(), get<2>(), get<0>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> bbgr() const { return {get<2>(), get<2>(), get<1>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> bbgg() const { return {get<2>(), get<2>(), get<1>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> bbgb() const { return {get<2>(), get<2>(), get<1>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> bbga() const { return {get<2>(), get<2>(), get<1>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> bbbr() const { return {get<2>(), get<2>(), get<2>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> bbbg() const { return {get<2>(), get<2>(), get<2>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> bbbb() const { return {get<2>(), get<2>(), get<2>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> bbba() const { return {get<2>(), get<2>(), get<2>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> bbar() const { return {get<2>(), get<2>(), get<3>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> bbag() const { return {get<2>(), get<2>(), get<3>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> bbab() const { return {get<2>(), get<2>(), get<3>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> bbaa() const { return {get<2>(), get<2>(), get<3>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> barr() const { return {get<2>(), get<3>(), get<0>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> barg() const { return {get<2>(), get<3>(), get<0>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> barb() const { return {get<2>(), get<3>(), get<0>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> bara() const { return {get<2>(), get<3>(), get<0>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> bagr() const { return {get<2>(), get<3>(), get<1>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> bagg() const { return {get<2>(), get<3>(), get<1>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> bagb() const { return {get<2>(), get<3>(), get<1>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> baga() const { return {get<2>(), get<3>(), get<1>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> babr() const { return {get<2>(), get<3>(), get<2>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> babg() const { return {get<2>(), get<3>(), get<2>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> babb() const { return {get<2>(), get<3>(), get<2>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> baba() const { return {get<2>(), get<3>(), get<2>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> baar() const { return {get<2>(), get<3>(), get<3>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> baag() const { return {get<2>(), get<3>(), get<3>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> baab() const { return {get<2>(), get<3>(), get<3>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> baaa() const { return {get<2>(), get<3>(), get<3>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> arrr() const { return {get<3>(), get<0>(), get<0>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> arrg() const { return {get<3>(), get<0>(), get<0>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> arrb() const { return {get<3>(), get<0>(), get<0>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> arra() const { return {get<3>(), get<0>(), get<0>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> argr() const { return {get<3>(), get<0>(), get<1>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> argg() const { return {get<3>(), get<0>(), get<1>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> argb() const { return {get<3>(), get<0>(), get<1>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> arga() const { return {get<3>(), get<0>(), get<1>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> arbr() const { return {get<3>(), get<0>(), get<2>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> arbg() const { return {get<3>(), get<0>(), get<2>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> arbb() const { return {get<3>(), get<0>(), get<2>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> arba() const { return {get<3>(), get<0>(), get<2>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> arar() const { return {get<3>(), get<0>(), get<3>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> arag() const { return {get<3>(), get<0>(), get<3>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> arab() const { return {get<3>(), get<0>(), get<3>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> araa() const { return {get<3>(), get<0>(), get<3>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> agrr() const { return {get<3>(), get<1>(), get<0>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> agrg() const { return {get<3>(), get<1>(), get<0>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> agrb() const { return {get<3>(), get<1>(), get<0>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> agra() const { return {get<3>(), get<1>(), get<0>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> aggr() const { return {get<3>(), get<1>(), get<1>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> aggg() const { return {get<3>(), get<1>(), get<1>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> aggb() const { return {get<3>(), get<1>(), get<1>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> agga() const { return {get<3>(), get<1>(), get<1>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> agbr() const { return {get<3>(), get<1>(), get<2>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> agbg() const { return {get<3>(), get<1>(), get<2>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> agbb() const { return {get<3>(), get<1>(), get<2>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> agba() const { return {get<3>(), get<1>(), get<2>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> agar() const { return {get<3>(), get<1>(), get<3>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> agag() const { return {get<3>(), get<1>(), get<3>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> agab() const { return {get<3>(), get<1>(), get<3>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> agaa() const { return {get<3>(), get<1>(), get<3>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> abrr() const { return {get<3>(), get<2>(), get<0>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> abrg() const { return {get<3>(), get<2>(), get<0>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> abrb() const { return {get<3>(), get<2>(), get<0>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> abra() const { return {get<3>(), get<2>(), get<0>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> abgr() const { return {get<3>(), get<2>(), get<1>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> abgg() const { return {get<3>(), get<2>(), get<1>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> abgb() const { return {get<3>(), get<2>(), get<1>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> abga() const { return {get<3>(), get<2>(), get<1>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> abbr() const { return {get<3>(), get<2>(), get<2>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> abbg() const { return {get<3>(), get<2>(), get<2>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> abbb() const { return {get<3>(), get<2>(), get<2>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> abba() const { return {get<3>(), get<2>(), get<2>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> abar() const { return {get<3>(), get<2>(), get<3>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> abag() const { return {get<3>(), get<2>(), get<3>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> abab() const { return {get<3>(), get<2>(), get<3>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> abaa() const { return {get<3>(), get<2>(), get<3>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> aarr() const { return {get<3>(), get<3>(), get<0>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> aarg() const { return {get<3>(), get<3>(), get<0>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> aarb() const { return {get<3>(), get<3>(), get<0>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> aara() const { return {get<3>(), get<3>(), get<0>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> aagr() const { return {get<3>(), get<3>(), get<1>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> aagg() const { return {get<3>(), get<3>(), get<1>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> aagb() const { return {get<3>(), get<3>(), get<1>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> aaga() const { return {get<3>(), get<3>(), get<1>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> aabr() const { return {get<3>(), get<3>(), get<2>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> aabg() const { return {get<3>(), get<3>(), get<2>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> aabb() const { return {get<3>(), get<3>(), get<2>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> aaba() const { return {get<3>(), get<3>(), get<2>(), get<3>()}; }

        constexpr vec<4ull, scalar_type> aaar() const { return {get<3>(), get<3>(), get<3>(), get<0>()}; }
        constexpr vec<4ull, scalar_type> aaag() const { return {get<3>(), get<3>(), get<3>(), get<1>()}; }
        constexpr vec<4ull, scalar_type> aaab() const { return {get<3>(), get<3>(), get<3>(), get<2>()}; }
        constexpr vec<4ull, scalar_type> aaaa() const { return {get<3>(), get<3>(), get<3>(), get<3>()}; }

        /**
         * Returns u + v (component-wise).
         */
        friend constexpr vec_type operator+(vec_type u, const vec_type &v) {
            u += v;
            return u;
        }
        /**
         * Returns u - v (component-wise).
         */
        friend constexpr vec_type operator-(vec_type u, const vec_type &v) {
            u -= v;
            return u;
        }
        /**
         * Returns u * s (scalar multiplication).
         */
        friend constexpr vec_type operator*(vec_type u, const scalar_type s) {
            u *= s;
            return u;
        }
        /**
         * Returns s * u (scalar multiplication).
         */
        friend constexpr vec_type operator*(const scalar_type s, vec_type u) {
            u *= s;
            return u;
        }

        template <std::size_t... Is>
        constexpr vec_type& mul_components(const vec_type& v, std::index_sequence<Is...>) {
            ((get<Is>() *= v.template get<Is>()), ...);
            return *this;
        }

        constexpr vec_type& operator*=(const vec_type& v) {
            return mul_components(v, std::make_index_sequence<dimension_type_v>{});
        }

        friend constexpr vec_type operator*(vec_type a, const vec_type& b) {
            a *= b;
            return a;
        }
        template <std::size_t... Is>
        constexpr vec_type& div_components(const vec_type& v, std::index_sequence<Is...>) {
            ((get<Is>() /= v.template get<Is>()), ...);
            return *this;
        }

        constexpr vec_type& operator/=(const vec_type& v) {
            return div_components(v, std::make_index_sequence<dimension_type_v>{});
        }

        friend constexpr vec_type operator/(vec_type a, const vec_type& b) {
            a /= b;
            return a;
        }

        /**
         * Returns u / s (scalar division).
         */
        friend constexpr vec_type operator/(vec_type u, const scalar_type s) {
            u /= s;
            return u;
        }

        friend constexpr vec_type operator-(vec_type u) {
            u.neg();
            return u;
        }
    };

    template <typename S, typename = std::enable_if_t<std::is_arithmetic_v<S>>>
    using vec2 = vec<2ull, S>;
    template <typename S, typename = std::enable_if_t<std::is_arithmetic_v<S>>>
    using vec3 = vec<3ull, S>;
    template <typename S, typename = std::enable_if_t<std::is_arithmetic_v<S>>>
    using vec4 = vec<4ull, S>;

    using vec2_f32 = vec2<float>;
    using vec3_f32 = vec3<float>;
    using vec4_f32 = vec4<float>;

    using vec2_f64 = vec2<double>;
    using vec3_f64 = vec3<double>;
    using vec4_f64 = vec4<double>;

    // template <std::size_t Dim, typename S>
    // template <typename... Ts>
    // inline vec<Dim, S>::vec(Ts &&...ts) : components{std::forward}

    // template <std::size_t Dim, typename S>
    // template <typename... Ts>
    // inline constexpr vec<Dim, S>::vec(Ts &&...ts) : components{std::forward<Ts>(ts)...} {
    //     static_assert(sizeof...(Ts) == dimension_type_v, "static error: the number of arguments in vec<Dim, S>() must be equal to the dimension of the vector");
    // }

    template <std::size_t Dim, typename S>
    template <std::size_t I>
    inline constexpr vec<Dim, S>::scalar_type &vec<Dim, S>::get() {
        return std::get<I>(components);
    }
    template <std::size_t Dim, typename S>
    template <std::size_t I>
    inline constexpr const vec<Dim, S>::scalar_type &vec<Dim, S>::get() const {
        return std::get<I>(components);
    }
    
    template <std::size_t Dim, typename S>
    template <std::size_t... Is>
    inline constexpr vec<Dim, S>::scalar_type vec<Dim, S>::dot(const vec_type &v, std::index_sequence<Is...>) const {
        scalar_type sum{0};
        ((sum += get<Is>() * v.template get<Is>()), ...);
        return sum;
    }
    template <std::size_t Dim, typename S>
    inline constexpr vec<Dim, S>::scalar_type vec<Dim, S>::dot(const vec_type &v) const
    {
        return dot(v, std::make_index_sequence<dimension_type_v>{});
    }
    template <std::size_t Dim, typename S>
    inline constexpr vec<3ull, typename vec<Dim, S>::scalar_type> vec<Dim, S>::cross(const vec_type &v) const {
        static_assert(Dim == 3ull, "static error: cross product is only defined for 3-dimensional vectors");
        return vec_type{
            get<1>() * v.template get<2>() - get<2>() * v.template get<1>(),
            get<2>() * v.template get<0>() - get<0>() * v.template get<2>(),
            get<0>() * v.template get<1>() - get<1>() * v.template get<0>()
        };
    }
    
    template <std::size_t Dim, typename S>
    inline constexpr vec<Dim, S>::scalar_type vec<Dim, S>::dot(const vec_type &u, const vec_type &v) {
        return u.dot(v);
    }
    template <std::size_t Dim, typename S>
    inline constexpr vec<3ull, typename vec<Dim, S>::scalar_type> vec<Dim, S>::cross(const vec_type &u, const vec_type &v) {
        return u.cross(v);
    }
    
    template <std::size_t Dim, typename S>
    inline constexpr vec<Dim, S>::scalar_type vec<Dim, S>::norm_sqr() const {
        return dot(*this);
    }
    template <std::size_t Dim, typename S>
    inline typename vec<Dim, S>::scalar_type vec<Dim, S>::norm() const {
        return std::sqrt(norm_sqr());
    }

    
    template <std::size_t Dim, typename S>
    template <std::size_t... Is>
    inline constexpr vec<Dim, S>::vec_type vec<Dim, S>::normalized_from(const scalar_type norm, std::index_sequence<Is...>) const {
        return vec_type{
            get<Is>() / norm...
        };
    }
    template <std::size_t Dim, typename S>
    inline constexpr vec<Dim, S>::vec_type vec<Dim, S>::normalized_from(const scalar_type norm) const
    {
        return normalized_from(norm, std::make_index_sequence<dimension_type_v>{});
    }
    template <std::size_t Dim, typename S>
    inline vec<Dim, S>::vec_type vec<Dim, S>::normalized() const {
        return normalized_from(norm());
    }

    template <std::size_t Dim, typename S>
    inline constexpr vec<Dim, S>::vec_type vec<Dim, S>::normalized_from(const vec_type &v, const scalar_type norm) {
        return v.normalized_from(norm);
    }
    template <std::size_t Dim, typename S>
    inline vec<Dim, S>::vec_type vec<Dim, S>::normalized(const vec_type &v) {
        return v.normalized();
    }


    template <std::size_t Dim, typename S>
    template <std::size_t... Is>
    inline constexpr vec<Dim, S>::vec_type &vec<Dim, S>::add(const vec_type &v, std::index_sequence<Is...>) {
        ((get<Is>() += v.template get<Is>()), ...);
        return *this;
    }
    template <std::size_t Dim, typename S>
    inline constexpr vec<Dim, S>::vec_type &vec<Dim, S>::operator+=(const vec_type &v) {
        return add(v, std::make_index_sequence<dimension_type_v>{});
    }

    template <std::size_t Dim, typename S>
    template <std::size_t... Is>
    inline constexpr vec<Dim, S>::vec_type &vec<Dim, S>::sub(const vec_type &v, std::index_sequence<Is...>) {
        ((get<Is>() -= v.template get<Is>()), ...);
        return *this;
    }
    template <std::size_t Dim, typename S>
    inline constexpr vec<Dim, S>::vec_type &vec<Dim, S>::operator-=(const vec_type &v) {
        return sub(v, std::make_index_sequence<dimension_type_v>{});
    }

    template <std::size_t Dim, typename S>
    template <std::size_t... Is>
    inline constexpr vec<Dim, S>::vec_type &vec<Dim, S>::mul(const scalar_type s, std::index_sequence<Is...>) {
        ((get<Is>() *= s), ...);
        return *this;
    }
    template <std::size_t Dim, typename S>
    inline constexpr vec<Dim, S>::vec_type &vec<Dim, S>::operator*=(const scalar_type s) {
        return mul(s, std::make_index_sequence<dimension_type_v>{});
    }

    template <std::size_t Dim, typename S>
    template <std::size_t... Is>
    inline constexpr vec<Dim, S>::vec_type &vec<Dim, S>::div(const scalar_type s, std::index_sequence<Is...>) {
        ((get<Is>() /= s), ...);
        return *this;
    }
    template <std::size_t Dim, typename S>
    inline constexpr vec<Dim, S>::vec_type &vec<Dim, S>::operator/=(const scalar_type s)
    {
        return div(s, std::make_index_sequence<dimension_type_v>{});
    }
    template <std::size_t Dim, typename S>
    template <std::size_t... Is>
    inline constexpr vec<Dim, S>::vec_type &vec<Dim, S>::neg(std::index_sequence<Is...>) {
        ((get<Is>() = -get<Is>()), ...);
        return *this;
    }
    template <std::size_t Dim, typename S>
    inline constexpr vec<Dim, S>::vec_type &vec<Dim, S>::neg() {
        return neg(std::make_index_sequence<dimension_type_v>{});
    }


    template<std::size_t Dim, typename S>
    template <std::size_t ...Is>
    constexpr bool vec<Dim, S>::eq(const vec_type &v, std::index_sequence<Is...>) const {
        return ((get<Is>() == v.template get<Is>()) && ...);
    }
    template<std::size_t Dim, typename S>
    constexpr bool vec<Dim, S>::eq(const vec_type &v) const {
        return eq(v, std::make_index_sequence<dimension_type_v>{});
    }


    template <std::size_t Dim, typename S>
    inline constexpr bool vec<Dim, S>::operator==(const vec_type &other) const {
        return this->eq(other);
    }
    template <std::size_t Dim, typename S>
    inline constexpr bool vec<Dim, S>::operator!=(const vec_type &other) const {
        return !(*this == other);
    }

    // template <std::size_t Dim, typename S>
    // template <std::size_t ...Is>
    // constexpr auto vec<Dim, S>::spaceship(const vec_type &v, std::index_sequence<Is...>) const {
    //     return (
    //         ((get<Is>() < v.template get<Is>())
    //             ? std::strong_ordering::less
    //             : (get<Is>() > v.template get<Is>())
    //                 ? std::strong_ordering::greater
    //                 : std::strong_ordering::equal)
    //         && ... 
    //     );
    // }
    // template <std::size_t Dim, typename S>
    // constexpr auto vec<Dim, S>::spaceship(const vec_type &v) const {
    //     return spaceship(v, std::make_index_sequence<dimension_type_v>{});
    // }
    // template <std::size_t Dim, typename S>
    // inline constexpr auto vec<Dim, S>::operator<=>(const vec_type &other) const {
    //     return this->spaceship(other);
    // }

    template <std::size_t Dim, typename S>
    inline constexpr typename vec<Dim, S>::vec_type vec<Dim, S>::zero{};

    template <std::size_t Dim, typename S>
    inline constexpr typename vec<Dim, S>::vec_type vec<Dim, S>::one = [] {
        typename vec<Dim, S>::vec_type v{};
        for (auto& c : v.components) c = S(1);
        return v;
        }();

    template <std::size_t Dim, typename S>
    std::ostream& operator<<(std::ostream& os, const vec<Dim, S>& v) {
        os << "vec" << Dim << '(';
        for (std::size_t i = 0; i < Dim; ++i) {
            if (i > 0) os << ", ";
            os << v.components[i];
        }
        os << ')';
        return os;
    }


    inline constexpr vec2_f32 make_vec2_f32_zero() {
        return vec2_f32::zero;
    }
    inline constexpr vec2_f32 make_vec2_f32(const float x, const float y) {
        return vec2_f32{x, y};
    }
    inline constexpr vec3_f32 make_vec3_f32_zero() {
        return vec3_f32::zero;
    }
    inline constexpr vec3_f32 make_vec3_f32(const float x, const float y, const float z) {
        return vec3_f32{x, y, z};
    }
    inline constexpr vec4_f32 make_vec4_f32_zero() {
        return vec4_f32::zero;
    }
    inline constexpr vec4_f32 make_vec4_f32(const float x, const float y, const float z, const float w) {
        return vec4_f32{x, y, z, w};
    }
}

#endif
