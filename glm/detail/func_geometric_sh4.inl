/// @ref core
/// @file glm/detail/func_geometric_sh4.inl

#pragma once

#include "_sh4zam.hpp"

#if GLM_ARCH & GLM_ARCH_SH4ZAM_BIT

namespace glm{
namespace detail
{
	template<qualifier Q, bool Aligned>
	struct compute_length<2, float, Q, Aligned>
	{
		GLM_FUNC_QUALIFIER static float call(vec<2, float, Q> const& v)
		{
			return sh4::use_fast_fsrra<Q>::value
				? shz_vec2_magnitude_fsrra(sh4::to_shz(v))
				: shz_vec2_magnitude(sh4::to_shz(v));
		}
	};

	template<qualifier Q, bool Aligned>
	struct compute_length<3, float, Q, Aligned>
	{
		GLM_FUNC_QUALIFIER static float call(vec<3, float, Q> const& v)
		{
			return sh4::use_fast_fsrra<Q>::value
				? shz_vec3_magnitude_fsrra(sh4::to_shz(v))
				: shz_vec3_magnitude(sh4::to_shz(v));
		}
	};

	template<qualifier Q, bool Aligned>
	struct compute_length<4, float, Q, Aligned>
	{
		GLM_FUNC_QUALIFIER static float call(vec<4, float, Q> const& v)
		{
			return sh4::use_fast_fsrra<Q>::value
				? shz_vec4_magnitude_fsrra(sh4::to_shz(v))
				: shz_vec4_magnitude(sh4::to_shz(v));
		}
	};

	template<qualifier Q, bool Aligned>
	struct compute_distance<2, float, Q, Aligned>
	{
		GLM_FUNC_QUALIFIER static float call(vec<2, float, Q> const& p0, vec<2, float, Q> const& p1)
		{
			return shz_vec2_distance(sh4::to_shz(p0), sh4::to_shz(p1));
		}
	};

	template<qualifier Q, bool Aligned>
	struct compute_distance<3, float, Q, Aligned>
	{
		GLM_FUNC_QUALIFIER static float call(vec<3, float, Q> const& p0, vec<3, float, Q> const& p1)
		{
			return shz_vec3_distance(sh4::to_shz(p0), sh4::to_shz(p1));
		}
	};

	template<qualifier Q, bool Aligned>
	struct compute_distance<4, float, Q, Aligned>
	{
		GLM_FUNC_QUALIFIER static float call(vec<4, float, Q> const& p0, vec<4, float, Q> const& p1)
		{
			return shz_vec4_distance(sh4::to_shz(p0), sh4::to_shz(p1));
		}
	};

	template<qualifier Q, bool Aligned>
	struct compute_dot<vec<2, float, Q>, float, Aligned>
	{
		GLM_FUNC_QUALIFIER GLM_CONSTEXPR static float call(vec<2, float, Q> const& a, vec<2, float, Q> const& b)
		{
			if (GLM_SH4_IS_CONST_EVAL())
				return a.x * b.x + a.y * b.y;
			return shz_vec2_dot(sh4::to_shz(a), sh4::to_shz(b));
		}
	};

	template<qualifier Q, bool Aligned>
	struct compute_dot<vec<3, float, Q>, float, Aligned>
	{
		GLM_FUNC_QUALIFIER GLM_CONSTEXPR static float call(vec<3, float, Q> const& a, vec<3, float, Q> const& b)
		{
			if (GLM_SH4_IS_CONST_EVAL())
				return a.x * b.x + a.y * b.y + a.z * b.z;
			return shz_vec3_dot(sh4::to_shz(a), sh4::to_shz(b));
		}
	};

	template<qualifier Q, bool Aligned>
	struct compute_dot<vec<4, float, Q>, float, Aligned>
	{
		GLM_FUNC_QUALIFIER GLM_CONSTEXPR static float call(vec<4, float, Q> const& a, vec<4, float, Q> const& b)
		{
			if (GLM_SH4_IS_CONST_EVAL())
				return (a.x * b.x + a.y * b.y) + (a.z * b.z + a.w * b.w);
			return shz_vec4_dot(sh4::to_shz(a), sh4::to_shz(b));
		}
	};

	template<qualifier Q, bool Aligned>
	struct compute_cross<float, Q, Aligned>
	{
		GLM_FUNC_QUALIFIER GLM_CONSTEXPR static vec<3, float, Q> call(vec<3, float, Q> const& x, vec<3, float, Q> const& y)
		{
			if (GLM_SH4_IS_CONST_EVAL())
				return vec<3, float, Q>(
					x.y * y.z - y.y * x.z,
					x.z * y.x - y.z * x.x,
					x.x * y.y - y.x * x.y);
			return sh4::from_shz<Q>(shz_vec3_cross(sh4::to_shz(x), sh4::to_shz(y)));
		}

		GLM_FUNC_QUALIFIER GLM_CONSTEXPR static vec<4, float, Q> call(vec<4, float, Q> const& x, vec<4, float, Q> const& y)
		{
			if (GLM_SH4_IS_CONST_EVAL())
				return vec<4, float, Q>(
					x.y * y.z - y.y * x.z,
					x.z * y.x - y.z * x.x,
					x.x * y.y - y.x * x.y,
					0.0f);
			shz_vec3_t const c = shz_vec3_cross(shz_vec3_init(x.x, x.y, x.z), shz_vec3_init(y.x, y.y, y.z));
			return vec<4, float, Q>(c.x, c.y, c.z, 0.0f);
		}
	};

