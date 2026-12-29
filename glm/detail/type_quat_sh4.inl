/// @ref core
/// @file glm/detail/type_quat_sh4.inl

#pragma once

#include "_sh4zam.hpp"

#if GLM_ARCH & GLM_ARCH_SH4ZAM_BIT

namespace glm
{
namespace detail
{
	template<qualifier Q, bool Aligned>
	struct compute_dot<qua<float, Q>, float, Aligned>
	{
		GLM_FUNC_QUALIFIER GLM_CONSTEXPR static float call(qua<float, Q> const& a, qua<float, Q> const& b)
		{
			if (GLM_SH4_IS_CONST_EVAL())
				return a.w * b.w + a.x * b.x + a.y * b.y + a.z * b.z;

			return shz_quat_dot(sh4::to_shz_quat(a), sh4::to_shz_quat(b));
		}
	};

	template<qualifier Q, bool Aligned>
	struct compute_quat_add<float, Q, Aligned>
	{
		GLM_FUNC_QUALIFIER GLM_CONSTEXPR static qua<float, Q> call(qua<float, Q> const& q, qua<float, Q> const& p)
		{
			if (GLM_SH4_IS_CONST_EVAL())
				return qua<float, Q>::wxyz(q.w + p.w, q.x + p.x, q.y + p.y, q.z + p.z);

			return sh4::from_shz_quat<Q>(shz_quat_add(sh4::to_shz_quat(q), sh4::to_shz_quat(p)));
		}
	};

	template<qualifier Q, bool Aligned>
	struct compute_quat_sub<float, Q, Aligned>
	{
		GLM_FUNC_QUALIFIER GLM_CONSTEXPR static qua<float, Q> call(qua<float, Q> const& q, qua<float, Q> const& p)
		{
			if (GLM_SH4_IS_CONST_EVAL())
				return qua<float, Q>::wxyz(q.w - p.w, q.x - p.x, q.y - p.y, q.z - p.z);

			return sh4::from_shz_quat<Q>(shz_quat_sub(sh4::to_shz_quat(q), sh4::to_shz_quat(p)));
		}
	};

	template<qualifier Q, bool Aligned>
	struct compute_quat_mul<float, Q, Aligned>
	{
		GLM_FUNC_QUALIFIER GLM_CONSTEXPR static qua<float, Q> call(qua<float, Q> const& p, qua<float, Q> const& q)
		{
			if (GLM_SH4_IS_CONST_EVAL())
			{
				return qua<float, Q>::wxyz(
					p.w * q.w - p.x * q.x - p.y * q.y - p.z * q.z,
					p.w * q.x + p.x * q.w + p.y * q.z - p.z * q.y,
					p.w * q.y + p.y * q.w + p.z * q.x - p.x * q.z,
					p.w * q.z + p.z * q.w + p.x * q.y - p.y * q.x);
			}

			return sh4::from_shz_quat<Q>(shz_quat_mult(sh4::to_shz_quat(p), sh4::to_shz_quat(q)));
		}
	};

	template<qualifier Q, bool Aligned>
	struct compute_quat_mul_scalar<float, Q, Aligned>
	{
		GLM_FUNC_QUALIFIER GLM_CONSTEXPR static qua<float, Q> call(qua<float, Q> const& q, float s)
		{
			if (GLM_SH4_IS_CONST_EVAL())
				return qua<float, Q>::wxyz(q.w * s, q.x * s, q.y * s, q.z * s);

			return sh4::from_shz_quat<Q>(shz_quat_scale(sh4::to_shz_quat(q), s));
		}
	};

	template<qualifier Q, bool Aligned>
	struct compute_quat_div_scalar<float, Q, Aligned>
	{
		GLM_FUNC_QUALIFIER GLM_CONSTEXPR static qua<float, Q> call(qua<float, Q> const& q, float s)
		{
			if (GLM_SH4_IS_CONST_EVAL())
				return qua<float, Q>::wxyz(q.w / s, q.x / s, q.y / s, q.z / s);

			if (sh4::use_fast_fsrra<Q>::value)
				return sh4::from_shz_quat<Q>(shz_quat_scale(sh4::to_shz_quat(q), shz_invf(s)));

			return qua<float, Q>::wxyz(q.w / s, q.x / s, q.y / s, q.z / s);
		}
	};

	template<qualifier Q, bool Aligned>
	struct compute_quat_mul_vec4<float, Q, Aligned>
	{
		GLM_FUNC_QUALIFIER GLM_CONSTEXPR static vec<4, float, Q> call(qua<float, Q> const& q, vec<4, float, Q> const& v)
		{
			if (GLM_SH4_IS_CONST_EVAL())
			{
				vec<3, float, Q> const qv(q.x, q.y, q.z);
				vec<3, float, Q> const v3(v);
				vec<3, float, Q> const uv(glm::cross(qv, v3));
				vec<3, float, Q> const uuv(glm::cross(qv, uv));
				return vec<4, float, Q>(v3 + ((uv * q.w) + uuv) * 2.0f, v.w);
			}

			return vec<4, float, Q>(
				sh4::from_shz<Q>(shz_quat_transform_vec3(sh4::to_shz_quat(q), shz_vec3_init(v.x, v.y, v.z))),
				v.w);
		}
	};
}//namespace detail

	template<qualifier Q>
	GLM_FUNC_QUALIFIER GLM_CONSTEXPR vec<3, float, Q> operator*(qua<float, Q> const& q, vec<3, float, Q> const& v)
	{
		if (GLM_SH4_IS_CONST_EVAL())
		{
			vec<3, float, Q> const QuatVector(q.x, q.y, q.z);
			vec<3, float, Q> const uv(glm::cross(QuatVector, v));
			vec<3, float, Q> const uuv(glm::cross(QuatVector, uv));
			return v + ((uv * q.w) + uuv) * 2.0f;
		}

		return sh4::from_shz<Q>(shz_quat_transform_vec3(sh4::to_shz_quat(q), sh4::to_shz(v)));
	}
}//namespace glm

#endif//GLM_ARCH & GLM_ARCH_SH4ZAM_BIT
