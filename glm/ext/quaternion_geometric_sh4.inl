/// @ref ext_quaternion_geometric
/// @file glm/ext/quaternion_geometric_sh4.inl

#pragma once

#include "../detail/_sh4zam.hpp"
#include <type_traits>

#if GLM_ARCH & GLM_ARCH_SH4ZAM_BIT

namespace glm
{
	template<qualifier Q>
	GLM_FUNC_QUALIFIER typename std::enable_if<sh4::use_fast_fsrra<Q>::value, qua<float, Q> >::type
	normalize(qua<float, Q> const& q)
	{
		return sh4::from_shz_quat<Q>(shz_quat_normalize_safe(sh4::to_shz_quat(q)));
	}

	template<qualifier Q>
	GLM_FUNC_QUALIFIER GLM_CONSTEXPR qua<float, Q> cross(qua<float, Q> const& q1, qua<float, Q> const& q2)
	{
		return q1 * q2;
	}
}//namespace glm

#endif//GLM_ARCH & GLM_ARCH_SH4ZAM_BIT
