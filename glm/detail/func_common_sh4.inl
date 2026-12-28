/// @ref core
/// @file glm/detail/func_common_sh4.inl

#pragma once

#include "_sh4zam.hpp"

#if GLM_ARCH & GLM_ARCH_SH4ZAM_BIT

namespace glm{
namespace detail
{

	// abs
	template<qualifier Q, bool Aligned>
	struct compute_abs_vector<2, float, Q, Aligned>
	{
		GLM_FUNC_QUALIFIER GLM_CONSTEXPR static vec<2, float, Q> call(vec<2, float, Q> const& x)
		{
			if (GLM_SH4_IS_CONST_EVAL())
				return vec<2, float, Q>(__builtin_fabsf(x.x), __builtin_fabsf(x.y));
			return sh4::from_shz<Q>(shz_vec2_abs(sh4::to_shz(x)));
		}
	};

	template<qualifier Q, bool Aligned>
	struct compute_abs_vector<3, float, Q, Aligned>
	{
		GLM_FUNC_QUALIFIER GLM_CONSTEXPR static vec<3, float, Q> call(vec<3, float, Q> const& x)
		{
			if (GLM_SH4_IS_CONST_EVAL())
				return vec<3, float, Q>(__builtin_fabsf(x.x), __builtin_fabsf(x.y), __builtin_fabsf(x.z));
			return sh4::from_shz<Q>(shz_vec3_abs(sh4::to_shz(x)));
		}
	};

	template<qualifier Q, bool Aligned>
	struct compute_abs_vector<4, float, Q, Aligned>
	{
		GLM_FUNC_QUALIFIER GLM_CONSTEXPR static vec<4, float, Q> call(vec<4, float, Q> const& x)
		{
			if (GLM_SH4_IS_CONST_EVAL())
				return vec<4, float, Q>(__builtin_fabsf(x.x), __builtin_fabsf(x.y), __builtin_fabsf(x.z), __builtin_fabsf(x.w));
			return sh4::from_shz<Q>(shz_vec4_abs(sh4::to_shz(x)));
		}
	};

	// sign
	template<qualifier Q, bool Aligned>
	struct compute_sign<2, float, Q, true, Aligned>
	{
		GLM_FUNC_QUALIFIER static vec<2, float, Q> call(vec<2, float, Q> const& x)
		{
			return sh4::from_shz<Q>(shz_vec2_sign(sh4::to_shz(x)));
		}
	};

	template<qualifier Q, bool Aligned>
	struct compute_sign<3, float, Q, true, Aligned>
	{
		GLM_FUNC_QUALIFIER static vec<3, float, Q> call(vec<3, float, Q> const& x)
		{
			return sh4::from_shz<Q>(shz_vec3_sign(sh4::to_shz(x)));
		}
	};

	template<qualifier Q, bool Aligned>
	struct compute_sign<4, float, Q, true, Aligned>
	{
		GLM_FUNC_QUALIFIER static vec<4, float, Q> call(vec<4, float, Q> const& x)
		{
			return sh4::from_shz<Q>(shz_vec4_sign(sh4::to_shz(x)));
		}
	};

	// floor, ceil, round, trunc, fract
	template<qualifier Q, bool Aligned>
	struct compute_floor<2, float, Q, Aligned>
	{
		GLM_FUNC_QUALIFIER static vec<2, float, Q> call(vec<2, float, Q> const& x)
		{
			return sh4::from_shz<Q>(shz_vec2_floor(sh4::to_shz(x)));
		}
	};

	template<qualifier Q, bool Aligned>
	struct compute_floor<3, float, Q, Aligned>
	{
		GLM_FUNC_QUALIFIER static vec<3, float, Q> call(vec<3, float, Q> const& x)
		{
			return sh4::from_shz<Q>(shz_vec3_floor(sh4::to_shz(x)));
		}
	};

	template<qualifier Q, bool Aligned>
	struct compute_floor<4, float, Q, Aligned>
	{
		GLM_FUNC_QUALIFIER static vec<4, float, Q> call(vec<4, float, Q> const& x)
		{
			return sh4::from_shz<Q>(shz_vec4_floor(sh4::to_shz(x)));
		}
	};

