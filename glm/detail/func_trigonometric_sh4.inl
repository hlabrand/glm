/// @ref core
/// @file glm/detail/func_trigonometric_sh4.inl

#pragma once

#include "_sh4zam.hpp"
#include "_vectorize.hpp"
#include <type_traits>

#if GLM_ARCH & GLM_ARCH_SH4ZAM_BIT

namespace glm
{
	template<length_t L, qualifier Q>
	GLM_FUNC_QUALIFIER typename std::enable_if<sh4::use_fsca_trig<Q>::value, vec<L, float, Q> >::type
	sin(vec<L, float, Q> const& v)
	{
		return detail::functor1<vec, L, float, float, Q>::call(
			[](float x) { return shz_sinf(x); }, v);
	}

	template<length_t L, qualifier Q>
	GLM_FUNC_QUALIFIER typename std::enable_if<sh4::use_fsca_trig<Q>::value, vec<L, float, Q> >::type
	cos(vec<L, float, Q> const& v)
	{
		return detail::functor1<vec, L, float, float, Q>::call(
			[](float x) { return shz_cosf(x); }, v);
	}

	template<length_t L, qualifier Q>
	GLM_FUNC_QUALIFIER typename std::enable_if<sh4::use_fsca_trig<Q>::value, vec<L, float, Q> >::type
	tan(vec<L, float, Q> const& v)
	{
		return detail::functor1<vec, L, float, float, Q>::call(
			[](float x) { return shz_tanf(x); }, v);
	}

	template<length_t L, qualifier Q>
	GLM_FUNC_QUALIFIER typename std::enable_if<sh4::use_fsca_trig<Q>::value, vec<L, float, Q> >::type
	asin(vec<L, float, Q> const& v)
	{
		return detail::functor1<vec, L, float, float, Q>::call(
			[](float x) { return shz_asinf(x); }, v);
	}

	template<length_t L, qualifier Q>
	GLM_FUNC_QUALIFIER typename std::enable_if<sh4::use_fsca_trig<Q>::value, vec<L, float, Q> >::type
	acos(vec<L, float, Q> const& v)
	{
		return detail::functor1<vec, L, float, float, Q>::call(
			[](float x) { return shz_acosf(x); }, v);
	}

#if defined(GLM_FORCE_SH4ZAM_FAST) || defined(GLM_FORCE_FAST_MATH)
	template<>
	GLM_FUNC_QUALIFIER float atan<float>(float y, float x)
	{
		return shz_atan2f(y, x);
	}
#endif

	template<length_t L, qualifier Q>
	GLM_FUNC_QUALIFIER typename std::enable_if<sh4::use_fsca_trig<Q>::value, vec<L, float, Q> >::type
	atan(vec<L, float, Q> const& y, vec<L, float, Q> const& x)
	{
		return detail::functor2<vec, L, float, Q>::call(
			[](float a, float b) { return shz_atan2f(a, b); }, y, x);
	}

	template<length_t L, qualifier Q>
	GLM_FUNC_QUALIFIER typename std::enable_if<sh4::use_fsca_trig<Q>::value, vec<L, float, Q> >::type
	atan(vec<L, float, Q> const& v)
	{
		return detail::functor1<vec, L, float, float, Q>::call(
			[](float x) { return shz_atanf(x); }, v);
	}

	template<length_t L, qualifier Q>
	GLM_FUNC_QUALIFIER typename std::enable_if<sh4::use_fsca_trig<Q>::value, vec<L, float, Q> >::type
	sinh(vec<L, float, Q> const& v)
	{
		return detail::functor1<vec, L, float, float, Q>::call(
			[](float x) { return shz_sinhf(x); }, v);
	}

	template<length_t L, qualifier Q>
	GLM_FUNC_QUALIFIER typename std::enable_if<sh4::use_fsca_trig<Q>::value, vec<L, float, Q> >::type
	cosh(vec<L, float, Q> const& v)
	{
		return detail::functor1<vec, L, float, float, Q>::call(
			[](float x) { return shz_coshf(x); }, v);
	}

	template<length_t L, qualifier Q>
	GLM_FUNC_QUALIFIER typename std::enable_if<sh4::use_fsca_trig<Q>::value, vec<L, float, Q> >::type
	tanh(vec<L, float, Q> const& v)
	{
		return detail::functor1<vec, L, float, float, Q>::call(
			[](float x) { return shz_tanhf(x); }, v);
	}

	template<length_t L, qualifier Q>
	GLM_FUNC_QUALIFIER typename std::enable_if<sh4::use_fsca_trig<Q>::value, vec<L, float, Q> >::type
	asinh(vec<L, float, Q> const& v)
	{
		return detail::functor1<vec, L, float, float, Q>::call(
			[](float x) { return shz_asinhf(x); }, v);
	}

	template<length_t L, qualifier Q>
	GLM_FUNC_QUALIFIER typename std::enable_if<sh4::use_fsca_trig<Q>::value, vec<L, float, Q> >::type
	acosh(vec<L, float, Q> const& v)
	{
		return detail::functor1<vec, L, float, float, Q>::call(
			[](float x) { return shz_acoshf(x); }, v);
	}

	template<length_t L, qualifier Q>
	GLM_FUNC_QUALIFIER typename std::enable_if<sh4::use_fsca_trig<Q>::value, vec<L, float, Q> >::type
	atanh(vec<L, float, Q> const& v)
	{
		return detail::functor1<vec, L, float, float, Q>::call(
			[](float x) { return shz_atanhf(x); }, v);
	}
}//namespace glm

#endif//GLM_ARCH & GLM_ARCH_SH4ZAM_BIT
