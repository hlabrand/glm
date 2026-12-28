/// @ref simd_sh4zam
/// @file glm/detail/_sh4zam.hpp

#pragma once

#include "qualifier.hpp"

#if GLM_ARCH & GLM_ARCH_SH4ZAM_BIT

namespace glm {
namespace sh4 {

	template<qualifier Q>
	struct use_fast_fsrra
	{
		static constexpr bool value =
#		if defined(GLM_FORCE_SH4ZAM_FAST)
			true;
#		else
			(Q == packed_lowp)
#			if GLM_CONFIG_ALIGNED_GENTYPES == GLM_ENABLE
			|| (Q == aligned_lowp)
#			endif
			;
#		endif
	};

	template<qualifier Q>
	struct use_fsca_trig
	{
		static constexpr bool value =
#		if defined(GLM_FORCE_SH4ZAM_FAST) || defined(GLM_FORCE_FAST_MATH)
			true;
#		else
			(Q == packed_lowp || Q == packed_mediump)
#			if GLM_CONFIG_ALIGNED_GENTYPES == GLM_ENABLE
			|| (Q == aligned_lowp || Q == aligned_mediump)
#			endif
			;
#		endif
	};

	template<qualifier Q>
	GLM_FUNC_QUALIFIER shz_vec2_t to_shz(vec<2, float, Q> const& v) noexcept
	{
		return shz_vec2_init(v.x, v.y);
	}

	template<qualifier Q>
	GLM_FUNC_QUALIFIER shz_vec3_t to_shz(vec<3, float, Q> const& v) noexcept
	{
		return shz_vec3_init(v.x, v.y, v.z);
	}

	template<qualifier Q>
	GLM_FUNC_QUALIFIER shz_vec4_t to_shz(vec<4, float, Q> const& v) noexcept
	{
		return shz_vec4_init(v.x, v.y, v.z, v.w);
	}

	template<qualifier Q>
	GLM_FUNC_QUALIFIER vec<2, float, Q> from_shz(shz_vec2_t v) noexcept
	{
		return vec<2, float, Q>(v.x, v.y);
	}

	template<qualifier Q>
	GLM_FUNC_QUALIFIER vec<3, float, Q> from_shz(shz_vec3_t v) noexcept
	{
		return vec<3, float, Q>(v.x, v.y, v.z);
	}

	template<qualifier Q>
	GLM_FUNC_QUALIFIER vec<4, float, Q> from_shz(shz_vec4_t v) noexcept
	{
		return vec<4, float, Q>(v.x, v.y, v.z, v.w);
	}

	template<qualifier Q>
	GLM_FUNC_QUALIFIER shz_quat_t to_shz_quat(qua<float, Q> const& q) noexcept
	{
		return shz_quat_init(q.w, q.x, q.y, q.z);
	}

	template<qualifier Q>
	GLM_FUNC_QUALIFIER qua<float, Q> from_shz_quat(shz_quat_t q) noexcept
	{
		return qua<float, Q>::wxyz(q.w, q.x, q.y, q.z);
	}

} // namespace sh4
} // namespace glm

#endif // GLM_ARCH & GLM_ARCH_SH4ZAM_BIT
