/// @ref ext_quaternion_common
/// @file glm/ext/quaternion_common_sh4.inl

#pragma once

#include "../detail/_sh4zam.hpp"
#include <type_traits>

#if GLM_ARCH & GLM_ARCH_SH4ZAM_BIT

namespace glm
{
	template<qualifier Q>
	GLM_FUNC_QUALIFIER GLM_CONSTEXPR qua<float, Q> inverse(qua<float, Q> const& q)
	{
		if (GLM_SH4_IS_CONST_EVAL())
			return conjugate(q) / dot(q, q);

		if (sh4::use_fast_fsrra<Q>::value)
			return sh4::from_shz_quat<Q>(shz_quat_inv(sh4::to_shz_quat(q)));

		float const invDot = 1.0f / dot(q, q);
		return qua<float, Q>::wxyz(q.w * invDot, -q.x * invDot, -q.y * invDot, -q.z * invDot);
	}

	template<qualifier Q>
	GLM_FUNC_QUALIFIER typename std::enable_if<sh4::use_fast_fsrra<Q>::value, qua<float, Q> >::type
	slerp(qua<float, Q> const& x, qua<float, Q> const& y, float a)
	{
		return sh4::from_shz_quat<Q>(
			shz_quat_slerp(sh4::to_shz_quat(y), sh4::to_shz_quat(x), 1.0f - a));
	}
}//namespace glm

#endif//GLM_ARCH & GLM_ARCH_SH4ZAM_BIT