	template<qualifier Q, bool Aligned>
	struct compute_normalize<2, float, Q, Aligned>
	{
		GLM_FUNC_QUALIFIER static vec<2, float, Q> call(vec<2, float, Q> const& v)
		{
			return sh4::from_shz<Q>(sh4::use_fast_fsrra<Q>::value
				? shz_vec2_normalize(sh4::to_shz(v))
				: shz_vec2_normalize_safe(sh4::to_shz(v)));
		}
	};

	template<qualifier Q, bool Aligned>
	struct compute_normalize<3, float, Q, Aligned>
	{
		GLM_FUNC_QUALIFIER static vec<3, float, Q> call(vec<3, float, Q> const& v)
		{
			return sh4::from_shz<Q>(sh4::use_fast_fsrra<Q>::value
				? shz_vec3_normalize(sh4::to_shz(v))
				: shz_vec3_normalize_safe(sh4::to_shz(v)));
		}
	};

	template<qualifier Q, bool Aligned>
	struct compute_normalize<4, float, Q, Aligned>
	{
		GLM_FUNC_QUALIFIER static vec<4, float, Q> call(vec<4, float, Q> const& v)
		{
			return sh4::from_shz<Q>(sh4::use_fast_fsrra<Q>::value
				? shz_vec4_normalize(sh4::to_shz(v))
				: shz_vec4_normalize_safe(sh4::to_shz(v)));
		}
	};

	template<qualifier Q, bool Aligned>
	struct compute_faceforward<2, float, Q, Aligned>
	{
		GLM_FUNC_QUALIFIER static vec<2, float, Q> call(vec<2, float, Q> const& N, vec<2, float, Q> const& I, vec<2, float, Q> const& Nref)
		{
			return shz_vec2_dot(sh4::to_shz(Nref), sh4::to_shz(I)) < 0.0f
				? N
				: sh4::from_shz<Q>(shz_vec2_neg(sh4::to_shz(N)));
		}
	};

	template<qualifier Q, bool Aligned>
	struct compute_faceforward<3, float, Q, Aligned>
	{
		GLM_FUNC_QUALIFIER static vec<3, float, Q> call(vec<3, float, Q> const& N, vec<3, float, Q> const& I, vec<3, float, Q> const& Nref)
		{
			return shz_vec3_dot(sh4::to_shz(Nref), sh4::to_shz(I)) < 0.0f
				? N
				: sh4::from_shz<Q>(shz_vec3_neg(sh4::to_shz(N)));
		}
	};

	template<qualifier Q, bool Aligned>
	struct compute_faceforward<4, float, Q, Aligned>
	{
		GLM_FUNC_QUALIFIER static vec<4, float, Q> call(vec<4, float, Q> const& N, vec<4, float, Q> const& I, vec<4, float, Q> const& Nref)
		{
			return shz_vec4_dot(sh4::to_shz(Nref), sh4::to_shz(I)) < 0.0f
				? N
				: sh4::from_shz<Q>(shz_vec4_neg(sh4::to_shz(N)));
		}
	};

	template<qualifier Q, bool Aligned>
	struct compute_reflect<2, float, Q, Aligned>
	{
		GLM_FUNC_QUALIFIER static vec<2, float, Q> call(vec<2, float, Q> const& I, vec<2, float, Q> const& N)
		{
			return sh4::from_shz<Q>(shz_vec2_reflect(sh4::to_shz(I), sh4::to_shz(N)));
		}
	};

	template<qualifier Q, bool Aligned>
	struct compute_reflect<3, float, Q, Aligned>
	{
		GLM_FUNC_QUALIFIER static vec<3, float, Q> call(vec<3, float, Q> const& I, vec<3, float, Q> const& N)
		{
			return sh4::from_shz<Q>(shz_vec3_reflect(sh4::to_shz(I), sh4::to_shz(N)));
		}
	};

	template<qualifier Q, bool Aligned>
	struct compute_reflect<4, float, Q, Aligned>
	{
		GLM_FUNC_QUALIFIER static vec<4, float, Q> call(vec<4, float, Q> const& I, vec<4, float, Q> const& N)
		{
			return sh4::from_shz<Q>(shz_vec4_reflect(sh4::to_shz(I), sh4::to_shz(N)));
		}
	};

	template<qualifier Q, bool Aligned>
	struct compute_refract<2, float, Q, Aligned>
	{
		GLM_FUNC_QUALIFIER static vec<2, float, Q> call(vec<2, float, Q> const& I, vec<2, float, Q> const& N, float eta)
		{
			return sh4::from_shz<Q>(shz_vec2_refract(sh4::to_shz(I), sh4::to_shz(N), eta));
		}
	};

	template<qualifier Q, bool Aligned>
	struct compute_refract<3, float, Q, Aligned>
	{
		GLM_FUNC_QUALIFIER static vec<3, float, Q> call(vec<3, float, Q> const& I, vec<3, float, Q> const& N, float eta)
		{
			return sh4::from_shz<Q>(shz_vec3_refract(sh4::to_shz(I), sh4::to_shz(N), eta));
		}
	};

	template<qualifier Q, bool Aligned>
	struct compute_refract<4, float, Q, Aligned>
	{
		GLM_FUNC_QUALIFIER static vec<4, float, Q> call(vec<4, float, Q> const& I, vec<4, float, Q> const& N, float eta)
		{
			return sh4::from_shz<Q>(shz_vec4_refract(sh4::to_shz(I), sh4::to_shz(N), eta));
		}
	};
}//namespace detail
}//namespace glm

#endif//GLM_ARCH & GLM_ARCH_SH4ZAM_BIT
