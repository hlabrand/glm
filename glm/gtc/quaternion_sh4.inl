/// @ref gtc_quaternion
/// @file glm/gtc/quaternion_sh4.inl

#pragma once

#include "../detail/_sh4zam.hpp"
#include <cstring>
#include <type_traits>

#if GLM_ARCH & GLM_ARCH_SH4ZAM_BIT

namespace glm
{
	template<qualifier Q>
	GLM_FUNC_QUALIFIER mat<4, 4, float, Q> mat4_cast(qua<float, Q> const& q)
	{
		mat<4, 4, float, Q> Result;
		shz_xmtrx_init_rotation_quat(sh4::to_shz_quat(q));
		sh4::mat4_bridge<Q>::xmtrx_store(Result);
		return Result;
	}

	template<qualifier Q>
	GLM_FUNC_QUALIFIER typename std::enable_if<sh4::use_fast_fsrra<Q>::value, qua<float, Q> >::type
	quat_cast(mat<4, 4, float, Q> const& m4)
	{
		if (detail::is_aligned<Q>::value)
		{
			return sh4::from_shz_quat<Q>(
				shz_mat4x4_get_rotation_quat(reinterpret_cast<shz_mat4x4_t const*>(&m4)));
		}

		shz_mat4x4_t tmp;
		std::memcpy(&tmp, &m4[0].x, sizeof(tmp));
		return sh4::from_shz_quat<Q>(shz_mat4x4_get_rotation_quat(&tmp));
	}
}//namespace glm

#endif//GLM_ARCH & GLM_ARCH_SH4ZAM_BIT
