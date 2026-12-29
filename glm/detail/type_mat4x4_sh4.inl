/// @ref core
/// @file glm/detail/type_mat4x4_sh4.inl

#pragma once

#include "_sh4zam.hpp"

#if GLM_ARCH & GLM_ARCH_SH4ZAM_BIT

namespace glm
{
namespace detail
{
	template<qualifier Q, bool Aligned>
	GLM_FUNC_QUALIFIER GLM_CONSTEXPR static mat<4, 4, float, Q> mul4x4_sh4(
		mat<4, 4, float, Q> const& m1,
		mat<4, 4, float, Q> const& m2)
	{
		if (GLM_SH4_IS_CONST_EVAL())
		{
			return mat<4, 4, float, Q>(
				m1[0].x * m2[0].x + m1[1].x * m2[0].y + m1[2].x * m2[0].z + m1[3].x * m2[0].w,
				m1[0].y * m2[0].x + m1[1].y * m2[0].y + m1[2].y * m2[0].z + m1[3].y * m2[0].w,
				m1[0].z * m2[0].x + m1[1].z * m2[0].y + m1[2].z * m2[0].z + m1[3].z * m2[0].w,
				m1[0].w * m2[0].x + m1[1].w * m2[0].y + m1[2].w * m2[0].z + m1[3].w * m2[0].w,

				m1[0].x * m2[1].x + m1[1].x * m2[1].y + m1[2].x * m2[1].z + m1[3].x * m2[1].w,
				m1[0].y * m2[1].x + m1[1].y * m2[1].y + m1[2].y * m2[1].z + m1[3].y * m2[1].w,
				m1[0].z * m2[1].x + m1[1].z * m2[1].y + m1[2].z * m2[1].z + m1[3].z * m2[1].w,
				m1[0].w * m2[1].x + m1[1].w * m2[1].y + m1[2].w * m2[1].z + m1[3].w * m2[1].w,

				m1[0].x * m2[2].x + m1[1].x * m2[2].y + m1[2].x * m2[2].z + m1[3].x * m2[2].w,
				m1[0].y * m2[2].x + m1[1].y * m2[2].y + m1[2].y * m2[2].z + m1[3].y * m2[2].w,
				m1[0].z * m2[2].x + m1[1].z * m2[2].y + m1[2].z * m2[2].z + m1[3].z * m2[2].w,
				m1[0].w * m2[2].x + m1[1].w * m2[2].y + m1[2].w * m2[2].z + m1[3].w * m2[2].w,

				m1[0].x * m2[3].x + m1[1].x * m2[3].y + m1[2].x * m2[3].z + m1[3].x * m2[3].w,
				m1[0].y * m2[3].x + m1[1].y * m2[3].y + m1[2].y * m2[3].z + m1[3].y * m2[3].w,
				m1[0].z * m2[3].x + m1[1].z * m2[3].y + m1[2].z * m2[3].z + m1[3].z * m2[3].w,
				m1[0].w * m2[3].x + m1[1].w * m2[3].y + m1[2].w * m2[3].z + m1[3].w * m2[3].w);
		}

		mat<4, 4, float, Q> Result;
		sh4::mat4_bridge<Q, Aligned>::mul(Result, m1, m2);
		return Result;
	}

	template<qualifier Q>
	struct mul4x4<float, Q, true>
	{
		GLM_FUNC_QUALIFIER GLM_CONSTEXPR static mat<4, 4, float, Q> call(
			mat<4, 4, float, Q> const& m1,
			mat<4, 4, float, Q> const& m2)
		{
			return mul4x4_sh4<Q, true>(m1, m2);
		}
	};

	template<qualifier Q>
	struct mul4x4<float, Q, false>
	{
		GLM_FUNC_QUALIFIER GLM_CONSTEXPR static mat<4, 4, float, Q> call(
			mat<4, 4, float, Q> const& m1,
			mat<4, 4, float, Q> const& m2)
		{
			return mul4x4_sh4<Q, false>(m1, m2);
		}
	};
}//namespace detail

	template<qualifier Q>
	GLM_FUNC_QUALIFIER GLM_CONSTEXPR typename mat<4, 4, float, Q>::col_type operator*
	(
		mat<4, 4, float, Q> const& m,
		typename mat<4, 4, float, Q>::row_type const& v
	)
	{
		if (GLM_SH4_IS_CONST_EVAL())
		{
			return typename mat<4, 4, float, Q>::col_type(
				m[0].x * v.x + m[1].x * v.y + m[2].x * v.z + m[3].x * v.w,
				m[0].y * v.x + m[1].y * v.y + m[2].y * v.z + m[3].y * v.w,
				m[0].z * v.x + m[1].z * v.y + m[2].z * v.z + m[3].z * v.w,
				m[0].w * v.x + m[1].w * v.y + m[2].w * v.z + m[3].w * v.w);
		}

		sh4::mat4_bridge<Q>::xmtrx_load(m);
		return sh4::from_shz<Q>(shz_xmtrx_transform_vec4(sh4::to_shz(v)));
	}

	template<qualifier Q>
	GLM_FUNC_QUALIFIER GLM_CONSTEXPR typename mat<4, 4, float, Q>::row_type operator*
	(
		typename mat<4, 4, float, Q>::col_type const& v,
		mat<4, 4, float, Q> const& m
	)
	{
		if (GLM_SH4_IS_CONST_EVAL())
		{
			return typename mat<4, 4, float, Q>::row_type(
				m[0].x * v.x + m[0].y * v.y + m[0].z * v.z + m[0].w * v.w,
				m[1].x * v.x + m[1].y * v.y + m[1].z * v.z + m[1].w * v.w,
				m[2].x * v.x + m[2].y * v.y + m[2].z * v.z + m[2].w * v.w,
				m[3].x * v.x + m[3].y * v.y + m[3].z * v.z + m[3].w * v.w);
		}

		sh4::mat4_bridge<Q>::xmtrx_load_transpose(m);
		return sh4::from_shz<Q>(shz_xmtrx_transform_vec4(sh4::to_shz(v)));
	}
}//namespace glm

#endif//GLM_ARCH & GLM_ARCH_SH4ZAM_BIT