	template<qualifier Q, bool Aligned>
	struct compute_ceil<2, float, Q, Aligned>
	{
		GLM_FUNC_QUALIFIER static vec<2, float, Q> call(vec<2, float, Q> const& x)
		{
			return sh4::from_shz<Q>(shz_vec2_ceil(sh4::to_shz(x)));
		}
	};

	template<qualifier Q, bool Aligned>
	struct compute_ceil<3, float, Q, Aligned>
	{
		GLM_FUNC_QUALIFIER static vec<3, float, Q> call(vec<3, float, Q> const& x)
		{
			return sh4::from_shz<Q>(shz_vec3_ceil(sh4::to_shz(x)));
		}
	};

	template<qualifier Q, bool Aligned>
	struct compute_ceil<4, float, Q, Aligned>
	{
		GLM_FUNC_QUALIFIER static vec<4, float, Q> call(vec<4, float, Q> const& x)
		{
			return sh4::from_shz<Q>(shz_vec4_ceil(sh4::to_shz(x)));
		}
	};

	template<qualifier Q, bool Aligned>
	struct compute_round<2, float, Q, Aligned>
	{
		GLM_FUNC_QUALIFIER static vec<2, float, Q> call(vec<2, float, Q> const& x)
		{
			return sh4::from_shz<Q>(shz_vec2_round(sh4::to_shz(x)));
		}
	};

	template<qualifier Q, bool Aligned>
	struct compute_round<3, float, Q, Aligned>
	{
		GLM_FUNC_QUALIFIER static vec<3, float, Q> call(vec<3, float, Q> const& x)
		{
			return sh4::from_shz<Q>(shz_vec3_round(sh4::to_shz(x)));
		}
	};

	template<qualifier Q, bool Aligned>
	struct compute_round<4, float, Q, Aligned>
	{
		GLM_FUNC_QUALIFIER static vec<4, float, Q> call(vec<4, float, Q> const& x)
		{
			return sh4::from_shz<Q>(shz_vec4_round(sh4::to_shz(x)));
		}
	};

	template<qualifier Q, bool Aligned>
	struct compute_trunc<2, float, Q, Aligned>
	{
		GLM_FUNC_QUALIFIER static vec<2, float, Q> call(vec<2, float, Q> const& x)
		{
			return vec<2, float, Q>(shz_truncf(x.x), shz_truncf(x.y));
		}
	};

	template<qualifier Q, bool Aligned>
	struct compute_trunc<3, float, Q, Aligned>
	{
		GLM_FUNC_QUALIFIER static vec<3, float, Q> call(vec<3, float, Q> const& x)
		{
			return vec<3, float, Q>(shz_truncf(x.x), shz_truncf(x.y), shz_truncf(x.z));
		}
	};

	template<qualifier Q, bool Aligned>
	struct compute_trunc<4, float, Q, Aligned>
	{
		GLM_FUNC_QUALIFIER static vec<4, float, Q> call(vec<4, float, Q> const& x)
		{
			return vec<4, float, Q>(shz_truncf(x.x), shz_truncf(x.y), shz_truncf(x.z), shz_truncf(x.w));
		}
	};

	template<qualifier Q, bool Aligned>
	struct compute_fract<2, float, Q, Aligned>
	{
		GLM_FUNC_QUALIFIER static vec<2, float, Q> call(vec<2, float, Q> const& x)
		{
			return sh4::from_shz<Q>(shz_vec2_fract(sh4::to_shz(x)));
		}
	};

	template<qualifier Q, bool Aligned>
	struct compute_fract<3, float, Q, Aligned>
	{
		GLM_FUNC_QUALIFIER static vec<3, float, Q> call(vec<3, float, Q> const& x)
		{
			return sh4::from_shz<Q>(shz_vec3_fract(sh4::to_shz(x)));
		}
	};

	template<qualifier Q, bool Aligned>
	struct compute_fract<4, float, Q, Aligned>
	{
		GLM_FUNC_QUALIFIER static vec<4, float, Q> call(vec<4, float, Q> const& x)
		{
			return sh4::from_shz<Q>(shz_vec4_fract(sh4::to_shz(x)));
		}
	};

	// fma
	template<qualifier Q, bool Aligned>
	struct compute_fma<2, float, Q, Aligned>
	{
		GLM_FUNC_QUALIFIER static vec<2, float, Q> call(vec<2, float, Q> const& a, vec<2, float, Q> const& b, vec<2, float, Q> const& c)
		{
			return vec<2, float, Q>(shz_fmaf(a.x, b.x, c.x), shz_fmaf(a.y, b.y, c.y));
		}
	};

