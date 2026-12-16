/* JB - A library with useful mathematical, XML, JSON, GTK and OpenGL functions.
 *
 * Copyright 2005-2026, Javier Burguete Tolosa.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are met:
 *
 *   1. Redistributions of source code must retain the above copyright notice,
 *     this list of conditions and the following disclaimer.
 *
 *   2. Redistributions in binary form must reproduce the above copyright
 *     notice, this list of conditions and the following disclaimer in the
 *     documentation and/or other materials provided with the distribution.
 *
 * THIS SOFTWARE IS PROVIDED BY Javier Burguete Tolosa ``AS IS'' AND ANY EXPRESS
 * OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES
 * OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO
 * EVENT SHALL Javier Burguete Tolosa OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT,
 * INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
 * (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
 * LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND
 * ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
 * SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

/**
 * \file math_sse.h
 * \brief Header file with useful mathematical functions for __m128.
 * \author Javier Burguete Tolosa.
 * \copyright Copyright 2005-2026, Javier Burguete Tolosa.
 */
#ifndef JB_MATH_SSE4__H
#define JB_MATH_SSE4__H 1

#include "math_f32.h"
#include "math_f64.h"

/**
 * union to work with bits in 4 packed float numbers.
 */
typedef union
{
  __m128 x;                     ///< floating point.
  __m128i i;                    ///< bits.
} JBM4xF32;

/**
 * union to work with bits in 2 packed double numbers.
 */
typedef union
{
  __m128d x;                    ///< floating point.
  __m128i i;                    ///< bits.
} JBM2xF64;

// float constants

#define JBM_4xF32_BIAS _mm_set1_epi32 (JBM_F32_BIAS)
///< bias for __m128.
#define JBM_4xF32_BITS_1 _mm_set1_epi32 (JBM_F32_BITS_1)
///< 1 bits for __m128.
#define JBM_4xF32_BITS_EXPONENT _mm_set1_epi32 (JBM_F32_BITS_EXPONENT)
///< exponent bits for __m128.
#define JBM_4xF32_BITS_MANTISSA _mm_set1_epi32 (JBM_F32_BITS_MANTISSA)
///< mantissa bits for __m128.
#define JBM_4xF32_BITS_SIGN _mm_set1_epi32 (JBM_F32_BITS_SIGN)
///< sign bits for __m128.
#define JBM_4xF32_CBRT2 _mm_set1_ps (JBM_F32_CBRT2)
///< cbrt(2) for __m128.
#define JBM_4xF32_CBRT4 _mm_set1_ps (JBM_F32_CBRT4)
///< cbrt(4) for __m128.
#define JBM_4xF32_PI_2_HI _mm_set1_ps (JBM_F32_PI_2_HI)
///< JBM_F32_PI_2_HI for __m128.
#define JBM_4xF32_PI_2_LO _mm_set1_ps (JBM_F32_PI_2_LO)
///< JBM_F32_PI_2_LO for __m128.

// double constants

#define JBM_2xF64_BIAS _mm_set1_epi64x (JBM_F64_BIAS)
///< bias for __m128d.
#define JBM_2xF64_BITS_1 _mm_set1_epi64x (JBM_F64_BITS_1)
///< 1 bits for __m128d.
#define JBM_2xF64_BITS_EXPONENT _mm_set1_epi64x (JBM_F64_BITS_EXPONENT)
///< exponent bits for __m128d.
#define JBM_2xF64_BITS_MANTISSA _mm_set1_epi64x (JBM_F64_BITS_MANTISSA)
///< mantissa bits for __m128d.
#define JBM_2xF64_BITS_SIGN _mm_set1_epi64x (JBM_F64_BITS_SIGN)
///< sign bits for __m128.
#define JBM_2xF64_CBRT2 _mm_set1_pd (JBM_F64_CBRT2)
///< cbrt(2) for __m128d.
#define JBM_2xF64_CBRT4 _mm_set1_pd (JBM_F64_CBRT4)
///< cbrt(4) for __m128d.
#define JBM_2xF64_PI_2_HI _mm_set1_pd (JBM_F64_PI_2_HI)
///< JBM_F64_PI_2_HI for __m128d.
#define JBM_2xF64_PI_2_LO _mm_set1_pd (JBM_F64_PI_2_LO)
///< JBM_F64_PI_2_LO for __m128d.

// Debug functions

static inline void
print_m128b32 (FILE *file, const char *label, const __m128i x)
{
  int y[4] JB_ALIGNED;
  unsigned int i;
  _mm_store_si128 ((__m128i *) y, x);
  for (i = 0; i < 4; ++i)
    fprintf (file, "%s[%u]=%08x\n", label, i, y[i]);
}

static inline void
print_m128b64 (FILE *file, const char *label, const __m128i x)
{
  long long int y[2] JB_ALIGNED;
  unsigned int i;
  _mm_store_si128 ((__m128i *) y, x);
  for (i = 0; i < 2; ++i)
    fprintf (file, "%s[%u]=%016llx\n", label, i, y[i]);
}

static inline void
print_m128i32 (FILE *file, const char *label, const __m128i x)
{
  int y[4] JB_ALIGNED;
  unsigned int i;
  _mm_store_si128 ((__m128i *) y, x);
  for (i = 0; i < 4; ++i)
    fprintf (file, "%s[%u]=%d\n", label, i, y[i]);
}

static inline void
print_m128i64 (FILE *file, const char *label, const __m128i x)
{
  long long int y[2] JB_ALIGNED;
  unsigned int i;
  _mm_store_si128 ((__m128i *) y, x);
  for (i = 0; i < 2; ++i)
    fprintf (file, "%s[%u]=%lld\n", label, i, y[i]);
}

static inline void
print_m128 (FILE *file, const char *label, const __m128 x)
{
  float y[4] JB_ALIGNED;
  unsigned int i;
  _mm_store_ps (y, x);
  for (i = 0; i < 4; ++i)
    fprintf (file, "%s[%u]=%.8g\n", label, i, y[i]);
}

static inline void
print_m128d (FILE *file, const char *label, const __m128d x)
{
  double y[2] JB_ALIGNED;
  unsigned int i;
  _mm_store_pd (y, x);
  for (i = 0; i < 2; ++i)
    fprintf (file, "%s[%u]=%.17lg\n", label, i, y[i]);
}

#ifndef __FMA__

static inline __m128
_mm_fmadd_ps (const __m128 x, const __m128 y, const __m128 z)
{
  return _mm_add_ps (_mm_mul_ps (x, y), z);
}

static inline __m128
_mm_fmsub_ps (const __m128 x, const __m128 y, const __m128 z)
{
  return _mm_sub_ps (_mm_mul_ps (x, y), z);
}

static inline __m128
_mm_fnmadd_ps (const __m128 x, const __m128 y, const __m128 z)
{
  return _mm_sub_ps (z, _mm_mul_ps (x, y));
}

static inline __m128
_mm_fnmsub_ps (const __m128 x, const __m128 y, const __m128 z)
{
  return _mm_sub_ps (_mm_xor_ps (z, _mm_set1_ps (-0.f)), _mm_mul_ps (x, y));
}

static inline __m128d
_mm_fmadd_pd (const __m128d x, const __m128d y, const __m128d z)
{
  return _mm_add_pd (_mm_mul_pd (x, y), z);
}

static inline __m128d
_mm_fmsub_pd (const __m128d x, const __m128d y, const __m128d z)
{
  return _mm_sub_pd (_mm_mul_pd (x, y), z);
}

static inline __m128d
_mm_fnmadd_pd (const __m128d x, const __m128d y, const __m128d z)
{
  return _mm_sub_pd (z, _mm_mul_pd (x, y));
}

static inline __m128d
_mm_fnmsub_pd (const __m128d x, const __m128d y, const __m128d z)
{
  return _mm_sub_pd (_mm_xor_pd (z, _mm_set1_pd (-0.)), _mm_mul_pd (x, y));
}

#endif

#if !__AVX2__

static inline __m128i
_mm_sllv_epi32 (const __m128i x, const __m128i y)
{
  uint32_t ix[4] JB_ALIGNED, iy[4] JB_ALIGNED;
  _mm_store_si128 ((__m128i *) ix, x);
  _mm_store_si128 ((__m128i *) iy, y);
  ix[0] <<= (iy[0] & 0x1fu);
  ix[1] <<= (iy[1] & 0x1fu);
  ix[2] <<= (iy[2] & 0x1fu);
  ix[3] <<= (iy[3] & 0x1fu);
  return _mm_load_si128 ((__m128i *) ix);
}

#endif

#if !JBM_AVX512

static inline __m128i
_mm_sllv_epi64 (const __m128i x, const __m128i y)
{
  uint64_t ix[2] JB_ALIGNED, iy[2] JB_ALIGNED;
  _mm_store_si128 ((__m128i *) ix, x);
  _mm_store_si128 ((__m128i *) iy, y);
  ix[0] <<= (iy[0] & 0x3fu);
  ix[1] <<= (iy[1] & 0x3fu);
  return _mm_load_si128 ((__m128i *) ix);
}

static inline __m128d
_mm_cvtepi64_pd (const __m128i x)
{
  return _mm_cvtepi32_pd (_mm_shuffle_epi32 (x, _MM_SHUFFLE (0, 0, 2, 0)));
}

static inline __m128i
_mm_cvtpd_epi64 (const __m128d x)
{
  return _mm_set_epi64x ((int64_t) _mm_cvtsd_f64 (_mm_unpackhi_pd (x, x)),
                         (int64_t) _mm_cvtsd_f64 (x));
}

#endif

/**
 * Function to calculate the additive reduction value of a __m128 vector.
 *
 * \return additive reduction (float).
 */
static inline float
jbm_4xf32_reduce_add (const __m128 x)   ///< __m128 vector.
{
  __m128 y;
  y = _mm_add_ps (x, _mm_shuffle_ps (x, x, _MM_SHUFFLE (1, 0, 3, 2)));
  y = _mm_add_ps (y, _mm_shuffle_ps (y, y, _MM_SHUFFLE (2, 3, 0, 1)));
  return _mm_cvtss_f32 (y);
}

/**
 * Function to calculate the maximum reduction value of a __m128 vector.
 *
 * \return maximum reduction (float).
 */
static inline float
jbm_4xf32_reduce_max (const __m128 x)
{
  __m128 y;
  y = _mm_max_ps (x, _mm_shuffle_ps (x, x, _MM_SHUFFLE (1, 0, 3, 2)));
  y = _mm_max_ps (y, _mm_shuffle_ps (y, y, _MM_SHUFFLE (2, 3, 0, 1)));
  return _mm_cvtss_f32 (y);
}

/**
 * Function to calculate the minimum reduction value of a __m128 vector.
 *
 * \return minimum reduction (float).
 */
static inline float
jbm_4xf32_reduce_min (const __m128 x)
{
  __m128 y;
  y = _mm_min_ps (x, _mm_shuffle_ps (x, x, _MM_SHUFFLE (1, 0, 3, 2)));
  y = _mm_min_ps (y, _mm_shuffle_ps (y, y, _MM_SHUFFLE (2, 3, 0, 1)));
  return _mm_cvtss_f32 (y);
}

/**
 * Function to calculate the maximum and minimum reduction value of a
 * __m128 vector.
 */
static inline void
jbm_4xf32_reduce_maxmin (const __m128 x,        ///< __m128 vector.
                         float *max,
                         ///< pointer to the maximum value (float).
                         float *min)
                ///< pointer to the minimum value (float).
{
  __m128 y, z;
  z = _mm_shuffle_ps (x, x, _MM_SHUFFLE (1, 0, 3, 2));
  y = _mm_max_ps (x, z);
  y = _mm_max_ps (y, _mm_shuffle_ps (y, y, _MM_SHUFFLE (2, 3, 0, 1)));
  *max = _mm_cvtss_f32 (y);
  y = _mm_min_ps (x, z);
  y = _mm_min_ps (y, _mm_shuffle_ps (y, y, _MM_SHUFFLE (2, 3, 0, 1)));
  *min = _mm_cvtss_f32 (y);
}

/**
 * Function to calculate the additive inverse value of a __m128 vector.
 *
 * \return opposite value vector (__m128).
 */
static inline __m128
jbm_4xf32_opposite (const __m128 x)     ///< __m128 vector.
{
  const JBM4xF32 y = {.i = JBM_4xF32_BITS_SIGN };
  return _mm_xor_ps (x, y.x);
}

/**
 * Function to calculate the multiplicative inverse value of a __m128 vector.
 *
 * \return reciprocal value vector (__m128).
 */
static inline __m128
jbm_4xf32_reciprocal (const __m128 x)   ///< __m128 vector.
{
  return _mm_div_ps (_mm_set1_ps (1.f), x);
}

/**
 * Function to calculate the sign of a __m128 vector.
 *
 * \return sign vector (__m128).
 */
static inline __m128
jbm_4xf32_sign (const __m128 x) ///< __m128 vector.
{
  const JBM4xF32 s = {.i = JBM_4xF32_BITS_SIGN };
  const JBM4xF32 o = {.i = JBM_4xF32_BITS_1 };
  return _mm_or_ps (_mm_and_ps (x, s.x), o.x);
}

/**
 * Function to calculate the absolute value of a __m128 vector.
 *
 * \return absolute value vector (__m128).
 */
static inline __m128
jbm_4xf32_abs (const __m128 x)  ///< __m128 vector.
{
  const JBM4xF32 y = {.i = JBM_4xF32_BITS_SIGN };
  return _mm_andnot_ps (y.x, x);
}

/**
 * Function to copy the sign of a __m128 vector to another __m128 vector.
 *
 * \return __m128 vector with magnitud of 1st vector and sign of 2nd vector.
 */
static inline __m128
jbm_4xf32_copysign (const __m128 x,
///< __m128 vector to preserve magnitude.
                    const __m128 y)     ///< __m128 vector to preserve sign.
{
  const JBM4xF32 m = {.i = JBM_4xF32_BITS_SIGN };
  return _mm_or_ps (jbm_4xf32_abs (x), _mm_and_ps (y, m.x));
}

/**
 * Function to calculate the hypot function (__m128).
 *
 * \return function value vector (__m128).
 */
static inline __m128
jbm_4xf32_hypot (const __m128 x,        ///< 1st __m128 vector.
                 const __m128 y)        ///< 2nd __m128 vector.
{
  const __m128 vinf = _mm_set1_ps (INFINITY);
  const __m128 ax = jbm_4xf32_abs (x);
  const __m128 ay = jbm_4xf32_abs (y);
  const __m128 a = _mm_max_ps (ax, ay);
  const __m128 b = _mm_min_ps (ax, ay);
  const __m128 t
    = _mm_andnot_ps (_mm_cmpeq_ps (a, _mm_setzero_ps ()), _mm_div_ps (b, a));
  return
    _mm_blendv_ps
    (_mm_blendv_ps (_mm_mul_ps (a,
                                _mm_sqrt_ps (_mm_fmadd_ps (t, t,
                                                           _mm_set1_ps (1.f)))),
                    _mm_add_ps (ax, ay), _mm_cmpunord_ps (ax, ay)), vinf,
     _mm_or_ps (_mm_cmpeq_ps (ax, vinf), _mm_cmpeq_ps (ay, vinf)));
}

/**
 * Function to calculate the rest of a division (__m128).
 *
 * \return rest value vector (in [0,|divisor|) interval).
 */
static inline __m128
jbm_4xf32_mod (const __m128 x,  ///< dividend (__m128).
               const __m128 d)  ///< divisor (__m128).
{
  const __m128 r = _mm_floor_ps (_mm_div_ps (x, d));
  __m128 rem = _mm_fnmadd_ps (d, r, x);
  rem = _mm_add_ps (rem, _mm_and_ps (d, _mm_cmplt_ps (rem, _mm_setzero_ps ())));
  rem = _mm_andnot_ps (_mm_cmpeq_ps (rem, d), rem);
  return
    _mm_blendv_ps (rem, _mm_mul_ps (_mm_set1_ps (0.5f), d),
                   _mm_cmpgt_ps (jbm_4xf32_abs (r), _mm_set1_ps (0x1p23f)));
}

/**
 * Function to implement the standard frexp function (__m128).
 *
 * \return normalized fraction value in [1/2,1) (__m128).
 */
static inline __m128
jbm_4xf32_frexp (const __m128 x,        ///< __m128 vector.
                 __m128i *e)    ///< pointer to the extracted exponents vector.
{
#if JBM_AVX512
  const __mmask8 is_special = _mm_fpclass_ps_mask (x, 0x9f);
  const __m128 m = _mm_getmant_ps (x, _MM_MANT_NORM_p5_1, _MM_MANT_SIGN_src);
  const __m128 exp = _mm_add_ps (_mm_getexp_ps (x), _mm_set1_ps (1.f));
  *e = _mm_maskz_cvtps_epi32 (~is_special, exp);
  return _mm_mask_mov_ps (m, is_special, x);
#else
  const __m128i zi = _mm_setzero_si128 ();
  const __m128i vbias = _mm_set1_epi32 ((int32_t) (JBM_F32_BIAS << 23u));
  const __m128i mant_mask = JBM_4xF32_BITS_MANTISSA;
  JBM4xF32 y;
  __m128i exp, is_sub, is_finite;
  // y=abs(x)
  y.x = jbm_4xf32_abs (x);
  // mask
  is_finite
    = _mm_cmpgt_epi32
    (_mm_set1_epi32 ((int32_t)
                     ((JBM_F32_BITS_EXPONENT - 1u) ^ JBM_F32_BITS_SIGN)),
     _mm_xor_si128 (_mm_sub_epi32 (y.i, _mm_set1_epi32 (1)),
                    JBM_4xF32_BITS_SIGN));
  // extract exponent
  exp = _mm_srli_epi32 (y.i, 23);
  // subnormals
  is_sub = _mm_and_si128 (is_finite, _mm_cmpeq_epi32 (exp, zi));
  y.x = _mm_blendv_ps (y.x,
                       _mm_mul_ps (y.x, _mm_set1_ps (0x1p23f)),
                       (__m128) is_sub);
  exp = _mm_blendv_epi8 (exp,
                         _mm_sub_epi32 (_mm_srli_epi32 (y.i, 23),
                                        _mm_set1_epi32 (23)), is_sub);
  // exponent
  *e = _mm_and_si128 (is_finite, _mm_sub_epi32 (exp, JBM_4xF32_BIAS));
  // build mantissa in [0.5,1)
  y.i = _mm_or_si128 (vbias, _mm_and_si128 (y.i, mant_mask));
  y.x = jbm_4xf32_copysign (y.x, x);
  return _mm_blendv_ps (x, y.x, (__m128) is_finite);
#endif
}

/**
 * Function to calculate the function \f$2^n\f$ with n an integer vector
 * (__m128i).
 *
 * \return function value (__m128).
 */
static inline __m128
jbm_4xf32_exp2n (const __m128i e)       ///< exponent vector (__m128i).
{
#if JBM_AVX512
  return _mm_scalef_ps (_mm_set1_ps (1.f), _mm_cvtepi32_ps (e));
#else
  const __m128i v127 = _mm_set1_epi32 (127);
  const __m128i es = _mm_max_epi32 (e, _mm_set1_epi32 (-150));
  JBM4xF32 x, sub;
  // subnormal
  sub.i = _mm_slli_epi32 (_mm_add_epi32 (es, _mm_set1_epi32 (150)), 23);
  sub.x = _mm_mul_ps (sub.x, _mm_set1_ps (0x1p-23f));
  // normal
  x.i = _mm_slli_epi32 (_mm_add_epi32 (e, v127), 23);
  x.i
    = _mm_blendv_epi8 (sub.i, x.i, _mm_cmpgt_epi32 (e, _mm_set1_epi32 (-127)));
  // infinity
  x.i = _mm_blendv_epi8 (x.i, JBM_4xF32_BITS_EXPONENT,
                         _mm_cmpgt_epi32 (e, v127));
  return x.x;
#endif
}

/**
 * Function to implement the standard ldexp function (__m128).
 *
 * \return function value (__m128).
 */
static inline __m128
jbm_4xf32_ldexp (const __m128 x,        ///< __m128 vector.
                 const __m128i e)       ///< exponent vector (__m128i).
{
#if JBM_AVX512
  return _mm_scalef_ps (x, _mm_cvtepi32_ps (e));
#else
  const __m128i vn126 = _mm_set1_epi32 (-126);
  const __m128i v127 = _mm_set1_epi32 (127);
  const __m128i e1
    = _mm_max_epi32 (_mm_min_epi32 (_mm_srai_epi32 (e, 1), v127), vn126);
  const __m128i e2
    = _mm_max_epi32 (_mm_min_epi32 (_mm_sub_epi32 (e, e1), v127), vn126);
  JBM4xF32 s1, s2;
  s1.i = _mm_slli_epi32 (_mm_add_epi32 (e1, v127), 23);
  s2.i = _mm_slli_epi32 (_mm_add_epi32 (e2, v127), 23);
  return _mm_mul_ps (_mm_mul_ps (x, s1.x), s2.x);
#endif
}

/**
 * Function to check small __m128 vectors.
 *
 * \return 1 on small number, 0 otherwise.
 */
static inline __m128
jbm_4xf32_small (const __m128 x)        ///< __m128 vector.
{
  return _mm_cmplt_ps (jbm_4xf32_abs (x), _mm_set1_ps (FLT_EPSILON));
}

/**
 * Function to calculate the __m128 vector with the components with lower
 * module in the [a, b] interval.
 * \f$\mathrm{modmin}(a, b)=\left\{\begin{array}{lc}
 * 0, & a\cdot b\le 0;\\
 * a, & a,b\ne 0,\;|a|<|b|;\\
 * b, & a,b\ne 0,\;|a|\ge|b|;
 * \end{array}\right.\f$.
 *
 * \return modmin __m128 vector.
 */
static inline __m128
jbm_4xf32_modmin (const __m128 a,       ///< 1st __m128d vector.
                  const __m128 b)       ///< 2nd __m128d vector.
{
  const __m128 z = _mm_setzero_ps ();
  __m128 aa, ab, y;
  ab = _mm_mul_ps (a, b);
  y = _mm_blendv_ps (z, a, _mm_cmpgt_ps (ab, z));
  aa = jbm_4xf32_abs (y);
  ab = jbm_4xf32_abs (b);
  return _mm_blendv_ps (y, b, _mm_cmpgt_ps (aa, ab));
}

/**
 * Function to interchange 2 __m128 vectors.
 */
static inline void
jbm_4xf32_change (__m128 *restrict a,   ///< 1st __m128 vector pointer.
                  __m128 *restrict b)   ///< 2nd __m128 vector pointer.
{
  __m128 c;
  JB_CHANGE (*a, *b, c);
}

/**
 * Function to calculate the double of a __m128 vector.
 *
 * \return __m128 double.
 */
static inline __m128
jbm_4xf32_dbl (const __m128 x)  ///< __m128d vector.
{
  return _mm_add_ps (x, x);
}

/**
 * Function to calculate the square of the components of a __m128 vector.
 *
 * \return __m128 vector square.
 */
static inline __m128
jbm_4xf32_sqr (const __m128 x)  ///< __m128 vector.
{
  return _mm_mul_ps (x, x);
}

/**
 * Function to perform an extrapolation between 2 __m128 vectors of 2D points.
 *
 * \return __m128 vector of y-coordinates of the extrapolated points.
 */
static inline __m128
jbm_4xf32_extrapolate (const __m128 x,
                       ///< __m128 vector of x-coordinates of the extrapolated
                       ///< points.
                       const __m128 x1,
                       ///< __m128 vector of x-coordinates of the 1st points.
                       const __m128 x2,
                       ///< __m128 vector of x-coordinates of the 2nd points.
                       const __m128 y1,
                       ///< __m128 vector of y-coordinates of the 1st points.
                       const __m128 y2)
                ///< __m128 vector of y-coordinates of the 2nd points.
{
  return _mm_fmadd_ps (_mm_sub_ps (x, x1),
                       _mm_div_ps (_mm_sub_ps
                                   (y2, y1), _mm_sub_ps (x2, x1)), y1);
}

/**
 * Function to perform an interpolation between 2 __m128 vectors of 2D points.
 *
 * \return __m128 vector of y-coordinates of the interpolated points.
 */
static inline __m128
jbm_4xf32_interpolate (const __m128 x,
                       ///< __m128 vector of x-coordinates of the interpolated
                       ///< points.
                       const __m128 x1,
                       ///< __m128 vector of x-coordinates of the 1st points.
                       const __m128 x2,
                       ///< __m128 vector of x-coordinates of the 2nd points.
                       const __m128 y1,
                       ///< __m128 vector of y-coordinates of the 1st points.
                       const __m128 y2)
                ///< __m128 vector of y-coordinates of the 2nd points.
{
  __m128 k;
  k = jbm_4xf32_extrapolate (x, x1, x2, y1, y2);
  k = _mm_blendv_ps (y1, k, _mm_cmpgt_ps (x, x1));
  return _mm_blendv_ps (y2, k, _mm_cmplt_ps (x, x2));
}

/**
 * Function to calculate the length of a __m128 vector of 2D segments.
 *
 * \return __m128 vector of segment lengths.
 */
static inline __m128
jbm_4xf32_v2_length (const __m128 x1,
///< __m128 vector of x-coordinates of the 1st points defining the segment.
                     const __m128 y1,
///< __m128 vector of y-coordinates of the 1st points defining the segment.
                     const __m128 x2,
///< __m128 vector of x-coordinates of the 2nd points defining the segment.
                     const __m128 y2)
///< __m128 vector of y-coordinates of the 2nd points defining the segment.
{
  return jbm_4xf32_hypot (_mm_sub_ps (x2, x1), _mm_sub_ps (y2, y1));
}

/**
 * Function to calculate the length of a __m128 vector of 3D segments.
 *
 * \return __m128 vector of segment lengths.
 */
static inline __m128
jbm_4xf32_v3_length (const __m128 x1,
///< __m128 vector of x-coordinates of the 1st points defining the segments.
                     const __m128 y1,
///< __m128 vector of y-coordinates of the 1st points defining the segments.
                     const __m128 z1,
///< __m128 vector of z-coordinates of the 1st points defining the segments.
                     const __m128 x2,
///< __m128 vector of x-coordinates of the 2nd points defining the segments.
                     const __m128 y2,
///< __m128 vector of y-coordinates of the 2nd points defining the segments.
                     const __m128 z2)
///< __m128 vector of z-coordinates of the 2nd points defining the segments.
{
  __m128 dx, dy, dz;
  dx = jbm_4xf32_sqr (_mm_sub_ps (x2, x1));
  dy = _mm_sub_ps (y2, y1);
  dy = _mm_fmadd_ps (dy, dy, dx);
  dz = _mm_sub_ps (z2, z1);
  return _mm_sqrt_ps (_mm_fmadd_ps (dz, dz, dy));
}

/**
 * Function to calculate a 1st order polynomial (__m128).
 *
 * \return __m128 vector of polynomial values.
 */
static inline __m128
jbm_4xf32_polynomial_1 (const __m128 x, ///< __m128 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm_fmadd_ps (x, _mm_set1_ps (p[1]), _mm_set1_ps (p[0]));
}

/**
 * Function to calculate a 2nd order polynomial (__m128).
 *
 * \return __m128 vector of polynomial values.
 */
static inline __m128
jbm_4xf32_polynomial_2 (const __m128 x, ///< __m128 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm_fmadd_ps (x,
                       jbm_4xf32_polynomial_1 (x, p + 1), _mm_set1_ps (p[0]));
}

/**
 * Function to calculate a 3rd order polynomial (__m128).
 *
 * \return __m128 vector of polynomial values.
 */
static inline __m128
jbm_4xf32_polynomial_3 (const __m128 x, ///< __m128 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm_fmadd_ps (x,
                       jbm_4xf32_polynomial_2 (x, p + 1), _mm_set1_ps (p[0]));
}

/**
 * Function to calculate a 4th order polynomial (__m128).
 *
 * \return __m128 vector of polynomial values.
 */
static inline __m128
jbm_4xf32_polynomial_4 (const __m128 x, ///< __m128 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm_fmadd_ps (x,
                       jbm_4xf32_polynomial_3 (x, p + 1), _mm_set1_ps (p[0]));
}

/**
 * Function to calculate a 5th order polynomial (__m128).
 *
 * \return __m128 vector of polynomial values.
 */
static inline __m128
jbm_4xf32_polynomial_5 (const __m128 x, ///< __m128 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm_fmadd_ps (x,
                       jbm_4xf32_polynomial_4 (x, p + 1), _mm_set1_ps (p[0]));
}

/**
 * Function to calculate a 6th order polynomial (__m128).
 *
 * \return __m128 vector of polynomial values.
 */
static inline __m128
jbm_4xf32_polynomial_6 (const __m128 x, ///< __m128 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm_fmadd_ps (x,
                       jbm_4xf32_polynomial_5 (x, p + 1), _mm_set1_ps (p[0]));
}

/**
 * Function to calculate a 7th order polynomial (__m128).
 *
 * \return __m128 vector of polynomial values.
 */
static inline __m128
jbm_4xf32_polynomial_7 (const __m128 x, ///< __m128 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm_fmadd_ps (x,
                       jbm_4xf32_polynomial_6 (x, p + 1), _mm_set1_ps (p[0]));
}

/**
 * Function to calculate a 8th order polynomial (__m128).
 *
 * \return __m128 vector of polynomial values.
 */
static inline __m128
jbm_4xf32_polynomial_8 (const __m128 x, ///< __m128 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm_fmadd_ps (x,
                       jbm_4xf32_polynomial_7 (x, p + 1), _mm_set1_ps (p[0]));
}

/**
 * Function to calculate a 9th order polynomial (__m128).
 *
 * \return __m128 vector of polynomial values.
 */
static inline __m128
jbm_4xf32_polynomial_9 (const __m128 x, ///< __m128 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm_fmadd_ps (x,
                       jbm_4xf32_polynomial_8 (x, p + 1), _mm_set1_ps (p[0]));
}

/**
 * Function to calculate a 10th order polynomial (__m128).
 *
 * \return __m128 vector of polynomial values.
 */
static inline __m128
jbm_4xf32_polynomial_10 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_fmadd_ps (x,
                       jbm_4xf32_polynomial_9 (x, p + 1), _mm_set1_ps (p[0]));
}

/**
 * Function to calculate a 11th order polynomial (__m128).
 *
 * \return __m128 vector of polynomial values.
 */
static inline __m128
jbm_4xf32_polynomial_11 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_fmadd_ps (x,
                       jbm_4xf32_polynomial_10 (x, p + 1), _mm_set1_ps (p[0]));
}

/**
 * Function to calculate a 12th order polynomial (__m128).
 *
 * \return __m128 vector of polynomial values.
 */
static inline __m128
jbm_4xf32_polynomial_12 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_fmadd_ps (x,
                       jbm_4xf32_polynomial_11 (x, p + 1), _mm_set1_ps (p[0]));
}

/**
 * Function to calculate a 13th order polynomial (__m128).
 *
 * \return __m128 vector of polynomial values.
 */
static inline __m128
jbm_4xf32_polynomial_13 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_fmadd_ps (x,
                       jbm_4xf32_polynomial_12 (x, p + 1), _mm_set1_ps (p[0]));
}

/**
 * Function to calculate a 14th order polynomial (__m128).
 *
 * \return __m128 vector of polynomial values.
 */
static inline __m128
jbm_4xf32_polynomial_14 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_fmadd_ps (x,
                       jbm_4xf32_polynomial_13 (x, p + 1), _mm_set1_ps (p[0]));
}

/**
 * Function to calculate a 15th order polynomial (__m128).
 *
 * \return __m128 vector of polynomial values.
 */
static inline __m128
jbm_4xf32_polynomial_15 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_fmadd_ps (x,
                       jbm_4xf32_polynomial_14 (x, p + 1), _mm_set1_ps (p[0]));
}

/**
 * Function to calculate a 16th order polynomial (__m128).
 *
 * \return __m128 vector of polynomial values.
 */
static inline __m128
jbm_4xf32_polynomial_16 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_fmadd_ps (x,
                       jbm_4xf32_polynomial_15 (x, p + 1), _mm_set1_ps (p[0]));
}

/**
 * Function to calculate a 17th order polynomial (__m128).
 *
 * \return __m128 vector of polynomial values.
 */
static inline __m128
jbm_4xf32_polynomial_17 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_fmadd_ps (x,
                       jbm_4xf32_polynomial_16 (x, p + 1), _mm_set1_ps (p[0]));
}

/**
 * Function to calculate a 18th order polynomial (__m128).
 *
 * \return __m128 vector of polynomial values.
 */
static inline __m128
jbm_4xf32_polynomial_18 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_fmadd_ps (x,
                       jbm_4xf32_polynomial_17 (x, p + 1), _mm_set1_ps (p[0]));
}

/**
 * Function to calculate a 19th order polynomial (__m128).
 *
 * \return __m128 vector of polynomial values.
 */
static inline __m128
jbm_4xf32_polynomial_19 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_fmadd_ps (x,
                       jbm_4xf32_polynomial_18 (x, p + 1), _mm_set1_ps (p[0]));
}

/**
 * Function to calculate a 20th order polynomial (__m128).
 *
 * \return __m128 vector of polynomial values.
 */
static inline __m128
jbm_4xf32_polynomial_20 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_fmadd_ps (x,
                       jbm_4xf32_polynomial_19 (x, p + 1), _mm_set1_ps (p[0]));
}

/**
 * Function to calculate a 21th order polynomial (__m128).
 *
 * \return __m128 vector of polynomial values.
 */
static inline __m128
jbm_4xf32_polynomial_21 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_fmadd_ps (x,
                       jbm_4xf32_polynomial_20 (x, p + 1), _mm_set1_ps (p[0]));
}

/**
 * Function to calculate a 22th order polynomial (__m128).
 *
 * \return __m128 vector of polynomial values.
 */
static inline __m128
jbm_4xf32_polynomial_22 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_fmadd_ps (x,
                       jbm_4xf32_polynomial_21 (x, p + 1), _mm_set1_ps (p[0]));
}

/**
 * Function to calculate a 23th order polynomial (__m128).
 *
 * \return __m128 vector of polynomial values.
 */
static inline __m128
jbm_4xf32_polynomial_23 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_fmadd_ps (x,
                       jbm_4xf32_polynomial_22 (x, p + 1), _mm_set1_ps (p[0]));
}

/**
 * Function to calculate a 24th order polynomial (__m128).
 *
 * \return __m128 vector of polynomial values.
 */
static inline __m128
jbm_4xf32_polynomial_24 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_fmadd_ps (x,
                       jbm_4xf32_polynomial_23 (x, p + 1), _mm_set1_ps (p[0]));
}

/**
 * Function to calculate a 25th order polynomial (__m128).
 *
 * \return __m128 vector of polynomial values.
 */
static inline __m128
jbm_4xf32_polynomial_25 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_fmadd_ps (x,
                       jbm_4xf32_polynomial_24 (x, p + 1), _mm_set1_ps (p[0]));
}

/**
 * Function to calculate a 26th order polynomial (__m128).
 *
 * \return __m128 vector of polynomial values.
 */
static inline __m128
jbm_4xf32_polynomial_26 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_fmadd_ps (x,
                       jbm_4xf32_polynomial_25 (x, p + 1), _mm_set1_ps (p[0]));
}

/**
 * Function to calculate a 27th order polynomial (__m128).
 *
 * \return __m128 vector of polynomial values.
 */
static inline __m128
jbm_4xf32_polynomial_27 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_fmadd_ps (x,
                       jbm_4xf32_polynomial_26 (x, p + 1), _mm_set1_ps (p[0]));
}

/**
 * Function to calculate a 28th order polynomial (__m128).
 *
 * \return __m128 vector of polynomial values.
 */
static inline __m128
jbm_4xf32_polynomial_28 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_fmadd_ps (x,
                       jbm_4xf32_polynomial_27 (x, p + 1), _mm_set1_ps (p[0]));
}

/**
 * Function to calculate a 29th order polynomial (__m128).
 *
 * \return __m128 vector of polynomial values.
 */
static inline __m128
jbm_4xf32_polynomial_29 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_fmadd_ps (x,
                       jbm_4xf32_polynomial_28 (x, p + 1), _mm_set1_ps (p[0]));
}

/**
 * Function to calculate a 0th+1st order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_1_0 (const __m128 x, ///< __m128 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm_div_ps (_mm_set1_ps (p[0]),
                     _mm_fmadd_ps (x, _mm_set1_ps (p[1]), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 0th+2nd order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_2_0 (const __m128 x, ///< __m128 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm_div_ps (_mm_set1_ps (p[0]),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_1
                                   (x, p + 1), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+1st order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_2_1 (const __m128 x, ///< __m128 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_1 (x, p),
                     _mm_fmadd_ps (x, _mm_set1_ps (p[2]), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 0th+3rd order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_3_0 (const __m128 x, ///< __m128 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm_div_ps (_mm_set1_ps (p[0]),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_2
                                   (x, p + 1), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 2nd+1st order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_3_1 (const __m128 x, ///< __m128 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_1 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_1
                                   (x, p + 2), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+2nd order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_3_2 (const __m128 x, ///< __m128 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_2 (x, p),
                     _mm_fmadd_ps (x, _mm_set1_ps (p[3]), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 0th+4th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_4_0 (const __m128 x, ///< __m128 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm_div_ps (_mm_set1_ps (p[0]),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_3
                                   (x, p + 1), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+3rd order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_4_1 (const __m128 x, ///< __m128 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_1 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_2
                                   (x, p + 2), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 2nd+2nd order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_4_2 (const __m128 x, ///< __m128 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_2 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_1
                                   (x, p + 3), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+3rd order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_4_3 (const __m128 x, ///< __m128 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_3 (x, p),
                     _mm_fmadd_ps (x, _mm_set1_ps (p[4]), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 0th+5th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_5_0 (const __m128 x, ///< __m128 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm_div_ps (_mm_set1_ps (p[0]),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_4
                                   (x, p + 1), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+4th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_5_1 (const __m128 x, ///< __m128 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_1 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_3
                                   (x, p + 2), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 2nd+3rd order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_5_2 (const __m128 x, ///< __m128 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_2 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_2
                                   (x, p + 3), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 3rd+2nd order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_5_3 (const __m128 x, ///< __m128 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_3 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_1
                                   (x, p + 4), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+4th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_5_4 (const __m128 x, ///< __m128 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_4 (x, p),
                     _mm_fmadd_ps (x, _mm_set1_ps (p[5]), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 0th+6th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_6_0 (const __m128 x, ///< __m128 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm_div_ps (_mm_set1_ps (p[0]),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_5
                                   (x, p + 1), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+5th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_6_1 (const __m128 x, ///< __m128 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_1 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_4
                                   (x, p + 2), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 2nd+4th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_6_2 (const __m128 x, ///< __m128 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_2 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_3
                                   (x, p + 3), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 3rd+3rd order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_6_3 (const __m128 x, ///< __m128 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_3 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_2
                                   (x, p + 4), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 4th+2nd order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_6_4 (const __m128 x, ///< __m128 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_4 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_1
                                   (x, p + 5), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+5th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_6_5 (const __m128 x, ///< __m128 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_5 (x, p),
                     _mm_fmadd_ps (x, _mm_set1_ps (p[6]), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 0th+7th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_7_0 (const __m128 x, ///< __m128 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm_div_ps (_mm_set1_ps (p[0]),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_6
                                   (x, p + 1), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+6th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_7_1 (const __m128 x, ///< __m128 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_1 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_5
                                   (x, p + 2), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 2nd+5th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_7_2 (const __m128 x, ///< __m128 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_2 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_4
                                   (x, p + 3), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 3rd+4th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_7_3 (const __m128 x, ///< __m128 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_3 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_3
                                   (x, p + 4), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 4th+3rd order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_7_4 (const __m128 x, ///< __m128 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_4 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_2
                                   (x, p + 5), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 5th+2nd order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_7_5 (const __m128 x, ///< __m128 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_5 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_1
                                   (x, p + 6), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+6th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_7_6 (const __m128 x, ///< __m128 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_6 (x, p),
                     _mm_fmadd_ps (x, _mm_set1_ps (p[7]), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 0th+8th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_8_0 (const __m128 x, ///< __m128 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm_div_ps (_mm_set1_ps (p[0]),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_7
                                   (x, p + 1), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+7th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_8_1 (const __m128 x, ///< __m128 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_1 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_6
                                   (x, p + 2), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 2nd+6th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_8_2 (const __m128 x, ///< __m128 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_2 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_5
                                   (x, p + 3), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 3rd+5th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_8_3 (const __m128 x, ///< __m128 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_3 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_4
                                   (x, p + 4), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 4th+4th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_8_4 (const __m128 x, ///< __m128 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_4 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_3
                                   (x, p + 5), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 5th+3rd order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_8_5 (const __m128 x, ///< __m128 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_5 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_2
                                   (x, p + 6), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 6th+2nd order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_8_6 (const __m128 x, ///< __m128 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_6 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_1
                                   (x, p + 7), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+7th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_8_7 (const __m128 x, ///< __m128 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_7 (x, p),
                     _mm_fmadd_ps (x, _mm_set1_ps (p[8]), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 0th+9th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_9_0 (const __m128 x, ///< __m128 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm_div_ps (_mm_set1_ps (p[0]),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_8
                                   (x, p + 1), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+8th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_9_1 (const __m128 x, ///< __m128 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_1 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_7
                                   (x, p + 2), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 2nd+7th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_9_2 (const __m128 x, ///< __m128 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_2 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_6
                                   (x, p + 3), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 3rd+6th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_9_3 (const __m128 x, ///< __m128 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_3 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_5
                                   (x, p + 4), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 4th+5th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_9_4 (const __m128 x, ///< __m128 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_4 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_4
                                   (x, p + 5), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 5th+4th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_9_5 (const __m128 x, ///< __m128 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_5 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_3
                                   (x, p + 6), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 6th+3rd order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_9_6 (const __m128 x, ///< __m128 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_6 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_2
                                   (x, p + 7), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 7th+2nd order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_9_7 (const __m128 x, ///< __m128 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_7 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_1
                                   (x, p + 8), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+8th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_9_8 (const __m128 x, ///< __m128 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_8 (x, p),
                     _mm_fmadd_ps (x, _mm_set1_ps (p[9]), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 0th+10th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_10_0 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (_mm_set1_ps (p[0]),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_9
                                   (x, p + 1), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+9th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_10_1 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_1 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_8
                                   (x, p + 2), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 2nd+8th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_10_2 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_2 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_7
                                   (x, p + 3), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 3rd+7th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_10_3 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_3 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_6
                                   (x, p + 4), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 4th+6th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_10_4 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_4 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_5
                                   (x, p + 5), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 5th+5th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_10_5 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_5 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_4
                                   (x, p + 6), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 6th+4th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_10_6 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_6 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_3
                                   (x, p + 7), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 7th+3rd order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_10_7 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_7 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_2
                                   (x, p + 8), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 8th+2nd order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_10_8 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_8 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_1
                                   (x, p + 9), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+9th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_10_9 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_9 (x, p),
                     _mm_fmadd_ps (x, _mm_set1_ps (p[10]), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 0th+11th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_11_0 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (_mm_set1_ps (p[0]),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_10
                                   (x, p + 1), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+10th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_11_1 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_1 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_9
                                   (x, p + 2), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 2nd+9th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_11_2 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_2 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_8
                                   (x, p + 3), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 3rd+8th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_11_3 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_3 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_7
                                   (x, p + 4), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 4th+7th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_11_4 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_4 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_6
                                   (x, p + 5), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 5th+6th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_11_5 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_5 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_5
                                   (x, p + 6), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 6th+5th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_11_6 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_6 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_4
                                   (x, p + 7), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 7th+4th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_11_7 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_7 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_3
                                   (x, p + 8), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 8th+3rd order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_11_8 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_8 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_2
                                   (x, p + 9), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 9th+2nd order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_11_9 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_9 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_1
                                   (x, p + 10), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+10th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_11_10 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_10 (x, p),
                     _mm_fmadd_ps (x, _mm_set1_ps (p[11]), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 0th+12th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_12_0 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (_mm_set1_ps (p[0]),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_11
                                   (x, p + 1), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+11th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_12_1 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_1 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_10
                                   (x, p + 2), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 2nd+10th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_12_2 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_2 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_9
                                   (x, p + 3), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 3rd+9th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_12_3 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_3 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_8
                                   (x, p + 4), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 4th+8th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_12_4 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_4 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_7
                                   (x, p + 5), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 5th+7th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_12_5 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_5 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_6
                                   (x, p + 6), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 6th+6th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_12_6 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_6 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_5
                                   (x, p + 7), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 7th+5th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_12_7 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_7 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_4
                                   (x, p + 8), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 8th+4th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_12_8 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_8 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_3
                                   (x, p + 9), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 9th+3rd order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_12_9 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_9 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_2
                                   (x, p + 10), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 10th+2nd order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_12_10 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_10 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_1
                                   (x, p + 11), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+11th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_12_11 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_11 (x, p),
                     _mm_fmadd_ps (x, _mm_set1_ps (p[12]), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 0th+13th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_13_0 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (_mm_set1_ps (p[0]),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_12
                                   (x, p + 1), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+12th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_13_1 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_1 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_11
                                   (x, p + 2), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 2nd+11th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_13_2 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_2 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_10
                                   (x, p + 3), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 3rd+10th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_13_3 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_3 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_9
                                   (x, p + 4), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 4th+9th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_13_4 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_4 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_8
                                   (x, p + 5), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 5th+8th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_13_5 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_5 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_7
                                   (x, p + 6), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 6th+7th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_13_6 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_6 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_6
                                   (x, p + 7), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 7th+6th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_13_7 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_7 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_5
                                   (x, p + 8), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 8th+5th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_13_8 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_8 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_4
                                   (x, p + 9), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 9th+4th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_13_9 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_9 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_3
                                   (x, p + 10), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 10th+3rd order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_13_10 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_10 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_2
                                   (x, p + 11), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 11th+2nd order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_13_11 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_11 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_1
                                   (x, p + 12), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+12th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_13_12 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_12 (x, p),
                     _mm_fmadd_ps (x, _mm_set1_ps (p[13]), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 0th+14th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_14_0 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (_mm_set1_ps (p[0]),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_13
                                   (x, p + 1), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+13th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_14_1 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_1 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_12
                                   (x, p + 2), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 2nd+12th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_14_2 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_2 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_11
                                   (x, p + 3), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 3rd+11th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_14_3 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_3 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_10
                                   (x, p + 4), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 4th+10th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_14_4 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_4 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_9
                                   (x, p + 5), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 5th+9th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_14_5 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_5 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_8
                                   (x, p + 6), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 6th+8th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_14_6 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_6 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_7
                                   (x, p + 7), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 7th+7th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_14_7 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_7 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_6
                                   (x, p + 8), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 8th+6th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_14_8 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_8 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_5
                                   (x, p + 9), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 9th+5th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_14_9 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_9 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_4
                                   (x, p + 10), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 10th+4th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_14_10 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_10 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_3
                                   (x, p + 11), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 11th+3rd order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_14_11 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_11 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_2
                                   (x, p + 12), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 12th+2nd order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_14_12 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_12 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_1
                                   (x, p + 13), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+13th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_14_13 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_13 (x, p),
                     _mm_fmadd_ps (x, _mm_set1_ps (p[14]), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 0th+15th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_15_0 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (_mm_set1_ps (p[0]),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_14
                                   (x, p + 1), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+14th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_15_1 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_1 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_13
                                   (x, p + 2), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 2nd+13th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_15_2 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_2 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_12
                                   (x, p + 3), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 3rd+12th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_15_3 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_3 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_11
                                   (x, p + 4), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 4th+11th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_15_4 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_4 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_10
                                   (x, p + 5), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 5th+10th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_15_5 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_5 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_9
                                   (x, p + 6), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 6th+9th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_15_6 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_6 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_8
                                   (x, p + 7), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 7th+8th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_15_7 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_7 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_7
                                   (x, p + 8), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 8th+7th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_15_8 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_8 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_6
                                   (x, p + 9), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 9th+6th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_15_9 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_9 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_5
                                   (x, p + 10), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 10th+5th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_15_10 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_10 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_4
                                   (x, p + 11), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 11th+4th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_15_11 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_11 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_3
                                   (x, p + 12), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 12th+3rd order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_15_12 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_12 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_2
                                   (x, p + 13), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 13th+2nd order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_15_13 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_13 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_1
                                   (x, p + 14), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+14th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_15_14 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_14 (x, p),
                     _mm_fmadd_ps (x, _mm_set1_ps (p[15]), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 0th+16th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_16_0 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (_mm_set1_ps (p[0]),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_15
                                   (x, p + 1), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+15th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_16_1 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_1 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_14
                                   (x, p + 2), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 2nd+14th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_16_2 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_2 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_13
                                   (x, p + 3), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 3rd+13th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_16_3 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_3 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_12
                                   (x, p + 4), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 4th+12th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_16_4 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_4 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_11
                                   (x, p + 5), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 5th+11th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_16_5 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_5 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_10
                                   (x, p + 6), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 6th+10th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_16_6 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_6 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_9
                                   (x, p + 7), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 7th+9th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_16_7 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_7 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_8
                                   (x, p + 8), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 8th+8th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_16_8 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_8 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_7
                                   (x, p + 9), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 9th+7th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_16_9 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_9 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_6
                                   (x, p + 10), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 10th+6th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_16_10 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_10 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_5
                                   (x, p + 11), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 11th+5th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_16_11 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_11 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_4
                                   (x, p + 12), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 12th+4th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_16_12 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_12 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_3
                                   (x, p + 13), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 13th+3rd order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_16_13 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_13 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_2
                                   (x, p + 14), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 14th+2nd order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_16_14 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_14 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_1
                                   (x, p + 15), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+15th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_16_15 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_15 (x, p),
                     _mm_fmadd_ps (x, _mm_set1_ps (p[16]), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 0th+17th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_17_0 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (_mm_set1_ps (p[0]),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_16
                                   (x, p + 1), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+16th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_17_1 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_1 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_15
                                   (x, p + 2), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 2nd+15th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_17_2 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_2 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_14
                                   (x, p + 3), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 3rd+14th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_17_3 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_3 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_13
                                   (x, p + 4), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 4th+13th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_17_4 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_4 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_12
                                   (x, p + 5), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 5th+12th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_17_5 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_5 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_11
                                   (x, p + 6), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 6th+11th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_17_6 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_6 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_10
                                   (x, p + 7), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 7th+10th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_17_7 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_7 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_9
                                   (x, p + 8), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 8th+9th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_17_8 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_8 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_8
                                   (x, p + 9), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 9th+8th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_17_9 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_9 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_7
                                   (x, p + 10), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 10th+7th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_17_10 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_10 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_6
                                   (x, p + 11), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 11th+6th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_17_11 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_11 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_5
                                   (x, p + 12), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 12th+5th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_17_12 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_12 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_4
                                   (x, p + 13), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 13th+4th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_17_13 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_13 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_3
                                   (x, p + 14), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 14th+3rd order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_17_14 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_14 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_2
                                   (x, p + 15), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 15th+2nd order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_17_15 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_15 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_1
                                   (x, p + 16), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+16th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_17_16 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_16 (x, p),
                     _mm_fmadd_ps (x, _mm_set1_ps (p[17]), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 0th+18th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_18_0 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (_mm_set1_ps (p[0]),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_17
                                   (x, p + 1), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+17th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_18_1 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_1 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_16
                                   (x, p + 2), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 2nd+16th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_18_2 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_2 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_15
                                   (x, p + 3), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 3rd+15th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_18_3 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_3 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_14
                                   (x, p + 4), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 4th+14th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_18_4 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_4 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_13
                                   (x, p + 5), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 5th+13th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_18_5 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_5 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_12
                                   (x, p + 6), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 6th+12th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_18_6 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_6 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_11
                                   (x, p + 7), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 7th+11th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_18_7 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_7 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_10
                                   (x, p + 8), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 8th+10th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_18_8 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_8 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_9
                                   (x, p + 9), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 9th+9th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_18_9 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_9 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_8
                                   (x, p + 10), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 10th+8th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_18_10 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_10 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_7
                                   (x, p + 11), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 11th+7th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_18_11 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_11 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_6
                                   (x, p + 12), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 12th+6th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_18_12 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_12 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_5
                                   (x, p + 13), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 13th+5th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_18_13 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_13 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_4
                                   (x, p + 14), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 14th+4th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_18_14 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_14 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_3
                                   (x, p + 15), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 15th+3rd order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_18_15 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_15 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_2
                                   (x, p + 16), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 16th+2nd order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_18_16 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_16 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_1
                                   (x, p + 17), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+17th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_18_17 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_17 (x, p),
                     _mm_fmadd_ps (x, _mm_set1_ps (p[18]), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 0th+19th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_19_0 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (_mm_set1_ps (p[0]),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_18
                                   (x, p + 1), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+18th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_19_1 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_1 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_17
                                   (x, p + 2), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 2nd+17th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_19_2 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_2 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_16
                                   (x, p + 3), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 3rd+16th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_19_3 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_3 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_15
                                   (x, p + 4), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 4th+15th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_19_4 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_4 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_14
                                   (x, p + 5), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 5th+14th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_19_5 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_5 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_13
                                   (x, p + 6), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 6th+13th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_19_6 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_6 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_12
                                   (x, p + 7), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 7th+12th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_19_7 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_7 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_11
                                   (x, p + 8), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 8th+11th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_19_8 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_8 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_10
                                   (x, p + 9), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 9th+10th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_19_9 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_9 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_9
                                   (x, p + 10), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 10th+9th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_19_10 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_10 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_8
                                   (x, p + 11), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 11th+8th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_19_11 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_11 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_7
                                   (x, p + 12), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 12th+7th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_19_12 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_12 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_6
                                   (x, p + 13), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 13th+6th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_19_13 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_13 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_5
                                   (x, p + 14), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 14th+5th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_19_14 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_14 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_4
                                   (x, p + 15), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 15th+4th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_19_15 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_15 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_3
                                   (x, p + 16), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 16th+3rd order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_19_16 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_16 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_2
                                   (x, p + 17), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 17th+2nd order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_19_17 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_17 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_1
                                   (x, p + 18), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+18th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_19_18 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_18 (x, p),
                     _mm_fmadd_ps (x, _mm_set1_ps (p[19]), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 0th+20th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_20_0 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (_mm_set1_ps (p[0]),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_19
                                   (x, p + 1), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+19th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_20_1 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_1 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_18
                                   (x, p + 2), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 2nd+18th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_20_2 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_2 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_17
                                   (x, p + 3), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 3rd+17th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_20_3 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_3 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_16
                                   (x, p + 4), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 4th+16th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_20_4 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_4 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_15
                                   (x, p + 5), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 5th+15th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_20_5 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_5 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_14
                                   (x, p + 6), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 6th+14th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_20_6 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_6 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_13
                                   (x, p + 7), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 7th+13th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_20_7 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_7 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_12
                                   (x, p + 8), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 8th+12th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_20_8 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_8 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_11
                                   (x, p + 9), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 9th+11th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_20_9 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_9 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_10
                                   (x, p + 10), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 10th+10th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_20_10 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_10 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_9
                                   (x, p + 11), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 11th+9th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_20_11 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_11 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_8
                                   (x, p + 12), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 12th+8th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_20_12 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_12 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_7
                                   (x, p + 13), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 13th+7th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_20_13 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_13 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_6
                                   (x, p + 14), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 14th+6th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_20_14 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_14 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_5
                                   (x, p + 15), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 15th+5th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_20_15 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_15 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_4
                                   (x, p + 16), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 16th+4th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_20_16 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_16 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_3
                                   (x, p + 17), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 17th+3rd order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_20_17 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_17 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_2
                                   (x, p + 18), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 18th+2nd order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_20_18 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_18 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_1
                                   (x, p + 19), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+19th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_20_19 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_19 (x, p),
                     _mm_fmadd_ps (x, _mm_set1_ps (p[20]), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 0th+21th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_21_0 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (_mm_set1_ps (p[0]),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_20
                                   (x, p + 1), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+20th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_21_1 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_1 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_19
                                   (x, p + 2), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 2nd+19th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_21_2 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_2 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_18
                                   (x, p + 3), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 3rd+18th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_21_3 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_3 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_17
                                   (x, p + 4), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 4th+17th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_21_4 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_4 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_16
                                   (x, p + 5), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 5th+16th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_21_5 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_5 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_15
                                   (x, p + 6), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 6th+15th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_21_6 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_6 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_14
                                   (x, p + 7), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 7th+14th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_21_7 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_7 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_13
                                   (x, p + 8), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 8th+13th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_21_8 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_8 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_12
                                   (x, p + 9), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 9th+12th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_21_9 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_9 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_11
                                   (x, p + 10), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 10th+11th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_21_10 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_10 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_10
                                   (x, p + 11), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 11th+10th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_21_11 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_11 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_9
                                   (x, p + 12), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 12th+9th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_21_12 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_12 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_8
                                   (x, p + 13), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 13th+8th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_21_13 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_13 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_7
                                   (x, p + 14), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 14th+7th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_21_14 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_14 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_6
                                   (x, p + 15), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 15th+6th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_21_15 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_15 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_5
                                   (x, p + 16), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 16th+5th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_21_16 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_16 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_4
                                   (x, p + 17), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 17th+4th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_21_17 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_17 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_3
                                   (x, p + 18), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 18th+3rd order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_21_18 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_18 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_2
                                   (x, p + 19), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 19th+2nd order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_21_19 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_19 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_1
                                   (x, p + 20), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+20th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_21_20 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_20 (x, p),
                     _mm_fmadd_ps (x, _mm_set1_ps (p[21]), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 0th+22th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_22_0 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (_mm_set1_ps (p[0]),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_21
                                   (x, p + 1), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+21th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_22_1 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_1 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_20
                                   (x, p + 2), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 2nd+20th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_22_2 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_2 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_19
                                   (x, p + 3), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 3rd+19th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_22_3 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_3 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_18
                                   (x, p + 4), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 4th+18th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_22_4 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_4 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_17
                                   (x, p + 5), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 5th+17th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_22_5 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_5 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_16
                                   (x, p + 6), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 6th+16th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_22_6 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_6 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_15
                                   (x, p + 7), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 7th+15th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_22_7 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_7 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_14
                                   (x, p + 8), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 8th+14th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_22_8 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_8 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_13
                                   (x, p + 9), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 9th+13th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_22_9 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_9 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_12
                                   (x, p + 10), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 10th+12th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_22_10 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_10 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_11
                                   (x, p + 11), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 11th+11th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_22_11 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_11 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_10
                                   (x, p + 12), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 12th+10th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_22_12 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_12 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_9
                                   (x, p + 13), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 13th+9th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_22_13 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_13 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_8
                                   (x, p + 14), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 14th+8th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_22_14 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_14 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_7
                                   (x, p + 15), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 15th+7th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_22_15 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_15 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_6
                                   (x, p + 16), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 16th+6th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_22_16 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_16 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_5
                                   (x, p + 17), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 17th+5th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_22_17 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_17 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_4
                                   (x, p + 18), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 18th+4th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_22_18 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_18 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_3
                                   (x, p + 19), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 19th+3rd order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_22_19 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_19 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_2
                                   (x, p + 20), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 20th+2nd order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_22_20 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_20 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_1
                                   (x, p + 21), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+21th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_22_21 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_21 (x, p),
                     _mm_fmadd_ps (x, _mm_set1_ps (p[22]), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 0th+23th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_23_0 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (_mm_set1_ps (p[0]),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_22
                                   (x, p + 1), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+22th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_23_1 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_1 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_21
                                   (x, p + 2), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 2nd+21th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_23_2 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_2 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_20
                                   (x, p + 3), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 3rd+20th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_23_3 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_3 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_19
                                   (x, p + 4), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 4th+19th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_23_4 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_4 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_18
                                   (x, p + 5), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 5th+18th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_23_5 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_5 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_17
                                   (x, p + 6), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 6th+17th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_23_6 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_6 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_16
                                   (x, p + 7), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 7th+16th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_23_7 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_7 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_15
                                   (x, p + 8), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 8th+15th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_23_8 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_8 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_14
                                   (x, p + 9), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 9th+14th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_23_9 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_9 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_13
                                   (x, p + 10), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 10th+13th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_23_10 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_10 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_12
                                   (x, p + 11), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 11th+12th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_23_11 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_11 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_11
                                   (x, p + 12), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 12th+11th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_23_12 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_12 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_10
                                   (x, p + 13), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 13th+10th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_23_13 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_13 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_9
                                   (x, p + 14), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 14th+9th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_23_14 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_14 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_8
                                   (x, p + 15), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 15th+8th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_23_15 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_15 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_7
                                   (x, p + 16), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 16th+7th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_23_16 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_16 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_6
                                   (x, p + 17), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 17th+6th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_23_17 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_17 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_5
                                   (x, p + 18), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 18th+5th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_23_18 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_18 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_4
                                   (x, p + 19), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 19th+4th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_23_19 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_19 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_3
                                   (x, p + 20), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 20th+3rd order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_23_20 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_20 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_2
                                   (x, p + 21), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 21th+2nd order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_23_21 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_21 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_1
                                   (x, p + 22), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+22th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_23_22 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_22 (x, p),
                     _mm_fmadd_ps (x, _mm_set1_ps (p[23]), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 0th+24th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_24_0 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (_mm_set1_ps (p[0]),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_23
                                   (x, p + 1), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+23th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_24_1 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_1 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_22
                                   (x, p + 2), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 2nd+22th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_24_2 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_2 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_21
                                   (x, p + 3), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 3rd+21th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_24_3 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_3 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_20
                                   (x, p + 4), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 4th+20th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_24_4 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_4 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_19
                                   (x, p + 5), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 5th+19th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_24_5 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_5 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_18
                                   (x, p + 6), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 6th+18th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_24_6 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_6 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_17
                                   (x, p + 7), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 7th+17th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_24_7 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_7 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_16
                                   (x, p + 8), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 8th+16th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_24_8 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_8 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_15
                                   (x, p + 9), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 9th+15th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_24_9 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_9 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_14
                                   (x, p + 10), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 10th+14th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_24_10 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_10 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_13
                                   (x, p + 11), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 11th+13th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_24_11 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_11 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_12
                                   (x, p + 12), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 12th+12th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_24_12 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_12 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_11
                                   (x, p + 13), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 13th+11th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_24_13 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_13 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_10
                                   (x, p + 14), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 14th+10th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_24_14 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_14 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_9
                                   (x, p + 15), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 15th+9th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_24_15 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_15 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_8
                                   (x, p + 16), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 16th+8th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_24_16 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_16 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_7
                                   (x, p + 17), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 17th+7th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_24_17 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_17 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_6
                                   (x, p + 18), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 18th+6th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_24_18 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_18 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_5
                                   (x, p + 19), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 19th+5th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_24_19 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_19 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_4
                                   (x, p + 20), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 20th+4th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_24_20 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_20 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_3
                                   (x, p + 21), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 21th+3rd order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_24_21 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_21 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_2
                                   (x, p + 22), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 22th+2nd order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_24_22 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_22 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_1
                                   (x, p + 23), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+23th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_24_23 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_23 (x, p),
                     _mm_fmadd_ps (x, _mm_set1_ps (p[24]), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 0th+25th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_25_0 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (_mm_set1_ps (p[0]),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_24
                                   (x, p + 1), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+24th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_25_1 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_1 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_23
                                   (x, p + 2), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 2nd+23th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_25_2 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_2 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_22
                                   (x, p + 3), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 3rd+22th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_25_3 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_3 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_21
                                   (x, p + 4), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 4th+21th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_25_4 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_4 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_20
                                   (x, p + 5), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 5th+20th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_25_5 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_5 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_19
                                   (x, p + 6), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 6th+19th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_25_6 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_6 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_18
                                   (x, p + 7), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 7th+18th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_25_7 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_7 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_17
                                   (x, p + 8), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 8th+17th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_25_8 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_8 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_16
                                   (x, p + 9), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 9th+16th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_25_9 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_9 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_15
                                   (x, p + 10), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 10th+15th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_25_10 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_10 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_14
                                   (x, p + 11), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 11th+14th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_25_11 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_11 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_13
                                   (x, p + 12), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 12th+13th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_25_12 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_12 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_12
                                   (x, p + 13), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 13th+12th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_25_13 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_13 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_11
                                   (x, p + 14), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 14th+11th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_25_14 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_14 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_10
                                   (x, p + 15), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 15th+10th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_25_15 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_15 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_9
                                   (x, p + 16), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 16th+9th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_25_16 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_16 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_8
                                   (x, p + 17), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 17th+8th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_25_17 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_17 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_7
                                   (x, p + 18), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 18th+7th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_25_18 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_18 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_6
                                   (x, p + 19), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 19th+6th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_25_19 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_19 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_5
                                   (x, p + 20), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 20th+5th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_25_20 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_20 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_4
                                   (x, p + 21), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 21th+4th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_25_21 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_21 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_3
                                   (x, p + 22), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 22th+3rd order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_25_22 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_22 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_2
                                   (x, p + 23), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 23th+2nd order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_25_23 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_23 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_1
                                   (x, p + 24), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+24th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_25_24 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_24 (x, p),
                     _mm_fmadd_ps (x, _mm_set1_ps (p[25]), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 0th+26th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_26_0 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (_mm_set1_ps (p[0]),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_25
                                   (x, p + 1), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+25th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_26_1 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_1 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_24
                                   (x, p + 2), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 2nd+24th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_26_2 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_2 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_23
                                   (x, p + 3), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 3rd+23th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_26_3 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_3 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_22
                                   (x, p + 4), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 4th+22th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_26_4 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_4 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_21
                                   (x, p + 5), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 5th+21th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_26_5 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_5 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_20
                                   (x, p + 6), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 6th+20th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_26_6 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_6 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_19
                                   (x, p + 7), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 7th+19th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_26_7 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_7 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_18
                                   (x, p + 8), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 8th+18th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_26_8 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_8 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_17
                                   (x, p + 9), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 9th+17th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_26_9 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_9 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_16
                                   (x, p + 10), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 10th+16th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_26_10 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_10 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_15
                                   (x, p + 11), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 11th+15th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_26_11 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_11 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_14
                                   (x, p + 12), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 12th+14th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_26_12 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_12 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_13
                                   (x, p + 13), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 13th+13th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_26_13 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_13 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_12
                                   (x, p + 14), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 14th+12th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_26_14 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_14 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_11
                                   (x, p + 15), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 15th+11th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_26_15 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_15 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_10
                                   (x, p + 16), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 16th+10th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_26_16 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_16 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_9
                                   (x, p + 17), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 17th+9th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_26_17 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_17 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_8
                                   (x, p + 18), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 18th+8th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_26_18 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_18 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_7
                                   (x, p + 19), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 19th+7th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_26_19 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_19 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_6
                                   (x, p + 20), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 20th+6th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_26_20 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_20 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_5
                                   (x, p + 21), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 21th+5th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_26_21 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_21 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_4
                                   (x, p + 22), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 22th+4th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_26_22 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_22 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_3
                                   (x, p + 23), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 23th+3rd order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_26_23 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_23 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_2
                                   (x, p + 24), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 24th+2nd order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_26_24 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_24 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_1
                                   (x, p + 25), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+25th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_26_25 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_25 (x, p),
                     _mm_fmadd_ps (x, _mm_set1_ps (p[26]), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 0th+27th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_27_0 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (_mm_set1_ps (p[0]),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_26
                                   (x, p + 1), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+26th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_27_1 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_1 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_25
                                   (x, p + 2), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 2nd+25th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_27_2 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_2 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_24
                                   (x, p + 3), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 3rd+24th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_27_3 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_3 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_23
                                   (x, p + 4), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 4th+23th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_27_4 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_4 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_22
                                   (x, p + 5), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 5th+22th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_27_5 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_5 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_21
                                   (x, p + 6), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 6th+21th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_27_6 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_6 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_20
                                   (x, p + 7), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 7th+20th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_27_7 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_7 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_19
                                   (x, p + 8), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 8th+19th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_27_8 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_8 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_18
                                   (x, p + 9), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 9th+18th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_27_9 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_9 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_17
                                   (x, p + 10), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 10th+17th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_27_10 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_10 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_16
                                   (x, p + 11), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 11th+16th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_27_11 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_11 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_15
                                   (x, p + 12), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 12th+15th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_27_12 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_12 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_14
                                   (x, p + 13), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 13th+14th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_27_13 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_13 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_13
                                   (x, p + 14), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 14th+13th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_27_14 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_14 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_12
                                   (x, p + 15), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 15th+12th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_27_15 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_15 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_11
                                   (x, p + 16), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 16th+11th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_27_16 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_16 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_10
                                   (x, p + 17), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 17th+10th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_27_17 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_17 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_9
                                   (x, p + 18), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 18th+9th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_27_18 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_18 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_8
                                   (x, p + 19), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 19th+8th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_27_19 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_19 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_7
                                   (x, p + 20), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 20th+7th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_27_20 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_20 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_6
                                   (x, p + 21), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 21th+6th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_27_21 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_21 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_5
                                   (x, p + 22), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 22th+5th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_27_22 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_22 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_4
                                   (x, p + 23), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 23th+4th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_27_23 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_23 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_3
                                   (x, p + 24), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 24th+3rd order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_27_24 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_24 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_2
                                   (x, p + 25), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 25th+2nd order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_27_25 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_25 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_1
                                   (x, p + 26), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+26th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_27_26 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_26 (x, p),
                     _mm_fmadd_ps (x, _mm_set1_ps (p[27]), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 0th+28th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_28_0 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (_mm_set1_ps (p[0]),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_27
                                   (x, p + 1), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+27th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_28_1 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_1 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_26
                                   (x, p + 2), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 2nd+26th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_28_2 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_2 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_25
                                   (x, p + 3), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 3rd+25th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_28_3 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_3 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_24
                                   (x, p + 4), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 4th+24th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_28_4 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_4 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_23
                                   (x, p + 5), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 5th+23th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_28_5 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_5 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_22
                                   (x, p + 6), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 6th+22th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_28_6 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_6 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_21
                                   (x, p + 7), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 7th+21th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_28_7 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_7 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_20
                                   (x, p + 8), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 8th+20th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_28_8 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_8 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_19
                                   (x, p + 9), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 9th+19th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_28_9 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_9 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_18
                                   (x, p + 10), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 10th+18th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_28_10 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_10 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_17
                                   (x, p + 11), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 11th+17th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_28_11 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_11 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_16
                                   (x, p + 12), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 12th+16th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_28_12 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_12 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_15
                                   (x, p + 13), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 13th+15th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_28_13 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_13 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_14
                                   (x, p + 14), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 14th+14th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_28_14 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_14 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_13
                                   (x, p + 15), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 15th+13th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_28_15 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_15 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_12
                                   (x, p + 16), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 16th+12th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_28_16 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_16 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_11
                                   (x, p + 17), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 17th+11th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_28_17 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_17 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_10
                                   (x, p + 18), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 18th+10th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_28_18 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_18 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_9
                                   (x, p + 19), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 19th+9th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_28_19 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_19 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_8
                                   (x, p + 20), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 20th+8th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_28_20 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_20 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_7
                                   (x, p + 21), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 21th+7th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_28_21 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_21 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_6
                                   (x, p + 22), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 22th+6th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_28_22 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_22 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_5
                                   (x, p + 23), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 23th+5th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_28_23 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_23 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_4
                                   (x, p + 24), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 24th+4th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_28_24 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_24 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_3
                                   (x, p + 25), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 25th+3rd order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_28_25 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_25 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_2
                                   (x, p + 26), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 26th+2nd order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_28_26 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_26 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_1
                                   (x, p + 27), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+27th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_28_27 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_27 (x, p),
                     _mm_fmadd_ps (x, _mm_set1_ps (p[28]), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 0th+29th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_29_0 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (_mm_set1_ps (p[0]),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_28
                                   (x, p + 1), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+28th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_29_1 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_1 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_27
                                   (x, p + 2), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 2nd+27th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_29_2 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_2 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_26
                                   (x, p + 3), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 3rd+26th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_29_3 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_3 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_25
                                   (x, p + 4), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 4th+25th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_29_4 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_4 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_24
                                   (x, p + 5), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 5th+24th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_29_5 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_5 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_23
                                   (x, p + 6), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 6th+23th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_29_6 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_6 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_22
                                   (x, p + 7), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 7th+22th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_29_7 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_7 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_21
                                   (x, p + 8), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 8th+21th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_29_8 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_8 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_20
                                   (x, p + 9), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 9th+20th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_29_9 (const __m128 x,        ///< __m128 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_9 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_19
                                   (x, p + 10), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 10th+19th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_29_10 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_10 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_18
                                   (x, p + 11), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 11th+18th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_29_11 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_11 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_17
                                   (x, p + 12), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 12th+17th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_29_12 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_12 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_16
                                   (x, p + 13), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 13th+16th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_29_13 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_13 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_15
                                   (x, p + 14), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 14th+15th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_29_14 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_14 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_14
                                   (x, p + 15), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 15th+14th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_29_15 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_15 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_13
                                   (x, p + 16), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 16th+13th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_29_16 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_16 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_12
                                   (x, p + 17), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 17th+12th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_29_17 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_17 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_11
                                   (x, p + 18), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 18th+11th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_29_18 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_18 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_10
                                   (x, p + 19), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 19th+10th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_29_19 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_19 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_9
                                   (x, p + 20), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 20th+9th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_29_20 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_20 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_8
                                   (x, p + 21), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 21th+8th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_29_21 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_21 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_7
                                   (x, p + 22), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 22th+7th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_29_22 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_22 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_6
                                   (x, p + 23), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 23th+6th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_29_23 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_23 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_5
                                   (x, p + 24), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 24th+5th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_29_24 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_24 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_4
                                   (x, p + 25), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 25th+4th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_29_25 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_25 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_3
                                   (x, p + 26), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 26th+3rd order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_29_26 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_26 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_2
                                   (x, p + 27), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 27th+2nd order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_29_27 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_27 (x, p),
                     _mm_fmadd_ps (x,
                                   jbm_4xf32_polynomial_1
                                   (x, p + 28), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+28th order rational (__m128).
 *
 * \return __m128 vector of rational values.
 */
static inline __m128
jbm_4xf32_rational_29_28 (const __m128 x,       ///< __m128 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm_div_ps (jbm_4xf32_polynomial_28 (x, p),
                     _mm_fmadd_ps (x, _mm_set1_ps (p[29]), _mm_set1_ps (1.f)));
}

/**
 * Function to calculate the well-conditioned function cbrt(x) for x
 * \f$\in\left[\frac12\;,1\right]\f$ (__m128).
 *
 * \return function value (__m128).
 */
static inline __m128
jbm_4xf32_cbrtwc (const __m128 x)
                ///< __m128 vector \f$\in\left[\frac12,\;1\right]\f$.
{
  return jbm_4xf32_rational_5_3 (x, K_CBRTWC_F32);
}

/**
 * Function to calculate the function cbrt(x) function (__m128).
 *
 * \return function value (__m128).
 */
static inline __m128
jbm_4xf32_cbrt (const __m128 x) ///< __m128 vector.
{
  __m128 xa, f, s;
  __m128i e, q, r;
  xa = jbm_4xf32_abs (x);
  f = jbm_4xf32_frexp (xa, &e);
  // q = floor(e / 3)
  q =
    _mm_cvtps_epi32 (_mm_floor_ps
                     (_mm_mul_ps
                      (_mm_cvtepi32_ps (e), _mm_set1_ps (1.f / 3.f))));
  // r = e - 3 * q
  r = _mm_sub_epi32 (e, _mm_add_epi32 (q, _mm_add_epi32 (q, q)));
  s = _mm_set1_ps (1.f);
#if JBM_AVX512
  s = _mm_mask_blend_ps (_mm_cmpeq_epi32_mask (r, _mm_set1_epi32 (1)), s,
                         JBM_4xF32_CBRT2);
  s = _mm_mask_blend_ps (_mm_cmpeq_epi32_mask (r, _mm_set1_epi32 (2)), s,
                         JBM_4xF32_CBRT4);
#else
  s = _mm_blendv_ps (s, JBM_4xF32_CBRT2,
                     (__m128) _mm_cmpeq_epi32 (r, _mm_set1_epi32 (1)));
  s = _mm_blendv_ps (s, JBM_4xF32_CBRT4,
                     (__m128) _mm_cmpeq_epi32 (r, _mm_set1_epi32 (2)));
#endif
  return
    _mm_blendv_ps
    (jbm_4xf32_copysign (jbm_4xf32_ldexp (_mm_mul_ps (jbm_4xf32_cbrtwc (f), s),
                                          q), x), x,
     _mm_or_ps (_mm_cmpeq_ps (xa, _mm_setzero_ps ()),
                _mm_cmpnlt_ps (xa, _mm_set1_ps (INFINITY))));
}

/**
 * Function to calculate the well-conditioned function exp2(x) for x in
 * \f$\in\left[\frac12\;,1\right]\f$ (__m128).
 *
 * \return function value.
 */
static inline __m128
jbm_4xf32_exp2wc (const __m128 x)
                ///< __m128 vector \f$\in[\frac12,1]\f$.
{
  return jbm_4xf32_polynomial_5 (x, K_EXP2WC_F32);
}

/**
 * Function to calculate the function exp2(x) using the jbm_expwc_4xf32 and
 * jbm_4xf32_exp2n functions (__m128).
 *
 * \return function value (__m128).
 */
static inline __m128
jbm_4xf32_exp2 (const __m128 x) ///< __m128 vector.
{
#if JBM_AVX512
  const __m128 y = _mm_floor_ps (x);
  return
    _mm_scalef_ps
    (jbm_4xf32_exp2wc
     (_mm_mask_mov_ps (_mm_sub_ps (x, y),
                       _mm_cmp_ps_mask (jbm_4xf32_abs (y),
                                        _mm_set1_ps (INFINITY), _CMP_EQ_OQ),
                       _mm_setzero_ps ())), y);
#else
  const __m128 y = _mm_floor_ps (x);
  return
    _mm_mul_ps
    (jbm_4xf32_exp2n
     (_mm_cvtps_epi32 (_mm_max_ps (_mm_min_ps (y, _mm_set1_ps (128.f)),
                                   _mm_set1_ps (-150.f)))),
     jbm_4xf32_exp2wc (_mm_andnot_ps (_mm_cmpeq_ps (jbm_4xf32_abs (y),
                                                    _mm_set1_ps (INFINITY)),
                                      _mm_sub_ps (x, y))));
#endif
}

/**
 * Function to calculate the function exp(x) using the jbm_4xf32_exp2 function
 * (__m128).
 *
 * \return function value.
 */
static inline __m128
jbm_4xf32_exp (const __m128 x)  ///< __m128 vector.
{
  return jbm_4xf32_exp2 (_mm_mul_ps (x, _mm_set1_ps (M_LOG2Ef)));
}

/**
 * Function to calculate the function exp10(x) using the jbm_exp2_4xdbl
 * function (__m128).
 *
 * \return function value.
 */
static inline __m128
jbm_4xf32_exp10 (const __m128 x)        ///< __m128 vector.
{
  return jbm_4xf32_exp2 (_mm_mul_ps (x, _mm_set1_ps (JBM_LOG2_10f)));
}

/**
 * Function to calculate the well-conditioned function expm1(x) for
 * \f$x\in\left[-\log(2)/2,\log(2)/2\right]\f$ (__m128).
 *
 * \return function value (__m128).
 */
static inline __m128
jbm_4xf32_expm1wc (const __m128 x)
///< __m128 vector \f$\in\left[-\log(2)/2,\log(2)/2\right]\f$.
{
  const float a1 = K_EXPM1WC_F32[0];
  const float b1 = K_EXPM1WC_F32[1];
  const float b2 = K_EXPM1WC_F32[2];
  const float b4 = K_EXPM1WC_F32[3];
  __m128 x2;
  x2 = jbm_4xf32_sqr (x);
  x2 = _mm_fmadd_ps (x2, _mm_set1_ps (b4), _mm_set1_ps (b2));
  x2 = _mm_fmadd_ps (x2, x, _mm_set1_ps (b1));
  x2 = _mm_fmadd_ps (x2, x, _mm_set1_ps (1.f));
  return _mm_mul_ps (x, _mm_div_ps (_mm_set1_ps (a1), x2));
}

/**
 * Function to calculate the function expm1(x) using the jbm_4xf32_expm1wc and
 * jbm_4xf32_exp functions (__m128).
 *
 * \return function value (__m128).
 */
static inline __m128
jbm_4xf32_expm1 (const __m128 x)        ///< __m128 vector.
{
  return
    _mm_blendv_ps (_mm_sub_ps (jbm_4xf32_exp (x), _mm_set1_ps (1.f)),
                   jbm_4xf32_expm1wc (x),
                   _mm_cmplt_ps (jbm_4xf32_abs (x),
                                 _mm_set1_ps (M_LN2f / 2.f)));
}

/**
 * Function to calculate the well-conditioned function log2(1+x) for x in
 * \f$[\sqrt{0.5}-1,\sqrt{2}-1]\f$ (__m128).
 *
 * \return function value (__m128).
 */
static inline __m128
jbm_4xf32_log2wc (const __m128 x)       ///< __m128 vector.
{
  return _mm_mul_ps (x, jbm_4xf32_rational_5_2 (x, K_LOG2WC_F32));
}

/**
 * Function to calculate the function log_2(x) using jbm_4xf32_log2wc and
 * jbm_4xf32_frexp (__m128).
 *
 * \return function value (__m128).
 */
static inline __m128
jbm_4xf32_log2 (const __m128 x) ///< __m128 vector.
{
  const __m128 v1 = _mm_set1_ps (1.f);
  const __m128 z = _mm_setzero_ps ();
#if JBM_AVX512
  __m128 e = _mm_getexp_ps (x);
  __m128 m = _mm_getmant_ps (x, _MM_MANT_NORM_1_2, _MM_MANT_SIGN_zero);
  const __mmask8 gt = _mm_cmp_ps_mask (m, _mm_set1_ps (M_SQRT2f), _CMP_GT_OQ);
  m = _mm_mask_mul_ps (m, gt, m, _mm_set1_ps (0.5f));
  e = _mm_mask_add_ps (e, gt, e, v1);
  const __m128
    y = _mm_mask_mov_ps (_mm_add_ps (jbm_4xf32_log2wc (_mm_sub_ps (m, v1)), e),
                         _mm_cmp_ps_mask (x, z, _CMP_EQ_OQ),
                         _mm_set1_ps (-INFINITY));
  return _mm_mask_mov_ps (y, _mm_cmp_ps_mask (x, z, _CMP_LT_OQ),
                          _mm_set1_ps (NAN));
#else
  __m128 y;
  __m128i e;
  y = jbm_4xf32_frexp (x, &e);
  const __m128 m = _mm_cmplt_ps (y, _mm_set1_ps (M_SQRT1_2f));
  y = _mm_add_ps (y, _mm_and_ps (m, y));
  e = _mm_add_epi32 (e, (__m128i) m);
  y = _mm_add_ps (jbm_4xf32_log2wc (_mm_sub_ps (y, v1)), _mm_cvtepi32_ps (e));
  y = _mm_blendv_ps (y, _mm_set1_ps (-INFINITY), _mm_cmpeq_ps (x, z));
  y = _mm_blendv_ps (y, _mm_set1_ps (NAN), _mm_cmplt_ps (x, z));
  return
    _mm_blendv_ps (y, x,
                   _mm_or_ps (_mm_cmpunord_ps (x, x),
                              _mm_cmpeq_ps (x, _mm_set1_ps (INFINITY))));
#endif
}

/**
 * Function to calculate the function log(x) using jbm_4xf32_log2 (__m128).
 *
 * \return function value (__m128).
 */
static inline __m128
jbm_4xf32_log (const __m128 x)  ///< __m128 vector.
{
  return _mm_mul_ps (jbm_4xf32_log2 (x), _mm_set1_ps (M_LN2f));
}

/**
 * Function to calculate the function log10(x) using jbm_log2_4xdbl.
 *
 * \return function value (__m128).
 */
static inline __m128
jbm_4xf32_log10 (const __m128 x)        ///< __m128 vector.
{
  return _mm_mul_ps (jbm_4xf32_log2 (x), _mm_set1_ps (JBM_LOG10_2f));
}

/**
 * Function to calculate the function log2(1+x) using jbm_4xf32_log2wc
 * (__m128).
 *
 * \return function value (__m128).
 */
static inline __m128
jbm_4xf32_log2p1 (const __m128 x)       ///< __m128 vector.
{
  const __m128 v1 = _mm_set1_ps (1.f);
  const __m128 vm1 = _mm_set1_ps (-1.f);
#if JBM_AVX512
  const __mmask8 in_wc
    = _mm_cmp_ps_mask (x, _mm_set1_ps (M_SQRT1_2f - 1.f), _CMP_GE_OQ)
    & _mm_cmp_ps_mask (x, _mm_set1_ps (M_SQRT2f - 1.f), _CMP_LE_OQ);
  const __mmask8 huge = _mm_cmp_ps_mask (x, _mm_set1_ps (0x1p24f), _CMP_GT_OQ);
  const __m128 u = _mm_mask_add_ps (x, ~huge, x, v1);
  __m128 e = _mm_maskz_getexp_ps (~in_wc, u);
  __m128 m = _mm_getmant_ps (u, _MM_MANT_NORM_1_2, _MM_MANT_SIGN_zero);
  const __mmask8 gt = _mm_cmp_ps_mask (m, _mm_set1_ps (M_SQRT2f), _CMP_GT_OQ);
  m = _mm_mask_mul_ps (m, gt, m, _mm_set1_ps (0.5f));
  e = _mm_mask_add_ps (e, gt, e, v1);
  e = _mm_maskz_mov_ps (~in_wc, e);
  const __m128 arg = _mm_mask_blend_ps (in_wc, _mm_sub_ps (m, v1), x);
  const __m128 y = _mm_mask_mov_ps (_mm_add_ps (jbm_4xf32_log2wc (arg), e),
                                    _mm_cmp_ps_mask (x, vm1, _CMP_EQ_OQ),
                                    _mm_set1_ps (-INFINITY));
  return _mm_mask_mov_ps (y, _mm_cmp_ps_mask (x, vm1, _CMP_LT_OQ),
                          _mm_set1_ps (NAN));
#else
  const __m128 in_wc
    = _mm_and_ps (_mm_cmpge_ps (x, _mm_set1_ps (M_SQRT1_2f - 1.f)),
                  _mm_cmple_ps (x, _mm_set1_ps (M_SQRT2f - 1.f)));
  const __m128 huge = _mm_cmpgt_ps (x, _mm_set1_ps (0x1p24f));
  const __m128 u = _mm_blendv_ps (_mm_add_ps (x, v1), x, huge);
  __m128i ei;
  __m128 m = jbm_4xf32_frexp (u, &ei);
  const __m128 lt_sqrt = _mm_cmplt_ps (m, _mm_set1_ps (M_SQRT1_2f));
  m = _mm_add_ps (m, _mm_and_ps (m, lt_sqrt));
  ei = _mm_add_epi32 (ei, (__m128i) lt_sqrt);
  const __m128 e = _mm_andnot_ps (in_wc, _mm_cvtepi32_ps (ei));
  const __m128 arg = _mm_blendv_ps (_mm_sub_ps (m, v1), x, in_wc);
  __m128 y = _mm_add_ps (jbm_4xf32_log2wc (arg), e);
  y = _mm_blendv_ps (y, _mm_set1_ps (-INFINITY), _mm_cmpeq_ps (x, vm1));
  y = _mm_blendv_ps (y, _mm_set1_ps (NAN), _mm_cmplt_ps (x, vm1));
  return
    _mm_blendv_ps (y, x,
                   _mm_or_ps (_mm_cmpunord_ps (x, x),
                              _mm_cmpeq_ps (x, _mm_set1_ps (INFINITY))));
#endif
}

/**
 * Function to calculate the function log(1+x) from jbm_4xf32_log2p1
 * (__m128).
 *
 * \return function value (__m128).
 */
static inline __m128
jbm_4xf32_log1p (const __m128 x)        ///< __m128 vector.
{
  return _mm_mul_ps (jbm_4xf32_log2p1 (x), _mm_set1_ps (M_LN2f));
}

/**
 * Function to calculate the function log10(1+x) from jbm_4xf32_log2p1
 * (__m128).
 *
 * \return function value (__m128).
 */
static inline __m128
jbm_4xf32_log10p1 (const __m128 x)      ///< __m128 vector.
{
  return _mm_mul_ps (jbm_4xf32_log2p1 (x), _mm_set1_ps (JBM_LOG10_2f));
}

/**
 * Function to calculate the function x^e with e an integer number (__m128).
 *
 * \return function value (__m128) (__m128).
 */
static inline __m128
jbm_4xf32_pown (const __m128 x, ///< __m128 vector.
                const int e)    ///< exponent (int).
{
  __m128 f, xn;
  unsigned int i;
  f = _mm_set1_ps (1.f);
  if (e < 0)
    xn = _mm_div_ps (f, x);
  else
    xn = x;
  for (i = (unsigned int) abs (e); i; i >>= 1, xn = jbm_4xf32_sqr (xn))
    if (i & 1)
      f = _mm_mul_ps (f, xn);
  return f;
}

/**
 * Function to calculate the function pow using the jbm_4xf32_exp2 and
 * jbm_4xf32_log2 functions (__m128).
 *
 * \return function value (__m128).
 */
static inline __m128
jbm_4xf32_pow (const __m128 x,  ///< __m128 vector.
               const __m128 e)  ///< exponent (__m128).
{
  return jbm_4xf32_exp2 (_mm_mul_ps (e, jbm_4xf32_log2 (x)));
}

/**
 * Function to calculate the well-conditioned function tan(x) for x in
 * [-pi/4,pi/4].
 *
 * \return function value (__m128).
 */
static inline __m128
jbm_4xf32_tanwc (const __m128 x)
                ///< __m128 vector \f$\in\left[-\pi/4,\pi/4\right]\f$.
{
  return _mm_mul_ps (x,
                     jbm_4xf32_rational_3_1 (jbm_4xf32_sqr (x), K_TANWC_F32));
}

/**
 * Function to calculate the well-conditioned functions sin(x) and cos(x) for
 * x in [-pi/4,pi/4] (__m128).
 */
static inline void
jbm_4xf32_sincoswc (const __m128 x,
                    ///< __m128 vector \f$\in\left[-\pi/4,\pi/4\right]\f$.
                    __m128 *s,  ///< pointer to the sin function value (__m128).
                    __m128 *c)  ///< pointer to the cos function value (__m128).
{
  const __m128 x2 = jbm_4xf32_sqr (x);
  *s = _mm_mul_ps (x, jbm_4xf32_polynomial_3 (x2, K_SINWC_F32));
  *c = jbm_4xf32_polynomial_3 (x2, K_COSWC_F32);
}

/**
 * Function to calculate reduction to \f$2\,\pi\f$ in trigonometric functions
 * (__m128).
 *
 * \return reduced vector (__m128).
 */
static inline __m128
jbm_4xf32_trig (const __m128 x, ///< __m128 vector.
                __m128i *q)     ///< quadrant (__m128i).
{
  const __m128 r = _mm_round_ps (_mm_mul_ps (x, _mm_set1_ps (M_2_PIf)),
                                 _MM_FROUND_TO_NEAREST_INT | _MM_FROUND_NO_EXC);
#if JBM_AVX512
  const __mmask8 m
    = _mm_cmp_ps_mask (jbm_4xf32_abs (r), _mm_set1_ps (0x1p22f), _CMP_LE_OQ);
  const __m128 rc = _mm_maskz_mov_ps (m, r);
  *q = _mm_cvtps_epi32 (rc);
  return
    _mm_maskz_mov_ps (m,
                      _mm_fnmadd_ps (rc, JBM_4xF32_PI_2_LO,
                                     _mm_fnmadd_ps (rc, JBM_4xF32_PI_2_HI, x)));
#else
  const __m128 m = _mm_cmple_ps (jbm_4xf32_abs (r), _mm_set1_ps (0x1p22f));
  const __m128 rc = _mm_and_ps (m, r);
  *q = _mm_cvtps_epi32 (rc);
  return
    _mm_and_ps (m,
                _mm_sub_ps (_mm_sub_ps (x, _mm_mul_ps (rc, JBM_4xF32_PI_2_HI)),
                            _mm_mul_ps (rc, JBM_4xF32_PI_2_LO)));
#endif
}

/**
 * Function to calculate the function sin(x) from jbm_4xf32_sincoswc
 * approximations (__m128).
 *
 * \return function value (__m128).
 */
static inline __m128
jbm_4xf32_sin (const __m128 x)  ///< __m128 vector.
{
  __m128 s, c, y;
  __m128i q;
  jbm_4xf32_sincoswc (jbm_4xf32_trig (x, &q), &s, &c);
#if JBM_AVX512
  y = _mm_mask_blend_ps (_mm_test_epi32_mask (q, _mm_set1_epi32 (1)), s, c);
  y = (__m128)
    _mm_mask_xor_epi32 ((__m128i) y,
                        _mm_test_epi32_mask (q, _mm_set1_epi32 (2)),
                        (__m128i) y,
                        _mm_set1_epi32 ((int32_t) JBM_F32_BITS_SIGN));
  return _mm_mask_mov_ps (y, _mm_fpclass_ps_mask (x, 0x99), _mm_set1_ps (NAN));
#else
  y = _mm_blendv_ps (s, c, (__m128) _mm_slli_epi32 (q, 31));
  y = _mm_xor_ps (y,
                  _mm_and_ps ((__m128) _mm_slli_epi32 (q, 30),
                              _mm_set1_ps (-0.f)));
  const __m128 diff = _mm_sub_ps (x, x);
  return _mm_blendv_ps (y, _mm_set1_ps (NAN), _mm_cmpunord_ps (diff, diff));
#endif
}

/**
 * Function to calculate the function cos(x) from jbm_4xf32_sincoswc
 * approximations (__m128).
 *
 * \return function value (__m128).
 */
static inline __m128
jbm_4xf32_cos (const __m128 x)  ///< __m128 vector.
{
  __m128 s, c, y;
  __m128i q;
  jbm_4xf32_sincoswc (jbm_4xf32_trig (x, &q), &s, &c);
#if JBM_AVX512
  y = _mm_mask_blend_ps (_mm_test_epi32_mask (q, _mm_set1_epi32 (1)), c, s);
  y = (__m128)
    _mm_mask_xor_epi32
    ((__m128i) y,
     _mm_test_epi32_mask (_mm_add_epi32 (q, _mm_set1_epi32 (1)),
                          _mm_set1_epi32 (2)),
     (__m128i) y, JBM_4xF32_BITS_SIGN);
  return _mm_mask_mov_ps (y, _mm_fpclass_ps_mask (x, 0x99), _mm_set1_ps (NAN));
#else
  y = _mm_blendv_ps (c, s, (__m128) _mm_slli_epi32 (q, 31));
  const __m128i q1 = _mm_add_epi32 (q, _mm_set1_epi32 (1));
  y = _mm_xor_ps (y,
                  _mm_and_ps ((__m128) _mm_slli_epi32 (q1, 30),
                              _mm_set1_ps (-0.f)));
  const __m128 diff = _mm_sub_ps (x, x);
  return _mm_blendv_ps (y, _mm_set1_ps (NAN), _mm_cmpunord_ps (diff, diff));
#endif
}

/**
 * Function to calculate the functions sin(x) and cos(x) from
 * jbm_4xf32_sincoswc approximations (__m128).
 */
static inline void
jbm_4xf32_sincos (const __m128 x,
                  ///< __m128 vector \f$\in\left[-\pi/4,\pi/4\right]\f$.
                  __m128 *s,    ///< pointer to the sin function value (__m128).
                  __m128 *c)    ///< pointer to the cos function value (__m128).
{
  const __m128i v1 = _mm_set1_epi32 (1);
  const __m128 vnan = _mm_set1_ps (NAN);
  __m128 sr, cr, ys, yc;
  __m128i q;
  jbm_4xf32_sincoswc (jbm_4xf32_trig (x, &q), &sr, &cr);
#if JBM_AVX512
  const __m128i v2 = _mm_set1_epi32 (2);
  const __mmask8 bad = _mm_fpclass_ps_mask (x, 0x99);
  const __mmask8 mo = _mm_test_epi32_mask (q, v1);
  ys = _mm_mask_blend_ps (mo, sr, cr);
  yc = _mm_mask_blend_ps (mo, cr, sr);
  ys = (__m128)
    _mm_mask_xor_epi32 ((__m128i) ys, _mm_test_epi32_mask (q, v2),
                        (__m128i) ys, JBM_4xF32_BITS_SIGN);
  yc = (__m128)
    _mm_mask_xor_epi32 ((__m128i) yc,
                        _mm_test_epi32_mask (_mm_add_epi32 (q, v1), v2),
                        (__m128i) yc, JBM_4xF32_BITS_SIGN);
  *s = _mm_mask_mov_ps (ys, bad, vnan);
  *c = _mm_mask_mov_ps (yc, bad, vnan);
#else
  const __m128 vs = _mm_set1_ps (-0.f);
  const __m128 diff = _mm_sub_ps (x, x);
  const __m128 bad = _mm_cmpunord_ps (diff, diff);
  const __m128 mo = (__m128) _mm_slli_epi32 (q, 31);
  ys = _mm_blendv_ps (sr, cr, mo);
  yc = _mm_blendv_ps (cr, sr, mo);
  ys = _mm_xor_ps (ys, _mm_and_ps ((__m128) _mm_slli_epi32 (q, 30), vs));
  const __m128i q1 = _mm_add_epi32 (q, _v1);
  yc = _mm_xor_ps (yc, _mm_and_ps ((__m128) _mm_slli_epi32 (q1, 30), vs));
  *s = _mm_blendv_ps (ys, vnan, bad);
  *c = _mm_blendv_ps (yc, vnan, bad);
#endif
}

/**
 * Function to calculate the function tan(x) from jbm_4xf32_tanwc approximation
 * (__m128).
 *
 * \return function value (__m128).
 */
static inline __m128
jbm_4xf32_tan (const __m128 x)  ///< __m128 vector.
{
  __m128 y;
  __m128i q;
  y = jbm_4xf32_tanwc (jbm_4xf32_trig (x, &q));
#if JBM_AVX512
  const __mmask8 odd = _mm_test_epi32_mask (q, _mm_set1_epi32 (1));
  y = _mm_mask_div_ps (y, odd, _mm_set1_ps (-1.f), y);
  return _mm_mask_mov_ps (y, _mm_fpclass_ps_mask (x, 0x99), _mm_set1_ps (NAN));
#else
  const __m128 odd = (__m128) _mm_slli_epi32 (q, 31);
  y = _mm_blendv_ps (y, _mm_div_ps (_mm_set1_ps (-1.f), y), odd);
  const __m128 diff = _mm_sub_ps (x, x);
  return _mm_blendv_ps (y, _mm_set1_ps (NAN), _mm_cmpunord_ps (diff, diff));
#endif
}

/**
 * Function to calculate the well-conditioned function atan(x) for x in [-1,1]
 * (__m128).
 *
 * \return function value (__m128).
 */
static inline __m128
jbm_4xf32_atanwc (const __m128 x)
                ///< __m128 vector \f$\in\left[-1,1\right]\f$.
{
  return
    _mm_mul_ps (x, jbm_4xf32_rational_4_2 (jbm_4xf32_sqr (x), K_ATANWC_F32));
}

/**
 * Function to calculate the function atan(x) using the jbm_4xf32_atanwc
 * function (__m128).
 *
 * \return function value (in [-pi/2,pi/2]) (__m128).
 */
static inline __m128
jbm_4xf32_atan (const __m128 x) ///< __m128 vector.
{
  __m128 f, ax, m;
  ax = jbm_4xf32_abs (x);
  m = _mm_cmpgt_ps (ax, _mm_set1_ps (1.f));
  ax = _mm_blendv_ps (ax, jbm_4xf32_reciprocal (ax), m);
  f = jbm_4xf32_atanwc (ax);
  f = _mm_blendv_ps (f, _mm_sub_ps (_mm_set1_ps (M_PI_2f), f), m);
  return jbm_4xf32_copysign (f, x);
}

/**
 * Function to calculate the function atan2(y,x) using the jbm_4xf32_atan
 * function (__m128).
 *
 * \return function value (in [-pi,pi]) (__m128).
 */
static inline __m128
jbm_4xf32_atan2 (const __m128 y,        ///< __m128 y component.
                 const __m128 x)        ///< __m128 x component.
{
  __m128 f, g;
  f = jbm_4xf32_atan (_mm_div_ps (y, x));
  g = _mm_add_ps (f, jbm_4xf32_copysign (_mm_set1_ps (M_PIf), y));
  return _mm_blendv_ps (f, g, _mm_and_ps (x, (__m128) JBM_4xF32_BITS_SIGN));
}

/**
 * Function to calculate the function asin(x) using the jbm_4xf32_atan function
 * (__m128).
 *
 * \return function value (in [-pi/2,pi/2]).
 */
static inline __m128
jbm_4xf32_asin (const __m128 x) ///< __m128 vector.
{
  return
    jbm_4xf32_atan (_mm_div_ps
                    (x, _mm_sqrt_ps (_mm_fnmadd_ps (x, x, _mm_set1_ps (1.f)))));
}

/**
 * Function to calculate the function acos(x) using the jbm_4xf32_atan function
 * (__m128).
 *
 * \return function value (in [0,pi]) (__m128).
 */
static inline __m128
jbm_4xf32_acos (const __m128 x) ///< __m128 vector.
{
  const __m128 k1 = _mm_set1_ps (1.f);
  return
    jbm_4xf32_dbl
    (jbm_4xf32_atan
     (_mm_sqrt_ps (_mm_div_ps (_mm_sub_ps (k1, x), _mm_add_ps (k1, x)))));
}

/**
 * Function to calculate the function sinh(x) of a __m128 vector.
 *
 * \return hyperbolic sine __m128 vector.
 */
static inline __m128
jbm_4xf32_sinh (const __m128 x) ///< __m128 vector.
{
  const __m128 ax = jbm_4xf32_abs (x);
  const __m128 f = jbm_4xf32_expm1wc (ax);
  const __m128 h = jbm_4xf32_exp (_mm_sub_ps (ax, _mm_set1_ps (M_LN2f)));
  return
    jbm_4xf32_copysign
    (_mm_blendv_ps
     (_mm_sub_ps (h, _mm_div_ps (_mm_set1_ps (0.25f), h)),
      _mm_mul_ps (_mm_set1_ps (0.5f),
                  _mm_add_ps (f,
                              _mm_div_ps (f,
                                          _mm_add_ps (_mm_set1_ps (1.f), f)))),
      _mm_cmplt_ps (ax, _mm_set1_ps (0.5f * M_LN2f))), x);
}

/**
 * Function to calculate the function cosh(x).
 *
 * \return function value (__m128).
 */
static inline __m128
jbm_4xf32_cosh (const __m128 x) ///< __m128 vector.
{
  const __m128 h
    = jbm_4xf32_exp (_mm_sub_ps (jbm_4xf32_abs (x), _mm_set1_ps (M_LN2f)));
  return _mm_add_ps (h, _mm_div_ps (_mm_set1_ps (0.25f), h));
}

/**
 * Function to calculate the function tanh(x).
 *
 * \return function value (__m128).
 */
static inline __m128
jbm_4xf32_tanh (const __m128 x) ///< __m128 vector.
{
  const __m128 x2 = jbm_4xf32_dbl (x);
  __m128 f = jbm_4xf32_expm1 (x2);
  f = _mm_div_ps (f, _mm_add_ps (f, _mm_set1_ps (2.f)));
  f =
    _mm_blendv_ps (f, _mm_set1_ps (1.f),
                   _mm_cmpgt_ps (x2, _mm_set1_ps (JBM_FLT_MAX_E_EXP)));
  return _mm_blendv_ps (f, _mm_set1_ps (-1.f),
                        _mm_cmplt_ps (x2, _mm_set1_ps (-JBM_FLT_MAX_E_EXP)));
}

/**
 * Function to calculate the function asinh(x) using jbm_4xf32_log1p and
 * jbm_4xf32_copysign (__m128).
 *
 * \return function value (__m128).
 */
static inline __m128
jbm_4xf32_asinh (const __m128 x)        ///< __m128 vector.
{
  const __m128 ax = jbm_4xf32_abs (x);
  const __m128 v1 = _mm_set1_ps (1.f);
  const __m128 ax2 = _mm_mul_ps (ax, ax);
  const __m128 d = _mm_add_ps (_mm_sqrt_ps (_mm_add_ps (ax2, v1)), v1);
  const __m128 num = _mm_add_ps (ax, _mm_div_ps (ax2, d));
#if JBM_AVX512
  const __mmask8 big = _mm_cmp_ps_mask (ax, _mm_set1_ps (0x1p64f), _CMP_GT_OQ);
  const __m128 arg = _mm_mask_blend_ps (big, num, ax);
  __m128 y = jbm_4xf32_log1p (arg);
  y = _mm_mask_add_ps (y, big, y, _mm_set1_ps (M_LN2f));
#else
  const __m128 big = _mm_cmpgt_ps (ax, _mm_set1_ps (0x1p64f));
  const __m128 arg = _mm_blendv_ps (num, ax, big);
  __m128 y = jbm_4xf32_log1p (arg);
  y = _mm_add_ps (y, _mm_and_ps (big, _mm_set1_ps (M_LN2f)));
#endif
  return jbm_4xf32_copysign (y, x);
}

/**
 * Function to calculate the function acosh(x) using jbm_4xf32_log1p
 * (__m128).
 *
 * \return function value (__m128).
 */
static inline __m128
jbm_4xf32_acosh (const __m128 x)        ///< __m128 vector.
{
  const __m128 v1 = _mm_set1_ps (1.f);
  const __m128 t = _mm_sub_ps (x, v1);
#if JBM_AVX512
  const __m128 num = _mm_add_ps (t, _mm_sqrt_ps (_mm_fmadd_ps (t, x, t)));
  const __mmask8 big = _mm_cmp_ps_mask (x, _mm_set1_ps (0x1p64f), _CMP_GT_OQ);
  const __m128 arg = _mm_mask_blend_ps (big, num, x);
  __m128 y = jbm_4xf32_log1p (arg);
  y = _mm_mask_add_ps (y, big, y, _mm_set1_ps (M_LN2f));
  return _mm_mask_mov_ps (y, _mm_cmp_ps_mask (x, v1, _CMP_LT_OQ),
                          _mm_set1_ps (NAN));
#else
  const __m128 num
    = _mm_add_ps (t, _mm_sqrt_ps (_mm_add_ps (_mm_mul_ps (t, x), t)));
  const __m128 big = _mm_cmpgt_ps (x, _mm_set1_ps (0x1p64f));
  const __m128 arg = _mm_blendv_ps (num, x, big);
  __m128 y = jbm_4xf32_log1p (arg);
  y = _mm_add_ps (y, _mm_and_ps (big, _mm_set1_ps (M_LN2f)));
  return _mm_blendv_ps (y, _mm_set1_ps (NAN), _mm_cmplt_ps (x, v1));
#endif
}

/**
 * Function to calculate the function atanh(x) using jbm_4xf32_log1p and
 * jbm_4xf32_copysign (__m128).
 *
 * \return function value (__m128).
 */
static inline __m128
jbm_4xf32_atanh (const __m128 x)        ///< __m128 vector.
{
  const __m128 ax = jbm_4xf32_abs (x);
  const __m128 v1 = _mm_set1_ps (1.f);
  const __m128 y = _mm_mul_ps (_mm_set1_ps (0.5f),
                               jbm_4xf32_log1p (_mm_div_ps (_mm_add_ps (ax, ax),
                                                            _mm_sub_ps (v1,
                                                                        ax))));
  const __m128 res = jbm_4xf32_copysign (y, x);
#if JBM_AVX512
  return _mm_mask_mov_ps (res, _mm_cmp_ps_mask (ax, v1, _CMP_GT_OQ),
                          _mm_set1_ps (NAN));
#else
  return _mm_blendv_ps (res, _mm_set1_ps (NAN), _mm_cmpgt_ps (ax, v1));
#endif
}

/**
 * Function to calculate the well-conditioned function erf(x) for x in
 * [-1,1] (__m128).
 *
 * \return function value (__m128).
 */
static inline __m128
jbm_4xf32_erfwc (const __m128 x)
                ///< __m128 vector \f$\in\left[-1,1\right]\f$.
{
  return
    _mm_mul_ps (x, jbm_4xf32_polynomial_5 (jbm_4xf32_sqr (x), K_ERFWC_F32));
}

/**
 * Function to calculate the well-conditioned function erfc(x) for
 * \f$x\in[1,\infty]\f$ (__m128).
 *
 * \return function value (__m128).
 */
static inline __m128
jbm_4xf32_erfcwc (const __m128 x)
                ///< __m128 vector \f$\in\left[1,\infty\right]\f$.
{
  __m128 f, x2;
  x2 = jbm_4xf32_sqr (x);
  f =
    _mm_mul_ps (jbm_4xf32_rational_7_4
                (jbm_4xf32_reciprocal (x),
                 K_ERFCWC_F32), _mm_div_ps (x, jbm_4xf32_exp (x2)));
  return _mm_blendv_ps (f, _mm_setzero_ps (),
                        _mm_cmpgt_ps (x, _mm_set1_ps (K_ERFC_MAX_F32)));
}

/**
 * Function to calculate the function erf(x) using jbm_4xf32_erfwc and
 * jbm_4xf32_erfcwc (__m128).
 *
 * \return function value (__m128).
 */
static inline __m128
jbm_4xf32_erf (const __m128 x)  ///< __m128 vector.
{
  const __m128 u = _mm_set1_ps (1.f);
  __m128 ax, f;
  ax = jbm_4xf32_abs (x);
  f = jbm_4xf32_copysign (_mm_sub_ps (u, jbm_4xf32_erfcwc (ax)), x);
  return _mm_blendv_ps (f, jbm_4xf32_erfwc (x), _mm_cmplt_ps (ax, u));
}

/**
 * Function to calculate the function erfc(x) using jbm_4xf32_erfwc and
 * jbm_4xdbl_erfcwc (__m128).
 *
 * \return function value (__m128).
 */
static inline __m128
jbm_4xf32_erfc (const __m128 x) ///< __m128 vector.
{
  const __m128 u2 = _mm_set1_ps (2.f);
  const __m128 u = _mm_set1_ps (1.f);
  __m128 ax, cwc, wc;
  ax = jbm_4xf32_abs (x);
  cwc = jbm_4xf32_erfcwc (ax);
  wc = _mm_sub_ps (u, jbm_4xf32_erfwc (x));
  return
    _mm_blendv_ps
    (_mm_blendv_ps
     (wc, _mm_sub_ps (u2, cwc), _mm_cmpgt_ps (ax, u)),
     cwc, _mm_cmpgt_ps (x, u));
}

/**
 * Function to calculate the solution of a __m128 vector of reduced quadratic
 * equations in an interval \f$\left[x_1,x_2\right]\f$ in the form
 * \f$x^2+a\,x+b=0\f$.
 *
 * \return __m128 vector of solution values.
 */
static inline __m128
jbm_solve_quadratic_reduced_4xf32 (const __m128 a,
///< __m128 vector of 1st order coefficient of the equations.
                                   const __m128 b,
///< __m128 vector of 0th order coefficient of the equations.
                                   const __m128 x1,
///< __m128 vector of left limits of the solution intervals.
                                   const __m128 x2)
///< __m128 vector of right limits of the solution intervals.
{
  __m128 ka, kb, k1, k2;
  k1 = _mm_set1_ps (-0.5f);
  ka = _mm_mul_ps (a, k1);
  kb = _mm_sqrt_ps (_mm_sub_ps (jbm_4xf32_sqr (ka), b));
  k1 = _mm_add_ps (ka, kb);
  k2 = _mm_sub_ps (ka, kb);
  k1 = _mm_blendv_ps (k1, k2, _mm_cmplt_ps (k1, x1));
  return _mm_blendv_ps (k1, k2, _mm_cmpgt_ps (k1, x2));
}

/**
 * Function to calculate the solution of a __m128 vector of quadratic equations
 * in an interval \f$\left[x_1,x_2\right]\f$ in the form \f$a\,x^2+b\,x+c=0\f$.
 *
 * \return __m128 vector of solution values.
 */
static inline __m128
jbm_4xf32_solve_quadratic (const __m128 a,
///< __m128 vector of 2nd order coefficient of the equations.
                           const __m128 b,
///< __m128 vector of 1st order coefficient of the equations.
                           const __m128 c,
///< __m128 vector of 0th order coefficient of the equations.
                           const __m128 x1,
///< __m128 vector of left limits of the solution intervals.
                           const __m128 x2)
///< __m128 vector of right limits of the solution intervals.
{
  __m128 k1, k2;
  k1 =
    jbm_solve_quadratic_reduced_4xf32 (_mm_div_ps
                                       (b, a), _mm_div_ps (c, a), x1, x2);
  k2 = _mm_div_ps (jbm_4xf32_opposite (c), b);
  return _mm_blendv_ps (k1, k2, jbm_4xf32_small (a));
}

/**
 * Function to calculate the solution of a __m128 vector of reduced cubic
 * equations in an interval \f$\left[x_1,x_2\right]\f$ in the form
 * \f$x^3+a\,x^2+b\,x+c=0\f$.
 *
 * \return __m128 vector of solution values.
 */
static inline __m128
jbm_4xf32_solve_cubic_reduced (const __m128 a,
///< __m128 vector of 2nd order coefficient of the equations.
                               const __m128 b,
///< __m128 vector of 1st order coefficient of the equations.
                               const __m128 c,
///< __m128 vector of 0th order coefficient of the equations.
                               const __m128 x1,
///< __m128 vector of left limits of the solution intervals.
                               const __m128 x2)
///< __m128 vector of right limits of the solution intervals.
{
  const __m128 c2p_3 = _mm_set1_ps (2.f * M_PIf / 3.f);
  const __m128 c_3 = _mm_set1_ps (1.f / 3.f);
  __m128 a3, k0, k1, k2, l0, l1, l2, l3, l4, l5;
  a3 = _mm_mul_ps (a, c_3);
  k0 = _mm_mul_ps (a3, a3);
  k1 = _mm_fmsub_ps (b, c_3, k0);
  k0 =
    _mm_fmsub_ps (_mm_fmsub_ps (b, a3, c),
                  _mm_set1_ps (0.5f), _mm_mul_ps (a3, k0));
  k2 = _mm_fmadd_ps (k0, k0, _mm_mul_ps (k1, _mm_mul_ps (k1, k1)));
  l1 = _mm_sqrt_ps (jbm_4xf32_opposite (k1));
  l0 =
    _mm_mul_ps (jbm_4xf32_acos
                (_mm_div_ps (k0, _mm_mul_ps (l1, _mm_mul_ps (l1, l1)))), c_3);
  l1 = _mm_add_ps (l1, l1);
  l2 = _mm_fmsub_ps (l1, jbm_4xf32_cos (l0), a3);
  l3 = _mm_fmsub_ps (l1, jbm_4xf32_cos (_mm_add_ps (l0, c2p_3)), a3);
  l3 =
    _mm_blendv_ps (l3, l2,
                   _mm_or_ps (_mm_cmplt_ps (l2, x1), _mm_cmpgt_ps (l2, x2)));
  l4 = _mm_fmsub_ps (l1, jbm_4xf32_cos (_mm_sub_ps (l0, c2p_3)), a3);
  l4 =
    _mm_blendv_ps (l4, l3,
                   _mm_or_ps (_mm_cmplt_ps (l3, x1), _mm_cmpgt_ps (l3, x2)));
  k1 = _mm_sqrt_ps (k2);
  l5 = jbm_4xf32_cbrt (_mm_add_ps (k0, k1));
  l5 = _mm_add_ps (l5, _mm_sub_ps (jbm_4xf32_cbrt (_mm_sub_ps (k0, k1)), a3));
  return _mm_blendv_ps (l5, l4, _mm_cmplt_ps (k2, _mm_setzero_ps ()));
}

/**
 * Function to calculate the solution of a __m128 vector of cubic equations in
 * an interval \f$\left[x_1,x_2\right]\f$ in the form
 * \f$a\,x^3+b\,x^2+c\,x+d=0\f$.
 *
 * \return __m128 vector of solution values.
 */
static inline __m128
jbm_4xf32_solve_cubic (const __m128 a,
///< __m128 vector of 3rd order coefficient of the equations.
                       const __m128 b,
///< __m128 vector of 2nd order coefficient of the equations.
                       const __m128 c,
///< __m128 vector of 1st order coefficient of the equations.
                       const __m128 d,
///< __m128 vector of 0th order coefficient of the equations.
                       const __m128 x1,
///< __m128 vector of left limits of the solution intervals.
                       const __m128 x2)
///< __m128 vector of right limits of the solution intervals.
{
  return
    _mm_blendv_ps (jbm_4xf32_solve_cubic_reduced
                   (_mm_div_ps (b, a),
                    _mm_div_ps (c, a), _mm_div_ps (d,
                                                   a),
                    x1, x2),
                   jbm_4xf32_solve_quadratic (b, c, d,
                                              x1, x2), jbm_4xf32_small (a));
}

/**
 * Function to calculate the total (1st order upwind) flux limiter:
 * \f$\psi\left(d_1,\,d_2\right)=0\f$ (__m128).
 *
 * \return flux limiter function value.
 */
static inline __m128
jbm_4xf32_flux_limiter_total (const __m128 d1 __attribute__((unused)),
                              ///< 1st flux limiter function parameter.
                              const __m128 d2 __attribute__((unused)))
  ///< 2nd flux limiter function parameter.
{
  return _mm_setzero_ps ();
}

/**
 * Function to calculate the null (2nd order upwind) flux limiter:
 * \f$\psi\left(d_1,\,d_2\right)=1\f$ (__m128).
 *
 * \return flux limiter function value.
 */
static inline __m128
jbm_4xf32_flux_limiter_null (const __m128 d1 __attribute__((unused)),
                             ///< 1st flux limiter function parameter.
                             const __m128 d2 __attribute__((unused)))
  ///< 2nd flux limiter function parameter.
{
  return _mm_set1_ps (1.f);
}

/**
 * Function to calculate the centred (2nd order centred) flux limiter:
 * \f$\psi\left(d_1,\,d_2\right)=\frac{d_1}{d_2}\f$ (__m128).
 *
 * \return flux limiter function value.
 */
static inline __m128
jbm_4xf32_flux_limiter_centred (const __m128 d1,
                                ///< 1st flux limiter function parameter.
                                const __m128 d2)
                ///< 2nd flux limiter function parameter.
{
  return _mm_blendv_ps (_mm_div_ps (d1, d2),
                        _mm_setzero_ps (), jbm_4xf32_small (d2));
}

/**
 * Function to calculate the superbee flux limiter:
 * \f$\psi\left(d_1,\,d_2\right)=\max\left[0,\,
 * \min\left(1,\,\frac{2\,d_1}{d_2}\right),\,
 * \min\left(2,\,\frac{d_1}{d_2}\right)\right]\f$ (__m128).
 *
 * \return flux limiter function value.
 */
static inline __m128
jbm_4xf32_flux_limiter_superbee (const __m128 d1,
                                 ///< 1st flux limiter function parameter.
                                 const __m128 d2)
                ///< 2nd flux limiter function parameter.
{
  __m128 r;
  r = _mm_div_ps (d1, d2);
  r =
    _mm_max_ps (_mm_min_ps
                (jbm_4xf32_dbl (r),
                 _mm_set1_ps (1.f)), _mm_min_ps (r, _mm_set1_ps (2.f)));
  return _mm_blendv_ps (_mm_setzero_ps (), r,
                        _mm_cmpgt_ps (_mm_mul_ps
                                      (d1, d2), _mm_set1_ps (FLT_EPSILON)));
}

/**
 * Function to calculate the minmod flux limiter:
 * \f$\psi\left(d_1,\,d_2\right)=\max\left[0,\,
 * \min\left(1,\,\frac{d_1}{d_2}\right)\right]\f$ (__m128).
 *
 * \return flux limiter function value.
 */
static inline __m128
jbm_4xf32_flux_limiter_minmod (const __m128 d1,
                               ///< 1st flux limiter function parameter.
                               const __m128 d2)
                ///< 2nd flux limiter function parameter.
{
  __m128 r;
  r = _mm_min_ps (_mm_div_ps (d1, d2), _mm_set1_ps (1.f));
  return _mm_blendv_ps (_mm_setzero_ps (), r,
                        _mm_cmpgt_ps (_mm_mul_ps
                                      (d1, d2), _mm_set1_ps (FLT_EPSILON)));
}

/**
 * Function to calculate the van Leer flux limiter:
 * \f$\psi\left(d_1,\,d_2\right)=
 * \frac{\frac{d_1}{d_2}+\left|\frac{d_1}{d_2}\right|}
 * {1+\left|\frac{d_1}{d_2}\right|}\f$ (__m128).
 *
 * \return flux limiter function value.
 */
static inline __m128
jbm_4xf32_flux_limiter_VanLeer (const __m128 d1,
                                ///< 1st flux limiter function parameter.
                                const __m128 d2)
                ///< 2nd flux limiter function parameter.
{
  __m128 r, k;
  r = _mm_div_ps (d1, d2);
  k = jbm_4xf32_abs (r);
  r = _mm_div_ps (_mm_add_ps (r, k), _mm_add_ps (_mm_set1_ps (1.f), k));
  return _mm_blendv_ps (_mm_setzero_ps (), r,
                        _mm_cmpgt_ps (_mm_mul_ps
                                      (d1, d2), _mm_set1_ps (FLT_EPSILON)));
}

/**
 * Function to calculate the van Albada flux limiter:
 * \f$\psi\left(d_1,\,d_2\right)=\frac{\frac{d_1}{d_2}+\frac{d_1^2}{d_2^2}}
 * {1+\frac{d_1^2}{d_2^2}}\f$ (__m128).
 *
 * \return flux limiter function value.
 */
static inline __m128
jbm_4xf32_flux_limiter_VanAlbada (const __m128 d1,
                                  ///< 1st flux limiter function parameter.
                                  const __m128 d2)
                ///< 2nd flux limiter function parameter.
{
  __m128 r, k;
  r = _mm_div_ps (d1, d2);
  k = jbm_4xf32_sqr (r);
  r = _mm_div_ps (_mm_add_ps (r, k), _mm_add_ps (_mm_set1_ps (1.f), k));
  return _mm_blendv_ps (_mm_setzero_ps (), r,
                        _mm_cmpgt_ps (_mm_mul_ps
                                      (d1, d2), _mm_set1_ps (FLT_EPSILON)));
}

/**
 * Function to calculate the minsuper flux limiter:
 * \f$\psi\left(d_1,\,d_2\right)=\max\left[0,\,
 * \min\left(2,\,\frac{d_1}{d_2}\right)\right]\f$ (__m128).
 *
 * \return flux limiter function value.
 */
static inline __m128
jbm_4xf32_flux_limiter_minsuper (const __m128 d1,
                                 ///< 1st flux limiter function parameter.
                                 const __m128 d2)
                ///< 2nd flux limiter function parameter.
{
  __m128 r;
  r = _mm_min_ps (_mm_div_ps (d1, d2), _mm_set1_ps (2.f));
  return _mm_blendv_ps (_mm_setzero_ps (), r,
                        _mm_cmpgt_ps (_mm_mul_ps
                                      (d1, d2), _mm_set1_ps (FLT_EPSILON)));
}

/**
 * Function to calculate the supermin flux limiter:
 * \f$\psi\left(d_1,\,d_2\right)=\max\left[0,\,
 * \min\left(1,\,\frac{2\,d_1}{d_2}\right)\right]\f$ (__m128).
 *
 * \return flux limiter function value.
 */
static inline __m128
jbm_4xf32_flux_limiter_supermin (const __m128 d1,
                                 ///< 1st flux limiter function parameter.
                                 const __m128 d2)
                ///< 2nd flux limiter function parameter.
{
  __m128 r;
  r = _mm_div_ps (d1, d2);
  r = _mm_min_ps (jbm_4xf32_dbl (r), _mm_set1_ps (1.f));
  return _mm_blendv_ps (_mm_setzero_ps (), r,
                        _mm_cmpgt_ps (_mm_mul_ps
                                      (d1, d2), _mm_set1_ps (FLT_EPSILON)));
}

/**
 * Function to calculate the monotonized central flux limiter:
 * \f$\psi\left(d_1,\,d_2\right)=\max\left[0,\,
 * \min\left(2,\,\frac{1+\frac{d_1}{d_2}}{2},\,\frac{2\,d_1}{d_2}\right)
 * \right]\f$ (__m128).
 *
 * \return flux limiter function value.
 */
static inline __m128
jbm_4xf32_flux_limiter_monotonized_central (const __m128 d1,
///< 1st flux limiter function parameter.
                                            const __m128 d2)
///< 2nd flux limiter function parameter.
{
  __m128 r, rm;
  r = _mm_div_ps (d1, d2);
  rm = _mm_mul_ps (_mm_set1_ps (0.5f), _mm_add_ps (r, _mm_set1_ps (1.f)));
  rm = _mm_min_ps (_mm_min_ps (_mm_set1_ps (2.f), rm), jbm_4xf32_dbl (r));
  return _mm_blendv_ps (_mm_setzero_ps (), rm,
                        _mm_cmpgt_ps (_mm_mul_ps
                                      (d1, d2), _mm_set1_ps (FLT_EPSILON)));
}

/**
 * Function to calculate the mean flux limiter:
 * \f$\psi\left(d_1,\,d_2\right)=
 * \max\left(0,\,\frac{1+\frac{d_1}{d_2}}{2}\right)\f$ (__m128).
 *
 * \return flux limiter function value.
 */
static inline __m128
jbm_4xf32_flux_limiter_mean (const __m128 d1,
                             ///< 1st flux limiter function parameter.
                             const __m128 d2)
                ///< 2nd flux limiter function parameter.
{
  __m128 r;
  r = _mm_mul_ps (_mm_set1_ps (0.5f),
                  _mm_add_ps (_mm_set1_ps (1.f), _mm_div_ps (d1, d2)));
  return _mm_blendv_ps (_mm_setzero_ps (), r,
                        _mm_cmpgt_ps (_mm_mul_ps
                                      (d1, d2), _mm_set1_ps (FLT_EPSILON)));
}

/**
 * Function to do a flux limiter function (__m128).
 *
 * \return flux limiter function value.
 */
static inline __m128
jbm_4xf32_flux_limiter (const __m128 d1,
                        ///< 1st flux limiter function parameter.
                        const __m128 d2,
                        ///< 2nd flux limiter function parameter.
                        unsigned int type)
                ///< type of flux limiter function.
{
  switch (type)
    {
    case JBM_FLUX_LIMITER_TYPE_TOTAL:
      return jbm_4xf32_flux_limiter_total (d1, d2);
    case JBM_FLUX_LIMITER_TYPE_NULL:
      return jbm_4xf32_flux_limiter_null (d1, d2);
    case JBM_FLUX_LIMITER_TYPE_CENTRED:
      return jbm_4xf32_flux_limiter_centred (d1, d2);
    case JBM_FLUX_LIMITER_TYPE_SUPERBEE:
      return jbm_4xf32_flux_limiter_superbee (d1, d2);
    case JBM_FLUX_LIMITER_TYPE_MINMOD:
      return jbm_4xf32_flux_limiter_minmod (d1, d2);
    case JBM_FLUX_LIMITER_TYPE_VAN_LEER:
      return jbm_4xf32_flux_limiter_VanLeer (d1, d2);
    case JBM_FLUX_LIMITER_TYPE_VAN_ALBADA:
      return jbm_4xf32_flux_limiter_VanAlbada (d1, d2);
    case JBM_FLUX_LIMITER_TYPE_MINSUPER:
      return jbm_4xf32_flux_limiter_minsuper (d1, d2);
    case JBM_FLUX_LIMITER_TYPE_SUPERMIN:
      return jbm_4xf32_flux_limiter_supermin (d1, d2);
    case JBM_FLUX_LIMITER_TYPE_MONOTONIZED_CENTRAL:
      return jbm_4xf32_flux_limiter_monotonized_central (d1, d2);
    }
  return jbm_4xf32_flux_limiter_mean (d1, d2);
}

/**
 * Function to approximate an integral of a function with the Gauss method
 * defined in an interval (__m128).
 *
 * \return __m128 vector of integral values.
 */
static inline __m128
jbm_4xf32_integral (__m128 (*f) (__m128),
                    ///< pointer to the function to integrate.
                    const __m128 x1,    ///< left limit of the interval.
                    const __m128 x2)    ///< right limit of the interval.
{
  __m128 k, x, dx, h;
#if JBM_INTEGRAL_GAUSS_N > 1
  __m128 k2, f1, f2;
#endif
  unsigned int i;
  h = _mm_set1_ps (0.5f);
  dx = _mm_mul_ps (h, _mm_sub_ps (x2, x1));
  x = _mm_mul_ps (h, _mm_add_ps (x2, x1));
  k = _mm_set1_ps (JBM_INTEGRAL_GAUSS_A_F32[0]);
  k = _mm_mul_ps (k, f (x));
#if JBM_INTEGRAL_GAUSS_N > 1
  for (i = JBM_INTEGRAL_GAUSS_N; --i > 0;)
    {
      k2 = _mm_mul_ps (_mm_set1_ps (JBM_INTEGRAL_GAUSS_B_F32[i]), dx);
      f1 = f (_mm_sub_ps (x, k2));
      f2 = f (_mm_add_ps (x, k2));
      k =
        _mm_fmadd_ps (_mm_set1_ps
                      (JBM_INTEGRAL_GAUSS_A_F32[i]), _mm_add_ps (f1, f2), k);
    }
#endif
  return _mm_mul_ps (k, dx);
}

/**
 * Function to calculate the additive reduction value of a __m128d vector.
 *
 * \return additive reduction (double).
 */
static inline double
jbm_2xf64_reduce_add (const __m128d x)  ///< __m128d vector.
{
  return _mm_cvtsd_f64 (_mm_add_sd (x, _mm_unpackhi_pd (x, x)));
}

/**
 * Function to calculate the maximum reduction value of a __m128d vector.
 *
 * \return maximum reduction (double).
 */
static inline double
jbm_2xf64_reduce_max (const __m128d x)  ///< __m128d vector.
{
  return _mm_cvtsd_f64 (_mm_max_pd (x, _mm_unpackhi_pd (x, x)));
}

/**
 * Function to calculate the minimum reduction value of a __m128d vector.
 *
 * \return minimum reduction (double).
 */
static inline double
jbm_2xf64_reduce_min (const __m128d x)  ///< __m128d vector.
{
  return _mm_cvtsd_f64 (_mm_min_pd (x, _mm_unpackhi_pd (x, x)));
}

/**
 * Function to calculate the maximum and minimum reduction value of a
 * __m128d vector.
 */
static inline void
jbm_2xf64_reduce_maxmin (const __m128d x,       ///< __m128d vector.
                         double *max,
                         ///< pointer to the maximum value (double).
                         double *min)
                ///< pointer to the maximum value (double).
{
  __m128d y = _mm_unpackhi_pd (x, x);
  *max = _mm_cvtsd_f64 (_mm_max_pd (x, y));
  *min = _mm_cvtsd_f64 (_mm_min_pd (x, y));
}

/**
 * Function to calculate the additive inverse value of a __m128d vector.
 *
 * \return negative value vector (__m128d).
 */
static inline __m128d
jbm_2xf64_opposite (const __m128d x)    ///< __m128d vector.
{
  const JBM2xF64 y = {.i = JBM_2xF64_BITS_SIGN };
  return _mm_xor_pd (x, y.x);
}

/**
 * Function to calculate the multiplicative inverse value of a __m128d vector.
 *
 * \return reciprocal value vector (__m128d).
 */
static inline __m128d
jbm_2xf64_reciprocal (const __m128d x)  ///< __m128d vector.
{
  return _mm_div_pd (_mm_set1_pd (1.), x);
}

/**
 * Function to calculate the double of a __m128d vector.
 *
 * \return __m128d double.
 */
static inline __m128d
jbm_2xf64_dbl (const __m128d x) ///< __m128d vector.
{
  return _mm_add_pd (x, x);
}

/**
 * Function to calculate the square of the components of a __m128d vector.
 *
 * \return __m128d vector square.
 */
static inline __m128d
jbm_2xf64_sqr (const __m128d x) ///< __m128d vector.
{
  return _mm_mul_pd (x, x);
}

/**
 * Function to calculate the sign of a __m128d vector.
 *
 * \return sign vector (__m128d).
 */
static inline __m128d
jbm_2xf64_sign (const __m128d x)        ///< __m128d vector.
{
  const JBM2xF64 s = {.i = JBM_2xF64_BITS_SIGN };
  const JBM2xF64 o = {.i = JBM_2xF64_BITS_1 };
  return _mm_or_pd (_mm_and_pd (x, s.x), o.x);
}

/**
 * Function to calculate the absolute value of a __m128d vector.
 *
 * \return absolute value vector.
 */
static inline __m128d
jbm_2xf64_abs (const __m128d x)
{
  const JBM2xF64 y = {.i = JBM_2xF64_BITS_SIGN };
  return _mm_andnot_pd (y.x, x);
}

/**
 * Function to copy the sign of a __m128d vector to another __m128d vector.
 *
 * \return __m128d vector with magnitud of 1st vector and sign of 2nd vector.
 */
static inline __m128d
jbm_2xf64_copysign (const __m128d x,
///< __m128 vector to preserve magnitude.
                    const __m128d y)    ///< __m128d vector to preserve sign.
{
  const JBM2xF64 m = {.i = JBM_2xF64_BITS_SIGN };
  return _mm_or_pd (jbm_2xf64_abs (x), _mm_and_pd (y, m.x));
}

/**
 * Function to calculate the hypot function (__m128d).
 *
 * \return function value vector (__m128d).
 */
static inline __m128d
jbm_2xf64_hypot (const __m128d x,       ///< 1st __m128d vector.
                 const __m128d y)       ///< 2nd __m128d vector.
{
  const __m128d vinf = _mm_set1_pd (INFINITY);
  const __m128d ax = jbm_2xf64_abs (x);
  const __m128d ay = jbm_2xf64_abs (y);
  const __m128d a = _mm_max_pd (ax, ay);
  const __m128d b = _mm_min_pd (ax, ay);
  const __m128d t
    = _mm_andnot_pd (_mm_cmpeq_pd (a, _mm_setzero_pd ()), _mm_div_pd (b, a));
  return
    _mm_blendv_pd
    (_mm_blendv_pd (_mm_mul_pd (a,
                                _mm_sqrt_pd (_mm_fmadd_pd (t, t,
                                                           _mm_set1_pd (1.)))),
                    _mm_add_pd (ax, ay), _mm_cmpunord_pd (ax, ay)), vinf,
     _mm_or_pd (_mm_cmpeq_pd (ax, vinf), _mm_cmpeq_pd (ay, vinf)));
}

/**
 * Function to calculate the rest of a division (__m128d).
 *
 * \return rest value (in [0,|divisor|) interval) (__m128d).
 */
static inline __m128d
jbm_2xf64_mod (const __m128d x, ///< dividend (__m128d).
               const __m128d d) ///< divisor (__m128d).
{
  const __m128d r = _mm_floor_pd (_mm_div_pd (x, d));
  __m128d rem = _mm_fnmadd_pd (d, r, x);
  rem = _mm_add_pd (rem, _mm_and_pd (d, _mm_cmplt_pd (rem, _mm_setzero_pd ())));
  rem = _mm_andnot_pd (_mm_cmpeq_pd (rem, d), rem);
  return
    _mm_blendv_pd (rem, _mm_mul_pd (_mm_set1_pd (0.5), d),
                   _mm_cmpgt_pd (jbm_2xf64_abs (r), _mm_set1_pd (0x1p52)));
}

/**
 * Function to implement the standard frexp function (__m128d).
 *
 * \return normalized fraction value in [1/2,1) (__m128d).
 */
static inline __m128d
jbm_2xf64_frexp (const __m128d x,       ///< __m128d vector.
                 __m128i *e)    ///< pointer to the extracted exponents vector.
{
#if JBM_AVX512
  const __mmask8 is_special = _mm_fpclass_pd_mask (x, 0x9f);
  const __m128d m = _mm_getmant_pd (x, _MM_MANT_NORM_p5_1, _MM_MANT_SIGN_src);
  const __m128d exp = _mm_add_pd (_mm_getexp_pd (x), _mm_set1_pd (1.));
  *e = _mm_maskz_cvtpd_epi64 (~is_special, exp);
  return _mm_mask_mov_pd (m, is_special, x);
#else
  const __m128i zi = _mm_setzero_si128 ();
  const __m128i vbias = _mm_set1_epi64x ((int64_t) JBM_F64_BIAS << 52);
  JBM2xF64 y;
  __m128i exp, is_sub, is_finite;
  // y=abs(x)
  y.x = jbm_2xf64_abs (x);
  // mask
  is_finite
    = _mm_cmpgt_epi64
    (_mm_set1_epi64x ((int64_t)
                      ((JBM_F64_BITS_EXPONENT - 1ull) ^ JBM_F64_BITS_SIGN)),
     _mm_xor_si128 (_mm_sub_epi64 (y.i, _mm_set1_epi64x (1ll)),
                    JBM_2xF64_BITS_SIGN));
  // extract exponent
  exp = _mm_srli_epi64 (y.i, 52);
  // subnormals
  is_sub = _mm_and_si128 (is_finite, _mm_cmpeq_epi64 (exp, zi));
  y.x = _mm_blendv_pd (y.x,
                       _mm_mul_pd (y.x, _mm_set1_pd (0x1p52)),
                       (__m128d) is_sub);
  exp = _mm_blendv_epi8 (exp,
                         _mm_sub_epi64 (_mm_srli_epi64 (y.i, 52),
                                        _mm_set1_epi64x (52ll)), is_sub);
  // exponent
  *e = _mm_and_si128 (is_finite, _mm_sub_epi64 (exp, JBM_2xF64_BIAS));
  // build mantissa in [0.5,1)
  y.i = _mm_or_si128 (vbias, _mm_and_si128 (y.i, JBM_2xF64_BITS_MANTISSA));
  y.x = jbm_2xf64_copysign (y.x, x);
  return _mm_blendv_pd (x, y.x, (__m128d) is_finite);
#endif
}

/**
 * Function to calculate the function \f$2^n\f$ with n an integer vector
 * (__m128i)
 *
 * \return function value (__m128d).
 */
static inline __m128d
jbm_2xf64_exp2n (const __m128i e)       ///< exponent vector (__m128i).
{
#if JBM_AVX512
  return _mm_scalef_pd (_mm_set1_pd (1.), _mm_cvtepi64_pd (e));
#else
  const __m128i v1023 = _mm_set1_epi64x (1023ll);
  JBM2xF64 x, sub;
  // subnormal
  sub.i = _mm_slli_epi64 (_mm_add_epi64 (e, _mm_set1_epi64x (1075ll)), 52);
  sub.x = _mm_mul_pd (sub.x, _mm_set1_pd (0x1p-52));
  // normal
  x.i = _mm_slli_epi64 (_mm_add_epi64 (e, v1023), 52);
  x.i = _mm_blendv_epi8 (x.i, sub.i,
                         _mm_cmpgt_epi64 (_mm_set1_epi64x (-1022ll), e));
  // zero
  x.i = _mm_andnot_si128 (_mm_cmpgt_epi64 (_mm_set1_epi64x (-1074ll), e), x.i);
  // infinity
  x.i = _mm_blendv_epi8 (x.i, JBM_2xF64_BITS_EXPONENT,
                         _mm_cmpgt_epi64 (e, v1023));
  return x.x;
#endif
}

/**
 * Function to implement the standard ldexp function (__m128d).
 *
 * \return function value (__m128d).
 */
static inline __m128d
jbm_2xf64_ldexp (const __m128d x,       ///< __m128d vector.
                 const __m128i e)       ///< exponent vector (__m128i).
{
#if JBM_AVX512
  return _mm_scalef_pd (x, _mm_cvtepi64_pd (e));
#else
  const __m128i v0 = _mm_setzero_si128 ();
  const __m128i v1022 = _mm_set1_epi64x (1022ll);
  const __m128i v1023 = _mm_set1_epi64x (1023ll);
  const __m128i v2044 = _mm_set1_epi64x (2044ll);
  const __m128i v4090 = _mm_set1_epi64x (4090ll);
  JBM2xF64 s1, s2;
  __m128i eb = _mm_add_epi64 (e, v2044);
  eb = _mm_andnot_si128 (_mm_cmpgt_epi64 (v0, eb), eb);
  eb = _mm_blendv_epi8 (eb, v4090, _mm_cmpgt_epi64 (eb, v4090));
  s1.i
    = _mm_slli_epi64 (_mm_add_epi64 (_mm_sub_epi64 (_mm_srli_epi64 (eb, 1),
                                                    v1022), v1023), 52);
  s2.i
    = _mm_slli_epi64 (_mm_add_epi64 (_mm_sub_epi64 (_mm_sub_epi64 (eb, v2044),
                                                    e1), v1023), 52);
  return _mm_mul_pd (_mm_mul_pd (x, s1.x), s2.x);
#endif
}

/**
 * Function to calculate a 1st order polynomial (__m128d).
 *
 * \return __m128d vector of polynomial values.
 */
static inline __m128d
jbm_2xf64_polynomial_1 (const __m128d x,        ///< __m128d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm_fmadd_pd (x, _mm_set1_pd (p[1]), _mm_set1_pd (p[0]));
}

/**
 * Function to calculate a 2nd order polynomial (__m128d).
 *
 * \return __m128d vector of polynomial values.
 */
static inline __m128d
jbm_2xf64_polynomial_2 (const __m128d x,        ///< __m128d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm_fmadd_pd (x,
                       jbm_2xf64_polynomial_1 (x, p + 1), _mm_set1_pd (p[0]));
}

/**
 * Function to calculate a 3rd order polynomial (__m128d).
 *
 * \return __m128d vector of polynomial values.
 */
static inline __m128d
jbm_2xf64_polynomial_3 (const __m128d x,        ///< __m128d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm_fmadd_pd (x,
                       jbm_2xf64_polynomial_2 (x, p + 1), _mm_set1_pd (p[0]));
}

/**
 * Function to calculate a 4th order polynomial (__m128d).
 *
 * \return __m128d vector of polynomial values.
 */
static inline __m128d
jbm_2xf64_polynomial_4 (const __m128d x,        ///< __m128d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm_fmadd_pd (x,
                       jbm_2xf64_polynomial_3 (x, p + 1), _mm_set1_pd (p[0]));
}

/**
 * Function to calculate a 5th order polynomial (__m128d).
 *
 * \return __m128d vector of polynomial values.
 */
static inline __m128d
jbm_2xf64_polynomial_5 (const __m128d x,        ///< __m128d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm_fmadd_pd (x,
                       jbm_2xf64_polynomial_4 (x, p + 1), _mm_set1_pd (p[0]));
}

/**
 * Function to calculate a 6th order polynomial (__m128d).
 *
 * \return __m128d vector of polynomial values.
 */
static inline __m128d
jbm_2xf64_polynomial_6 (const __m128d x,        ///< __m128d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm_fmadd_pd (x,
                       jbm_2xf64_polynomial_5 (x, p + 1), _mm_set1_pd (p[0]));
}

/**
 * Function to calculate a 7th order polynomial (__m128d).
 *
 * \return __m128d vector of polynomial values.
 */
static inline __m128d
jbm_2xf64_polynomial_7 (const __m128d x,        ///< __m128d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm_fmadd_pd (x,
                       jbm_2xf64_polynomial_6 (x, p + 1), _mm_set1_pd (p[0]));
}

/**
 * Function to calculate a 8th order polynomial (__m128d).
 *
 * \return __m128d vector of polynomial values.
 */
static inline __m128d
jbm_2xf64_polynomial_8 (const __m128d x,        ///< __m128d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm_fmadd_pd (x,
                       jbm_2xf64_polynomial_7 (x, p + 1), _mm_set1_pd (p[0]));
}

/**
 * Function to calculate a 9th order polynomial (__m128d).
 *
 * \return __m128d vector of polynomial values.
 */
static inline __m128d
jbm_2xf64_polynomial_9 (const __m128d x,        ///< __m128d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm_fmadd_pd (x,
                       jbm_2xf64_polynomial_8 (x, p + 1), _mm_set1_pd (p[0]));
}

/**
 * Function to calculate a 10th order polynomial (__m128d).
 *
 * \return __m128d vector of polynomial values.
 */
static inline __m128d
jbm_2xf64_polynomial_10 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_fmadd_pd (x,
                       jbm_2xf64_polynomial_9 (x, p + 1), _mm_set1_pd (p[0]));
}

/**
 * Function to calculate a 11th order polynomial (__m128d).
 *
 * \return __m128d vector of polynomial values.
 */
static inline __m128d
jbm_2xf64_polynomial_11 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_fmadd_pd (x,
                       jbm_2xf64_polynomial_10 (x, p + 1), _mm_set1_pd (p[0]));
}

/**
 * Function to calculate a 12th order polynomial (__m128d).
 *
 * \return __m128d vector of polynomial values.
 */
static inline __m128d
jbm_2xf64_polynomial_12 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_fmadd_pd (x,
                       jbm_2xf64_polynomial_11 (x, p + 1), _mm_set1_pd (p[0]));
}

/**
 * Function to calculate a 13th order polynomial (__m128d).
 *
 * \return __m128d vector of polynomial values.
 */
static inline __m128d
jbm_2xf64_polynomial_13 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_fmadd_pd (x,
                       jbm_2xf64_polynomial_12 (x, p + 1), _mm_set1_pd (p[0]));
}

/**
 * Function to calculate a 14th order polynomial (__m128d).
 *
 * \return __m128d vector of polynomial values.
 */
static inline __m128d
jbm_2xf64_polynomial_14 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_fmadd_pd (x,
                       jbm_2xf64_polynomial_13 (x, p + 1), _mm_set1_pd (p[0]));
}

/**
 * Function to calculate a 15th order polynomial (__m128d).
 *
 * \return __m128d vector of polynomial values.
 */
static inline __m128d
jbm_2xf64_polynomial_15 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_fmadd_pd (x,
                       jbm_2xf64_polynomial_14 (x, p + 1), _mm_set1_pd (p[0]));
}

/**
 * Function to calculate a 16th order polynomial (__m128d).
 *
 * \return __m128d vector of polynomial values.
 */
static inline __m128d
jbm_2xf64_polynomial_16 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_fmadd_pd (x,
                       jbm_2xf64_polynomial_15 (x, p + 1), _mm_set1_pd (p[0]));
}

/**
 * Function to calculate a 17th order polynomial (__m128d).
 *
 * \return __m128d vector of polynomial values.
 */
static inline __m128d
jbm_2xf64_polynomial_17 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_fmadd_pd (x,
                       jbm_2xf64_polynomial_16 (x, p + 1), _mm_set1_pd (p[0]));
}

/**
 * Function to calculate a 18th order polynomial (__m128d).
 *
 * \return __m128d vector of polynomial values.
 */
static inline __m128d
jbm_2xf64_polynomial_18 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_fmadd_pd (x,
                       jbm_2xf64_polynomial_17 (x, p + 1), _mm_set1_pd (p[0]));
}

/**
 * Function to calculate a 19th order polynomial (__m128d).
 *
 * \return __m128d vector of polynomial values.
 */
static inline __m128d
jbm_2xf64_polynomial_19 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_fmadd_pd (x,
                       jbm_2xf64_polynomial_18 (x, p + 1), _mm_set1_pd (p[0]));
}

/**
 * Function to calculate a 20th order polynomial (__m128d).
 *
 * \return __m128d vector of polynomial values.
 */
static inline __m128d
jbm_2xf64_polynomial_20 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_fmadd_pd (x,
                       jbm_2xf64_polynomial_19 (x, p + 1), _mm_set1_pd (p[0]));
}

/**
 * Function to calculate a 21th order polynomial (__m128d).
 *
 * \return __m128d vector of polynomial values.
 */
static inline __m128d
jbm_2xf64_polynomial_21 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_fmadd_pd (x,
                       jbm_2xf64_polynomial_20 (x, p + 1), _mm_set1_pd (p[0]));
}

/**
 * Function to calculate a 22th order polynomial (__m128d).
 *
 * \return __m128d vector of polynomial values.
 */
static inline __m128d
jbm_2xf64_polynomial_22 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_fmadd_pd (x,
                       jbm_2xf64_polynomial_21 (x, p + 1), _mm_set1_pd (p[0]));
}

/**
 * Function to calculate a 23th order polynomial (__m128d).
 *
 * \return __m128d vector of polynomial values.
 */
static inline __m128d
jbm_2xf64_polynomial_23 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_fmadd_pd (x,
                       jbm_2xf64_polynomial_22 (x, p + 1), _mm_set1_pd (p[0]));
}

/**
 * Function to calculate a 24th order polynomial (__m128d).
 *
 * \return __m128d vector of polynomial values.
 */
static inline __m128d
jbm_2xf64_polynomial_24 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_fmadd_pd (x,
                       jbm_2xf64_polynomial_23 (x, p + 1), _mm_set1_pd (p[0]));
}

/**
 * Function to calculate a 25th order polynomial (__m128d).
 *
 * \return __m128d vector of polynomial values.
 */
static inline __m128d
jbm_2xf64_polynomial_25 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_fmadd_pd (x,
                       jbm_2xf64_polynomial_24 (x, p + 1), _mm_set1_pd (p[0]));
}

/**
 * Function to calculate a 26th order polynomial (__m128d).
 *
 * \return __m128d vector of polynomial values.
 */
static inline __m128d
jbm_2xf64_polynomial_26 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_fmadd_pd (x,
                       jbm_2xf64_polynomial_25 (x, p + 1), _mm_set1_pd (p[0]));
}

/**
 * Function to calculate a 27th order polynomial (__m128d).
 *
 * \return __m128d vector of polynomial values.
 */
static inline __m128d
jbm_2xf64_polynomial_27 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_fmadd_pd (x,
                       jbm_2xf64_polynomial_26 (x, p + 1), _mm_set1_pd (p[0]));
}

/**
 * Function to calculate a 28th order polynomial (__m128d).
 *
 * \return __m128d vector of polynomial values.
 */
static inline __m128d
jbm_2xf64_polynomial_28 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_fmadd_pd (x,
                       jbm_2xf64_polynomial_27 (x, p + 1), _mm_set1_pd (p[0]));
}

/**
 * Function to calculate a 29th order polynomial (__m128d).
 *
 * \return __m128d vector of polynomial values.
 */
static inline __m128d
jbm_2xf64_polynomial_29 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_fmadd_pd (x,
                       jbm_2xf64_polynomial_28 (x, p + 1), _mm_set1_pd (p[0]));
}

/**
 * Function to calculate a 0th+1st order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_1_0 (const __m128d x,        ///< __m128d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm_div_pd (_mm_set1_pd (p[0]),
                     _mm_fmadd_pd (x, _mm_set1_pd (p[1]), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 0th+2nd order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_2_0 (const __m128d x,        ///< __m128d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm_div_pd (_mm_set1_pd (p[0]),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_1
                                   (x, p + 1), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+1st order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_2_1 (const __m128d x,        ///< __m128d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_1 (x, p),
                     _mm_fmadd_pd (x, _mm_set1_pd (p[2]), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 0th+3rd order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_3_0 (const __m128d x,        ///< __m128d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm_div_pd (_mm_set1_pd (p[0]),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_2
                                   (x, p + 1), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+2nd order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_3_1 (const __m128d x,        ///< __m128d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_1 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_1
                                   (x, p + 2), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+2nd order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_3_2 (const __m128d x,        ///< __m128d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_2 (x, p),
                     _mm_fmadd_pd (x, _mm_set1_pd (p[3]), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 0th+4th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_4_0 (const __m128d x,        ///< __m128d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm_div_pd (_mm_set1_pd (p[0]),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_3
                                   (x, p + 1), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+3rd order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_4_1 (const __m128d x,        ///< __m128d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_1 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_2
                                   (x, p + 2), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 2nd+2nd order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_4_2 (const __m128d x,        ///< __m128d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_2 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_1
                                   (x, p + 3), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+3rd order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_4_3 (const __m128d x,        ///< __m128d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_3 (x, p),
                     _mm_fmadd_pd (x, _mm_set1_pd (p[4]), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 0th+5th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_5_0 (const __m128d x,        ///< __m128d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm_div_pd (_mm_set1_pd (p[0]),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_4
                                   (x, p + 1), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+4th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_5_1 (const __m128d x,        ///< __m128d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_1 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_3
                                   (x, p + 2), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 2nd+3rd order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_5_2 (const __m128d x,        ///< __m128d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_2 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_2
                                   (x, p + 3), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 3rd+2nd order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_5_3 (const __m128d x,        ///< __m128d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_3 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_1
                                   (x, p + 4), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+4th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_5_4 (const __m128d x,        ///< __m128d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_4 (x, p),
                     _mm_fmadd_pd (x, _mm_set1_pd (p[5]), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 0th+6th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_6_0 (const __m128d x,        ///< __m128d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm_div_pd (_mm_set1_pd (p[0]),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_5
                                   (x, p + 1), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+5th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_6_1 (const __m128d x,        ///< __m128d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_1 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_4
                                   (x, p + 2), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 2nd+4th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_6_2 (const __m128d x,        ///< __m128d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_2 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_3
                                   (x, p + 3), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 3rd+3rd order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_6_3 (const __m128d x,        ///< __m128d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_3 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_2
                                   (x, p + 4), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 4th+2nd order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_6_4 (const __m128d x,        ///< __m128d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_4 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_1
                                   (x, p + 5), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+5th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_6_5 (const __m128d x,        ///< __m128d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_5 (x, p),
                     _mm_fmadd_pd (x, _mm_set1_pd (p[6]), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 0th+7th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_7_0 (const __m128d x,        ///< __m128d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm_div_pd (_mm_set1_pd (p[0]),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_6
                                   (x, p + 1), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+6th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_7_1 (const __m128d x,        ///< __m128d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_1 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_5
                                   (x, p + 2), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 2nd+5th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_7_2 (const __m128d x,        ///< __m128d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_2 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_4
                                   (x, p + 3), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 3rd+4th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_7_3 (const __m128d x,        ///< __m128d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_3 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_3
                                   (x, p + 4), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 4th+3rd order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_7_4 (const __m128d x,        ///< __m128d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_4 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_2
                                   (x, p + 5), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 5th+2nd order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_7_5 (const __m128d x,        ///< __m128d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_5 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_1
                                   (x, p + 6), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+6th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_7_6 (const __m128d x,        ///< __m128d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_6 (x, p),
                     _mm_fmadd_pd (x, _mm_set1_pd (p[7]), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 0th+8th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_8_0 (const __m128d x,        ///< __m128d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm_div_pd (_mm_set1_pd (p[0]),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_7
                                   (x, p + 1), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+7th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_8_1 (const __m128d x,        ///< __m128d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_1 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_6
                                   (x, p + 2), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 2nd+6th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_8_2 (const __m128d x,        ///< __m128d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_2 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_5
                                   (x, p + 3), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 3rd+5th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_8_3 (const __m128d x,        ///< __m128d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_3 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_4
                                   (x, p + 4), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 4th+4th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_8_4 (const __m128d x,        ///< __m128d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_4 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_3
                                   (x, p + 5), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 5th+3rd order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_8_5 (const __m128d x,        ///< __m128d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_5 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_2
                                   (x, p + 6), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 6th+2nd order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_8_6 (const __m128d x,        ///< __m128d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_6 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_1
                                   (x, p + 7), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+7th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_8_7 (const __m128d x,        ///< __m128d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_7 (x, p),
                     _mm_fmadd_pd (x, _mm_set1_pd (p[8]), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 0th+9th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_9_0 (const __m128d x,        ///< __m128d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm_div_pd (_mm_set1_pd (p[0]),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_8
                                   (x, p + 1), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+8th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_9_1 (const __m128d x,        ///< __m128d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_1 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_7
                                   (x, p + 2), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 2nd+7th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_9_2 (const __m128d x,        ///< __m128d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_2 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_6
                                   (x, p + 3), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 3rd+6th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_9_3 (const __m128d x,        ///< __m128d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_3 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_5
                                   (x, p + 4), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 4th+5th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_9_4 (const __m128d x,        ///< __m128d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_4 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_4
                                   (x, p + 5), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 5th+4th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_9_5 (const __m128d x,        ///< __m128d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_5 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_3
                                   (x, p + 6), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 6th+3rd order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_9_6 (const __m128d x,        ///< __m128d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_6 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_2
                                   (x, p + 7), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 7th+2nd order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_9_7 (const __m128d x,        ///< __m128d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_7 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_1
                                   (x, p + 8), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+8th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_9_8 (const __m128d x,        ///< __m128d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_8 (x, p),
                     _mm_fmadd_pd (x, _mm_set1_pd (p[9]), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 0th+10th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_10_0 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (_mm_set1_pd (p[0]),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_9
                                   (x, p + 1), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+9th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_10_1 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_1 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_8
                                   (x, p + 2), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 2nd+8th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_10_2 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_2 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_7
                                   (x, p + 3), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 3rd+7th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_10_3 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_3 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_6
                                   (x, p + 4), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 4th+6th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_10_4 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_4 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_5
                                   (x, p + 5), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 5th+5th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_10_5 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_5 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_4
                                   (x, p + 6), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 6th+4th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_10_6 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_6 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_3
                                   (x, p + 7), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 7th+3rd order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_10_7 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_7 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_2
                                   (x, p + 8), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 8th+2nd order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_10_8 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_8 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_1
                                   (x, p + 9), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+9th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_10_9 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_9 (x, p),
                     _mm_fmadd_pd (x, _mm_set1_pd (p[10]), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 0th+11th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_11_0 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (_mm_set1_pd (p[0]),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_10
                                   (x, p + 1), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+10th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_11_1 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_1 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_9
                                   (x, p + 2), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 2nd+9th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_11_2 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_2 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_8
                                   (x, p + 3), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 3rd+8th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_11_3 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_3 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_7
                                   (x, p + 4), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 4th+7th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_11_4 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_4 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_6
                                   (x, p + 5), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 5th+6th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_11_5 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_5 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_5
                                   (x, p + 6), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 6th+5th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_11_6 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_6 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_4
                                   (x, p + 7), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 7th+4th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_11_7 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_7 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_3
                                   (x, p + 8), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 8th+3rd order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_11_8 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_8 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_2
                                   (x, p + 9), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 9th+2nd order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_11_9 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_9 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_1
                                   (x, p + 10), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+10th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_11_10 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_10 (x, p),
                     _mm_fmadd_pd (x, _mm_set1_pd (p[11]), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 0th+12th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_12_0 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (_mm_set1_pd (p[0]),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_11
                                   (x, p + 1), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+11th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_12_1 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_1 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_10
                                   (x, p + 2), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 2nd+10th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_12_2 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_2 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_9
                                   (x, p + 3), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 3rd+9th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_12_3 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_3 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_8
                                   (x, p + 4), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 4th+8th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_12_4 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_4 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_7
                                   (x, p + 5), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 5th+7th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_12_5 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_5 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_6
                                   (x, p + 6), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 6th+6th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_12_6 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_6 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_5
                                   (x, p + 7), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 7th+5th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_12_7 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_7 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_4
                                   (x, p + 8), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 8th+4th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_12_8 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_8 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_3
                                   (x, p + 9), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 9th+3rd order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_12_9 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_9 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_2
                                   (x, p + 10), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 10th+2nd order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_12_10 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_10 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_1
                                   (x, p + 11), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+11th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_12_11 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_11 (x, p),
                     _mm_fmadd_pd (x, _mm_set1_pd (p[12]), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 0th+13th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_13_0 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (_mm_set1_pd (p[0]),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_12
                                   (x, p + 1), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+12th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_13_1 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_1 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_11
                                   (x, p + 2), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 2nd+11th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_13_2 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_2 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_10
                                   (x, p + 3), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 3rd+10th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_13_3 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_3 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_9
                                   (x, p + 4), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 4th+9th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_13_4 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_4 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_8
                                   (x, p + 5), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 5th+8th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_13_5 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_5 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_7
                                   (x, p + 6), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 6th+7th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_13_6 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_6 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_6
                                   (x, p + 7), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 7th+6th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_13_7 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_7 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_5
                                   (x, p + 8), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 8th+5th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_13_8 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_8 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_4
                                   (x, p + 9), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 9th+4th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_13_9 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_9 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_3
                                   (x, p + 10), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 10th+3rd order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_13_10 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_10 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_2
                                   (x, p + 11), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 11th+2nd order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_13_11 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_11 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_1
                                   (x, p + 12), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+12th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_13_12 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_12 (x, p),
                     _mm_fmadd_pd (x, _mm_set1_pd (p[13]), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 0th+14th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_14_0 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (_mm_set1_pd (p[0]),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_13
                                   (x, p + 1), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+13th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_14_1 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_1 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_12
                                   (x, p + 2), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 2nd+12th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_14_2 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_2 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_11
                                   (x, p + 3), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 3rd+11th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_14_3 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_3 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_10
                                   (x, p + 4), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 4th+10th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_14_4 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_4 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_9
                                   (x, p + 5), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 5th+9th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_14_5 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_5 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_8
                                   (x, p + 6), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 6th+8th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_14_6 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_6 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_7
                                   (x, p + 7), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 7th+7th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_14_7 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_7 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_6
                                   (x, p + 8), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 8th+6th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_14_8 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_8 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_5
                                   (x, p + 9), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 9th+5th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_14_9 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_9 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_4
                                   (x, p + 10), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 10th+4th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_14_10 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_10 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_3
                                   (x, p + 11), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 11th+3rd order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_14_11 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_11 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_2
                                   (x, p + 12), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 12th+2nd order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_14_12 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_12 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_1
                                   (x, p + 13), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+13th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_14_13 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_13 (x, p),
                     _mm_fmadd_pd (x, _mm_set1_pd (p[14]), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 0th+15th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_15_0 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (_mm_set1_pd (p[0]),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_14
                                   (x, p + 1), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+14th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_15_1 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_1 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_13
                                   (x, p + 2), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 2nd+13th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_15_2 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_2 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_12
                                   (x, p + 3), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 3rd+12th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_15_3 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_3 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_11
                                   (x, p + 4), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 4th+11th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_15_4 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_4 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_10
                                   (x, p + 5), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 5th+10th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_15_5 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_5 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_9
                                   (x, p + 6), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 6th+9th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_15_6 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_6 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_8
                                   (x, p + 7), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 7th+8th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_15_7 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_7 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_7
                                   (x, p + 8), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 8th+7th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_15_8 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_8 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_6
                                   (x, p + 9), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 9th+6th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_15_9 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_9 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_5
                                   (x, p + 10), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 10th+5th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_15_10 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_10 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_4
                                   (x, p + 11), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 11th+4th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_15_11 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_11 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_3
                                   (x, p + 12), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 12th+3rd order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_15_12 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_12 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_2
                                   (x, p + 13), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 13th+2nd order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_15_13 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_13 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_1
                                   (x, p + 14), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+14th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_15_14 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_14 (x, p),
                     _mm_fmadd_pd (x, _mm_set1_pd (p[15]), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 0th+16th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_16_0 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (_mm_set1_pd (p[0]),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_15
                                   (x, p + 1), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+15th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_16_1 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_1 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_14
                                   (x, p + 2), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 2nd+14th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_16_2 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_2 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_13
                                   (x, p + 3), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 3rd+13th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_16_3 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_3 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_12
                                   (x, p + 4), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 4th+12th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_16_4 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_4 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_11
                                   (x, p + 5), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 5th+11th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_16_5 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_5 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_10
                                   (x, p + 6), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 6th+10th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_16_6 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_6 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_9
                                   (x, p + 7), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 7th+9th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_16_7 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_7 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_8
                                   (x, p + 8), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 8th+8th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_16_8 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_8 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_7
                                   (x, p + 9), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 9th+7th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_16_9 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_9 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_6
                                   (x, p + 10), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 10th+6th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_16_10 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_10 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_5
                                   (x, p + 11), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 11th+5th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_16_11 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_11 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_4
                                   (x, p + 12), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 12th+4th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_16_12 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_12 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_3
                                   (x, p + 13), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 13th+3rd order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_16_13 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_13 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_2
                                   (x, p + 14), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 14th+2nd order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_16_14 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_14 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_1
                                   (x, p + 15), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+15th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_16_15 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_15 (x, p),
                     _mm_fmadd_pd (x, _mm_set1_pd (p[16]), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 0th+17th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_17_0 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (_mm_set1_pd (p[0]),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_16
                                   (x, p + 1), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+16th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_17_1 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_1 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_15
                                   (x, p + 2), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 2nd+15th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_17_2 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_2 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_14
                                   (x, p + 3), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 3rd+14th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_17_3 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_3 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_13
                                   (x, p + 4), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 4th+13th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_17_4 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_4 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_12
                                   (x, p + 5), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 5th+12th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_17_5 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_5 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_11
                                   (x, p + 6), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 6th+11th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_17_6 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_6 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_10
                                   (x, p + 7), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 7th+10th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_17_7 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_7 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_9
                                   (x, p + 8), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 8th+9th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_17_8 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_8 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_8
                                   (x, p + 9), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 9th+8th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_17_9 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_9 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_7
                                   (x, p + 10), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 10th+7th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_17_10 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_10 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_6
                                   (x, p + 11), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 11th+6th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_17_11 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_11 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_5
                                   (x, p + 12), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 12th+5th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_17_12 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_12 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_4
                                   (x, p + 13), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 13th+4th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_17_13 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_13 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_3
                                   (x, p + 14), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 14th+3rd order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_17_14 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_14 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_2
                                   (x, p + 15), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 15th+2nd order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_17_15 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_15 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_1
                                   (x, p + 16), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+16th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_17_16 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_16 (x, p),
                     _mm_fmadd_pd (x, _mm_set1_pd (p[17]), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 0th+18th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_18_0 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (_mm_set1_pd (p[0]),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_17
                                   (x, p + 1), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+17th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_18_1 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_1 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_16
                                   (x, p + 2), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 2nd+16th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_18_2 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_2 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_15
                                   (x, p + 3), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 3rd+15th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_18_3 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_3 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_14
                                   (x, p + 4), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 4th+14th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_18_4 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_4 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_13
                                   (x, p + 5), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 5th+13th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_18_5 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_5 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_12
                                   (x, p + 6), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 6th+12th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_18_6 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_6 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_11
                                   (x, p + 7), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 7th+11th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_18_7 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_7 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_10
                                   (x, p + 8), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 8th+10th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_18_8 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_8 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_9
                                   (x, p + 9), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 9th+9th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_18_9 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_9 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_8
                                   (x, p + 10), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 10th+8th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_18_10 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_10 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_7
                                   (x, p + 11), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 11th+7th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_18_11 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_11 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_6
                                   (x, p + 12), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 12th+6th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_18_12 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_12 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_5
                                   (x, p + 13), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 13th+5th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_18_13 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_13 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_4
                                   (x, p + 14), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 14th+4th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_18_14 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_14 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_3
                                   (x, p + 15), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 15th+3rd order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_18_15 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_15 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_2
                                   (x, p + 16), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 16th+2nd order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_18_16 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_16 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_1
                                   (x, p + 17), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+17th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_18_17 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_17 (x, p),
                     _mm_fmadd_pd (x, _mm_set1_pd (p[18]), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 0th+19th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_19_0 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (_mm_set1_pd (p[0]),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_18
                                   (x, p + 1), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+18th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_19_1 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_1 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_17
                                   (x, p + 2), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 2nd+17th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_19_2 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_2 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_16
                                   (x, p + 3), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 3rd+16th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_19_3 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_3 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_15
                                   (x, p + 4), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 4th+15th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_19_4 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_4 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_14
                                   (x, p + 5), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 5th+14th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_19_5 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_5 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_13
                                   (x, p + 6), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 6th+13th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_19_6 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_6 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_12
                                   (x, p + 7), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 7th+12th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_19_7 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_7 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_11
                                   (x, p + 8), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 8th+11th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_19_8 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_8 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_10
                                   (x, p + 9), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 9th+10th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_19_9 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_9 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_9
                                   (x, p + 10), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 10th+9th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_19_10 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_10 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_8
                                   (x, p + 11), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 11th+8th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_19_11 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_11 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_7
                                   (x, p + 12), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 12th+7th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_19_12 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_12 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_6
                                   (x, p + 13), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 13th+6th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_19_13 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_13 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_5
                                   (x, p + 14), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 14th+5th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_19_14 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_14 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_4
                                   (x, p + 15), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 15th+4th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_19_15 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_15 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_3
                                   (x, p + 16), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 16th+3rd order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_19_16 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_16 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_2
                                   (x, p + 17), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 17th+2nd order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_19_17 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_17 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_1
                                   (x, p + 18), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+18th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_19_18 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_18 (x, p),
                     _mm_fmadd_pd (x, _mm_set1_pd (p[19]), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 0th+20th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_20_0 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (_mm_set1_pd (p[0]),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_19
                                   (x, p + 1), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+19th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_20_1 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_1 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_18
                                   (x, p + 2), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 2nd+18th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_20_2 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_2 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_17
                                   (x, p + 3), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 3rd+17th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_20_3 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_3 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_16
                                   (x, p + 4), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 4th+16th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_20_4 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_4 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_15
                                   (x, p + 5), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 5th+15th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_20_5 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_5 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_14
                                   (x, p + 6), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 6th+14th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_20_6 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_6 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_13
                                   (x, p + 7), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 7th+13th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_20_7 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_7 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_12
                                   (x, p + 8), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 8th+12th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_20_8 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_8 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_11
                                   (x, p + 9), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 9th+11th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_20_9 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_9 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_10
                                   (x, p + 10), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 10th+10th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_20_10 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_10 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_9
                                   (x, p + 11), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 11th+9th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_20_11 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_11 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_8
                                   (x, p + 12), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 12th+8th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_20_12 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_12 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_7
                                   (x, p + 13), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 13th+7th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_20_13 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_13 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_6
                                   (x, p + 14), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 14th+6th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_20_14 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_14 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_5
                                   (x, p + 15), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 15th+5th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_20_15 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_15 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_4
                                   (x, p + 16), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 16th+4th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_20_16 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_16 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_3
                                   (x, p + 17), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 17th+3rd order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_20_17 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_17 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_2
                                   (x, p + 18), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 18th+2nd order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_20_18 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_18 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_1
                                   (x, p + 19), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+19th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_20_19 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_19 (x, p),
                     _mm_fmadd_pd (x, _mm_set1_pd (p[20]), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 0th+21th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_21_0 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (_mm_set1_pd (p[0]),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_20
                                   (x, p + 1), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+20th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_21_1 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_1 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_19
                                   (x, p + 2), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 2nd+19th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_21_2 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_2 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_18
                                   (x, p + 3), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 3rd+18th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_21_3 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_3 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_17
                                   (x, p + 4), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 4th+17th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_21_4 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_4 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_16
                                   (x, p + 5), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 5th+16th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_21_5 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_5 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_15
                                   (x, p + 6), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 6th+15th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_21_6 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_6 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_14
                                   (x, p + 7), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 7th+14th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_21_7 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_7 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_13
                                   (x, p + 8), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 8th+13th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_21_8 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_8 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_12
                                   (x, p + 9), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 9th+12th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_21_9 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_9 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_11
                                   (x, p + 10), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 10th+11th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_21_10 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_10 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_10
                                   (x, p + 11), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 11th+10th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_21_11 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_11 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_9
                                   (x, p + 12), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 12th+9th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_21_12 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_12 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_8
                                   (x, p + 13), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 13th+8th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_21_13 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_13 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_7
                                   (x, p + 14), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 14th+7th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_21_14 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_14 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_6
                                   (x, p + 15), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 15th+6th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_21_15 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_15 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_5
                                   (x, p + 16), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 16th+5th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_21_16 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_16 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_4
                                   (x, p + 17), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 17th+4th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_21_17 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_17 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_3
                                   (x, p + 18), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 18th+3rd order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_21_18 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_18 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_2
                                   (x, p + 19), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 19th+2nd order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_21_19 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_19 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_1
                                   (x, p + 20), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+20th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_21_20 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_20 (x, p),
                     _mm_fmadd_pd (x, _mm_set1_pd (p[21]), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 0th+22th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_22_0 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (_mm_set1_pd (p[0]),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_21
                                   (x, p + 1), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+21th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_22_1 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_1 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_20
                                   (x, p + 2), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 2nd+20th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_22_2 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_2 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_19
                                   (x, p + 3), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 3rd+19th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_22_3 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_3 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_18
                                   (x, p + 4), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 4th+18th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_22_4 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_4 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_17
                                   (x, p + 5), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 5th+17th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_22_5 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_5 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_16
                                   (x, p + 6), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 6th+16th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_22_6 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_6 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_15
                                   (x, p + 7), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 7th+15th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_22_7 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_7 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_14
                                   (x, p + 8), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 8th+14th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_22_8 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_8 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_13
                                   (x, p + 9), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 9th+13th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_22_9 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_9 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_12
                                   (x, p + 10), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 10th+12th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_22_10 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_10 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_11
                                   (x, p + 11), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 11th+11th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_22_11 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_11 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_10
                                   (x, p + 12), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 12th+10th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_22_12 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_12 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_9
                                   (x, p + 13), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 13th+9th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_22_13 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_13 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_8
                                   (x, p + 14), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 14th+8th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_22_14 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_14 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_7
                                   (x, p + 15), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 15th+7th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_22_15 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_15 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_6
                                   (x, p + 16), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 16th+6th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_22_16 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_16 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_5
                                   (x, p + 17), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 17th+5th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_22_17 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_17 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_4
                                   (x, p + 18), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 18th+4th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_22_18 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_18 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_3
                                   (x, p + 19), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 19th+3rd order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_22_19 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_19 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_2
                                   (x, p + 20), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 20th+2nd order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_22_20 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_20 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_1
                                   (x, p + 21), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+21th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_22_21 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_21 (x, p),
                     _mm_fmadd_pd (x, _mm_set1_pd (p[22]), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 0th+23th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_23_0 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (_mm_set1_pd (p[0]),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_22
                                   (x, p + 1), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+22th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_23_1 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_1 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_21
                                   (x, p + 2), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 2nd+21th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_23_2 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_2 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_20
                                   (x, p + 3), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 3rd+20th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_23_3 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_3 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_19
                                   (x, p + 4), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 4th+19th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_23_4 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_4 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_18
                                   (x, p + 5), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 5th+18th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_23_5 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_5 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_17
                                   (x, p + 6), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 6th+17th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_23_6 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_6 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_16
                                   (x, p + 7), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 7th+16th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_23_7 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_7 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_15
                                   (x, p + 8), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 8th+15th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_23_8 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_8 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_14
                                   (x, p + 9), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 9th+14th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_23_9 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_9 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_13
                                   (x, p + 10), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 10th+13th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_23_10 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_10 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_12
                                   (x, p + 11), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 11th+12th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_23_11 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_11 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_11
                                   (x, p + 12), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 12th+11th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_23_12 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_12 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_10
                                   (x, p + 13), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 13th+10th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_23_13 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_13 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_9
                                   (x, p + 14), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 14th+9th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_23_14 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_14 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_8
                                   (x, p + 15), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 15th+8th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_23_15 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_15 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_7
                                   (x, p + 16), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 16th+7th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_23_16 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_16 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_6
                                   (x, p + 17), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 17th+6th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_23_17 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_17 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_5
                                   (x, p + 18), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 18th+5th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_23_18 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_18 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_4
                                   (x, p + 19), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 19th+4th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_23_19 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_19 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_3
                                   (x, p + 20), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 20th+3rd order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_23_20 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_20 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_2
                                   (x, p + 21), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 21th+2nd order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_23_21 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_21 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_1
                                   (x, p + 22), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+22th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_23_22 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_22 (x, p),
                     _mm_fmadd_pd (x, _mm_set1_pd (p[23]), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 0th+24th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_24_0 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (_mm_set1_pd (p[0]),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_23
                                   (x, p + 1), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+23th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_24_1 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_1 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_22
                                   (x, p + 2), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 2nd+22th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_24_2 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_2 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_21
                                   (x, p + 3), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 3rd+21th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_24_3 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_3 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_20
                                   (x, p + 4), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 4th+20th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_24_4 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_4 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_19
                                   (x, p + 5), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 5th+19th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_24_5 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_5 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_18
                                   (x, p + 6), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 6th+18th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_24_6 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_6 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_17
                                   (x, p + 7), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 7th+17th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_24_7 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_7 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_16
                                   (x, p + 8), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 8th+16th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_24_8 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_8 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_15
                                   (x, p + 9), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 9th+15th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_24_9 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_9 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_14
                                   (x, p + 10), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 10th+14th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_24_10 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_10 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_13
                                   (x, p + 11), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 11th+13th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_24_11 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_11 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_12
                                   (x, p + 12), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 12th+12th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_24_12 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_12 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_11
                                   (x, p + 13), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 13th+11th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_24_13 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_13 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_10
                                   (x, p + 14), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 14th+10th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_24_14 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_14 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_9
                                   (x, p + 15), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 15th+9th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_24_15 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_15 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_8
                                   (x, p + 16), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 16th+8th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_24_16 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_16 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_7
                                   (x, p + 17), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 17th+7th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_24_17 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_17 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_6
                                   (x, p + 18), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 18th+6th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_24_18 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_18 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_5
                                   (x, p + 19), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 19th+5th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_24_19 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_19 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_4
                                   (x, p + 20), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 20th+4th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_24_20 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_20 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_3
                                   (x, p + 21), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 21th+3rd order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_24_21 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_21 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_2
                                   (x, p + 22), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 22th+2nd order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_24_22 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_22 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_1
                                   (x, p + 23), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+23th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_24_23 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_23 (x, p),
                     _mm_fmadd_pd (x, _mm_set1_pd (p[24]), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 0th+25th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_25_0 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (_mm_set1_pd (p[0]),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_24
                                   (x, p + 1), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+24th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_25_1 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_1 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_23
                                   (x, p + 2), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 2nd+23th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_25_2 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_2 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_22
                                   (x, p + 3), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 3rd+22th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_25_3 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_3 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_21
                                   (x, p + 4), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 4th+21th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_25_4 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_4 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_20
                                   (x, p + 5), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 5th+20th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_25_5 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_5 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_19
                                   (x, p + 6), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 6th+19th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_25_6 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_6 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_18
                                   (x, p + 7), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 7th+18th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_25_7 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_7 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_17
                                   (x, p + 8), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 8th+17th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_25_8 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_8 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_16
                                   (x, p + 9), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 9th+16th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_25_9 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_9 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_15
                                   (x, p + 10), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 10th+15th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_25_10 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_10 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_14
                                   (x, p + 11), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 11th+14th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_25_11 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_11 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_13
                                   (x, p + 12), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 12th+13th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_25_12 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_12 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_12
                                   (x, p + 13), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 13th+12th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_25_13 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_13 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_11
                                   (x, p + 14), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 14th+11th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_25_14 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_14 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_10
                                   (x, p + 15), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 15th+10th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_25_15 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_15 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_9
                                   (x, p + 16), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 16th+9th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_25_16 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_16 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_8
                                   (x, p + 17), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 17th+8th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_25_17 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_17 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_7
                                   (x, p + 18), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 18th+7th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_25_18 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_18 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_6
                                   (x, p + 19), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 19th+6th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_25_19 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_19 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_5
                                   (x, p + 20), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 20th+5th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_25_20 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_20 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_4
                                   (x, p + 21), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 21th+4th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_25_21 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_21 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_3
                                   (x, p + 22), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 22th+3rd order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_25_22 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_22 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_2
                                   (x, p + 23), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 23th+2nd order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_25_23 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_23 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_1
                                   (x, p + 24), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+24th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_25_24 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_24 (x, p),
                     _mm_fmadd_pd (x, _mm_set1_pd (p[25]), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 0th+26th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_26_0 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (_mm_set1_pd (p[0]),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_25
                                   (x, p + 1), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+25th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_26_1 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_1 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_24
                                   (x, p + 2), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 2nd+24th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_26_2 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_2 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_23
                                   (x, p + 3), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 3rd+23th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_26_3 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_3 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_22
                                   (x, p + 4), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 4th+22th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_26_4 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_4 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_21
                                   (x, p + 5), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 5th+21th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_26_5 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_5 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_20
                                   (x, p + 6), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 6th+20th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_26_6 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_6 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_19
                                   (x, p + 7), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 7th+19th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_26_7 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_7 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_18
                                   (x, p + 8), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 8th+18th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_26_8 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_8 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_17
                                   (x, p + 9), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 9th+17th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_26_9 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_9 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_16
                                   (x, p + 10), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 10th+16th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_26_10 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_10 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_15
                                   (x, p + 11), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 11th+15th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_26_11 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_11 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_14
                                   (x, p + 12), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 12th+14th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_26_12 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_12 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_13
                                   (x, p + 13), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 13th+13th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_26_13 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_13 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_12
                                   (x, p + 14), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 14th+12th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_26_14 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_14 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_11
                                   (x, p + 15), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 15th+11th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_26_15 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_15 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_10
                                   (x, p + 16), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 16th+10th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_26_16 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_16 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_9
                                   (x, p + 17), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 17th+9th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_26_17 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_17 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_8
                                   (x, p + 18), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 18th+8th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_26_18 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_18 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_7
                                   (x, p + 19), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 19th+7th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_26_19 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_19 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_6
                                   (x, p + 20), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 20th+6th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_26_20 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_20 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_5
                                   (x, p + 21), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 21th+5th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_26_21 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_21 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_4
                                   (x, p + 22), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 22th+4th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_26_22 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_22 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_3
                                   (x, p + 23), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 23th+3rd order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_26_23 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_23 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_2
                                   (x, p + 24), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 24th+2nd order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_26_24 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_24 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_1
                                   (x, p + 25), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+25th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_26_25 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_25 (x, p),
                     _mm_fmadd_pd (x, _mm_set1_pd (p[26]), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 0th+27th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_27_0 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (_mm_set1_pd (p[0]),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_26
                                   (x, p + 1), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+26th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_27_1 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_1 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_25
                                   (x, p + 2), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 2nd+25th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_27_2 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_2 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_24
                                   (x, p + 3), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 3rd+24th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_27_3 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_3 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_23
                                   (x, p + 4), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 4th+23th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_27_4 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_4 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_22
                                   (x, p + 5), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 5th+22th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_27_5 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_5 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_21
                                   (x, p + 6), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 6th+21th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_27_6 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_6 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_20
                                   (x, p + 7), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 7th+20th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_27_7 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_7 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_19
                                   (x, p + 8), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 8th+19th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_27_8 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_8 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_18
                                   (x, p + 9), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 9th+18th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_27_9 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_9 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_17
                                   (x, p + 10), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 10th+17th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_27_10 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_10 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_16
                                   (x, p + 11), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 11th+16th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_27_11 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_11 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_15
                                   (x, p + 12), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 12th+15th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_27_12 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_12 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_14
                                   (x, p + 13), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 13th+14th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_27_13 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_13 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_13
                                   (x, p + 14), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 14th+13th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_27_14 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_14 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_12
                                   (x, p + 15), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 15th+12th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_27_15 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_15 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_11
                                   (x, p + 16), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 16th+11th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_27_16 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_16 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_10
                                   (x, p + 17), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 17th+10th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_27_17 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_17 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_9
                                   (x, p + 18), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 18th+9th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_27_18 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_18 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_8
                                   (x, p + 19), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 19th+8th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_27_19 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_19 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_7
                                   (x, p + 20), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 20th+7th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_27_20 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_20 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_6
                                   (x, p + 21), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 21th+6th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_27_21 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_21 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_5
                                   (x, p + 22), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 22th+5th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_27_22 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_22 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_4
                                   (x, p + 23), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 23th+4th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_27_23 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_23 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_3
                                   (x, p + 24), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 24th+3rd order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_27_24 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_24 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_2
                                   (x, p + 25), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 25th+2nd order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_27_25 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_25 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_1
                                   (x, p + 26), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+26th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_27_26 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_26 (x, p),
                     _mm_fmadd_pd (x, _mm_set1_pd (p[27]), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 0th+28th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_28_0 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (_mm_set1_pd (p[0]),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_27
                                   (x, p + 1), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+27th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_28_1 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_1 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_26
                                   (x, p + 2), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 2nd+26th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_28_2 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_2 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_25
                                   (x, p + 3), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 3rd+25th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_28_3 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_3 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_24
                                   (x, p + 4), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 4th+24th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_28_4 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_4 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_23
                                   (x, p + 5), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 5th+23th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_28_5 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_5 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_22
                                   (x, p + 6), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 6th+22th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_28_6 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_6 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_21
                                   (x, p + 7), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 7th+21th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_28_7 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_7 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_20
                                   (x, p + 8), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 8th+20th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_28_8 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_8 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_19
                                   (x, p + 9), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 9th+19th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_28_9 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_9 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_18
                                   (x, p + 10), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 10th+18th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_28_10 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_10 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_17
                                   (x, p + 11), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 11th+17th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_28_11 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_11 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_16
                                   (x, p + 12), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 12th+16th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_28_12 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_12 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_15
                                   (x, p + 13), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 13th+15th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_28_13 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_13 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_14
                                   (x, p + 14), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 14th+14th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_28_14 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_14 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_13
                                   (x, p + 15), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 15th+13th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_28_15 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_15 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_12
                                   (x, p + 16), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 16th+12th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_28_16 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_16 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_11
                                   (x, p + 17), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 17th+11th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_28_17 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_17 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_10
                                   (x, p + 18), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 18th+10th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_28_18 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_18 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_9
                                   (x, p + 19), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 19th+9th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_28_19 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_19 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_8
                                   (x, p + 20), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 20th+8th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_28_20 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_20 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_7
                                   (x, p + 21), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 21th+7th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_28_21 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_21 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_6
                                   (x, p + 22), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 22th+6th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_28_22 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_22 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_5
                                   (x, p + 23), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 23th+5th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_28_23 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_23 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_4
                                   (x, p + 24), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 24th+4th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_28_24 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_24 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_3
                                   (x, p + 25), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 25th+3rd order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_28_25 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_25 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_2
                                   (x, p + 26), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 26th+2nd order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_28_26 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_26 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_1
                                   (x, p + 27), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+27th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_28_27 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_27 (x, p),
                     _mm_fmadd_pd (x, _mm_set1_pd (p[28]), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 0th+29th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_29_0 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (_mm_set1_pd (p[0]),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_28
                                   (x, p + 1), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+28th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_29_1 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_1 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_27
                                   (x, p + 2), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 2nd+27th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_29_2 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_2 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_26
                                   (x, p + 3), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 3rd+26th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_29_3 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_3 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_25
                                   (x, p + 4), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 4th+25th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_29_4 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_4 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_24
                                   (x, p + 5), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 5th+24th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_29_5 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_5 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_23
                                   (x, p + 6), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 6th+23th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_29_6 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_6 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_22
                                   (x, p + 7), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 7th+22th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_29_7 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_7 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_21
                                   (x, p + 8), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 8th+21th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_29_8 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_8 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_20
                                   (x, p + 9), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 9th+20th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_29_9 (const __m128d x,       ///< __m128d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_9 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_19
                                   (x, p + 10), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 10th+19th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_29_10 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_10 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_18
                                   (x, p + 11), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 11th+18th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_29_11 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_11 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_17
                                   (x, p + 12), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 12th+17th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_29_12 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_12 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_16
                                   (x, p + 13), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 13th+16th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_29_13 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_13 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_15
                                   (x, p + 14), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 14th+15th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_29_14 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_14 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_14
                                   (x, p + 15), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 15th+14th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_29_15 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_15 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_13
                                   (x, p + 16), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 16th+13th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_29_16 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_16 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_12
                                   (x, p + 17), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 17th+12th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_29_17 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_17 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_11
                                   (x, p + 18), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 18th+11th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_29_18 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_18 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_10
                                   (x, p + 19), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 19th+10th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_29_19 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_19 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_9
                                   (x, p + 20), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 20th+9th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_29_20 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_20 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_8
                                   (x, p + 21), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 21th+8th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_29_21 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_21 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_7
                                   (x, p + 22), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 22th+7th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_29_22 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_22 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_6
                                   (x, p + 23), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 23th+6th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_29_23 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_23 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_5
                                   (x, p + 24), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 24th+5th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_29_24 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_24 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_4
                                   (x, p + 25), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 25th+4th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_29_25 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_25 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_3
                                   (x, p + 26), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 26th+3rd order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_29_26 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_26 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_2
                                   (x, p + 27), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 27th+2nd order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_29_27 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_27 (x, p),
                     _mm_fmadd_pd (x,
                                   jbm_2xf64_polynomial_1
                                   (x, p + 28), _mm_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+28th order rational (__m128d).
 *
 * \return __m128d vector of rational values.
 */
static inline __m128d
jbm_2xf64_rational_29_28 (const __m128d x,      ///< __m128d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm_div_pd (jbm_2xf64_polynomial_28 (x, p),
                     _mm_fmadd_pd (x, _mm_set1_pd (p[29]), _mm_set1_pd (1.)));
}

/**
 * Function to calculate the well-conditioned function cbrt(x) for x
 * \f$\in\left[\frac12\;,1\right]\f$ (__m128d).
 *
 * \return function value (__m128d).
 */
static inline __m128d
jbm_2xf64_cbrtwc (const __m128d x)
                ///< __m128d vector \f$\in\left[\frac12,\;1\right]\f$.
{
  return jbm_2xf64_rational_11_6 (x, K_CBRTWC_F64);
}

/**
 * Function to calculate the function cbrt(x) (__m128d).
 *
 * \return function value (__m128d).
 */
static inline __m128d
jbm_2xf64_cbrt (const __m128d x)        ///< __m128d vector.
{
  __m128d xa, f, s;
  __m128i e, q, r;
  xa = jbm_2xf64_abs (x);
  f = jbm_2xf64_frexp (xa, &e);
  // q = floor (e / 3)
#if JBM_AVX512
  q = _mm_cvtpd_epi64 (_mm_floor_pd (_mm_mul_pd (_mm_cvtepi64_pd (e),
                                                 _mm_set1_pd (1. / 3.))));
#else
  q = _mm_cvtepi32_epi64
    (_mm_cvtpd_epi32
     (_mm_floor_pd (_mm_mul_pd (_mm_cvtepi32_pd (_mm_shuffle_epi32 (e, 0x08)),
                                _mm_set1_pd (1. / 3.)))));
#endif
  // r = e - 3 * q
  r = _mm_sub_epi64 (e, _mm_add_epi64 (q, _mm_add_epi64 (q, q)));
  s = _mm_set1_pd (1.);
#if JBM_AVX512
  s = _mm_mask_blend_pd (_mm_cmpeq_epi64_mask (r, _mm_set1_epi64x (1)), s,
                         JBM_2xF64_CBRT2);
  s = _mm_mask_blend_pd (_mm_cmpeq_epi64_mask (r, _mm_set1_epi64x (2)), s,
                         JBM_2xF64_CBRT4);
#else
  s = _mm_blendv_pd (s, JBM_2xF64_CBRT2,
                     (__m128d) _mm_cmpeq_epi64 (r, _mm_set1_epi64x (1)));
  s =
    _mm_blendv_pd (s, JBM_2xF64_CBRT4,
                   (__m128d) _mm_cmpeq_epi64 (r, _mm_set1_epi64x (2)));
#endif
  return
    _mm_blendv_pd
    (jbm_2xf64_copysign (jbm_2xf64_ldexp (_mm_mul_pd (jbm_2xf64_cbrtwc (f), s),
                                          q), x), x,
     _mm_or_pd (_mm_cmpeq_pd (xa, _mm_setzero_pd ()),
                _mm_cmpnlt_pd (xa, _mm_set1_pd (INFINITY))));
}

/**
 * Function to calculate the well-conditioned function expm1(x) for x in
 * [-log(2)/2,log(2)/2] (__m128d).
 *
 * \return function value (__m128d).
 */
static inline __m128d
jbm_2xf64_expm1wc (const __m128d x)
///< __m128d vector \f$\in\left[-\log(2)/2,\log(2)/2\right]\f$.
{
  return _mm_mul_pd (x, jbm_2xf64_rational_8_2 (x, K_EXPM1WC_F64));
}

/**
 * Function to calculate the well-conditioned function exp2(x) for x in
 * \f$\in\left[\frac12\;,1\right]\f$ (__m128d).
 *
 * \return function value.
 */
static inline __m128d
jbm_2xf64_exp2wc (const __m128d x)
                ///< __m128d vector \f$\in[\frac12,1]\f$.
{
  return jbm_2xf64_rational_9_4 (x, K_EXP2WC_F64);
}

/**
 * Function to calculate the function exp2(x) using the jbm_expwc_2xf64 and
 * jbm_2xf64_exp2n functions.
 *
 * \return function value (__m128d).
 */
static inline __m128d
jbm_2xf64_exp2 (const __m128d x)        ///< __m128d vector.
{
#if JBM_AVX512
  const __m128d y = _mm_floor_pd (x);
  return
    _mm_scalef_pd
    (jbm_2xf64_exp2wc
     (_mm_mask_mov_pd (_mm_sub_pd (x, y),
                       _mm_cmp_pd_mask (jbm_2xf64_abs (y),
                                        _mm_set1_pd (INFINITY), _CMP_EQ_OQ),
                       _mm_setzero_pd ())), y);
#else
  const __m128d y = _mm_floor_pd (x);
  return
    _mm_mul_pd
    (jbm_2xf64_exp2n
     (_mm_cvtpd_epi64 (_mm_max_pd (_mm_min_pd (y, _mm_set1_pd (1024.)),
                                   _mm_set1_pd (-1075.)))),
     jbm_2xf64_exp2wc (_mm_andnot_pd (_mm_cmpeq_pd (jbm_2xf64_abs (y),
                                                    _mm_set1_pd (INFINITY)),
                                      _mm_sub_pd (x, y))));
#endif
}

/**
 * Function to calculate the function exp(x) using the jbm_2xf64_exp2 function.
 *
 * \return function value (__m128d).
 */
static inline __m128d
jbm_2xf64_exp (const __m128d x) ///< __m128d vector.
{
  return jbm_2xf64_exp2 (_mm_mul_pd (x, _mm_set1_pd (M_LOG2E)));
}

/**
 * Function to calculate the function exp10(x) using the jbm_2xf64_exp2
 * function (__m128d).
 *
 * \return function value (__m128d).
 */
static inline __m128d
jbm_2xf64_exp10 (const __m128d x)       ///< __m128d vector.
{
  return jbm_2xf64_exp2 (_mm_mul_pd (x, _mm_set1_pd (JBM_LOG2_10)));
}

/**
 * Function to calculate the function expm1(x) using the jbm_2xf64_expm1wc and
 * jbm_2xf64_exp functions (__m128d).
 *
 * \return function value (__m128d).
 */
static inline __m128d
jbm_2xf64_expm1 (const __m128d x)       ///< __m128d vector.
{
  return
    _mm_blendv_pd (_mm_sub_pd (jbm_2xf64_exp (x), _mm_set1_pd (1.)),
                   jbm_2xf64_expm1wc (x),
                   _mm_cmplt_pd (jbm_2xf64_abs (x), _mm_set1_pd (M_LN2 / 2.)));
}

/**
 * Function to calculate the well-conditioned function log2(1+x) for x in
 * \f$[\sqrt{0.5}-1,\sqrt{2}-1]\f$ (__m128d).
 *
 * \return function value (__m128d).
 */
static inline __m128d
jbm_2xf64_log2wc (const __m128d x)      ///< __m128d vector \f$\in[0.5,1]\f$.
{
  return _mm_mul_pd (x, jbm_2xf64_rational_11_5 (x, K_LOG2WC_F64));
}

/**
 * Function to calculate the function log2(x) using jbm_2xf64_log2wc and
 * jbm_2xdbl_frexp.
 *
 * \return function value (__m128d).
 */
static inline __m128d
jbm_2xf64_log2 (const __m128d x)        ///< __m128d vector.
{
  const __m128d v1 = _mm_set1_pd (1.);
  const __m128d z = _mm_setzero_pd ();
#if JBM_AVX512
  __m128d e = _mm_getexp_pd (x);
  __m128d m = _mm_getmant_pd (x, _MM_MANT_NORM_1_2, _MM_MANT_SIGN_zero);
  const __mmask8 gt = _mm_cmp_pd_mask (m, _mm_set1_pd (M_SQRT2), _CMP_GT_OQ);
  m = _mm_mask_mul_pd (m, gt, m, _mm_set1_pd (0.5));
  e = _mm_mask_add_pd (e, gt, e, v1);
  const __m128d y
    = _mm_mask_mov_pd (_mm_add_pd (jbm_2xf64_log2wc (_mm_sub_pd (m, v1)), e),
                       _mm_cmp_pd_mask (x, z, _CMP_EQ_OQ),
                       _mm_set1_pd (-INFINITY));
  return _mm_mask_mov_pd (y, _mm_cmp_pd_mask (x, z, _CMP_LT_OQ),
                          _mm_set1_pd (NAN));
#else
  __m128d y;
  __m128i e;
  y = jbm_2xf64_frexp (x, &e);
  const __m128d m = _mm_cmplt_pd (y, _mm_set1_pd (M_SQRT1_2));
  y = _mm_add_pd (y, _mm_and_pd (m, y));
  e = _mm_add_epi64 (e, (__m128i) m);
  const __m128i pack = _mm_shuffle_epi32 (e, _MM_SHUFFLE (3, 1, 2, 0));
  y = _mm_add_pd (jbm_2xf64_log2wc (_mm_sub_pd (y, v1)),
                  _mm_cvtepi32_pd (pack));
  y = _mm_blendv_pd (y, _mm_set1_pd (-INFINITY), _mm_cmpeq_pd (x, z));
  y = _mm_blendv_pd (y, _mm_set1_pd (NAN), _mm_cmplt_pd (x, z));
  return
    _mm_blendv_pd (y, x,
                   _mm_or_pd (_mm_cmpunord_pd (x, x),
                              _mm_cmpeq_pd (x, _mm_set1_pd (INFINITY))));
#endif
}

/**
 * Function to calculate the function log(x) using jbm_2xf64_log2 (__m128d).
 *
 * \return function value (__m128d).
 */
static inline __m128d
jbm_2xf64_log (const __m128d x) ///< __m128d vector.
{
  return _mm_mul_pd (jbm_2xf64_log2 (x), _mm_set1_pd (M_LN2));
}

/**
 * Function to calculate the function log10(x) using jbm_2xf64_log2 (__m128d).
 *
 * \return function value (__m128d).
 */
static inline __m128d
jbm_2xf64_log10 (const __m128d x)       ///< __m128d vector.
{
  return _mm_mul_pd (jbm_2xf64_log2 (x), _mm_set1_pd (JBM_LOG10_2));
}

/**
 * Function to calculate the function log2(1+x) using jbm_2xf64_log2wc
 * (__m128d).
 *
 * \return function value (__m128d).
 */
static inline __m128d
jbm_2xf64_log2p1 (const __m128d x)      ///< __m128d vector.
{
  const __m128d v1 = _mm_set1_pd (1.);
  const __m128d vm1 = _mm_set1_pd (-1.);
#if JBM_AVX512
  const __mmask8 in_wc
    = _mm_cmp_pd_mask (x, _mm_set1_pd (M_SQRT1_2 - 1.0), _CMP_GE_OQ)
    & _mm_cmp_pd_mask (x, _mm_set1_pd (M_SQRT2 - 1.0), _CMP_LE_OQ);
  const __mmask8 huge = _mm_cmp_pd_mask (x, _mm_set1_pd (0x1p53), _CMP_GT_OQ);
  const __m128d u = _mm_mask_add_pd (x, ~huge, x, v1);
  __m128d e = _mm_getexp_pd (u);
  __m128d m = _mm_getmant_pd (u, _MM_MANT_NORM_1_2, _MM_MANT_SIGN_zero);
  const __mmask8 gt = _mm_cmp_pd_mask (m, _mm_set1_pd (M_SQRT2), _CMP_GT_OQ);
  m = _mm_mask_mul_pd (m, gt, m, _mm_set1_pd (0.5));
  e = _mm_mask_add_pd (e, gt, e, v1);
  e = _mm_maskz_mov_pd (~in_wc, e);
  const __m128d arg = _mm_mask_blend_pd (in_wc, _mm_sub_pd (m, v1), x);
  const __m128d y = _mm_mask_mov_pd (_mm_add_pd (jbm_2xf64_log2wc (arg), e),
                                     _mm_cmp_pd_mask (x, vm1, _CMP_EQ_OQ),
                                     _mm_set1_pd (-INFINITY));
  return _mm_mask_mov_pd (y, _mm_cmp_pd_mask (x, vm1, _CMP_LT_OQ),
                          _mm_set1_pd (NAN));
#else
  const __m128d in_wc
    = _mm_and_pd (_mm_cmpge_pd (x, _mm_set1_pd (M_SQRT1_2 - 1.)),
                  _mm_cmple_pd (x, _mm_set1_pd (M_SQRT2 - 1.)));
  const __m128d huge = _mm_cmpgt_pd (x, _mm_set1_pd (0x1p53));
  const __m128d u = _mm_blendv_pd (_mm_add_pd (x, v1), x, huge);
  __m128i ei;
  __m128d m = jbm_2xf64_frexp (u, &ei);
  const __m128d lt_sqrt = _mm_cmplt_pd (m, _mm_set1_pd (M_SQRT1_2));
  m = _mm_add_pd (m, _mm_and_pd (m, lt_sqrt));
  ei = _mm_add_epi64 (ei, (__m128i) lt_sqrt);
  const __m128i pack = _mm_shuffle_epi32 (ei, _MM_SHUFFLE (3, 1, 2, 0));
  const __m128d e = _mm_andnot_pd (in_wc, _mm_cvtepi32_pd (pack));
  const __m128d arg = _mm_blendv_pd (_mm_sub_pd (m, v1), x, in_wc);
  __m128d y = _mm_add_pd (jbm_2xf64_log2wc (arg), e);
  y = _mm_blendv_pd (y, _mm_set1_pd (-INFINITY), _mm_cmpeq_pd (x, vm1));
  y = _mm_blendv_pd (y, _mm_set1_pd (NAN), _mm_cmplt_pd (x, vm1));
  return
    _mm_blendv_pd (y, x,
                   _mm_or_pd (_mm_cmpunord_pd (x, x),
                              _mm_cmpeq_pd (x, _mm_set1_pd (INFINITY))));
#endif
}

/**
 * Function to calculate the function log(1+x) from jbm_2xf64_log2p1
 * (__m128d).
 *
 * \return function value (__m128d).
 */
static inline __m128d
jbm_2xf64_log1p (const __m128d x)       ///< __m128d vector.
{
  return _mm_mul_pd (jbm_2xf64_log2p1 (x), _mm_set1_pd (M_LN2));
}

/**
 * Function to calculate the function log10(1+x) from jbm_2xf64_log2p1
 * (__m128d).
 *
 * \return function value (__m128d).
 */
static inline __m128d
jbm_2xf64_log10p1 (const __m128d x)     ///< __m128d vector.
{
  return _mm_mul_pd (jbm_2xf64_log2p1 (x), _mm_set1_pd (JBM_LOG10_2));
}

/**
 * Function to calculate the function x^e with e an integer number (__m128d).
 *
 * \return function value (__m128d) (__m128d).
 */
static inline __m128d
jbm_2xf64_pown (const __m128d x,        ///< __m128d vector.
                const int e)    ///< exponent (int).
{
  __m128d f, xn;
  unsigned int i;
  f = _mm_set1_pd (1.);
  if (e < 0)
    xn = _mm_div_pd (f, x);
  else
    xn = x;
  for (i = (unsigned int) abs (e); i; i >>= 1, xn = jbm_2xf64_sqr (xn))
    if (i & 1)
      f = _mm_mul_pd (f, xn);
  return f;
}

/**
 * Function to calculate the function f64 using the jbm_2xf64_exp2 and
 * jbm_2xf64_log2 functions.
 *
 * \return function value (__m128d).
 */
static inline __m128d
jbm_2xf64_pow (const __m128d x, ///< __m128d vector.
               const __m128d e) ///< exponent (__m128d).
{
  return jbm_2xf64_exp2 (_mm_mul_pd (e, jbm_2xf64_log2 (x)));
}

/**
 * Function to calculate the well-conditioned function tann(x) for x in
 * [-pi/4,pi/4] (__m128d)
 *
 * \return function value (__m128d).
 */
static inline __m128d
jbm_2xf64_tanwc (const __m128d x)
                ///< __m128d vector \f$\in\left[-\pi/4,\pi/4\right]\f$.
{
  return
    _mm_mul_pd (x, jbm_2xf64_rational_6_3 (jbm_2xf64_sqr (x), K_TANWC_F64));
}

/**
 * Function to calculate the well-conditioned functions sin(x) and cos(x) for
 * x in [-pi/4,pi/4] (__m128d).
 */
static inline void
jbm_2xf64_sincoswc (const __m128d x,
                    ///< __m128d vector \f$\in\left[-\pi/4,\pi/4\right]\f$.
                    __m128d *s,
                    ///< pointer to the f64 function value (__m128d).
                    __m128d *c)
                ///< pointer to the f64 function value (__m128d).
{
  const __m128d x2 = jbm_2xf64_sqr (x);
  *s = _mm_mul_pd (x, jbm_2xf64_polynomial_6 (x2, K_SINWC_F64));
  *c = jbm_2xf64_polynomial_6 (x2, K_COSWC_F64);
}

/**
 * Function to calculate reduction to \f$2\,\pi\f$ in trigonometric functions
 * (__m128d).
 *
 * \return reduced vector (__m128d).
 */
static inline __m128d
jbm_2xf64_trig (const __m128d x,        ///< __m128d vector.
                __m128i *q)     ///< quadrant (__m128i).
{
  const __m128d r = _mm_round_pd (_mm_mul_pd (x, _mm_set1_pd (M_2_PI)),
                                  _MM_FROUND_TO_NEAREST_INT |
                                  _MM_FROUND_NO_EXC);
#if JBM_AVX512
  const __mmask8 m
    = _mm_cmp_pd_mask (jbm_2xf64_abs (r), _mm_set1_pd (0x1p51), _CMP_LE_OQ);
  const __m128d rc = _mm_maskz_mov_pd (m, r);
  *q = _mm_cvtpd_epi64 (rc);
  return
    _mm_maskz_mov_pd (m,
                      _mm_fnmadd_pd (rc, JBM_2xF64_PI_2_LO,
                                     _mm_fnmadd_pd (rc, JBM_2xF64_PI_2_HI, x)));
#else
  // Límite 0x1p30 en SSE4.2 puro para evitar overflow en _mm_cvtpd_epi32
  const __m128d m = _mm_cmple_pd (jbm_2xf64_abs (r), _mm_set1_pd (0x1p30));
  const __m128d rc = _mm_and_pd (m, r);
  *q = _mm_cvtepi32_epi64 (_mm_cvtpd_epi32 (rc));
  return
    _mm_and_pd (m,
                _mm_sub_pd (_mm_sub_pd (x, _mm_mul_pd (rc, JBM_2xF64_PI_2_HI)),
                            _mm_mul_pd (rc, JBM_2xF64_PI_2_LO)));
#endif
}

/**
 * Function to calculate the function sin(x) from jbm_2xf64_sincoswc
 * approximations (__m128d).
 *
 * \return function value (__m128d).
 */
static inline __m128d
jbm_2xf64_sin (const __m128d x) ///< __m128d vector.
{
  __m128d s, c, y;
  __m128i q;
  jbm_2xf64_sincoswc (jbm_2xf64_trig (x, &q), &s, &c);
#if JBM_AVX512
  y = _mm_mask_blend_pd (_mm_test_epi64_mask (q, _mm_set1_epi64x (1)), s, c);
  y = (__m128d)
    _mm_mask_xor_epi64 ((__m128i) y,
                        _mm_test_epi64_mask (q, _mm_set1_epi64x (2)),
                        (__m128i) y, JBM_2xF64_BITS_SIGN);
  return _mm_mask_mov_pd (y, _mm_fpclass_pd_mask (x, 0x99), _mm_set1_pd (NAN));
#else
  y = _mm_blendv_pd (s, c, (__m128d) _mm_slli_epi64 (q, 63));
  y = _mm_xor_pd (y,
                  _mm_and_pd ((__m128d) _mm_slli_epi64 (q, 62),
                              _mm_set1_pd (-0.)));
  const __m128d diff = _mm_sub_pd (x, x);
  const __m128d bad = _mm_cmpunord_pd (diff, diff);
  return _mm_blendv_pd (y, _mm_set1_pd (NAN), bad);
#endif
}

/**
 * Function to calculate the function cos(x) from jbm_2xf64_sincoswc
 * approximations (__m128d).
 *
 * \return function value (__m128d).
 */
static inline __m128d
jbm_2xf64_cos (const __m128d x) ///< __m128d vector.
{
  __m128d s, c, y;
  __m128i q;
  jbm_2xf64_sincoswc (jbm_2xf64_trig (x, &q), &s, &c);
#if JBM_AVX512
  y = _mm_mask_blend_pd (_mm_test_epi64_mask (q, _mm_set1_epi64x (1)), c, s);
  y = (__m128d)
    _mm_mask_xor_epi64
    ((__m128i) y,
     _mm_test_epi64_mask (_mm_add_epi64 (q, _mm_set1_epi64x (1)),
                          _mm_set1_epi64x (2)),
     (__m128i) y, JBM_2xF64_BITS_SIGN);
  return _mm_mask_mov_pd (y, _mm_fpclass_pd_mask (x, 0x99), _mm_set1_pd (NAN));
#else
  y = _mm_blendv_pd (c, s, (__m128d) _mm_slli_epi64 (q, 63));
  const __m128i q1 = _mm_add_epi64 (q, _mm_set1_epi64x (1));
  y = _mm_xor_pd (y,
                  _mm_and_pd ((__m128d) _mm_slli_epi64 (q1, 62),
                              _mm_set1_pd (-0.)));
  const __m128d diff = _mm_sub_pd (x, x);
  return _mm_blendv_pd (y, _mm_set1_pd (NAN), _mm_cmpunord_pd (diff, diff));
#endif
}

/**
 * Function to calculate the functions sin(x) and cos(x) from jbm_2xf64_sincoswc
 * approximations (__m128d).
 */
static inline void
jbm_2xf64_sincos (const __m128d x,
                  ///< __m128d vector \f$\in\left[-\pi/4,\pi/4\right]\f$.
                  __m128d *s,   ///< pointer to the f64 function value (__m128d).
                  __m128d *c)   ///< pointer to the f64 function value (__m128d).
{
  const __m128i v1 = _mm_set1_epi64x (1);
  const __m128d vnan = _mm_set1_pd (NAN);
  __m128d sr, cr, ys, yc;
  __m128i q;
  jbm_2xf64_sincoswc (jbm_2xf64_trig (x, &q), &sr, &cr);
#if JBM_AVX512
  const __m128i v2 = _mm_set1_epi64x (2);
  const __mmask8 bad = _mm_fpclass_pd_mask (x, 0x99);
  const __mmask8 mo = _mm_test_epi64_mask (q, v1);
  ys = _mm_mask_blend_pd (mo, sr, cr);
  yc = _mm_mask_blend_pd (mo, cr, sr);
  ys = (__m128d)
    _mm_mask_xor_epi64 ((__m128i) ys, _mm_test_epi64_mask (q, v2),
                        (__m128i) ys, JBM_2xF64_BITS_SIGN);
  yc = (__m128d)
    _mm_mask_xor_epi64 ((__m128i) yc,
                        _mm_test_epi64_mask (_mm_add_epi64 (q, v1), v2),
                        (__m128i) yc, JBM_2xF64_BITS_SIGN);
  *s = _mm_mask_mov_pd (ys, bad, vnan);
  *c = _mm_mask_mov_pd (yc, bad, vnan);
#else
  const __m128d vs = _mm_set1_pd (-0.);
  const __m128d diff = _mm_sub_pd (x, x);
  const __m128d bad = _mm_cmpunord_pd (diff, diff);
  const __m128d mo = (__m128d) _mm_slli_epi64 (q, 63);
  ys = _mm_blendv_pd (sr, cr, mo);
  yc = _mm_blendv_pd (cr, sr, mo);
  ys = _mm_xor_pd (ys, _mm_and_pd ((__m128d) _mm_slli_epi64 (q, 62), vs));
  const __m128i q1 = _mm_add_epi64 (q, v1);
  yc = _mm_xor_pd (yc, _mm_and_pd ((__m128d) _mm_slli_epi64 (q1, 62), vs));
  *s = _mm_blendv_pd (ys, vnan, bad);
  *c = _mm_blendv_pd (yc, vnan, bad);
#endif
}

/**
 * Function to calculate the function tan(x) from jbm_2xf64_tanwc approximation
 * (__m128d).
 *
 * \return function value (__m128d).
 */
static inline __m128d
jbm_2xf64_tan (const __m128d x) ///< __m128d vector.
{
  __m128d y;
  __m128i q;
  y = jbm_2xf64_tanwc (jbm_2xf64_trig (x, &q));
#if JBM_AVX512
  const __mmask8 odd = _mm_test_epi64_mask (q, _mm_set1_epi64x (1));
  y = _mm_mask_div_pd (y, odd, _mm_set1_pd (-1.), y);
  return _mm_mask_mov_pd (y, _mm_fpclass_pd_mask (x, 0x99), _mm_set1_pd (NAN));
#else
  const __m128d odd = (__m128d) _mm_slli_epi64 (q, 63);
  y = _mm_blendv_pd (y, _mm_div_pd (_mm_set1_pd (-1.), y), odd);
  const __m128d diff = _mm_sub_pd (x, x);
  const __m128d bad =
    return _mm_blendv_pd (y, _mm_set1_pd (NAN), _mm_cmpunord_pd (diff, diff));
#endif
}

/**
 * Function to calculate the well-conditioned function atan(x) for x in [-1,1]
 * (__m128d).
 *
 * \return function value (__m128d).
 */
static inline __m128d
jbm_2xf64_atanwc (const __m128d x)
                ///< __m128d vector \f$\in\left[-1,1\right]\f$.
{
  return
    _mm_mul_pd (x, jbm_2xf64_rational_11_5 (jbm_2xf64_sqr (x), K_ATANWC_F64));
}

/**
 * Function to calculate the function atan(x) using the jbm_2xf64_atanwc
 * function (__m128d).
 *
 * \return function value (__m128d in [-pi/2,pi/2]).
 */
static inline __m128d
jbm_2xf64_atan (const __m128d x)        ///< double number.
{
  __m128d f, ax, m;
  ax = jbm_2xf64_abs (x);
  m = _mm_cmpgt_pd (ax, _mm_set1_pd (1.));
  ax = _mm_blendv_pd (ax, jbm_2xf64_reciprocal (ax), m);
  f = jbm_2xf64_atanwc (ax);
  f = _mm_blendv_pd (f, _mm_sub_pd (_mm_set1_pd (M_PI_2), f), m);
  return jbm_2xf64_copysign (f, x);
}

/**
 * Function to calculate the function atan2(y,x) using the jbm_2xf64_atan
 * function (__m128d).
 *
 * \return function value (__m128d in [-pi,pi]).
 */
static inline __m128d
jbm_2xf64_atan2 (const __m128d y,       ///< __m128d y component.
                 const __m128d x)       ///< __m128d x component.
{
  __m128d f, g;
  f = jbm_2xf64_atan (_mm_div_pd (y, x));
  g = _mm_add_pd (f, jbm_2xf64_copysign (_mm_set1_pd (M_PI), y));
  return _mm_blendv_pd (f, g, _mm_and_pd (x, (__m128d) JBM_2xF64_BITS_SIGN));
}

/**
 * Function to calculate the function asin(x) using the jbm_2xf64_atan function
 * (__m128d).
 *
 * \return function value (__m128d in [-pi/2,pi/2]).
 */
static inline __m128d
jbm_2xf64_asin (const __m128d x)        ///< __m128d vector.
{
  return
    jbm_2xf64_atan (_mm_div_pd
                    (x, _mm_sqrt_pd (_mm_fnmadd_pd (x, x, _mm_set1_pd (1.)))));
}

/**
 * Function to calculate the function acos(x) using the jbm_2xf64_atan function
 * (__m128d).
 *
 * \return function value (__m128d in [0,pi]).
 */
static inline __m128d
jbm_2xf64_acos (const __m128d x)        ///< __m128d vector.
{
  const __m128d k1 = _mm_set1_pd (1.);
  return
    jbm_2xf64_dbl
    (jbm_2xf64_atan
     (_mm_sqrt_pd (_mm_div_pd (_mm_sub_pd (k1, x), _mm_add_pd (k1, x)))));
}

/**
 * Function to calculate the function sinh(x) of a __m128d vector.
 *
 * \return function value (__m128d).
 */
static inline __m128d
jbm_2xf64_sinh (const __m128d x)        ///< __m128d vector.
{
  const __m128d ax = jbm_2xf64_abs (x);
  const __m128d f = jbm_2xf64_expm1wc (ax);
  const __m128d h = jbm_2xf64_exp (_mm_sub_pd (ax, _mm_set1_pd (M_LN2)));
  return
    jbm_2xf64_copysign
    (_mm_blendv_pd
     (_mm_sub_pd
      (h, _mm_div_pd (_mm_set1_pd (0.25), h)),
      _mm_mul_pd (_mm_set1_pd (0.5),
                  _mm_add_pd (f,
                              _mm_div_pd (f,
                                          _mm_add_pd (_mm_set1_pd (1.), f)))),
      _mm_cmplt_pd (ax, _mm_set1_pd (0.5 * M_LN2))), x);
}


/**
 * Function to calculate the function cosh(x).
 *
 * \return function value (__m128d).
 */
static inline __m128d
jbm_2xf64_cosh (const __m128d x)        ///< __m128d vector.
{
  const __m128d h
    = jbm_2xf64_exp (_mm_sub_pd (jbm_2xf64_abs (x), _mm_set1_pd (M_LN2)));
  return _mm_add_pd (h, _mm_div_pd (_mm_set1_pd (0.25), h));
}

/**
 * Function to calculate the function tanh(x).
 *
 * \return function value (__m128d).
 */
static inline __m128d
jbm_2xf64_tanh (const __m128d x)        ///< __m128d vector.
{
  const __m128d x2 = jbm_2xf64_dbl (x);
  __m128d f = jbm_2xf64_expm1 (x2);
  f = _mm_div_pd (f, _mm_add_pd (f, _mm_set1_pd (2.)));
  f =
    _mm_blendv_pd (f, _mm_set1_pd (1.),
                   _mm_cmpgt_pd (x2, _mm_set1_pd (JBM_DBL_MAX_E_EXP)));
  return _mm_blendv_pd (f, _mm_set1_pd (-1.),
                        _mm_cmplt_pd (x2, _mm_set1_pd (-JBM_DBL_MAX_E_EXP)));
}

/**
 * Function to calculate the function asinh(x) using jbm_2xf64_log1p and
 * jbm_2xf64_copysign (__m128d).
 *
 * \return function value (__m128d).
 */
static inline __m128d
jbm_2xf64_asinh (const __m128d x)       ///< __m128d vector.
{
  const __m128d ax = jbm_2xf64_abs (x);
  const __m128d v1 = _mm_set1_pd (1.0);
  const __m128d ax2 = _mm_mul_pd (ax, ax);
  const __m128d d = _mm_add_pd (_mm_sqrt_pd (_mm_add_pd (ax2, v1)), v1);
  const __m128d num = _mm_add_pd (ax, _mm_div_pd (ax2, d));
#if JBM_AVX512
  const __mmask8 big = _mm_cmp_pd_mask (ax, _mm_set1_pd (0x1p512), _CMP_GT_OQ);
  const __m128d arg = _mm_mask_blend_pd (big, num, ax);
  __m128d y = jbm_2xf64_log1p (arg);
  y = _mm_mask_add_pd (y, big, y, _mm_set1_pd (M_LN2));
#else
  const __m128d big = _mm_cmpgt_pd (ax, _mm_set1_pd (0x1p512));
  const __m128d arg = _mm_blendv_pd (num, ax, big);
  __m128d y = jbm_2xf64_log1p (arg);
  y = _mm_add_pd (y, _mm_and_pd (big, _mm_set1_pd (M_LN2)));
#endif
  return jbm_2xf64_copysign (y, x);
}

/**
 * Function to calculate the function acosh(x) using jbm_2xf64_log1p
 * (__m128d).
 *
 * \return function value (__m128d).
 */
static inline __m128d
jbm_2xf64_acosh (const __m128d x)       ///< __m128d vector.
{
  const __m128d v1 = _mm_set1_pd (1.0);
  const __m128d t = _mm_sub_pd (x, v1);
#if JBM_AVX512
  const __m128d num = _mm_add_pd (t, _mm_sqrt_pd (_mm_fmadd_pd (t, x, t)));
  const __mmask8 big = _mm_cmp_pd_mask (x, _mm_set1_pd (0x1p512), _CMP_GT_OQ);
  const __m128d arg = _mm_mask_blend_pd (big, num, x);
  __m128d y = jbm_2xf64_log1p (arg);
  y = _mm_mask_add_pd (y, big, y, _mm_set1_pd (M_LN2));
  return _mm_mask_mov_pd (y, _mm_cmp_pd_mask (x, v1, _CMP_LT_OQ),
                          _mm_set1_pd (NAN));
#else
  const __m128d num
    = _mm_add_pd (t, _mm_sqrt_pd (_mm_add_pd (_mm_mul_pd (t, x), t)));
  const __m128d big = _mm_cmpgt_pd (x, _mm_set1_pd (0x1p512));
  const __m128d arg = _mm_blendv_pd (num, x, big);
  __m128d y = jbm_2xf64_log1p (arg);
  y = _mm_add_pd (y, _mm_and_pd (big, _mm_set1_pd (M_LN2)));
  return _mm_blendv_pd (y, _mm_set1_pd (NAN), _mm_cmplt_pd (x, v1));
#endif
}

/**
 * Function to calculate the function atanh(x) using jbm_2xf64_log1p and
 * jbm_2xf64_copysign (__m128d).
 *
 * \return function value (__m128d).
 */
static inline __m128d
jbm_2xf64_atanh (const __m128d x)       ///< __m128d vector.
{
  const __m128d ax = jbm_2xf64_abs (x);
  const __m128d v1 = _mm_set1_pd (1.0);
  const __m128d y = _mm_mul_pd (_mm_set1_pd (0.5),
                                jbm_2xf64_log1p (_mm_div_pd
                                                 (_mm_add_pd (ax, ax),
                                                  _mm_sub_pd (v1, ax))));
  const __m128d res = jbm_2xf64_copysign (y, x);
#if JBM_AVX512
  return _mm_mask_mov_pd (res, _mm_cmp_pd_mask (ax, v1, _CMP_GT_OQ),
                          _mm_set1_pd (NAN));
#else
  return _mm_blendv_pd (res, _mm_set1_pd (NAN), _mm_cmpgt_pd (ax, v1));
#endif
}

/**
 * Function to calculate the well-conditioned function erf(x) for x in
 * [-1,1] (__m128d).
 *
 * \return function value (__m128d).
 */
static inline __m128d
jbm_2xf64_erfwc (const __m128d x)
                ///< __m128d vector \f$\in\left[-1,1\right]\f$.
{
  return
    _mm_mul_pd (x, jbm_2xf64_rational_9_4 (jbm_2xf64_sqr (x), K_ERFWC_F64));
}

/**
 * Function to calculate the well-conditioned function erfc(x) for
 * \f$x\in[1,\infty]\f$ (__m128d).
 *
 * \return function value (__m128d).
 */
static inline __m128d
jbm_2xf64_erfcwc (const __m128d x)
                ///< __m128d vector \f$\in\left[1,\infty\right]\f$.
{
  __m128d f, x2;
  x2 = jbm_2xf64_sqr (x);
  f =
    _mm_mul_pd (jbm_2xf64_rational_16_8
                (jbm_2xf64_reciprocal (x),
                 K_ERFCWC_F64), _mm_div_pd (x, jbm_2xf64_exp (x2)));
  return _mm_blendv_pd (f, _mm_setzero_pd (),
                        _mm_cmpgt_pd (x, _mm_set1_pd (K_ERFC_MAX_F64)));
}

/**
 * Function to calculate the function erf(x) using jbm_2xf64_erfwc and
 * jbm_2xf64_erfcwc (__m128d).
 *
 * \return function value (__m128d).
 */
static inline __m128d
jbm_2xf64_erf (const __m128d x) ///< __m128d vector.
{
  const __m128d u = _mm_set1_pd (1.);
  __m128d ax, f;
  ax = jbm_2xf64_abs (x);
  f = jbm_2xf64_copysign (_mm_sub_pd (u, jbm_2xf64_erfcwc (ax)), x);
  return _mm_blendv_pd (f, jbm_2xf64_erfwc (x), _mm_cmplt_pd (ax, u));
}

/**
 * Function to calculate the function erfc(x) using jbm_2xf64_erfwc and
 * jbm_2xf64_erfcwc (__m128d).
 *
 * \return function value (__m128d).
 */
static inline __m128d
jbm_2xf64_erfc (const __m128d x)        ///< __m128d vector.
{
  const __m128d u2 = _mm_set1_pd (2.);
  const __m128d u = _mm_set1_pd (1.);
  __m128d ax, cwc, wc;
  ax = jbm_2xf64_abs (x);
  cwc = jbm_2xf64_erfcwc (ax);
  wc = _mm_sub_pd (u, jbm_2xf64_erfwc (x));
  return
    _mm_blendv_pd
    (_mm_blendv_pd
     (wc, _mm_sub_pd (u2, cwc), _mm_cmpgt_pd (ax, u)),
     cwc, _mm_cmpgt_pd (x, u));
}

/**
 * Function to check small __m128d vectors.
 *
 * \return 1 on small number, 0 otherwise.
 */
static inline __m128d
jbm_2xf64_small (const __m128d x)       ///< __m128d vector.
{
  return _mm_cmplt_pd (jbm_2xf64_abs (x), _mm_set1_pd (FLT_EPSILON));
}

/**
 * Function to calculate the __m128d vector with the components with lower
 * module in the [a, b] interval.
 * \f$\mathrm{modmin}(a, b)=\left\{\begin{array}{lc}
 * 0, & a\cdot b\le 0;\\
 * a, & a,b\ne 0,\;|a|<|b|;\\
 * b, & a,b\ne 0,\;|a|\ge|b|;
 * \end{array}\right.\f$.
 *
 * \return modmin __m128d vector.
 */
static inline __m128d
jbm_2xf64_modmin (const __m128d a,      ///< 1st __m128d vector.
                  const __m128d b)      ///< 2nd __m128d vector.
{
  const __m128d z = _mm_setzero_pd ();
  __m128d aa, ab, y;
  ab = _mm_mul_pd (a, b);
  y = _mm_blendv_pd (a, z, _mm_cmple_pd (ab, z));
  aa = jbm_2xf64_abs (y);
  ab = jbm_2xf64_abs (b);
  return _mm_blendv_pd (y, b, _mm_cmpgt_pd (aa, ab));
}

/**
 * Function to interchange 2 __m128d vectors.
 */
static inline void
jbm_2xf64_change (__m128d *restrict a,  ///< 1st __m128d vector pointer.
                  __m128d *restrict b)  ///< 2nd __m128d vector pointer.
{
  __m128d c;
  JB_CHANGE (*a, *b, c);
}

/**
 * Function to perform an extrapolation between 2 __m128d vectors of 2D points.
 *
 * \return __m128d vector of y-coordinates of the extrapolated points.
 */
static inline __m128d
jbm_2xf64_extrapolate (const __m128d x,
                       ///< __m128d vector of x-coordinates of the extrapolated
                       ///< points.
                       const __m128d x1,
                       ///< __m128d vector of x-coordinates of the 1st points.
                       const __m128d x2,
                       ///< __m128d vector of x-coordinates of the 2nd points.
                       const __m128d y1,
                       ///< __m128d vector of y-coordinates of the 1st points.
                       const __m128d y2)
                ///< __m128d vector of y-coordinates of the 2nd points.
{
  __m128d d;
  d = _mm_sub_pd (x, x1);
  return _mm_fmadd_pd (d,
                       _mm_div_pd (_mm_sub_pd
                                   (y2, y1), _mm_sub_pd (x2, x1)), y1);
}

/**
 * Function to perform an interpolation between 2 __m128d vectors of 2D points.
 *
 * \return __m128d vector of y-coordinates of the interpolated points.
 */
static inline __m128d
jbm_2xf64_interpolate (const __m128d x,
                       ///< __m128d vector of x-coordinates of the interpolated
                       ///< points.
                       const __m128d x1,
                       ///< __m128d vector of x-coordinates of the 1st points.
                       const __m128d x2,
                       ///< __m128d vector of x-coordinates of the 2nd points.
                       const __m128d y1,
                       ///< __m128d vector of y-coordinates of the 1st points.
                       const __m128d y2)
                ///< __m128d vector of y-coordinates of the 2nd points.
{
  __m128d k;
  k = jbm_2xf64_extrapolate (x, x1, x2, y1, y2);
  k = _mm_blendv_pd (y1, k, _mm_cmpgt_pd (x, x1));
  return _mm_blendv_pd (y2, k, _mm_cmplt_pd (x, x2));
}

/**
 * Function to calculate the length of a __m128d vector of 2D segments.
 *
 * \return __m128d vector of segment lengths.
 */
static inline __m128d
jbm_2xf64_v2_length (const __m128d x1,
///< __m128d vector of x-coordinates of the 1st points defining the segment.
                     const __m128d y1,
///< __m128d vector of y-coordinates of the 1st points defining the segment.
                     const __m128d x2,
///< __m128d vector of x-coordinates of the 2nd points defining the segment.
                     const __m128d y2)
///< __m128d vector of y-coordinates of the 2nd points defining the segment.
{
  return jbm_2xf64_hypot (_mm_sub_pd (x2, x1), _mm_sub_pd (y2, y1));
}

/**
 * Function to calculate the length of a __m128d vector of 3D segments.
 *
 * \return __m128d vector of segment lengths.
 */
static inline __m128d
jbm_2xf64_v3_length (const __m128d x1,
///< __m128d vector of x-coordinates of the 1st points defining the segments.
                     const __m128d y1,
///< __m128d vector of y-coordinates of the 1st points defining the segments.
                     const __m128d z1,
///< __m128d vector of z-coordinates of the 1st points defining the segments.
                     const __m128d x2,
///< __m128d vector of x-coordinates of the 2nd points defining the segments.
                     const __m128d y2,
///< __m128d vector of y-coordinates of the 2nd points defining the segments.
                     const __m128d z2)
///< __m128d vector of z-coordinates of the 2nd points defining the segments.
{
  __m128d dx, dy, dz;
  dx = jbm_2xf64_sqr (_mm_sub_pd (x2, x1));
  dy = _mm_sub_pd (y2, y1);
  dy = _mm_fmadd_pd (dy, dy, dx);
  dz = _mm_sub_pd (z2, z1);
  return _mm_sqrt_pd (_mm_fmadd_pd (dz, dz, dy));
}

/**
 * Function to calculate the solution of a __m128d vector of reduced quadratic
 * equations in an interval \f$\left[x_1,x_2\right]\f$ in the form
 * \f$x^2+a\,x+b=0\f$.
 *
 * \return __m128d vector of solution values.
 */
static inline __m128d
jbm_solve_quadratic_reduced_2xf64 (const __m128d a,
///< __m128d vector of 1st order coefficient of the equations.
                                   const __m128d b,
///< __m128d vector of 0th order coefficient of the equations.
                                   const __m128d x1,
///< __m128d vector of left limits of the solution intervals.
                                   const __m128d x2)
///< __m128d vector of right limits of the solution intervals.
{
  __m128d ka, kb, k1, k2;
  k1 = _mm_set1_pd (-0.5);
  ka = _mm_mul_pd (a, k1);
  kb = _mm_sqrt_pd (_mm_sub_pd (jbm_2xf64_sqr (ka), b));
  k1 = _mm_add_pd (ka, kb);
  k2 = _mm_sub_pd (ka, kb);
  k1 = _mm_blendv_pd (k1, k2, _mm_cmplt_pd (k1, x1));
  return _mm_blendv_pd (k1, k2, _mm_cmpgt_pd (k1, x2));
}

/**
 * Function to calculate the solution of a __m128d vector of quadratic equations
 * in an interval \f$\left[x_1,x_2\right]\f$ in the form \f$a\,x^2+b\,x+c=0\f$.
 *
 * \return __m128d vector of solution values.
 */
static inline __m128d
jbm_2xf64_solve_quadratic (const __m128d a,
///< __m128d vector of 2nd order coefficient of the equations.
                           const __m128d b,
///< __m128d vector of 1st order coefficient of the equations.
                           const __m128d c,
///< __m128d vector of 0th order coefficient of the equations.
                           const __m128d x1,
///< __m128d vector of left limits of the solution intervals.
                           const __m128d x2)
///< __m128d vector of right limits of the solution intervals.
{
  __m128d k1, k2;
  k1 =
    jbm_solve_quadratic_reduced_2xf64 (_mm_div_pd
                                       (b, a), _mm_div_pd (c, a), x1, x2);
  k2 = _mm_div_pd (jbm_2xf64_opposite (c), b);
  return _mm_blendv_pd (k1, k2, jbm_2xf64_small (a));
}

/**
 * Function to calculate the solution of a __m128d vector of reduced cubic
 * equations in an interval \f$\left[x_1,x_2\right]\f$ in the form
 * \f$x^3+a\,x^2+b\,x+c=0\f$.
 *
 * \return __m128d vector of solution values.
 */
static inline __m128d
jbm_2xf64_solve_cubic_reduced (const __m128d a,
///< __m128d vector of 2nd order coefficient of the equations.
                               const __m128d b,
///< __m128d vector of 1st order coefficient of the equations.
                               const __m128d c,
///< __m128d vector of 0th order coefficient of the equations.
                               const __m128d x1,
///< __m128d vector of left limits of the solution intervals.
                               const __m128d x2)
///< __m128d vector of right limits of the solution intervals.
{
  const __m128d c2p_3 = _mm_set1_pd (2. * M_PI / 3.);
  const __m128d c_3 = _mm_set1_pd (1. / 3.);
  __m128d a3, k0, k1, k2, l0, l1, l2, l3, l4, l5;
  a3 = _mm_mul_pd (a, c_3);
  k0 = _mm_mul_pd (a3, a3);
  k1 = _mm_fmsub_pd (b, c_3, k0);
  k0 =
    _mm_fmsub_pd (_mm_fmsub_pd (b, a3, c),
                  _mm_set1_pd (0.5), _mm_mul_pd (a3, k0));
  k2 = _mm_fmadd_pd (k0, k0, _mm_mul_pd (k1, _mm_mul_pd (k1, k1)));
  l1 = _mm_sqrt_pd (jbm_2xf64_opposite (k1));
  l0 =
    _mm_mul_pd (jbm_2xf64_acos
                (_mm_div_pd (k0, _mm_mul_pd (l1, _mm_mul_pd (l1, l1)))), c_3);
  l1 = _mm_add_pd (l1, l1);
  l2 = _mm_fmsub_pd (l1, jbm_2xf64_cos (l0), a3);
  l3 = _mm_fmsub_pd (l1, jbm_2xf64_cos (_mm_add_pd (l0, c2p_3)), a3);
  l3 =
    _mm_blendv_pd (l3, l2,
                   _mm_or_pd (_mm_cmp_pd
                              (l2, x1, _CMP_LT_OS),
                              _mm_cmp_pd (l2, x2, _CMP_GT_OS)));
  l4 = _mm_fmsub_pd (l1, jbm_2xf64_cos (_mm_sub_pd (l0, c2p_3)), a3);
  l4 =
    _mm_blendv_pd (l4, l3,
                   _mm_or_pd (_mm_cmp_pd
                              (l3, x1, _CMP_LT_OS),
                              _mm_cmp_pd (l3, x2, _CMP_GT_OS)));
  k1 = _mm_sqrt_pd (k2);
  l5 = jbm_2xf64_cbrt (_mm_add_pd (k0, k1));
  l5 = _mm_add_pd (l5, _mm_sub_pd (jbm_2xf64_cbrt (_mm_sub_pd (k0, k1)), a3));
  return _mm_blendv_pd (l5, l4, _mm_cmp_pd (k2, _mm_setzero_pd (), _CMP_LT_OS));
}

/**
 * Function to calculate the solution of a __m128d vector of cubic equations in
 * an interval \f$\left[x_1,x_2\right]\f$ in the form
 * \f$a\,x^3+b\,x^2+c\,x+d=0\f$.
 *
 * \return __m128d vector of solution values.
 */
static inline __m128d
jbm_2xf64_solve_cubic (const __m128d a,
///< __m128d vector of 3rd order coefficient of the equations.
                       const __m128d b,
///< __m128d vector of 2nd order coefficient of the equations.
                       const __m128d c,
///< __m128d vector of 1st order coefficient of the equations.
                       const __m128d d,
///< __m128d vector of 0th order coefficient of the equations.
                       const __m128d x1,
///< __m128d vector of left limits of the solution intervals.
                       const __m128d x2)
///< __m128d vector of right limits of the solution intervals.
{
  return
    _mm_blendv_pd (jbm_2xf64_solve_cubic_reduced
                   (_mm_div_pd (b, a),
                    _mm_div_pd (c, a), _mm_div_pd (d,
                                                   a),
                    x1, x2),
                   jbm_2xf64_solve_quadratic (b, c, d,
                                              x1, x2), jbm_2xf64_small (a));
}

/**
 * Function to calculate the total (1st order upwind) flux limiter:
 * \f$\psi\left(d_1,\,d_2\right)=0\f$ (__m128d).
 *
 * \return flux limiter function value.
 */
static inline __m128d
jbm_2xf64_flux_limiter_total (const __m128d d1 __attribute__((unused)),
                              ///< 1st flux limiter function parameter.
                              const __m128d d2 __attribute__((unused)))
  ///< 2nd flux limiter function parameter.
{
  return _mm_setzero_pd ();
}

/**
 * Function to calculate the null (2nd order upwind) flux limiter:
 * \f$\psi\left(d_1,\,d_2\right)=1\f$ (__m128d).
 *
 * \return flux limiter function value.
 */
static inline __m128d
jbm_2xf64_flux_limiter_null (const __m128d d1 __attribute__((unused)),
                             ///< 1st flux limiter function parameter.
                             const __m128d d2 __attribute__((unused)))
  ///< 2nd flux limiter function parameter.
{
  return _mm_set1_pd (1.);
}

/**
 * Function to calculate the centred (2nd order centred) flux limiter:
 * \f$\psi\left(d_1,\,d_2\right)=\frac{d_1}{d_2}\f$ (__m128d).
 *
 * \return flux limiter function value.
 */
static inline __m128d
jbm_2xf64_flux_limiter_centred (const __m128d d1,
                                ///< 1st flux limiter function parameter.
                                const __m128d d2)
                ///< 2nd flux limiter function parameter.
{
  return _mm_blendv_pd (_mm_div_pd (d1, d2),
                        _mm_setzero_pd (), jbm_2xf64_small (d2));
}

/**
 * Function to calculate the superbee flux limiter:
 * \f$\psi\left(d_1,\,d_2\right)=\max\left[0,\,
 * \min\left(1,\,\frac{2\,d_1}{d_2}\right),\,
 * \min\left(2,\,\frac{d_1}{d_2}\right)\right]\f$ (__m128d).
 *
 * \return flux limiter function value.
 */
static inline __m128d
jbm_2xf64_flux_limiter_superbee (const __m128d d1,
                                 ///< 1st flux limiter function parameter.
                                 const __m128d d2)
                ///< 2nd flux limiter function parameter.
{
  __m128d r;
  r = _mm_div_pd (d1, d2);
  r =
    _mm_max_pd (_mm_min_pd
                (jbm_2xf64_dbl (r), _mm_set1_pd (1.)),
                _mm_min_pd (r, _mm_set1_pd (2.)));
  return _mm_blendv_pd (_mm_setzero_pd (), r,
                        _mm_cmpgt_pd (_mm_mul_pd
                                      (d1, d2), _mm_set1_pd (DBL_EPSILON)));
}

/**
 * Function to calculate the minmod flux limiter:
 * \f$\psi\left(d_1,\,d_2\right)=\max\left[0,\,
 * \min\left(1,\,\frac{d_1}{d_2}\right)\right]\f$ (__m128d).
 *
 * \return flux limiter function value.
 */
static inline __m128d
jbm_2xf64_flux_limiter_minmod (const __m128d d1,
                               ///< 1st flux limiter function parameter.
                               const __m128d d2)
                ///< 2nd flux limiter function parameter.
{
  __m128d r;
  r = _mm_min_pd (_mm_div_pd (d1, d2), _mm_set1_pd (1.));
  return _mm_blendv_pd (_mm_setzero_pd (), r,
                        _mm_cmpgt_pd (_mm_mul_pd
                                      (d1, d2), _mm_set1_pd (DBL_EPSILON)));
}

/**
 * Function to calculate the van Leer flux limiter:
 * \f$\psi\left(d_1,\,d_2\right)=
 * \frac{\frac{d_1}{d_2}+\left|\frac{d_1}{d_2}\right|}
 * {1+\left|\frac{d_1}{d_2}\right|}\f$ (__m128d).
 *
 * \return flux limiter function value.
 */
static inline __m128d
jbm_2xf64_flux_limiter_VanLeer (const __m128d d1,
                                ///< 1st flux limiter function parameter.
                                const __m128d d2)
                ///< 2nd flux limiter function parameter.
{
  __m128d r, k;
  r = _mm_div_pd (d1, d2);
  k = jbm_2xf64_abs (r);
  r = _mm_div_pd (_mm_add_pd (r, k), _mm_add_pd (_mm_set1_pd (1.), k));
  return _mm_blendv_pd (_mm_setzero_pd (), r,
                        _mm_cmpgt_pd (_mm_mul_pd
                                      (d1, d2), _mm_set1_pd (DBL_EPSILON)));
}

/**
 * Function to calculate the van Albada flux limiter:
 * \f$\psi\left(d_1,\,d_2\right)=\frac{\frac{d_1}{d_2}+\frac{d_1^2}{d_2^2}}
 * {1+\frac{d_1^2}{d_2^2}}\f$ (__m128d).
 *
 * \return flux limiter function value.
 */
static inline __m128d
jbm_2xf64_flux_limiter_VanAlbada (const __m128d d1,
                                  ///< 1st flux limiter function parameter.
                                  const __m128d d2)
                ///< 2nd flux limiter function parameter.
{
  __m128d r, k;
  r = _mm_div_pd (d1, d2);
  k = jbm_2xf64_sqr (r);
  r = _mm_div_pd (_mm_add_pd (r, k), _mm_add_pd (_mm_set1_pd (1.), k));
  return _mm_blendv_pd (_mm_setzero_pd (), r,
                        _mm_cmpgt_pd (_mm_mul_pd
                                      (d1, d2), _mm_set1_pd (DBL_EPSILON)));
}

/**
 * Function to calculate the minsuper flux limiter:
 * \f$\psi\left(d_1,\,d_2\right)=\max\left[0,\,
 * \min\left(2,\,\frac{d_1}{d_2}\right)\right]\f$ (__m128d).
 *
 * \return flux limiter function value.
 */
static inline __m128d
jbm_2xf64_flux_limiter_minsuper (const __m128d d1,
                                 ///< 1st flux limiter function parameter.
                                 const __m128d d2)
                ///< 2nd flux limiter function parameter.
{
  __m128d r;
  r = _mm_min_pd (_mm_div_pd (d1, d2), _mm_set1_pd (2.));
  return _mm_blendv_pd (_mm_setzero_pd (), r,
                        _mm_cmpgt_pd (_mm_mul_pd
                                      (d1, d2), _mm_set1_pd (DBL_EPSILON)));
}

/**
 * Function to calculate the supermin flux limiter:
 * \f$\psi\left(d_1,\,d_2\right)=\max\left[0,\,
 * \min\left(1,\,\frac{2\,d_1}{d_2}\right)\right]\f$ (__m128d).
 *
 * \return flux limiter function value.
 */
static inline __m128d
jbm_2xf64_flux_limiter_supermin (const __m128d d1,
                                 ///< 1st flux limiter function parameter.
                                 const __m128d d2)
                ///< 2nd flux limiter function parameter.
{
  __m128d r;
  r = _mm_div_pd (d1, d2);
  r = _mm_min_pd (jbm_2xf64_dbl (r), _mm_set1_pd (1.));
  return _mm_blendv_pd (_mm_setzero_pd (), r,
                        _mm_cmpgt_pd (_mm_mul_pd
                                      (d1, d2), _mm_set1_pd (DBL_EPSILON)));
}

/**
 * Function to calculate the monotonized central flux limiter:
 * \f$\psi\left(d_1,\,d_2\right)=\max\left[0,\,
 * \min\left(2,\,\frac{1+\frac{d_1}{d_2}}{2},\,\frac{2\,d_1}{d_2}\right)
 * \right]\f$ (__m128d).
 *
 * \return flux limiter function value.
 */
static inline __m128d
jbm_2xf64_flux_limiter_monotonized_central (const __m128d d1,
///< 1st flux limiter function parameter.
                                            const __m128d d2)
///< 2nd flux limiter function parameter.
{
  __m128d r, rm;
  r = _mm_div_pd (d1, d2);
  rm = _mm_mul_pd (_mm_set1_pd (0.5), _mm_add_pd (r, _mm_set1_pd (1.)));
  rm = _mm_min_pd (_mm_min_pd (_mm_set1_pd (2.), rm), jbm_2xf64_dbl (r));
  return _mm_blendv_pd (_mm_setzero_pd (), rm,
                        _mm_cmpgt_pd (_mm_mul_pd
                                      (d1, d2), _mm_set1_pd (DBL_EPSILON)));
}

/**
 * Function to calculate the mean flux limiter:
 * \f$\psi\left(d_1,\,d_2\right)=
 * \max\left(0,\,\frac{1+\frac{d_1}{d_2}}{2}\right)\f$ (__m128d).
 *
 * \return flux limiter function value.
 */
static inline __m128d
jbm_2xf64_flux_limiter_mean (const __m128d d1,
                             ///< 1st flux limiter function parameter.
                             const __m128d d2)
                ///< 2nd flux limiter function parameter.
{
  __m128d r;
  r = _mm_mul_pd (_mm_set1_pd (0.5),
                  _mm_add_pd (_mm_set1_pd (1.), _mm_div_pd (d1, d2)));
  return _mm_blendv_pd (_mm_setzero_pd (), r,
                        _mm_cmpgt_pd (_mm_mul_pd
                                      (d1, d2), _mm_set1_pd (DBL_EPSILON)));
}

/**
 * Function to do a flux limiter function (__m128d).
 *
 * \return flux limiter function value.
 */
static inline __m128d
jbm_2xf64_flux_limiter (const __m128d d1,
                        ///< 1st flux limiter function parameter.
                        const __m128d d2,
                        ///< 2nd flux limiter function parameter.
                        unsigned int type)
                ///< type of flux limiter function.
{
  switch (type)
    {
    case JBM_FLUX_LIMITER_TYPE_TOTAL:
      return jbm_2xf64_flux_limiter_total (d1, d2);
    case JBM_FLUX_LIMITER_TYPE_NULL:
      return jbm_2xf64_flux_limiter_null (d1, d2);
    case JBM_FLUX_LIMITER_TYPE_CENTRED:
      return jbm_2xf64_flux_limiter_centred (d1, d2);
    case JBM_FLUX_LIMITER_TYPE_SUPERBEE:
      return jbm_2xf64_flux_limiter_superbee (d1, d2);
    case JBM_FLUX_LIMITER_TYPE_MINMOD:
      return jbm_2xf64_flux_limiter_minmod (d1, d2);
    case JBM_FLUX_LIMITER_TYPE_VAN_LEER:
      return jbm_2xf64_flux_limiter_VanLeer (d1, d2);
    case JBM_FLUX_LIMITER_TYPE_VAN_ALBADA:
      return jbm_2xf64_flux_limiter_VanAlbada (d1, d2);
    case JBM_FLUX_LIMITER_TYPE_MINSUPER:
      return jbm_2xf64_flux_limiter_minsuper (d1, d2);
    case JBM_FLUX_LIMITER_TYPE_SUPERMIN:
      return jbm_2xf64_flux_limiter_supermin (d1, d2);
    case JBM_FLUX_LIMITER_TYPE_MONOTONIZED_CENTRAL:
      return jbm_2xf64_flux_limiter_monotonized_central (d1, d2);
    }
  return jbm_2xf64_flux_limiter_mean (d1, d2);
}

/**
 * Function to approximate an integral of a function with the Gauss method
 * defined in an interval (__m128d).
 *
 * \return __m128d vector of integral values.
 */
static inline __m128d
jbm_2xf64_integral (__m128d (*f) (__m128d),
                    ///< pointer to the function to integrate.
                    const __m128d x1,   ///< left limit of the interval.
                    const __m128d x2)   ///< right limit of the interval.
{
  __m128d k, x, dx, h;
#if JBM_INTEGRAL_GAUSS_N > 1
  __m128d k2, f1, f2;
#endif
  unsigned int i;
  h = _mm_set1_pd (0.5);
  dx = _mm_mul_pd (h, _mm_sub_pd (x2, x1));
  x = _mm_mul_pd (h, _mm_add_pd (x2, x1));
  k = _mm_set1_pd (JBM_INTEGRAL_GAUSS_A_F64[0]);
  k = _mm_mul_pd (k, f (x));
#if JBM_INTEGRAL_GAUSS_N > 1
  for (i = JBM_INTEGRAL_GAUSS_N; --i > 0;)
    {
      k2 = _mm_mul_pd (_mm_set1_pd (JBM_INTEGRAL_GAUSS_B_F64[i]), dx);
      f1 = f (_mm_sub_pd (x, k2));
      f2 = f (_mm_add_pd (x, k2));
      k =
        _mm_fmadd_pd (_mm_set1_pd
                      (JBM_INTEGRAL_GAUSS_A_F64[i]), _mm_add_pd (f1, f2), k);
    }
#endif
  return _mm_mul_pd (k, dx);
}

#ifndef __AVX__

///> macro to automatize sets on one array.
#define JBM_ARRAY_SET(xr, xd, n, type, load128, store128) \
  unsigned int i, j; \
  for (i = 0, j = n >> (2 + 8 / sizeof (type)); j > 0; --j) \
    { \
      store128 (xr + i, load128 (xd + i)); \
      i += 16 / sizeof (type); \
      store128 (xr + i, load128 (xd + i)); \
      i += 16 / sizeof (type); \
      store128 (xr + i, load128 (xd + i)); \
      i += 16 / sizeof (type); \
      store128 (xr + i, load128 (xd + i)); \
      i += 16 / sizeof (type); \
    } \
  if ((n - i) >> (1 + 8 / sizeof (type))) \
    { \
      store128 (xr + i, load128 (xd + i)); \
      i += 16 / sizeof (type); \
      store128 (xr + i, load128 (xd + i)); \
      i += 16 / sizeof (type); \
    } \
  if ((n - i) >> (8 / sizeof (type))) \
    { \
      store128 (xr + i, load128 (xd + i)); \
      i += 16 / sizeof (type); \
    } \
  for (; i < n; ++i) \
    xr[i] = xd[i];

///> macro to automatize sets on one array and one number.
#define JBM_ARRAY_SET1(xr, xd, n, type, set128, store128) \
  unsigned int i, j; \
  for (i = 0, j = n >> (2 + 8 / sizeof (type)); j > 0; --j) \
    { \
      store128 (xr + i, set128 (xd)); \
      i += 16 / sizeof (type); \
      store128 (xr + i, set128 (xd)); \
      i += 16 / sizeof (type); \
      store128 (xr + i, set128 (xd)); \
      i += 16 / sizeof (type); \
      store128 (xr + i, set128 (xd)); \
      i += 16 / sizeof (type); \
    } \
  if ((n - i) >> (1 + 8 / sizeof (type))) \
    { \
      store128 (xr + i, set128 (xd)); \
      i += 16 / sizeof (type); \
      store128 (xr + i, set128 (xd)); \
      i += 16 / sizeof (type); \
    } \
  if ((n - i) >> (8 / sizeof (type))) \
    { \
      store128 (xr + i, set128 (xd)); \
      i += 16 / sizeof (type); \
    } \
  for (; i < n; ++i) \
    xr[i] = xd;

///> macro to automatize operations on one array.
#define JBM_ARRAY_OP(xr, xd, n, type, load128, store128, op128, op) \
  unsigned int i, j; \
  for (i = 0, j = n >> (2 + 8 / sizeof (type)); j > 0; --j) \
    { \
      store128 (xr + i, op128 (load128 (xd + i))); \
      i += 16 / sizeof (type); \
      store128 (xr + i, op128 (load128 (xd + i))); \
      i += 16 / sizeof (type); \
      store128 (xr + i, op128 (load128 (xd + i))); \
      i += 16 / sizeof (type); \
      store128 (xr + i, op128 (load128 (xd + i))); \
      i += 16 / sizeof (type); \
    } \
  if ((n - i) >> (1 + 8 / sizeof (type))) \
    { \
      store128 (xr + i, op128 (load128 (xd + i))); \
      i += 16 / sizeof (type); \
      store128 (xr + i, op128 (load128 (xd + i))); \
      i += 16 / sizeof (type); \
    } \
  if ((n - i) >> (8 / sizeof (type))) \
    { \
      store128 (xr + i, op128 (load128 (xd + i))); \
      i += 16 / sizeof (type); \
    } \
  for (; i < n; ++i) \
    xr[i] = op (xd[i]);

///> macro to automatize operations on one array and one number.
#define JBM_ARRAY_OP1(xr, x1, x2, n, type128, type, load128, store128, set128, \
                      op128, op) \
  const type128 x128 = set128 (x2); \
  unsigned int i, j; \
  for (i = 0, j = n >> (2 + 8 / sizeof (type)); j > 0; --j) \
    { \
      store128 (xr + i, op128 (load128 (x1 + i), x128)); \
      i += 16 / sizeof (type); \
      store128 (xr + i, op128 (load128 (x1 + i), x128)); \
      i += 16 / sizeof (type); \
      store128 (xr + i, op128 (load128 (x1 + i), x128)); \
      i += 16 / sizeof (type); \
      store128 (xr + i, op128 (load128 (x1 + i), x128)); \
      i += 16 / sizeof (type); \
    } \
  if ((n - i) >> (1 + 8 / sizeof (type))) \
    { \
      store128 (xr + i, op128 (load128 (x1 + i), x128)); \
      i += 16 / sizeof (type); \
      store128 (xr + i, op128 (load128 (x1 + i), x128)); \
      i += 16 / sizeof (type); \
    } \
  if ((n - i) >> (8 / sizeof (type))) \
    { \
      store128 (xr + i, op128 (load128 (x1 + i), x128)); \
      i += 16 / sizeof (type); \
    } \
  for (; i < n; ++i) \
    xr[i] = op (x1[i], x2);

///> macro to automatize operations on two arrays.
#define JBM_ARRAY_OP2(xr, x1, x2, n, type, load128, store128, op128, op) \
  unsigned int i, j; \
  for (i = 0, j = n >> (2 + 8 / sizeof (type)); j > 0; --j) \
    { \
      store128 (xr + i, op128 (load128 (x1 + i), load128 (x2 + i))); \
      i += 16 / sizeof (type); \
      store128 (xr + i, op128 (load128 (x1 + i), load128 (x2 + i))); \
      i += 16 / sizeof (type); \
      store128 (xr + i, op128 (load128 (x1 + i), load128 (x2 + i))); \
      i += 16 / sizeof (type); \
      store128 (xr + i, op128 (load128 (x1 + i), load128 (x2 + i))); \
      i += 16 / sizeof (type); \
    } \
  if ((n - i) >> (1 + 8 / sizeof (type))) \
    { \
      store128 (xr + i, op128 (load128 (x1 + i), load128 (x2 + i))); \
      i += 16 / sizeof (type); \
      store128 (xr + i, op128 (load128 (x1 + i), load128 (x2 + i))); \
      i += 16 / sizeof (type); \
    } \
  if ((n - i) >> (8 / sizeof (type))) \
    { \
      store128 (xr + i, op128 (load128 (x1 + i), load128 (x2 + i))); \
      i += 16 / sizeof (type); \
    } \
  for (; i < n; ++i) \
    xr[i] = op (x1[i], x2[i]);

///> macro to automatize operations on two arrays and one number.
#define JBM_ARRAY_OP21(xr, x1, x2, x3, n, type128, type, load128, store128, \
                      set128, op128, op) \
  const type128 x128 = set128 (x2); \
  unsigned int i, j; \
  for (i = 0, j = n >> (2 + 8 / sizeof (type)); j > 0; --j) \
    { \
      store128 (xr + i, op128 (load128 (x3 + i), load128 (x1 + i), x128)); \
      i += 16 / sizeof (type); \
      store128 (xr + i, op128 (load128 (x3 + i), load128 (x1 + i), x128)); \
      i += 16 / sizeof (type); \
      store128 (xr + i, op128 (load128 (x3 + i), load128 (x1 + i), x128)); \
      i += 16 / sizeof (type); \
      store128 (xr + i, op128 (load128 (x3 + i), load128 (x1 + i), x128)); \
      i += 16 / sizeof (type); \
    } \
  if ((n - i) >> (1 + 8 / sizeof (type))) \
    { \
      store128 (xr + i, op128 (load128 (x3 + i), load128 (x1 + i), x128)); \
      i += 16 / sizeof (type); \
      store128 (xr + i, op128 (load128 (x3 + i), load128 (x1 + i), x128)); \
      i += 16 / sizeof (type); \
    } \
  if ((n - i) >> (8 / sizeof (type))) \
    { \
      store128 (xr + i, op128 (load128 (x3 + i), load128 (x1 + i), x128)); \
      i += 16 / sizeof (type); \
    } \
  for (; i < n; ++i) \
    xr[i] = op (x1[i], x2, x3[i]);

///> macro to automatize operations on three arrays.
#define JBM_ARRAY_OP3(xr, x1, x2, x3, n, type, load128, store128, op128, op) \
  unsigned int i, j; \
  for (i = 0, j = n >> (2 + 8 / sizeof (type)); j > 0; --j) \
    { \
      store128 (xr + i, op128 (load128 (x3 + i), load128 (x1 + i), \
                               load128 (x2 + i))); \
      i += 16 / sizeof (type); \
      store128 (xr + i, op128 (load128 (x3 + i), load128 (x1 + i), \
                               load128 (x2 + i))); \
      i += 16 / sizeof (type); \
      store128 (xr + i, op128 (load128 (x3 + i), load128 (x1 + i), \
                               load128 (x2 + i))); \
      i += 16 / sizeof (type); \
      store128 (xr + i, op128 (load128 (x3 + i), load128 (x1 + i), \
                               load128 (x2 + i))); \
      i += 16 / sizeof (type); \
    } \
  if ((n - i) >> (1 + 8 / sizeof (type))) \
    { \
      store128 (xr + i, op128 (load128 (x3 + i), load128 (x1 + i), \
                               load128 (x2 + i))); \
      i += 16 / sizeof (type); \
      store128 (xr + i, op128 (load128 (x3 + i), load128 (x1 + i), \
                               load128 (x2 + i))); \
      i += 16 / sizeof (type); \
    } \
  if ((n - i) >> (8 / sizeof (type))) \
    { \
      store128 (xr + i, op128 (load128 (x3 + i), load128 (x1 + i), \
                               load128 (x2 + i))); \
      i += 16 / sizeof (type); \
    } \
  for (; i < n; ++i) \
    xr[i] = op (x3[i], x1[i], x2[i]);

///> macro to automatize reduction operations on arrays.
#define JBM_ARRAY_REDUCE_OP(x, n, type128, type, load128, op128, op, \
                            reduce128, initial_value) \
  type128 a128, b128, c128, d128; \
  type a = initial_value; \
  unsigned int i, j; \
  i = 0; \
  j = n >> (2 + 8 / sizeof (type)); \
  if (j) \
    { \
      a128 = load128 (x + i); \
      i += 16 / sizeof (type); \
      b128 = load128 (x + i); \
      i += 16 / sizeof (type); \
      c128 = load128 (x + i); \
      i += 16 / sizeof (type); \
      d128 = load128 (x + i); \
      i += 16 / sizeof (type); \
      while (--j) \
        { \
          a128 = op128 (a128, load128 (x + i)); \
          i += 16 / sizeof (type); \
          b128 = op128 (b128, load128 (x + i)); \
          i += 16 / sizeof (type); \
          c128 = op128 (c128, load128 (x + i)); \
          i += 16 / sizeof (type); \
          d128 = op128 (d128, load128 (x + i)); \
          i += 16 / sizeof (type); \
        } \
      a128 = op128 (a128, b128); \
      c128 = op128 (c128, d128); \
      a = op (a, reduce128 (op128 (a128, c128))); \
    } \
  j = (n - i) >> (8 / sizeof (type)); \
  if (j) \
    { \
      a128 = load128 (x + i); \
      i += 16 / sizeof (type); \
      while (--j) \
        { \
          a128 = op128 (a128, load128 (x + i)); \
          i += 16 / sizeof (type); \
        } \
      a = op (a, reduce128 (a128)); \
    } \
  while (i < n) \
    a = op (a, x[i++]); \
  return a;

///> macro to automatize dot products on arrays.
#define JBM_ARRAY_DOT(x1, x2, n, type128, type, load128, mul128, add128, \
                      ma128, reduce128) \
  type128 a128, b128, c128, d128; \
  type a = (type) 0.; \
  unsigned int i, j; \
  i = 0; \
  j = n >> (2 + 8 / sizeof (type)); \
  if (j) \
    { \
      a128 = mul128 (load128 (x1 + i), load128 (x2 + i)); \
      i += 16 / sizeof (type); \
      b128 = mul128 (load128 (x1 + i), load128 (x2 + i)); \
      i += 16 / sizeof (type); \
      c128 = mul128 (load128 (x1 + i), load128 (x2 + i)); \
      i += 16 / sizeof (type); \
      d128 = mul128 (load128 (x1 + i), load128 (x2 + i)); \
      i += 16 / sizeof (type); \
      while (--j) \
        { \
          a128 = ma128 (load128 (x1 + i), load128 (x2 + i), a128); \
          i += 16 / sizeof (type); \
          b128 = ma128 (load128 (x1 + i), load128 (x2 + i), b128); \
          i += 16 / sizeof (type); \
          c128 = ma128 (load128 (x1 + i), load128 (x2 + i), c128); \
          i += 16 / sizeof (type); \
          d128 = ma128 (load128 (x1 + i), load128 (x2 + i), d128); \
          i += 16 / sizeof (type); \
        } \
      a128 = add128 (a128, b128); \
      c128 = add128 (c128, d128); \
      a += reduce128 (add128 (a128, c128)); \
    } \
  j = (n - i) >> (8 / sizeof (type)); \
  if (j) \
    { \
      a128 = mul128 (load128 (x1 + i), load128 (x2 + i)); \
      i += 16 / sizeof (type); \
      while (--j) \
        { \
          a128 = ma128 (load128 (x1 + i), load128 (x2 + i), a128); \
          i += 16 / sizeof (type); \
        } \
      a += reduce128 (a128); \
    } \
  for (; i < n; ++i) \
    a += JBM_MUL (x1[i], x2[i]); \
  return a;

///> macro to automatize maxmin operations on arrays.
#define JBM_ARRAY_MAXMIN(x, n, type128, type, load128, max128, max, min128, \
                         min, redmax128, redmin128, mx, mn) \
  type128 x128, mxa128, mxb128, mna128, mnb128; \
  type mx = -INFINITY, mn = INFINITY; \
  unsigned int i, j; \
  i = 0; \
  j = n >> (2 + 8 / sizeof (type)); \
  if (j) \
    { \
      mxa128 = mna128 = load128 (x + i); \
      i += 16 / sizeof (type); \
      mxb128 = mnb128 = load128 (x + i); \
      i += 16 / sizeof (type); \
      while (--j) \
        { \
          x128 = load128 (x + i); \
          mxa128 = max128 (mxa128, x128); \
          mna128 = min128 (mna128, x128); \
          i += 16 / sizeof (type); \
          x128 = load128 (x + i); \
          mxb128 = max128 (mxb128, x128); \
          mnb128 = min128 (mnb128, x128); \
          i += 16 / sizeof (type); \
        } \
      mx = max (mx, redmax128 (max128 (mxa128, mxb128))); \
      mn = min (mn, redmin128 (min128 (mna128, mnb128))); \
    } \
  j = (n - i) >> (8 / sizeof (type)); \
  if (j) \
    { \
      mxa128 = mna128 = load128 (x + i); \
      i += 16 / sizeof (type); \
      while (--j) \
        { \
          x128 = load128 (x + i); \
          mxa128 = max128 (mxa128, x128); \
          mna128 = min128 (mna128, x128); \
          i += 16 / sizeof (type); \
        } \
      mx = max (mx, redmax128 (mxa128)); \
      mn = min (mn, redmin128 (mna128)); \
    } \
  for (; i < n; ++i) \
    mx = max (mx, x[i]), mn = min (mn, x[i]); \

/**
 * Function to set a float array with another float array.
 */
static inline void
jbm_array_f32_set (float *xr,   ///< result float array.
                   const float *xd,     ///< data float array.
                   const unsigned int n)        ///< number of array elements.
{
  JBM_ARRAY_SET (xr, xd, n, float, _mm_loadu_ps, _mm_storeu_ps);
}

/**
 * Function to calculate the root square of a float array.
 */
static inline void
jbm_array_f32_sqrt (float *xr,  ///< result float array.
                    const float *xd,    ///< data float array.
                    const unsigned int n)       ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, float, _mm_loadu_ps,
                _mm_storeu_ps, _mm_sqrt_ps, sqrtf);
}

/**
 * Function to calculate the square of a float array.
 */
static inline void
jbm_array_f32_opposite (float *xr,      ///< result float array.
                        const float *xd,        ///< data float array.
                        const unsigned int n)   ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, float, _mm_loadu_ps,
                _mm_storeu_ps, jbm_4xf32_opposite, jbm_f32_opposite);
}

/**
 * Function to calculate the square of a float array.
 */
static inline void
jbm_array_f32_reciprocal (float *xr,    ///< result float array.
                          const float *xd,      ///< data float array.
                          const unsigned int n) ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, float, _mm_loadu_ps,
                _mm_storeu_ps, jbm_4xf32_reciprocal, jbm_f32_reciprocal);
}

/**
 * Function to calculate the double of a float array.
 */
static inline void
jbm_array_f32_dbl (float *xr,   ///< result float array.
                   const float *xd,     ///< data float array.
                   const unsigned int n)        ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, float, _mm_loadu_ps,
                _mm_storeu_ps, jbm_4xf32_dbl, jbm_f32_dbl);
}

/**
 * Function to calculate the square of a float array.
 */
static inline void
jbm_array_f32_sqr (float *xr,   ///< result float array.
                   const float *xd,     ///< data float array.
                   const unsigned int n)        ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, float, _mm_loadu_ps,
                _mm_storeu_ps, jbm_4xf32_sqr, jbm_f32_sqr);
}

/**
 * Function to calculate the abs function of a float array.
 */
static inline void
jbm_array_f32_abs (float *xr,   ///< result float array.
                   const float *xd,     ///< data float array.
                   const unsigned int n)        ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, float, _mm_loadu_ps,
                _mm_storeu_ps, jbm_4xf32_abs, jbm_f32_abs);
}

/**
 * Function to calculate the cbrt function of a float array.
 */
static inline void
jbm_array_f32_cbrt (float *xr,  ///< result float array.
                    const float *xd,    ///< data float array.
                    const unsigned int n)       ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, float, _mm_loadu_ps,
                _mm_storeu_ps, jbm_4xf32_cbrt, jbm_f32_cbrt);
}

/**
 * Function to calculate the exp2 function a float array.
 */
static inline void
jbm_array_f32_exp2 (float *xr,  ///< result float array.
                    const float *xd,    ///< data float array.
                    const unsigned int n)       ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, float, _mm_loadu_ps,
                _mm_storeu_ps, jbm_4xf32_exp2, jbm_f32_exp2);
}

/**
 * Function to calculate the exp function a float array.
 */
static inline void
jbm_array_f32_exp (float *xr,   ///< result float array.
                   const float *xd,     ///< data float array.
                   const unsigned int n)        ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, float, _mm_loadu_ps,
                _mm_storeu_ps, jbm_4xf32_exp, jbm_f32_exp);
}

/**
 * Function to calculate the exp10 function a float array.
 */
static inline void
jbm_array_f32_exp10 (float *xr, ///< result float array.
                     const float *xd,   ///< data float array.
                     const unsigned int n)      ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, float, _mm_loadu_ps,
                _mm_storeu_ps, jbm_4xf32_exp10, jbm_f32_exp10);
}

/**
 * Function to calculate the expm1 function a float array.
 */
static inline void
jbm_array_f32_expm1 (float *xr, ///< result float array.
                     const float *xd,   ///< data float array.
                     const unsigned int n)      ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, float, _mm_loadu_ps,
                _mm_storeu_ps, jbm_4xf32_expm1, jbm_f32_expm1);
}

/**
 * Function to calculate the log2 function a float array.
 */
static inline void
jbm_array_f32_log2 (float *xr,  ///< result float array.
                    const float *xd,    ///< data float array.
                    const unsigned int n)       ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, float, _mm_loadu_ps,
                _mm_storeu_ps, jbm_4xf32_log2, jbm_f32_log2);
}

/**
 * Function to calculate the log function a float array.
 */
static inline void
jbm_array_f32_log (float *xr,   ///< result float array.
                   const float *xd,     ///< data float array.
                   const unsigned int n)        ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, float, _mm_loadu_ps,
                _mm_storeu_ps, jbm_4xf32_log, jbm_f32_log);
}

/**
 * Function to calculate the log10 function a float array.
 */
static inline void
jbm_array_f32_log10 (float *xr, ///< result float array.
                     const float *xd,   ///< data float array.
                     const unsigned int n)      ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, float, _mm_loadu_ps,
                _mm_storeu_ps, jbm_4xf32_log10, jbm_f32_log10);
}

/**
 * Function to calculate the sin function a float array.
 */
static inline void
jbm_array_f32_sin (float *xr,   ///< result float array.
                   const float *xd,     ///< data float array.
                   const unsigned int n)        ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, float, _mm_loadu_ps,
                _mm_storeu_ps, jbm_4xf32_sin, jbm_f32_sin);
}

/**
 * Function to calculate the cos function a float array.
 */
static inline void
jbm_array_f32_cos (float *xr,   ///< result float array.
                   const float *xd,     ///< data float array.
                   const unsigned int n)        ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, float, _mm_loadu_ps,
                _mm_storeu_ps, jbm_4xf32_cos, jbm_f32_cos);
}

/**
 * Function to calculate the tan function a float array.
 */
static inline void
jbm_array_f32_tan (float *xr,   ///< result float array.
                   const float *xd,     ///< data float array.
                   const unsigned int n)        ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, float, _mm_loadu_ps,
                _mm_storeu_ps, jbm_4xf32_tan, jbm_f32_tan);
}

/**
 * Function to calculate the asin function a float array.
 */
static inline void
jbm_array_f32_asin (float *xr,  ///< result float array.
                    const float *xd,    ///< data float array.
                    const unsigned int n)       ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, float, _mm_loadu_ps,
                _mm_storeu_ps, jbm_4xf32_asin, jbm_f32_asin);
}

/**
 * Function to calculate the acos function a float array.
 */
static inline void
jbm_array_f32_acos (float *xr,  ///< result float array.
                    const float *xd,    ///< data float array.
                    const unsigned int n)       ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, float, _mm_loadu_ps,
                _mm_storeu_ps, jbm_4xf32_acos, jbm_f32_acos);
}

/**
 * Function to calculate the atan function a float array.
 */
static inline void
jbm_array_f32_atan (float *xr,  ///< result float array.
                    const float *xd,    ///< data float array.
                    const unsigned int n)       ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, float, _mm_loadu_ps,
                _mm_storeu_ps, jbm_4xf32_atan, jbm_f32_atan);
}

/**
 * Function to calculate the sinh function a float array.
 */
static inline void
jbm_array_f32_sinh (float *xr,  ///< result float array.
                    const float *xd,    ///< data float array.
                    const unsigned int n)       ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, float, _mm_loadu_ps,
                _mm_storeu_ps, jbm_4xf32_sinh, jbm_f32_sinh);
}

/**
 * Function to calculate the cosh function a float array.
 */
static inline void
jbm_array_f32_cosh (float *xr,  ///< result float array.
                    const float *xd,    ///< data float array.
                    const unsigned int n)       ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, float, _mm_loadu_ps,
                _mm_storeu_ps, jbm_4xf32_cosh, jbm_f32_cosh);
}

/**
 * Function to calculate the tanh function a float array.
 */
static inline void
jbm_array_f32_tanh (float *xr,  ///< result float array.
                    const float *xd,    ///< data float array.
                    const unsigned int n)       ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, float, _mm_loadu_ps,
                _mm_storeu_ps, jbm_4xf32_tanh, jbm_f32_tanh);
}

/**
 * Function to calculate the asinh function a float array.
 */
static inline void
jbm_array_f32_asinh (float *xr, ///< result float array.
                     const float *xd,   ///< data float array.
                     const unsigned int n)      ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, float, _mm_loadu_ps,
                _mm_storeu_ps, jbm_4xf32_asinh, jbm_f32_asinh);
}

/**
 * Function to calculate the acosh function a float array.
 */
static inline void
jbm_array_f32_acosh (float *xr, ///< result float array.
                     const float *xd,   ///< data float array.
                     const unsigned int n)      ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, float, _mm_loadu_ps,
                _mm_storeu_ps, jbm_4xf32_acosh, jbm_f32_acosh);
}

/**
 * Function to calculate the atanh function a float array.
 */
static inline void
jbm_array_f32_atanh (float *xr, ///< result float array.
                     const float *xd,   ///< data float array.
                     const unsigned int n)      ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, float, _mm_loadu_ps,
                _mm_storeu_ps, jbm_4xf32_atanh, jbm_f32_atanh);
}

/**
 * Function to calculate the erf function a float array.
 */
static inline void
jbm_array_f32_erf (float *xr,   ///< result float array.
                   const float *xd,     ///< data float array.
                   const unsigned int n)        ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, float, _mm_loadu_ps,
                _mm_storeu_ps, jbm_4xf32_erf, jbm_f32_erf);
}

/**
 * Function to calculate the erfc function a float array.
 */
static inline void
jbm_array_f32_erfc (float *xr,  ///< result float array.
                    const float *xd,    ///< data float array.
                    const unsigned int n)       ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, float, _mm_loadu_ps,
                _mm_storeu_ps, jbm_4xf32_erfc, jbm_f32_erfc);
}

/**
 * Function to calculate the summation of the elements of a float array.
 *
 * \return the summation value.
 */
static inline float
jbm_array_f32_sum (const float *x,      ///< float array.
                   const unsigned int n)        ///< number of array elements.
{
  JBM_ARRAY_REDUCE_OP (x, n, __m128, float,
                       _mm_loadu_ps, _mm_add_ps,
                       JBM_ADD, jbm_4xf32_reduce_add, 0.f);
}

/**
 * Function to find the highest element of a float array.
 *
 * \return the highest value.
 */
static inline float
jbm_array_f32_reduce_max (const float *x,       ///< float array.
                          const unsigned int n) ///< number of array elements.
{
  JBM_ARRAY_REDUCE_OP (x, n, __m128, float,
                       _mm_loadu_ps, _mm_max_ps,
                       fmaxf, jbm_4xf32_reduce_max, -INFINITY);
}

/**
 * Function to find the lowest element of a float array.
 *
 * \return the lowest value.
 */
static inline float
jbm_array_f32_reduce_min (const float *x,       ///< float array.
                          const unsigned int n) ///< number of array elements.
{
  JBM_ARRAY_REDUCE_OP (x, n, __m128, float,
                       _mm_loadu_ps, _mm_min_ps,
                       fminf, jbm_4xf32_reduce_min, INFINITY);
}

/**
 * Function to find the highest and the lowest elements of a float array.
 */
static inline void
jbm_array_f32_reduce_maxmin (const float *x,    ///< float array.
                             float *max,        ///< the highest value.
                             float *min,        ///< the lowest value.
                             const unsigned int n)
                ///< number of array elements.
{
  JBM_ARRAY_MAXMIN (x, n, __m128, float,
                    _mm_loadu_ps, _mm_max_ps, fmaxf,
                    _mm_min_ps, fmin,
                    jbm_4xf32_reduce_max, jbm_4xf32_reduce_min, mx, mn);
  *max = mx, *min = mn;
}

/**
 * Function to set a float array with a number.
 */
static inline void
jbm_array_f32_set1 (float *xr,  ///< result float array.
                    const float xd,     ///< data float number.
                    const unsigned int n)       ///< number of array elements.
{
  JBM_ARRAY_SET1 (xr, xd, n, float, _mm_set1_ps, _mm_storeu_ps);
}

/**
 * Function to add 1 float array + 1 number.
 */
static inline void
jbm_array_f32_add1 (float *xr,  ///< result float array.
                    const float *x1,    ///< addend float array.
                    const float x2,     ///< addend float number.
                    const unsigned int n)       ///< number of array elements.
{
  JBM_ARRAY_OP1 (xr, x1, x2, n, __m128, float,
                 _mm_loadu_ps, _mm_storeu_ps, _mm_set1_ps, _mm_add_ps, JBM_ADD);
}

/**
 * Function to subtract 1 float array + 1 number.
 */
static inline void
jbm_array_f32_sub1 (float *xr,  ///< result float array.
                    const float *x1,    ///< minuend float array.
                    const float x2,     ///< subtrahend float number.
                    const unsigned int n)       ///< number of array elements.
{
  JBM_ARRAY_OP1 (xr, x1, x2, n, __m128, float,
                 _mm_loadu_ps, _mm_storeu_ps, _mm_set1_ps, _mm_sub_ps, JBM_SUB);
}

/**
 * Function to multiply a float array by a float number.
 */
static inline void
jbm_array_f32_mul1 (float *xr,  ///< result float array.
                    const float *x1,    ///< multiplier float array.
                    const float x2,     ///< multiplicand float number.
                    const unsigned int n)       ///< number of array elements.
{
  JBM_ARRAY_OP1 (xr, x1, x2, n, __m128, float,
                 _mm_loadu_ps, _mm_storeu_ps, _mm_set1_ps, _mm_mul_ps, JBM_MUL);
}

/**
 * Function to divide a float array by a float number.
 */
static inline void
jbm_array_f32_div1 (float *xr,  ///< result float array.
                    const float *x1,    ///< dividend float array.
                    const float x2,     ///< divisor float number.
                    const unsigned int n)       ///< number of array elements.
{
  JBM_ARRAY_OP1 (xr, x1, x2, n, __m128, float,
                 _mm_loadu_ps, _mm_storeu_ps, _mm_set1_ps, _mm_div_ps, JBM_DIV);
}

/**
 * Function to calculate the maximum between 1 float array + 1 number.
 */
static inline void
jbm_array_f32_max1 (float *xr,  ///< result float array.
                    const float *x1,    ///< float array.
                    const float x2,     ///< float number.
                    const unsigned int n)       ///< number of array elements.
{
  JBM_ARRAY_OP1 (xr, x1, x2, n, __m128, float,
                 _mm_loadu_ps, _mm_storeu_ps, _mm_set1_ps, _mm_max_ps, fmaxf);
}

/**
 * Function to calculate the minimum between 1 float array + 1 number.
 */
static inline void
jbm_array_f32_min1 (float *xr,  ///< result float array.
                    const float *x1,    ///< float array.
                    const float x2,     ///< float number.
                    const unsigned int n)       ///< number of array elements.
{
  JBM_ARRAY_OP1 (xr, x1, x2, n, __m128, float,
                 _mm_loadu_ps, _mm_storeu_ps, _mm_set1_ps, _mm_min_ps, fminf);
}

/**
 * Function to calculate the module between 1 float array + 1 number.
 */
static inline void
jbm_array_f32_mod1 (float *xr,  ///< result float array.
                    const float *x1,    ///< float array.
                    const float x2,     ///< float number.
                    const unsigned int n)       ///< number of array elements.
{
  JBM_ARRAY_OP1 (xr, x1, x2, n, __m128, float,
                 _mm_loadu_ps, _mm_storeu_ps,
                 _mm_set1_ps, jbm_4xf32_mod, jbm_f32_mod);
}

/**
 * Function to calculate the pow function between 1 float array + 1 number.
 */
static inline void
jbm_array_f32_pow1 (float *xr,  ///< result float array.
                    const float *x1,    ///< float array.
                    const float x2,     ///< float number.
                    const unsigned int n)       ///< number of array elements.
{
  JBM_ARRAY_OP1 (xr, x1, x2, n, __m128, float,
                 _mm_loadu_ps, _mm_storeu_ps,
                 _mm_set1_ps, jbm_4xf32_pow, jbm_f32_pow);
}

/**
 * Function to add 2 float arrays.
 */
static inline void
jbm_array_f32_add (float *xr,   ///< result float array.
                   const float *x1,     ///< 1st addend float array.
                   const float *x2,     ///< 2nd addend float array.
                   const unsigned int n)        ///< number of array elements.
{
  JBM_ARRAY_OP2 (xr, x1, x2, n, float, _mm_loadu_ps,
                 _mm_storeu_ps, _mm_add_ps, JBM_ADD);
}

/**
 * Function to subtract 2 float arrays.
 */
static inline void
jbm_array_f32_sub (float *xr,   ///< result float array.
                   const float *x1,     ///< minuend float array.
                   const float *x2,     ///< subtrahend float array.
                   const unsigned int n)        ///< number of array elements.
{
  JBM_ARRAY_OP2 (xr, x1, x2, n, float, _mm_loadu_ps,
                 _mm_storeu_ps, _mm_sub_ps, JBM_SUB);
}

/**
 * Function to multiply 2 float arrays.
 */
static inline void
jbm_array_f32_mul (float *xr,   ///< result float array.
                   const float *x1,     ///< multiplier float array.
                   const float *x2,     ///< multiplicand float array.
                   const unsigned int n)        ///< number of array elements.
{
  JBM_ARRAY_OP2 (xr, x1, x2, n, float, _mm_loadu_ps,
                 _mm_storeu_ps, _mm_mul_ps, JBM_MUL);
}

/**
 * Function to divide 2 float arrays.
 */
static inline void
jbm_array_f32_div (float *xr,   ///< result float array.
                   const float *x1,     ///< dividend float array.
                   const float *x2,     ///< divisor float array.
                   const unsigned int n)        ///< number of array elements.
{
  JBM_ARRAY_OP2 (xr, x1, x2, n, float, _mm_loadu_ps,
                 _mm_storeu_ps, _mm_div_ps, JBM_DIV);
}

/**
 * Function to calculate the maximum in 2 float arrays.
 */
static inline void
jbm_array_f32_max (float *xr,   ///< result float array.
                   const float *x1,     ///< 1st float array.
                   const float *x2,     ///< 2nd float array.
                   const unsigned int n)        ///< number of array elements.
{
  JBM_ARRAY_OP2 (xr, x1, x2, n, float, _mm_loadu_ps,
                 _mm_storeu_ps, _mm_max_ps, fmax);
}

/**
 * Function to calculate the minimum in 2 float arrays.
 */
static inline void
jbm_array_f32_min (float *xr,   ///< result float array.
                   const float *x1,     ///< 1st float array.
                   const float *x2,     ///< 2nd float array.
                   const unsigned int n)        ///< number of array elements.
{
  JBM_ARRAY_OP2 (xr, x1, x2, n, float, _mm_loadu_ps,
                 _mm_storeu_ps, _mm_min_ps, fmin);
}

/**
 * Function to calculate the module in 2 float arrays.
 */
static inline void
jbm_array_f32_mod (float *xr,   ///< result float array.
                   const float *x1,     ///< 1st float array.
                   const float *x2,     ///< 2nd float array.
                   const unsigned int n)        ///< number of array elements.
{
  JBM_ARRAY_OP2 (xr, x1, x2, n, float, _mm_loadu_ps,
                 _mm_storeu_ps, jbm_4xf32_mod, jbm_f32_mod);
}

/**
 * Function to do the pow function in 2 float arrays.
 */
static inline void
jbm_array_f32_pow (float *xr,   ///< result float array.
                   const float *x1,     ///< 1st float array.
                   const float *x2,     ///< 2nd float array.
                   const unsigned int n)        ///< number of array elements.
{
  JBM_ARRAY_OP2 (xr, x1, x2, n, float, _mm_loadu_ps,
                 _mm_storeu_ps, jbm_4xf32_pow, jbm_f32_pow);
}

/**
 * Function to do the dot product of 2 float arrays.
 *
 * \return dot product (float).
 */
static inline float
jbm_array_f32_dot (const float *x1,     ///< multiplier float array.
                   const float *x2,     ///< multiplicand float array.
                   const unsigned int n)        ///< number of array elements.
{
  JBM_ARRAY_DOT (x1, x2, n, __m128, float, _mm_loadu_ps, _mm_mul_ps,
                 _mm_add_ps, _mm_fmadd_ps, jbm_4xf32_reduce_add);
}

/**
 * Function to calculate the fmadd function of two float arrays and
 * one float number: \f$xr_i=\left(x1_i\cdot x2_i\right)+x3\f$.
 */
static inline void
jbm_array_f32_fmadd1 (float *xr,        ///< result float array.
                      const float *x1,  ///< 1st multiplicand float array.
                      const float x2,   ///< 2nd multiplicand float number.
                      const float *x3,  ///< addend float array.
                      const unsigned int n)     ///< number of array elements.
{
  JBM_ARRAY_OP21 (xr, x1, x2, x3, n, __m128, float,
                  _mm_loadu_ps, _mm_storeu_ps, _mm_set1_ps, _mm_fmadd_ps, fmaf);
}

/**
 * Function to calculate the fnmadd function of two float arrays and
 * one float number: \f$xr_i=-\left(x1_i\cdot x2_i\right)+x3\f$.
 */
static inline void
jbm_array_f32_fnmadd1 (float *xr,       ///< result float array.
                       const float *x1, ///< 1st multiplicand float array.
                       const float x2,  ///< 2nd multiplicand float number.
                       const float *x3, ///< addend float array.
                       const unsigned int n)    ///< number of array elements.
{
  JBM_ARRAY_OP21 (xr, x1, x2, x3, n, __m128, float,
                  _mm_loadu_ps, _mm_storeu_ps,
                  _mm_set1_ps, _mm_fnmadd_ps, jbm_f32_fnmadd);
}

/**
 * Function to calculate the fmsub function of two float arrays and
 * one float number: \f$xr_i=\left(x1_i\cdot x2_i\right)-x3\f$.
 */
static inline void
jbm_array_f32_fmsub1 (float *xr,        ///< result float array.
                      const float *x1,  ///< 1st multiplicand float array.
                      const float x2,   ///< 2nd multiplicand float number.
                      const float *x3,  ///< subtrahend float array.
                      const unsigned int n)     ///< number of array elements.
{
  JBM_ARRAY_OP21 (xr, x1, x2, x3, n, __m128, float,
                  _mm_loadu_ps, _mm_storeu_ps,
                  _mm_set1_ps, _mm_fmsub_ps, jbm_f32_fmsub);
}

/**
 * Function to calculate the fnmsub function of two float arrays and
 * one float number: \f$xr_i=-\left(x1_i\cdot x2_i\right)-x3\f$.
 */
static inline void
jbm_array_f32_fnmsub1 (float *xr,       ///< result float array.
                       const float *x1, ///< 1st multiplicand float array.
                       const float x2,  ///< 2nd multiplicand float number.
                       const float *x3, ///< subtrahend float array.
                       const unsigned int n)    ///< number of array elements.
{
  JBM_ARRAY_OP21 (xr, x1, x2, x3, n, __m128, float,
                  _mm_loadu_ps, _mm_storeu_ps,
                  _mm_set1_ps, _mm_fnmsub_ps, jbm_f32_fnmsub);
}

/**
 * Function to calculate the coefficients of a linear regression adjusted by 
 * minimum squares: \f$y=a+b\,x\f$ (float).
 */
static inline void
jbm_array_f32_regression_linear (const float *x,
                                 ///< array of point x-coordinates (float).
                                 const float *y,
                                 ///< array of point y-coordinates (float).
                                 const unsigned int n,
                                 ///< number of array elements.
                                 float *a,
///< pointer to the 0th order regression coefficient.
                                 float *b)
///< pointer to the 1st order regression coefficient.
{
  __m128 x2, y2, mx2, my2, sx2, sy2, sx2b, sy2b, sx2c, sy2c, sx2d, sy2d;
  float mx, my, sx, sy, dx, dy;
  unsigned int i, nn;
  mx = jbm_array_f32_sum (x, n) / (float) n;
  my = jbm_array_f32_sum (y, n) / (float) n;
  mx2 = _mm_set1_ps (mx);
  my2 = _mm_set1_ps (my);
  sx2 = sy2 = sx2b = sy2b = sx2c = sy2c = sx2d = sy2d = _mm_setzero_ps ();
  i = 0;
  nn = n >> 4;
  if (nn)
    {
      for (; nn > 0; --nn, i += 4)
        {
          x2 = _mm_sub_ps (_mm_loadu_ps (x + i), mx2);
          y2 = _mm_sub_ps (_mm_loadu_ps (y + i), my2);
          sx2 = _mm_fmadd_ps (x2, x2, sx2);
          sy2 = _mm_fmadd_ps (x2, y2, sy2);
          i += 4;
          x2 = _mm_sub_ps (_mm_loadu_ps (x + i), mx2);
          y2 = _mm_sub_ps (_mm_loadu_ps (y + i), my2);
          sx2b = _mm_fmadd_ps (x2, x2, sx2b);
          sy2b = _mm_fmadd_ps (x2, y2, sy2b);
          i += 4;
          x2 = _mm_sub_ps (_mm_loadu_ps (x + i), mx2);
          y2 = _mm_sub_ps (_mm_loadu_ps (y + i), my2);
          sx2c = _mm_fmadd_ps (x2, x2, sx2c);
          sy2c = _mm_fmadd_ps (x2, y2, sy2c);
          i += 4;
          x2 = _mm_sub_ps (_mm_loadu_ps (x + i), mx2);
          y2 = _mm_sub_ps (_mm_loadu_ps (y + i), my2);
          sx2d = _mm_fmadd_ps (x2, x2, sx2d);
          sy2d = _mm_fmadd_ps (x2, y2, sy2d);
        }
      sx2 = _mm_add_ps (sx2, sx2b);
      sy2 = _mm_add_ps (sy2, sy2b);
      sx2c = _mm_add_ps (sx2c, sx2d);
      sy2c = _mm_add_ps (sy2c, sy2d);
      sx2 = _mm_add_ps (sx2, sx2c);
      sy2 = _mm_add_ps (sy2, sy2c);
    }
  nn = (n - i) >> 3;
  if (nn)
    {
      x2 = _mm_sub_ps (_mm_loadu_ps (x + i), mx2);
      y2 = _mm_sub_ps (_mm_loadu_ps (y + i), my2);
      sx2 = _mm_fmadd_ps (x2, x2, sx2);
      sy2 = _mm_fmadd_ps (x2, y2, sy2);
      i += 4;
      x2 = _mm_sub_ps (_mm_loadu_ps (x + i), mx2);
      y2 = _mm_sub_ps (_mm_loadu_ps (y + i), my2);
      sx2 = _mm_fmadd_ps (x2, x2, sx2);
      sy2 = _mm_fmadd_ps (x2, y2, sy2);
      i += 4;
    }
  nn = (n - i) >> 2;
  if (nn)
    {
      x2 = _mm_sub_ps (_mm_loadu_ps (x + i), mx2);
      y2 = _mm_sub_ps (_mm_loadu_ps (y + i), my2);
      sx2 = _mm_fmadd_ps (x2, x2, sx2);
      sy2 = _mm_fmadd_ps (x2, y2, sy2);
      i += 4;
    }
  sx2 = _mm_hadd_ps (sx2, sx2);
  sy2 = _mm_hadd_ps (sy2, sy2);
  sx = _mm_cvtss_f32 (_mm_hadd_ps (sx2, sx2));
  sy = _mm_cvtss_f32 (_mm_hadd_ps (sy2, sy2));
  for (; i < n; ++i)
    {
      dx = x[i] - mx;
      dy = y[i] - my;
      sx += dx * dx;
      sy += dx * dy;
    }
  *b = sy / sx;
  *a = my - (*b) * mx;
}

/**
 * Function to set a double array with another double array.
 */
static inline void
jbm_array_f64_set (double *xr,  ///< result double array.
                   const double *xd,    ///< data double array.
                   const unsigned int n)        ///< number of array elements.
{
  JBM_ARRAY_SET (xr, xd, n, double, _mm_loadu_pd, _mm_storeu_pd);
}

/**
 * Function to calculate the root square of a double array.
 */
static inline void
jbm_array_f64_sqrt (double *xr, ///< result double array.
                    const double *xd,   ///< data double array.
                    const unsigned int n)       ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, double, _mm_loadu_pd,
                _mm_storeu_pd, _mm_sqrt_pd, sqrt);
}

/**
 * Function to calculate the opposite of a double array.
 */
static inline void
jbm_array_f64_opposite (double *xr,     ///< result double array.
                        const double *xd,       ///< data double array.
                        const unsigned int n)   ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, double, _mm_loadu_pd,
                _mm_storeu_pd, jbm_2xf64_opposite, jbm_f64_opposite);
}

/**
 * Function to calculate the reciprocal of a double array.
 */
static inline void
jbm_array_f64_reciprocal (double *xr,   ///< result double array.
                          const double *xd,     ///< data double array.
                          const unsigned int n) ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, double, _mm_loadu_pd,
                _mm_storeu_pd, jbm_2xf64_reciprocal, jbm_f64_reciprocal);
}

/**
 * Function to calculate the double of a double array.
 */
static inline void
jbm_array_f64_dbl (double *xr,  ///< result double array.
                   const double *xd,    ///< data double array.
                   const unsigned int n)        ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, double, _mm_loadu_pd,
                _mm_storeu_pd, jbm_2xf64_dbl, jbm_f64_dbl);
}

/**
 * Function to calculate the square of a double array.
 */
static inline void
jbm_array_f64_sqr (double *xr,  ///< result double array.
                   const double *xd,    ///< data double array.
                   const unsigned int n)        ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, double, _mm_loadu_pd,
                _mm_storeu_pd, jbm_2xf64_sqr, jbm_f64_sqr);
}

/**
 * Function to calculate the abs function of a double array.
 */
static inline void
jbm_array_f64_abs (double *xr,  ///< result double array.
                   const double *xd,    ///< data double array.
                   const unsigned int n)        ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, double, _mm_loadu_pd,
                _mm_storeu_pd, jbm_2xf64_abs, jbm_f64_abs);
}

/**
 * Function to calculate the cbrt function of a double array.
 */
static inline void
jbm_array_f64_cbrt (double *xr, ///< result double array.
                    const double *xd,   ///< data double array.
                    const unsigned int n)       ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, double, _mm_loadu_pd,
                _mm_storeu_pd, jbm_2xf64_cbrt, jbm_f64_cbrt);
}

/**
 * Function to calculate the exp2 function a double array.
 */
static inline void
jbm_array_f64_exp2 (double *xr, ///< result double array.
                    const double *xd,   ///< data double array.
                    const unsigned int n)       ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, double, _mm_loadu_pd,
                _mm_storeu_pd, jbm_2xf64_exp2, jbm_f64_exp2);
}

/**
 * Function to calculate the exp function a double array.
 */
static inline void
jbm_array_f64_exp (double *xr,  ///< result double array.
                   const double *xd,    ///< data double array.
                   const unsigned int n)        ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, double, _mm_loadu_pd,
                _mm_storeu_pd, jbm_2xf64_exp, jbm_f64_exp);
}

/**
 * Function to calculate the exp10 function a double array.
 */
static inline void
jbm_array_f64_exp10 (double *xr,        ///< result double array.
                     const double *xd,  ///< data double array.
                     const unsigned int n)      ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, double, _mm_loadu_pd,
                _mm_storeu_pd, jbm_2xf64_exp10, jbm_f64_exp10);
}

/**
 * Function to calculate the expm1 function a double array.
 */
static inline void
jbm_array_f64_expm1 (double *xr,        ///< result double array.
                     const double *xd,  ///< data double array.
                     const unsigned int n)      ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, double, _mm_loadu_pd,
                _mm_storeu_pd, jbm_2xf64_expm1, jbm_f64_expm1);
}

/**
 * Function to calculate the log2 function a double array.
 */
static inline void
jbm_array_f64_log2 (double *xr, ///< result double array.
                    const double *xd,   ///< data double array.
                    const unsigned int n)       ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, double, _mm_loadu_pd,
                _mm_storeu_pd, jbm_2xf64_log2, jbm_f64_log2);
}

/**
 * Function to calculate the log function a double array.
 */
static inline void
jbm_array_f64_log (double *xr,  ///< result double array.
                   const double *xd,    ///< data double array.
                   const unsigned int n)        ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, double, _mm_loadu_pd,
                _mm_storeu_pd, jbm_2xf64_log, jbm_f64_log);
}

/**
 * Function to calculate the log10 function a double array.
 */
static inline void
jbm_array_f64_log10 (double *xr,        ///< result double array.
                     const double *xd,  ///< data double array.
                     const unsigned int n)      ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, double, _mm_loadu_pd,
                _mm_storeu_pd, jbm_2xf64_log10, jbm_f64_log10);
}

/**
 * Function to calculate the sin function a double array.
 */
static inline void
jbm_array_f64_sin (double *xr,  ///< result double array.
                   const double *xd,    ///< data double array.
                   const unsigned int n)        ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, double, _mm_loadu_pd,
                _mm_storeu_pd, jbm_2xf64_sin, jbm_f64_sin);
}

/**
 * Function to calculate the cos function a double array.
 */
static inline void
jbm_array_f64_cos (double *xr,  ///< result double array.
                   const double *xd,    ///< data double array.
                   const unsigned int n)        ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, double, _mm_loadu_pd,
                _mm_storeu_pd, jbm_2xf64_cos, jbm_f64_cos);
}

/**
 * Function to calculate the tan function a double array.
 */
static inline void
jbm_array_f64_tan (double *xr,  ///< result double array.
                   const double *xd,    ///< data double array.
                   const unsigned int n)        ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, double, _mm_loadu_pd,
                _mm_storeu_pd, jbm_2xf64_tan, jbm_f64_tan);
}

/**
 * Function to calculate the asin function a double array.
 */
static inline void
jbm_array_f64_asin (double *xr, ///< result double array.
                    const double *xd,   ///< data double array.
                    const unsigned int n)       ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, double, _mm_loadu_pd,
                _mm_storeu_pd, jbm_2xf64_asin, jbm_f64_asin);
}

/**
 * Function to calculate the acos function a double array.
 */
static inline void
jbm_array_f64_acos (double *xr, ///< result double array.
                    const double *xd,   ///< data double array.
                    const unsigned int n)       ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, double, _mm_loadu_pd,
                _mm_storeu_pd, jbm_2xf64_acos, jbm_f64_acos);
}

/**
 * Function to calculate the atan function a double array.
 */
static inline void
jbm_array_f64_atan (double *xr, ///< result double array.
                    const double *xd,   ///< data double array.
                    const unsigned int n)       ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, double, _mm_loadu_pd,
                _mm_storeu_pd, jbm_2xf64_atan, jbm_f64_atan);
}

/**
 * Function to calculate the sinh function a double array.
 */
static inline void
jbm_array_f64_sinh (double *xr, ///< result double array.
                    const double *xd,   ///< data double array.
                    const unsigned int n)       ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, double, _mm_loadu_pd,
                _mm_storeu_pd, jbm_2xf64_sinh, jbm_f64_sinh);
}

/**
 * Function to calculate the cosh function a double array.
 */
static inline void
jbm_array_f64_cosh (double *xr, ///< result double array.
                    const double *xd,   ///< data double array.
                    const unsigned int n)       ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, double, _mm_loadu_pd,
                _mm_storeu_pd, jbm_2xf64_cosh, jbm_f64_cosh);
}

/**
 * Function to calculate the tanh function a double array.
 */
static inline void
jbm_array_f64_tanh (double *xr, ///< result double array.
                    const double *xd,   ///< data double array.
                    const unsigned int n)       ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, double, _mm_loadu_pd,
                _mm_storeu_pd, jbm_2xf64_tanh, jbm_f64_tanh);
}

/**
 * Function to calculate the asinh function a double array.
 */
static inline void
jbm_array_f64_asinh (double *xr,        ///< result double array.
                     const double *xd,  ///< data double array.
                     const unsigned int n)      ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, double, _mm_loadu_pd,
                _mm_storeu_pd, jbm_2xf64_asinh, jbm_f64_asinh);
}

/**
 * Function to calculate the acosh function a double array.
 */
static inline void
jbm_array_f64_acosh (double *xr,        ///< result double array.
                     const double *xd,  ///< data double array.
                     const unsigned int n)      ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, double, _mm_loadu_pd,
                _mm_storeu_pd, jbm_2xf64_acosh, jbm_f64_acosh);
}

/**
 * Function to calculate the atanh function a double array.
 */
static inline void
jbm_array_f64_atanh (double *xr,        ///< result double array.
                     const double *xd,  ///< data double array.
                     const unsigned int n)      ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, double, _mm_loadu_pd,
                _mm_storeu_pd, jbm_2xf64_atanh, jbm_f64_atanh);
}

/**
 * Function to calculate the erf function a double array.
 */
static inline void
jbm_array_f64_erf (double *xr,  ///< result double array.
                   const double *xd,    ///< data double array.
                   const unsigned int n)        ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, double, _mm_loadu_pd,
                _mm_storeu_pd, jbm_2xf64_erf, jbm_f64_erf);
}

/**
 * Function to calculate the erfc function a double array.
 */
static inline void
jbm_array_f64_erfc (double *xr, ///< result double array.
                    const double *xd,   ///< data double array.
                    const unsigned int n)       ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, double, _mm_loadu_pd,
                _mm_storeu_pd, jbm_2xf64_erfc, jbm_f64_erfc);
}

/**
 * Function to calculate the summation of the elements of a double array.
 *
 * \return the summation value.
 */
static inline double
jbm_array_f64_sum (const double *x,     ///< double array.
                   const unsigned int n)        ///< number of array elements.
{
  JBM_ARRAY_REDUCE_OP (x, n, __m128d, double,
                       _mm_loadu_pd, _mm_add_pd,
                       JBM_ADD, jbm_2xf64_reduce_add, 0.);
}

/**
 * Function to find the highest element of a double array.
 *
 * \return the highest value.
 */
static inline double
jbm_array_f64_reduce_max (const double *x,      ///< double array.
                          const unsigned int n) ///< number of array elements.
{
  JBM_ARRAY_REDUCE_OP (x, n, __m128d, double,
                       _mm_loadu_pd, _mm_max_pd,
                       fmaxf, jbm_2xf64_reduce_max, -INFINITY);
}

/**
 * Function to find the lowest element of a double array.
 *
 * \return the lowest value.
 */
static inline double
jbm_array_f64_reduce_min (const double *x,      ///< double array.
                          const unsigned int n) ///< number of array elements.
{
  JBM_ARRAY_REDUCE_OP (x, n, __m128d, double,
                       _mm_loadu_pd, _mm_min_pd,
                       fminf, jbm_2xf64_reduce_min, INFINITY);
}

/**
 * Function to find the highest and the lowest elements of a double array.
 */
static inline void
jbm_array_f64_reduce_maxmin (const double *x,   ///< double array.
                             double *max,       ///< the highest value.
                             double *min,       ///< the lowest value.
                             const unsigned int n)
                ///< number of array elements.
{
  JBM_ARRAY_MAXMIN (x, n, __m128d, double,
                    _mm_loadu_pd, _mm_max_pd, fmaxf,
                    _mm_min_pd, fmin,
                    jbm_2xf64_reduce_max, jbm_2xf64_reduce_min, mx, mn);
  *max = mx, *min = mn;
}

/**
 * Function to set a double array with a number.
 */
static inline void
jbm_array_f64_set1 (double *xr, ///< result double array.
                    const double xd,    ///< data double number.
                    const unsigned int n)       ///< number of array elements.
{
  JBM_ARRAY_SET1 (xr, xd, n, double, _mm_set1_pd, _mm_storeu_pd);
}

/**
 * Function to add 1 double array + 1 number.
 */
static inline void
jbm_array_f64_add1 (double *xr, ///< result double array.
                    const double *x1,   ///< addend double array.
                    const double x2,    ///< addend double number.
                    const unsigned int n)       ///< number of array elements.
{
  JBM_ARRAY_OP1 (xr, x1, x2, n, __m128d, double,
                 _mm_loadu_pd, _mm_storeu_pd, _mm_set1_pd, _mm_add_pd, JBM_ADD);
}

/**
 * Function to subtract 1 double array - 1 double number.
 */
static inline void
jbm_array_f64_sub1 (double *xr, ///< result double array.
                    const double *x1,   ///< minuend double array.
                    const double x2,    ///< subtrahend double number.
                    const unsigned int n)       ///< number of array elements.
{
  JBM_ARRAY_OP1 (xr, x1, x2, n, __m128d, double,
                 _mm_loadu_pd, _mm_storeu_pd, _mm_set1_pd, _mm_sub_pd, JBM_SUB);
}

/**
 * Function to multiply a double array by a double number.
 */
static inline void
jbm_array_f64_mul1 (double *xr, ///< result double array.
                    const double *x1,   ///< multiplier double array.
                    const double x2,    ///< multiplicand double number.
                    const unsigned int n)       ///< number of array elements.
{
  JBM_ARRAY_OP1 (xr, x1, x2, n, __m128d, double,
                 _mm_loadu_pd, _mm_storeu_pd, _mm_set1_pd, _mm_mul_pd, JBM_MUL);
}

/**
 * Function to divide a double array by a double number.
 */
static inline void
jbm_array_f64_div1 (double *xr, ///< result double array.
                    const double *x1,   ///< dividend double array.
                    const double x2,    ///< divisor double number.
                    const unsigned int n)       ///< number of array elements.
{
  JBM_ARRAY_OP1 (xr, x1, x2, n, __m128d, double,
                 _mm_loadu_pd, _mm_storeu_pd, _mm_set1_pd, _mm_div_pd, JBM_DIV);
}

/**
 * Function to calculate the maximum between 1 double array + 1 number.
 */
static inline void
jbm_array_f64_max1 (double *xr, ///< result double array.
                    const double *x1,   ///< double array.
                    const double x2,    ///< double number.
                    const unsigned int n)       ///< number of array elements.
{
  JBM_ARRAY_OP1 (xr, x1, x2, n, __m128d, double,
                 _mm_loadu_pd, _mm_storeu_pd, _mm_set1_pd, _mm_max_pd, fmax);
}

/**
 * Function to calculate the minimum between 1 double array + 1 number.
 */
static inline void
jbm_array_f64_min1 (double *xr, ///< result double array.
                    const double *x1,   ///< double array.
                    const double x2,    ///< double number.
                    const unsigned int n)       ///< number of array elements.
{
  JBM_ARRAY_OP1 (xr, x1, x2, n, __m128d, double,
                 _mm_loadu_pd, _mm_storeu_pd, _mm_set1_pd, _mm_min_pd, fmin);
}

/**
 * Function to calculate the module between 1 double array + 1 number.
 */
static inline void
jbm_array_f64_mod1 (double *xr, ///< result double array.
                    const double *x1,   ///< double array.
                    const double x2,    ///< double number.
                    const unsigned int n)       ///< number of array elements.
{
  JBM_ARRAY_OP1 (xr, x1, x2, n, __m128d, double,
                 _mm_loadu_pd, _mm_storeu_pd,
                 _mm_set1_pd, jbm_2xf64_mod, jbm_f64_mod);
}

/**
 * Function to calculate the pow function between 1 double array + 1 number.
 */
static inline void
jbm_array_f64_pow1 (double *xr, ///< result double array.
                    const double *x1,   ///< double array.
                    const double x2,    ///< double number.
                    const unsigned int n)       ///< number of array elements.
{
  JBM_ARRAY_OP1 (xr, x1, x2, n, __m128d, double,
                 _mm_loadu_pd, _mm_storeu_pd,
                 _mm_set1_pd, jbm_2xf64_pow, jbm_f64_pow);
}

/**
 * Function to add 2 double arrays.
 */
static inline void
jbm_array_f64_add (double *xr,  ///< result double array.
                   const double *x1,    ///< 1st addend double array.
                   const double *x2,    ///< 2nd addend double array.
                   const unsigned int n)        ///< number of array elements.
{
  JBM_ARRAY_OP2 (xr, x1, x2, n, double,
                 _mm_loadu_pd, _mm_storeu_pd, _mm_add_pd, JBM_ADD);
}

/**
 * Function to subtract 2 double arrays.
 */
static inline void
jbm_array_f64_sub (double *xr,  ///< result double array.
                   const double *x1,    ///< minuend double array.
                   const double *x2,    ///< subtrahend double array.
                   const unsigned int n)        ///< number of array elements.
{
  JBM_ARRAY_OP2 (xr, x1, x2, n, double,
                 _mm_loadu_pd, _mm_storeu_pd, _mm_sub_pd, JBM_SUB);
}

/**
 * Function to multiply 2 double arrays.
 */
static inline void
jbm_array_f64_mul (double *xr,  ///< result double array.
                   const double *x1,    ///< multiplier double array.
                   const double *x2,    ///< multiplicand double array.
                   const unsigned int n)        ///< number of array elements.
{
  JBM_ARRAY_OP2 (xr, x1, x2, n, double,
                 _mm_loadu_pd, _mm_storeu_pd, _mm_mul_pd, JBM_MUL);
}

/**
 * Function to divide 2 double arrays.
 */
static inline void
jbm_array_f64_div (double *xr,  ///< result double array.
                   const double *x1,    ///< dividend double array.
                   const double *x2,    ///< divisor double array.
                   const unsigned int n)        ///< number of array elements.
{
  JBM_ARRAY_OP2 (xr, x1, x2, n, double,
                 _mm_loadu_pd, _mm_storeu_pd, _mm_div_pd, JBM_DIV);
}

/**
 * Function to calculate the maximum in 2 double arrays.
 */
static inline void
jbm_array_f64_max (double *xr,  ///< result double array.
                   const double *x1,    ///< 1st double array.
                   const double *x2,    ///< 2nd double array.
                   const unsigned int n)        ///< number of array elements.
{
  JBM_ARRAY_OP2 (xr, x1, x2, n, double,
                 _mm_loadu_pd, _mm_storeu_pd, _mm_max_pd, fmax);
}

/**
 * Function to calculate the minimum in 2 double arrays.
 */
static inline void
jbm_array_f64_min (double *xr,  ///< result double array.
                   const double *x1,    ///< 1st double array.
                   const double *x2,    ///< 2nd double array.
                   const unsigned int n)        ///< number of array elements.
{
  JBM_ARRAY_OP2 (xr, x1, x2, n, double,
                 _mm_loadu_pd, _mm_storeu_pd, _mm_min_pd, fmin);
}

/**
 * Function to calculate the module in 2 double arrays.
 */
static inline void
jbm_array_f64_mod (double *xr,  ///< result double array.
                   const double *x1,    ///< 1st double array.
                   const double *x2,    ///< 2nd double array.
                   const unsigned int n)        ///< number of array elements.
{
  JBM_ARRAY_OP2 (xr, x1, x2, n, double,
                 _mm_loadu_pd, _mm_storeu_pd, jbm_2xf64_mod, jbm_f64_mod);
}

/**
 * Function to do the pow function in 2 double arrays.
 */
static inline void
jbm_array_f64_pow (double *xr,  ///< result double array.
                   const double *x1,    ///< 1st double array.
                   const double *x2,    ///< 2nd double array.
                   const unsigned int n)        ///< number of array elements.
{
  JBM_ARRAY_OP2 (xr, x1, x2, n, double,
                 _mm_loadu_pd, _mm_storeu_pd, jbm_2xf64_pow, jbm_f64_pow);
}

/**
 * Function to do the dot product of 2 double arrays.
 *
 * \return dot product (double).
 */
static inline double
jbm_array_f64_dot (const double *x1,    ///< multiplier double array.
                   const double *x2,    ///< multiplicand double array.
                   const unsigned int n)        ///< number of array elements.
{
  JBM_ARRAY_DOT (x1, x2, n, __m128d, double, _mm_loadu_pd, _mm_mul_pd,
                 _mm_add_pd, _mm_fmadd_pd, jbm_2xf64_reduce_add);
}

/**
 * Function to calculate the fmadd function of two double arrays and
 * one double number: \f$xr_i=\left(x1_i\cdot x2_i\right)+x3\f$.
 */
static inline void
jbm_array_f64_fmadd1 (double *xr,       ///< result double array.
                      const double *x1, ///< 1st multiplicand double array.
                      const double x2,  ///< 2nd multiplicand double number.
                      const double *x3, ///< addend double array.
                      const unsigned int n)     ///< number of array elements.
{
  JBM_ARRAY_OP21 (xr, x1, x2, x3, n, __m128d, double,
                  _mm_loadu_pd, _mm_storeu_pd, _mm_set1_pd, _mm_fmadd_pd, fma);
}

/**
 * Function to calculate the fnmadd function of two double arrays and
 * one double number: \f$xr_i=-\left(x1_i\cdot x2_i\right)+x3\f$.
 */
static inline void
jbm_array_f64_fnmadd1 (double *xr,      ///< result double array.
                       const double *x1,
                       ///< 1st multiplicand double array.
                       const double x2, ///< 2nd multiplicand double number.
                       const double *x3,        ///< addend double array.
                       const unsigned int n)    ///< number of array elements.
{
  JBM_ARRAY_OP21 (xr, x1, x2, x3, n, __m128d, double,
                  _mm_loadu_pd, _mm_storeu_pd,
                  _mm_set1_pd, _mm_fnmadd_pd, jbm_f64_fnmadd);
}

/**
 * Function to calculate the fmsub function of two double arrays and
 * one double number: \f$xr_i=\left(x1_i\cdot x2_i\right)-x3\f$.
 */
static inline void
jbm_array_f64_fmsub1 (double *xr,       ///< result double array.
                      const double *x1, ///< 1st multiplicand double array.
                      const double x2,  ///< 2nd multiplicand double number.
                      const double *x3, ///< subtrahend double array.
                      const unsigned int n)     ///< number of array elements.
{
  JBM_ARRAY_OP21 (xr, x1, x2, x3, n, __m128d, double,
                  _mm_loadu_pd, _mm_storeu_pd,
                  _mm_set1_pd, _mm_fmsub_pd, jbm_f64_fmsub);
}

/**
 * Function to calculate the fnmsub function of two double arrays and
 * one double number: \f$xr_i=-\left(x1_i\cdot x2_i\right)-x3\f$.
 */
static inline void
jbm_array_f64_fnmsub1 (double *xr,      ///< result double array.
                       const double *x1,
                       ///< 1st multiplicand double array.
                       const double x2, ///< 2nd multiplicand double number.
                       const double *x3,        ///< subtrahend double array.
                       const unsigned int n)    ///< number of array elements.
{
  JBM_ARRAY_OP21 (xr, x1, x2, x3, n, __m128d, double,
                  _mm_loadu_pd, _mm_storeu_pd,
                  _mm_set1_pd, _mm_fnmsub_pd, jbm_f64_fnmsub);
}

/**
 * Function to calculate the fmadd function of three double arrays:
 * \f$xr_i=\left(x1_i\cdot x2_i\right)+x3_i\f$.
 */
static inline void
jbm_array_f64_fmadd (double *xr,        ///< result double array.
                     const double *x1,  ///< 1st multiplicand double array.
                     const double *x2,  ///< 2nd multiplicand double array.
                     const double *x3,  ///< addend double array.
                     const unsigned int n)      ///< number of array elements.
{
  JBM_ARRAY_OP3 (xr, x1, x2, x3, n, double,
                 _mm_loadu_pd, _mm_storeu_pd, _mm_fmadd_pd, fma);
}

/**
 * Function to calculate the fnmadd function of three double arrays:
 * \f$xr_i=-\left(x1_i\cdot x2_i\right)+x3_i\f$.
 */
static inline void
jbm_array_f64_fnmadd (double *xr,       ///< result double array.
                      const double *x1, ///< 1st multiplicand double array.
                      const double *x2, ///< 2nd multiplicand double array.
                      const double *x3, ///< addend double array.
                      const unsigned int n)     ///< number of array elements.
{
  JBM_ARRAY_OP3 (xr, x1, x2, x3, n, double,
                 _mm_loadu_pd, _mm_storeu_pd, _mm_fnmadd_pd, jbm_f64_fnmadd);
}

/**
 * Function to calculate the fmsub function of three double arrays:
 * \f$xr_i=\left(x1_i\cdot x2_i\right)-x3_i\f$.
 */
static inline void
jbm_array_f64_fmsub (double *xr,        ///< result double array.
                     const double *x1,  ///< 1st multiplicand double array.
                     const double *x2,  ///< 2nd multiplicand double array.
                     const double *x3,  ///< subtrahend double array.
                     const unsigned int n)      ///< number of array elements.
{
  JBM_ARRAY_OP3 (xr, x1, x2, x3, n, double,
                 _mm_loadu_pd, _mm_storeu_pd, _mm_fmsub_pd, jbm_f64_fmsub);
}

/**
 * Function to calculate the fnmsub function of three double arrays:
 * \f$xr_i=-\left(x1_i\cdot x2_i\right)-x3_i\f$.
 */
static inline void
jbm_array_f64_fnmsub (double *xr,       ///< result double array.
                      const double *x1, ///< 1st multiplicand double array.
                      const double *x2, ///< 2nd multiplicand double array.
                      const double *x3, ///< subtrahend double array.
                      const unsigned int n)     ///< number of array elements.
{
  JBM_ARRAY_OP3 (xr, x1, x2, x3, n, double,
                 _mm_loadu_pd, _mm_storeu_pd, _mm_fnmsub_pd, jbm_f64_fnmsub);
}

/**
 * Function to calculate the coefficients of a linear regression adjusted by 
 * minimum squares: \f$y=a+b\,x\f$ (double).
 */
static inline void
jbm_array_f64_regression_linear (const double *x,
                                 ///< array of point x-coordinates (double).
                                 const double *y,
                                 ///< array of point y-coordinates (double).
                                 const unsigned int n,
                                 ///< number of array elements.
                                 double *a,
///< pointer to the 0th order regression coefficient.
                                 double *b)
///< pointer to the 1st order regression coefficient.
{
  __m128d x2, y2, mx2, my2, sx2, sy2, sx2b, sy2b, sx2c, sy2c, sx2d, sy2d;
  double mx, my, sx, sy, dx, dy;
  unsigned int i, nn;
  mx = jbm_array_f64_sum (x, n) / (double) n;
  my = jbm_array_f64_sum (y, n) / (double) n;
  mx2 = _mm_set1_pd (mx);
  my2 = _mm_set1_pd (my);
  sx2 = sy2 = sx2b = sy2b = sx2c = sy2c = sx2d = sy2d = _mm_setzero_pd ();
  i = 0;
  nn = n >> 3;
  if (nn)
    {
      for (; nn > 0; --nn, i += 2)
        {
          x2 = _mm_sub_pd (_mm_loadu_pd (x + i), mx2);
          y2 = _mm_sub_pd (_mm_loadu_pd (y + i), my2);
          sx2 = _mm_fmadd_pd (x2, x2, sx2);
          sy2 = _mm_fmadd_pd (x2, y2, sy2);
          i += 2;
          x2 = _mm_sub_pd (_mm_loadu_pd (x + i), mx2);
          y2 = _mm_sub_pd (_mm_loadu_pd (y + i), my2);
          sx2b = _mm_fmadd_pd (x2, x2, sx2b);
          sy2b = _mm_fmadd_pd (x2, y2, sy2b);
          i += 2;
          x2 = _mm_sub_pd (_mm_loadu_pd (x + i), mx2);
          y2 = _mm_sub_pd (_mm_loadu_pd (y + i), my2);
          sx2c = _mm_fmadd_pd (x2, x2, sx2c);
          sy2c = _mm_fmadd_pd (x2, y2, sy2c);
          i += 2;
          x2 = _mm_sub_pd (_mm_loadu_pd (x + i), mx2);
          y2 = _mm_sub_pd (_mm_loadu_pd (y + i), my2);
          sx2d = _mm_fmadd_pd (x2, x2, sx2d);
          sy2d = _mm_fmadd_pd (x2, y2, sy2d);
        }
      sx2 = _mm_add_pd (sx2, sx2b);
      sy2 = _mm_add_pd (sy2, sy2b);
      sx2c = _mm_add_pd (sx2c, sx2d);
      sy2c = _mm_add_pd (sy2c, sy2d);
      sx2 = _mm_add_pd (sx2, sx2c);
      sy2 = _mm_add_pd (sy2, sy2c);
    }
  nn = (n - i) >> 2;
  if (nn)
    {
      x2 = _mm_sub_pd (_mm_loadu_pd (x + i), mx2);
      y2 = _mm_sub_pd (_mm_loadu_pd (y + i), my2);
      sx2 = _mm_fmadd_pd (x2, x2, sx2);
      sy2 = _mm_fmadd_pd (x2, y2, sy2);
      i += 2;
      x2 = _mm_sub_pd (_mm_loadu_pd (x + i), mx2);
      y2 = _mm_sub_pd (_mm_loadu_pd (y + i), my2);
      sx2 = _mm_fmadd_pd (x2, x2, sx2);
      sy2 = _mm_fmadd_pd (x2, y2, sy2);
      i += 2;
    }
  nn = (n - i) >> 1;
  if (nn)
    {
      x2 = _mm_sub_pd (_mm_loadu_pd (x + i), mx2);
      y2 = _mm_sub_pd (_mm_loadu_pd (y + i), my2);
      sx2 = _mm_fmadd_pd (x2, x2, sx2);
      sy2 = _mm_fmadd_pd (x2, y2, sy2);
      i += 2;
    }
  sx = _mm_cvtsd_f64 (_mm_add_pd (sx2, _mm_unpackhi_pd (sx2, sx2)));
  sy = _mm_cvtsd_f64 (_mm_add_pd (sy2, _mm_unpackhi_pd (sy2, sy2)));
  if (i < n)
    {
      dx = x[i] - mx;
      dy = y[i] - my;
      sx += dx * dx;
      sy += dx * dy;
    }
  *b = sy / sx;
  *a = my - (*b) * mx;
}

#endif

#endif
