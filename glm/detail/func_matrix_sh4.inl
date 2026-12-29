/// @ref core
/// @file glm/detail/func_matrix_sh4.inl

#pragma once

#include "_sh4zam.hpp"

#if GLM_ARCH & GLM_ARCH_SH4ZAM_BIT

namespace glm
{
namespace detail
{
	template<qualifier Q, bool Aligned>
	struct compute_matrixCompMult<4, 4, float, Q, Aligned>
	{
		GLM_FUNC_QUALIFIER static mat<4, 4, float, Q> call(
			mat<4, 4, float, Q> const& x,
			mat<4, 4, float, Q> const& y)
		{
			mat<4, 4, float, Q> Result;
			for (length_t c = 0; c < 4; ++c)
			{
				Result[c] = vec<4, float, Q>(
					x[c].x * y[c].x,
					x[c].y * y[c].y,
					x[c].z * y[c].z,
					x[c].w * y[c].w);
			}
			return Result;
		}
	};

	template<qualifier Q>
	struct compute_outerProduct<4, 4, float, Q>
	{
		GLM_FUNC_QUALIFIER static mat<4, 4, float, Q> call(
			vec<4, float, Q> const& c,
			vec<4, float, Q> const& r)
		{
			mat<4, 4, float, Q> m;
			for (length_t i = 0; i < 4; ++i)
			{
				m[i] = vec<4, float, Q>(
					c.x * r[i],
					c.y * r[i],
					c.z * r[i],
					c.w * r[i]);
			}
			return m;
		}
	};

	template<qualifier Q, bool Aligned>
	struct compute_transpose<4, 4, float, Q, Aligned>
	{
		GLM_FUNC_QUALIFIER static mat<4, 4, float, Q> call(mat<4, 4, float, Q> const& m)
		{
			mat<4, 4, float, Q> Result;
			sh4::mat4_bridge<Q, Aligned>::xmtrx_load_transpose(m);
			sh4::mat4_bridge<Q, Aligned>::xmtrx_store(Result);
			return Result;
		}
	};

	template<qualifier Q, bool Aligned>
	struct compute_determinant<4, 4, float, Q, Aligned>
	{
		GLM_FUNC_QUALIFIER static float call(mat<4, 4, float, Q> const& m)
		{
			return sh4::mat4_bridge<Q, Aligned>::determinant(m);
		}
	};

	template<qualifier Q, bool Aligned>
	struct compute_inverse<4, 4, float, Q, Aligned>
	{
		GLM_FUNC_QUALIFIER static mat<4, 4, float, Q> call(mat<4, 4, float, Q> const& m)
		{
			mat<4, 4, float, Q> Result;
			sh4::mat4_bridge<Q, Aligned>::inverse(Result, m);
			return Result;
		}
	};
}//namespace detail
}//namespace glm

#endif//GLM_ARCH & GLM_ARCH_SH4ZAM_BIT