	template<qualifier Q, bool Aligned>
	struct compute_fma<3, float, Q, Aligned>
	{
		GLM_FUNC_QUALIFIER static vec<3, float, Q> call(vec<3, float, Q> const& a, vec<3, float, Q> const& b, vec<3, float, Q> const& c)
		{
			return vec<3, float, Q>(shz_fmaf(a.x, b.x, c.x), shz_fmaf(a.y, b.y, c.y), shz_fmaf(a.z, b.z, c.z));
		}
	};

	template<qualifier Q, bool Aligned>
	struct compute_fma<4, float, Q, Aligned>
	{
		GLM_FUNC_QUALIFIER static vec<4, float, Q> call(vec<4, float, Q> const& a, vec<4, float, Q> const& b, vec<4, float, Q> const& c)
		{
			return vec<4, float, Q>(shz_fmaf(a.x, b.x, c.x), shz_fmaf(a.y, b.y, c.y), shz_fmaf(a.z, b.z, c.z), shz_fmaf(a.w, b.w, c.w));
		}
	};

	// mix (scalar & vector interpolator)
	template<qualifier Q, bool Aligned>
	struct compute_mix_scalar<2, float, float, Q, Aligned>
	{
		GLM_FUNC_QUALIFIER GLM_CONSTEXPR static vec<2, float, Q> call(vec<2, float, Q> const& x, vec<2, float, Q> const& y, float const& a)
		{
			if (GLM_SH4_IS_CONST_EVAL())
				return vec<2, float, Q>(x.x + a * (y.x - x.x), x.y + a * (y.y - x.y));
			return sh4::from_shz<Q>(shz_vec2_lerp(sh4::to_shz(x), sh4::to_shz(y), a));
		}
	};

	template<qualifier Q, bool Aligned>
	struct compute_mix_scalar<3, float, float, Q, Aligned>
	{
		GLM_FUNC_QUALIFIER GLM_CONSTEXPR static vec<3, float, Q> call(vec<3, float, Q> const& x, vec<3, float, Q> const& y, float const& a)
		{
			if (GLM_SH4_IS_CONST_EVAL())
				return vec<3, float, Q>(x.x + a * (y.x - x.x), x.y + a * (y.y - x.y), x.z + a * (y.z - x.z));
			return sh4::from_shz<Q>(shz_vec3_lerp(sh4::to_shz(x), sh4::to_shz(y), a));
		}
	};

	template<qualifier Q, bool Aligned>
	struct compute_mix_scalar<4, float, float, Q, Aligned>
	{
		GLM_FUNC_QUALIFIER GLM_CONSTEXPR static vec<4, float, Q> call(vec<4, float, Q> const& x, vec<4, float, Q> const& y, float const& a)
		{
			if (GLM_SH4_IS_CONST_EVAL())
				return vec<4, float, Q>(x.x + a * (y.x - x.x), x.y + a * (y.y - x.y), x.z + a * (y.z - x.z), x.w + a * (y.w - x.w));
			return sh4::from_shz<Q>(shz_vec4_lerp(sh4::to_shz(x), sh4::to_shz(y), a));
		}
	};

	template<qualifier Q, bool Aligned>
	struct compute_mix_vector<2, float, float, Q, Aligned>
	{
		GLM_FUNC_QUALIFIER GLM_CONSTEXPR static vec<2, float, Q> call(vec<2, float, Q> const& x, vec<2, float, Q> const& y, vec<2, float, Q> const& a)
		{
			if (GLM_SH4_IS_CONST_EVAL())
				return vec<2, float, Q>(x.x + a.x * (y.x - x.x), x.y + a.y * (y.y - x.y));
			return vec<2, float, Q>(shz_lerpf(x.x, y.x, a.x), shz_lerpf(x.y, y.y, a.y));
		}
	};

