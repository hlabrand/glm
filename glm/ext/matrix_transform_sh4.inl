/// @ref ext_matrix_transform
/// @file glm/ext/matrix_transform_sh4.inl

#pragma once

#include "../detail/_sh4zam.hpp"
#include <cmath>
#include <type_traits>

#if GLM_ARCH & GLM_ARCH_SH4ZAM_BIT

namespace glm
{
	template<qualifier Q>
	GLM_FUNC_QUALIFIER GLM_CONSTEXPR mat<4, 4, float, Q> translate(
		mat<4, 4, float, Q> const& m,
		vec<3, float, Q> const& v)
	{
		if (GLM_SH4_IS_CONST_EVAL())
		{
			mat<4, 4, float, Q> Result(m);
			Result[3] = m[0] * v.x + m[1] * v.y + m[2] * v.z + m[3];
			return Result;
		}

		mat<4, 4, float, Q> Result;
		sh4::mat4_bridge<Q>::xmtrx_load(m);
#	if SHZ_BACKEND == SHZ_SH4
		shz_xmtrx_translate(v.x, v.y, v.z);
#	else
		shz_xmtrx_write_col(3, shz_xmtrx_transform_vec4(shz_vec4_init(v.x, v.y, v.z, 1.0f)));
#	endif
		sh4::mat4_bridge<Q>::xmtrx_store(Result);
		return Result;
	}

	template<qualifier Q>
	GLM_FUNC_QUALIFIER mat<4, 4, float, Q> rotate(
		mat<4, 4, float, Q> const& m,
		float angle,
		vec<3, float, Q> const& v)
	{
		if (sh4::use_fsca_trig<Q>::value)
		{
			mat<4, 4, float, Q> Result;
			sh4::mat4_bridge<Q>::xmtrx_load(m);
			shz_xmtrx_rotate(angle, v.x, v.y, v.z);
			sh4::mat4_bridge<Q>::xmtrx_store(Result);
			return Result;
		}

		float const c = std::cos(angle);
		float const s = std::sin(angle);

		vec<3, float, Q> const axis(normalize(v));
		vec<3, float, Q> const temp((1.0f - c) * axis);

		sh4::mat4_bridge<Q>::xmtrx_load(m);

		mat<4, 4, float, Q> Result;
		Result[0] = sh4::from_shz<Q>(shz_xmtrx_transform_vec4(shz_vec4_init(
			c + temp.x * axis.x,
			temp.x * axis.y + s * axis.z,
			temp.x * axis.z - s * axis.y,
			0.0f)));
		Result[1] = sh4::from_shz<Q>(shz_xmtrx_transform_vec4(shz_vec4_init(
			temp.y * axis.x - s * axis.z,
			c + temp.y * axis.y,
			temp.y * axis.z + s * axis.x,
			0.0f)));
		Result[2] = sh4::from_shz<Q>(shz_xmtrx_transform_vec4(shz_vec4_init(
			temp.z * axis.x + s * axis.y,
			temp.z * axis.y - s * axis.x,
			c + temp.z * axis.z,
			0.0f)));
		Result[3] = m[3];
		return Result;
	}

	template<qualifier Q>
	GLM_FUNC_QUALIFIER mat<4, 4, float, Q> scale(
		mat<4, 4, float, Q> const& m,
		vec<3, float, Q> const& v)
	{
		mat<4, 4, float, Q> Result;
		sh4::mat4_bridge<Q>::xmtrx_load(m);
		shz_xmtrx_scale(v.x, v.y, v.z);
		sh4::mat4_bridge<Q>::xmtrx_store(Result);
		return Result;
	}

	template<qualifier Q>
	GLM_FUNC_QUALIFIER typename std::enable_if<sh4::use_fast_fsrra<Q>::value, mat<4, 4, float, Q> >::type
	lookAtRH(
		vec<3, float, Q> const& eye,
		vec<3, float, Q> const& center,
		vec<3, float, Q> const& up)
	{
		mat<4, 4, float, Q> Result;
		shz_xmtrx_init_lookat(sh4::to_shz(eye), sh4::to_shz(center), sh4::to_shz(up));
		sh4::mat4_bridge<Q>::xmtrx_store(Result);
		return Result;
	}
}//namespace glm

#endif//GLM_ARCH & GLM_ARCH_SH4ZAM_BIT
