/// @ref core
/// @file glm/detail/func_exponential_sh4.inl

#pragma once

#include "_sh4zam.hpp"

#if GLM_ARCH & GLM_ARCH_SH4ZAM_BIT

namespace glm{
namespace detail
{
	template<qualifier Q, bool Aligned>
	struct compute_sqrt<2, float, Q, Aligned>
	{
		GLM_FUNC_QUALIFIER static vec<2, float, Q> call(vec<2, float, Q> const& v)
		{
			return sh4::use_fast_fsrra<Q>::value
				? vec<2, float, Q>(shz_sqrtf_fsrra_safe(v.x), shz_sqrtf_fsrra_safe(v.y))
				: sh4::from_shz<Q>(shz_vec2_sqrtf(sh4::to_shz(v)));
		}
	};

	template<qualifier Q, bool Aligned>
	struct compute_sqrt<3, float, Q, Aligned>
	{
		GLM_FUNC_QUALIFIER static vec<3, float, Q> call(vec<3, float, Q> const& v)
		{
			return sh4::use_fast_fsrra<Q>::value
				? vec<3, float, Q>(shz_sqrtf_fsrra_safe(v.x), shz_sqrtf_fsrra_safe(v.y), shz_sqrtf_fsrra_safe(v.z))
				: sh4::from_shz<Q>(shz_vec3_sqrtf(sh4::to_shz(v)));
		}
	};

	template<qualifier Q, bool Aligned>
	struct compute_sqrt<4, float, Q, Aligned>
	{
		GLM_FUNC_QUALIFIER static vec<4, float, Q> call(vec<4, float, Q> const& v)
		{
			return sh4::use_fast_fsrra<Q>::value
				? vec<4, float, Q>(shz_sqrtf_fsrra_safe(v.x), shz_sqrtf_fsrra_safe(v.y), shz_sqrtf_fsrra_safe(v.z), shz_sqrtf_fsrra_safe(v.w))
				: sh4::from_shz<Q>(shz_vec4_sqrtf(sh4::to_shz(v)));
		}
	};

	template<qualifier Q, bool Aligned>
	struct compute_inversesqrt<2, float, Q, Aligned>
	{
		GLM_FUNC_QUALIFIER static vec<2, float, Q> call(vec<2, float, Q> const& v)
		{
			return sh4::use_fast_fsrra<Q>::value
				? vec<2, float, Q>(shz_inv_sqrtf_fsrra(v.x), shz_inv_sqrtf_fsrra(v.y))
				: sh4::from_shz<Q>(shz_vec2_inv_sqrtf(sh4::to_shz(v)));
		}
	};

	template<bool Aligned>
	struct compute_inversesqrt<2, float, lowp, Aligned>
	{
		GLM_FUNC_QUALIFIER static vec<2, float, lowp> call(vec<2, float, lowp> const& v)
		{
			return vec<2, float, lowp>(shz_inv_sqrtf_fsrra(v.x), shz_inv_sqrtf_fsrra(v.y));
		}
	};

	template<qualifier Q, bool Aligned>
	struct compute_inversesqrt<3, float, Q, Aligned>
	{
		GLM_FUNC_QUALIFIER static vec<3, float, Q> call(vec<3, float, Q> const& v)
		{
			return sh4::use_fast_fsrra<Q>::value
				? vec<3, float, Q>(shz_inv_sqrtf_fsrra(v.x), shz_inv_sqrtf_fsrra(v.y), shz_inv_sqrtf_fsrra(v.z))
				: sh4::from_shz<Q>(shz_vec3_inv_sqrtf(sh4::to_shz(v)));
		}
	};

	template<bool Aligned>
	struct compute_inversesqrt<3, float, lowp, Aligned>
	{
		GLM_FUNC_QUALIFIER static vec<3, float, lowp> call(vec<3, float, lowp> const& v)
		{
			return vec<3, float, lowp>(shz_inv_sqrtf_fsrra(v.x), shz_inv_sqrtf_fsrra(v.y), shz_inv_sqrtf_fsrra(v.z));
		}
	};

	template<qualifier Q, bool Aligned>
	struct compute_inversesqrt<4, float, Q, Aligned>
	{
		GLM_FUNC_QUALIFIER static vec<4, float, Q> call(vec<4, float, Q> const& v)
		{
			return sh4::use_fast_fsrra<Q>::value
				? vec<4, float, Q>(shz_inv_sqrtf_fsrra(v.x), shz_inv_sqrtf_fsrra(v.y), shz_inv_sqrtf_fsrra(v.z), shz_inv_sqrtf_fsrra(v.w))
				: sh4::from_shz<Q>(shz_vec4_inv_sqrtf(sh4::to_shz(v)));
		}
	};

	template<bool Aligned>
	struct compute_inversesqrt<4, float, lowp, Aligned>
	{
		GLM_FUNC_QUALIFIER static vec<4, float, lowp> call(vec<4, float, lowp> const& v)
		{
			return vec<4, float, lowp>(shz_inv_sqrtf_fsrra(v.x), shz_inv_sqrtf_fsrra(v.y), shz_inv_sqrtf_fsrra(v.z), shz_inv_sqrtf_fsrra(v.w));
		}
	};
}//namespace detail
}//namespace glm

#endif//GLM_ARCH & GLM_ARCH_SH4ZAM_BIT
