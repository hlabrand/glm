/// @ref simd_sh4zam
/// @file glm/detail/_sh4zam.hpp

#pragma once

#include "qualifier.hpp"
#include <cstring>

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

        template<qualifier Q>
        GLM_FUNC_QUALIFIER void fence_mat4_read(mat<4, 4, float, Q> const& m) noexcept
        {
#       if SHZ_BACKEND == SHZ_SH4
                __asm__ __volatile__("" : : "m"(*reinterpret_cast<float const (*)[16]>(&m[0].x)));
#	else
                (void)m;
#	endif
        }

        template<qualifier Q>
        GLM_FUNC_QUALIFIER void fence_mat4_write(mat<4, 4, float, Q>& m) noexcept
        {
#	if SHZ_BACKEND == SHZ_SH4
		__asm__ __volatile__("" : "+m"(*reinterpret_cast<float (*)[16]>(&m[0].x)));
#	else
                (void)m;
#	endif
        }

        template<qualifier Q, bool Aligned = detail::is_aligned<Q>::value>
        struct mat4_bridge;

        template<qualifier Q>
        struct mat4_bridge<Q, true>
        {
                GLM_FUNC_QUALIFIER static shz_mat4x4_t const* ptr(mat<4, 4, float, Q> const& m) noexcept
                {
                        static_assert(sizeof(mat<4, 4, float, Q>) == sizeof(shz_mat4x4_t), "SH4ZAM mat4 size mismatch");
                        static_assert(alignof(mat<4, 4, float, Q>) >= alignof(shz_mat4x4_t), "SH4ZAM mat4 alignment mismatch");
                        fence_mat4_read(m);
                        return reinterpret_cast<shz_mat4x4_t const*>(&m);
                }
                
                GLM_FUNC_QUALIFIER static shz_mat4x4_t* ptr(mat<4, 4, float, Q>& m) noexcept
                {
                        static_assert(sizeof(mat<4, 4, float, Q>) == sizeof(shz_mat4x4_t), "SH4ZAM mat4 size mismatch");
                        static_assert(alignof(mat<4, 4, float, Q>) >= alignof(shz_mat4x4_t), "SH4ZAM mat4 alignment mismatch");
                        return reinterpret_cast<shz_mat4x4_t*>(&m);
                }

                GLM_FUNC_QUALIFIER static void xmtrx_load(mat<4, 4, float, Q> const& m) noexcept
                {
                        shz_xmtrx_load_4x4(ptr(m));
                        fence_mat4_read(m);
                }

                GLM_FUNC_QUALIFIER static void xmtrx_load_transpose(mat<4, 4, float, Q> const& m) noexcept
                {
                        shz_xmtrx_load_transpose_4x4(ptr(m));
                        fence_mat4_read(m);
                }

                GLM_FUNC_QUALIFIER static void xmtrx_store(mat<4, 4, float, Q>& m) noexcept
                {
                        fence_mat4_write(m);
                        shz_xmtrx_store_4x4(ptr(m));
                        fence_mat4_write(m);
                }

                GLM_FUNC_QUALIFIER static void mul(mat<4, 4, float, Q>& out, mat<4, 4, float, Q> const& m1, mat<4, 4, float, Q> const& m2) noexcept
                {
                        fence_mat4_read(m1);
                        fence_mat4_read(m2);
                        fence_mat4_write(out);
                        shz_xmtrx_load_apply_store_4x4(ptr(out), ptr(m1), ptr(m2));
                        fence_mat4_read(m1);
                        fence_mat4_read(m2);
                        fence_mat4_write(out);
                }

                GLM_FUNC_QUALIFIER static float determinant(mat<4, 4, float, Q> const& m) noexcept
                {
                        float const det = shz_mat4x4_determinant(ptr(m));
                        fence_mat4_read(m);
                        return det;
                }

                GLM_FUNC_QUALIFIER static void inverse(mat<4, 4, float, Q>& out, mat<4, 4, float, Q> const& m) noexcept
                {
                        fence_mat4_write(out);
                        shz_mat4x4_inverse(ptr(m), ptr(out));
                        fence_mat4_read(m);
                        fence_mat4_write(out);
                }
        };

        template<qualifier Q>
        struct mat4_bridge<Q, false>
        {
                GLM_FUNC_QUALIFIER static void xmtrx_load(mat<4, 4, float, Q> const& m) noexcept
                {
                        fence_mat4_read(m);
                        shz_xmtrx_load_unaligned_4x4(&m[0].x);
                        fence_mat4_read(m);
                }
                
                GLM_FUNC_QUALIFIER static void xmtrx_load_transpose(mat<4, 4, float, Q> const& m) noexcept
                {
                        fence_mat4_read(m);
                        shz_xmtrx_load_transpose_unaligned_4x4(&m[0].x);
                        fence_mat4_read(m);
                }

                GLM_FUNC_QUALIFIER static void xmtrx_store(mat<4, 4, float, Q>& m) noexcept
                {
                        fence_mat4_write(m);
                        shz_xmtrx_store_unaligned_4x4(&m[0].x);
                        fence_mat4_write(m);
                }

                GLM_FUNC_QUALIFIER static void mul(mat<4, 4, float, Q>& out, mat<4, 4, float, Q> const& m1, mat<4, 4, float, Q> const& m2) noexcept
                {
                        fence_mat4_read(m1);
                        fence_mat4_read(m2);
                        fence_mat4_write(out);
                        shz_xmtrx_load_apply_store_unaligned_4x4(&out[0].x, &m1[0].x, &m2[0].x);
                        fence_mat4_read(m1);
                        fence_mat4_read(m2);
                        fence_mat4_write(out);
                }

                GLM_FUNC_QUALIFIER static float determinant(mat<4, 4, float, Q> const& m) noexcept
                {
                        fence_mat4_read(m);
                        shz_xmtrx_load_unaligned_4x4(&m[0].x);
                        fence_mat4_read(m);
                        return shz_xmtrx_determinant();
                }

                GLM_FUNC_QUALIFIER static void inverse(mat<4, 4, float, Q>& out, mat<4, 4, float, Q> const& m) noexcept
                {
                        shz_mat4x4_t src, dst;
                        std::memcpy(&src, &m[0].x, sizeof(src));
                        shz_mat4x4_inverse(&src, &dst);
                        std::memcpy(&out[0].x, &dst, sizeof(dst));
                }
        };
} // namespace sh4
} // namespace glm

#endif // GLM_ARCH & GLM_ARCH_SH4ZAM_BIT
