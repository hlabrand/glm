/// @ref ext_quaternion_trigonometric
/// @file glm/ext/quaternion_trigonometric_sh4.inl

#pragma once

#include "../detail/_sh4zam.hpp"
#include <type_traits>

#if GLM_ARCH & GLM_ARCH_SH4ZAM_BIT

namespace glm
{
	template<qualifier Q>
	GLM_FUNC_QUALIFIER typename std::enable_if<sh4::use_fsca_trig<Q>::value, float>::type
	angle(qua<float, Q> const& x)
	{
		return shz_quat_angle(sh4::to_shz_quat(x));
	}

	template<qualifier Q>
	GLM_FUNC_QUALIFIER typename std::enable_if<sh4::use_fast_fsrra<Q>::value, vec<3, float, Q> >::type
	axis(qua<float, Q> const& x)
	{
		float const tmp1 = 1.0f - x.w * x.w;
		if (tmp1 <= 0.0f)
			return vec<3, float, Q>(0.0f, 0.0f, 1.0f);

		float const tmp2 = shz_inv_sqrtf(tmp1);
		return vec<3, float, Q>(x.x * tmp2, x.y * tmp2, x.z * tmp2);
	}

	template<qualifier Q>
	GLM_FUNC_QUALIFIER typename std::enable_if<sh4::use_fsca_trig<Q>::value, qua<float, Q> >::type
	angleAxis(float const& angle, vec<3, float, Q> const& v)
	{
		return sh4::from_shz_quat<Q>(shz_quat_from_axis_angle(sh4::to_shz(v), angle));
	}
}//namespace glm

#endif//GLM_ARCH & GLM_ARCH_SH4ZAM_BIT
