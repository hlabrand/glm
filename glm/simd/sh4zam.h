/// @ref simd_sh4zam
/// @file glm/simd/sh4zam.h

#pragma once

#if GLM_ARCH & GLM_ARCH_SH4ZAM_BIT

#if defined(__GNUC__) || defined(__clang__)
#	pragma GCC system_header
#endif

#include <sh4zam/shz_sh4zam.h>

#if !defined(SHZ_VERSION) || (SHZ_VERSION < SHZ_VERSION_INIT(0, 11, 0))
#	error "GLM_FORCE_SH4ZAM requires SH4ZAM >= v0.11.0. Update kos-ports/sh4zam or your sh4zam clone."
#endif

#if defined(__GNUC__) || defined(__clang__)
#	define GLM_SH4_IS_CONST_EVAL() (__builtin_is_constant_evaluated())
#else
#	define GLM_SH4_IS_CONST_EVAL() (false)
#endif

#endif // GLM_ARCH & GLM_ARCH_SH4ZAM_BIT