	template<qualifier Q, bool Aligned>
	struct compute_mix_vector<3, float, float, Q, Aligned>
	{
		GLM_FUNC_QUALIFIER GLM_CONSTEXPR static vec<3, float, Q> call(vec<3, float, Q> const& x, vec<3, float, Q> const& y, vec<3, float, Q> const& a)
		{
			if (GLM_SH4_IS_CONST_EVAL())
				return vec<3, float, Q>(x.x + a.x * (y.x - x.x), x.y + a.y * (y.y - x.y), x.z + a.z * (y.z - x.z));
			return vec<3, float, Q>(shz_lerpf(x.x, y.x, a.x), shz_lerpf(x.y, y.y, a.y), shz_lerpf(x.z, y.z, a.z));
		}
	};

	template<qualifier Q, bool Aligned>
	struct compute_mix_vector<4, float, float, Q, Aligned>
	{
		GLM_FUNC_QUALIFIER GLM_CONSTEXPR static vec<4, float, Q> call(vec<4, float, Q> const& x, vec<4, float, Q> const& y, vec<4, float, Q> const& a)
		{
			if (GLM_SH4_IS_CONST_EVAL())
				return vec<4, float, Q>(x.x + a.x * (y.x - x.x), x.y + a.y * (y.y - x.y), x.z + a.z * (y.z - x.z), x.w + a.w * (y.w - x.w));
			return vec<4, float, Q>(shz_lerpf(x.x, y.x, a.x), shz_lerpf(x.y, y.y, a.y), shz_lerpf(x.z, y.z, a.z), shz_lerpf(x.w, y.w, a.w));
		}
	};

	// step & smoothstep (SH4ZAM takes (vec, edge...) whereas GLM passes (edge..., x))
	template<qualifier Q, bool Aligned>
	struct compute_step_vector<2, float, Q, Aligned>
	{
		GLM_FUNC_QUALIFIER static vec<2, float, Q> call(vec<2, float, Q> const& edge, vec<2, float, Q> const& x)
		{
			return sh4::from_shz<Q>(shz_vec2_stepv(sh4::to_shz(x), sh4::to_shz(edge)));
		}
	};

	template<qualifier Q, bool Aligned>
	struct compute_step_vector<3, float, Q, Aligned>
	{
		GLM_FUNC_QUALIFIER static vec<3, float, Q> call(vec<3, float, Q> const& edge, vec<3, float, Q> const& x)
		{
			return sh4::from_shz<Q>(shz_vec3_stepv(sh4::to_shz(x), sh4::to_shz(edge)));
		}
	};

	template<qualifier Q, bool Aligned>
	struct compute_step_vector<4, float, Q, Aligned>
	{
		GLM_FUNC_QUALIFIER static vec<4, float, Q> call(vec<4, float, Q> const& edge, vec<4, float, Q> const& x)
		{
			return sh4::from_shz<Q>(shz_vec4_stepv(sh4::to_shz(x), sh4::to_shz(edge)));
		}
	};

	template<qualifier Q, bool Aligned>
	struct compute_smoothstep_vector<2, float, Q, Aligned>
	{
		GLM_FUNC_QUALIFIER static vec<2, float, Q> call(vec<2, float, Q> const& edge0, vec<2, float, Q> const& edge1, vec<2, float, Q> const& x)
		{
			return sh4::from_shz<Q>(shz_vec2_smoothstepv(sh4::to_shz(x), sh4::to_shz(edge0), sh4::to_shz(edge1)));
		}
	};

	template<qualifier Q, bool Aligned>
	struct compute_smoothstep_vector<3, float, Q, Aligned>
	{
		GLM_FUNC_QUALIFIER static vec<3, float, Q> call(vec<3, float, Q> const& edge0, vec<3, float, Q> const& edge1, vec<3, float, Q> const& x)
		{
			return sh4::from_shz<Q>(shz_vec3_smoothstepv(sh4::to_shz(x), sh4::to_shz(edge0), sh4::to_shz(edge1)));
		}
	};

	template<qualifier Q, bool Aligned>
	struct compute_smoothstep_vector<4, float, Q, Aligned>
	{
		GLM_FUNC_QUALIFIER static vec<4, float, Q> call(vec<4, float, Q> const& edge0, vec<4, float, Q> const& edge1, vec<4, float, Q> const& x)
		{
			return sh4::from_shz<Q>(shz_vec4_smoothstepv(sh4::to_shz(x), sh4::to_shz(edge0), sh4::to_shz(edge1)));
		}
	};
}//namespace detail
}//namespace glm

#endif//GLM_ARCH & GLM_ARCH_SH4ZAM_BIT
