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
 * \file math_avx.h
 * \brief Header file with useful mathematical functions for __m256.
 * \author Javier Burguete Tolosa.
 * \copyright Copyright 2005-2026, Javier Burguete Tolosa.
 */
#ifndef JB_MATH_AVX__H
#define JB_MATH_AVX__H 1

#include "math_f32.h"
#include "math_f64.h"

/**
 * union to work with bits in 8 packed float numbers.
 */
typedef union
{
  __m256 x;                     ///< floating point.
  __m256i i;                    ///< bits.
} JBM8xF32;

/**
 * union to work with bits in 4 packed double numbers.
 */
typedef union
{
  __m256d x;                    ///< floating point.
  __m256i i;                    ///< bits.
} JBM4xF64;

// float constants

#define JBM_8xF32_BIAS _mm256_set1_epi32 ((int32_t) JBM_F32_BIAS)
///< bias for __m256.
#define JBM_8xF32_BITS_1 _mm256_set1_epi32 ((int32_t) JBM_F32_BITS_1)
///< 1 bits for __m256.
#define JBM_8xF32_BITS_EXPONENT _mm256_set1_epi32 \
  ((int32_t) JBM_F32_BITS_EXPONENT)
///< exponent bits for __m256.
#define JBM_8xF32_BITS_MANTISSA _mm256_set1_epi32 \
  ((int32_t) JBM_F32_BITS_MANTISSA)
///< mantissa bits for __m256.
#define JBM_8xF32_BITS_SIGN _mm256_set1_epi32 ((int32_t) JBM_F32_BITS_SIGN)
///< sign bits for __m256.
#define JBM_8xF32_CBRT2 _mm256_set1_ps (JBM_F32_CBRT2)
///< cbrt(2) for __m256.
#define JBM_8xF32_CBRT4 _mm256_set1_ps (JBM_F32_CBRT4)
///< cbrt(4) for __m256.
#define JBM_8xF32_PI_2_HI _mm256_set1_ps (JBM_F32_PI_2_HI)
///< JBM_F32_PI_2_HI for __m256.
#define JBM_8xF32_PI_2_LO _mm256_set1_ps (JBM_F32_PI_2_LO)
///< JBM_F32_PI_2_LO for __m256.

// double constants

#define JBM_4xF64_BIAS _mm256_set1_epi64x ((int64_t) JBM_F64_BIAS)
///< bias for __m256d.
#define JBM_4xF64_BITS_1 _mm256_set1_epi64x ((int64_t) JBM_F64_BITS_1)
///< 1 bits for __m256d.
#define JBM_4xF64_BITS_EXPONENT _mm256_set1_epi64x \
  ((int64_t) JBM_F64_BITS_EXPONENT)
///< exponent bits for __m256d.
#define JBM_4xF64_BITS_MANTISSA _mm256_set1_epi64x \
  ((int64_t) JBM_F64_BITS_MANTISSA)
///< mantissa bits for __m256d.
#define JBM_4xF64_BITS_SIGN _mm256_set1_epi64x ((int64_t) JBM_F64_BITS_SIGN)
///< sign bits for __m256d.
#define JBM_4xF64_CBRT2 _mm256_set1_pd (JBM_F64_CBRT2)
///< cbrt(2) for __m256d.
#define JBM_4xF64_CBRT4 _mm256_set1_pd (JBM_F64_CBRT4)
///< cbrt(4) for __m256d.
#define JBM_4xF64_PI_2_HI _mm256_set1_pd (JBM_F64_PI_2_HI)
///< JBM_F64_PI_2_HI for __m256d.
#define JBM_4xF64_PI_2_LO _mm256_set1_pd (JBM_F64_PI_2_LO)
///< JBM_F64_PI_2_LO for __m256d.

// Debug functions

static inline void
print_m256b32 (FILE *file, const char *label, __m256i x)
{
  int y[8] JB_ALIGNED;
  unsigned int i;
  _mm256_store_si256 ((__m256i *) y, x);
  for (i = 0; i < 8; ++i)
    fprintf (file, "%s[%u]=%08x\n", label, i, y[i]);
}

static inline void
print_m256b64 (FILE *file, const char *label, __m256i x)
{
  long long int y[4] JB_ALIGNED;
  unsigned int i;
  _mm256_store_si256 ((__m256i *) y, x);
  for (i = 0; i < 4; ++i)
    fprintf (file, "%s[%u]=%016llx\n", label, i, y[i]);
}

static inline void
print_m256i32 (FILE *file, const char *label, __m256i x)
{
  int y[8] JB_ALIGNED;
  unsigned int i;
  _mm256_store_si256 ((__m256i *) y, x);
  for (i = 0; i < 8; ++i)
    fprintf (file, "%s[%u]=%d\n", label, i, y[i]);
}

static inline void
print_m256i64 (FILE *file, const char *label, __m256i x)
{
  long long int y[4] JB_ALIGNED;
  unsigned int i;
  _mm256_store_si256 ((__m256i *) y, x);
  for (i = 0; i < 4; ++i)
    fprintf (file, "%s[%u]=%llu\n", label, i, y[i]);
}

static inline void
print_m256 (FILE *file, const char *label, __m256 x)
{
  float y[8] JB_ALIGNED;
  unsigned int i;
  _mm256_store_ps (y, x);
  for (i = 0; i < 8; ++i)
    fprintf (file, "%s[%u]=%.8g\n", label, i, y[i]);
}

static inline void
print_m256d (FILE *file, const char *label, __m256d x)
{
  double y[4] JB_ALIGNED;
  unsigned int i;
  _mm256_store_pd (y, x);
  for (i = 0; i < 4; ++i)
    fprintf (file, "%s[%u]=%.17lg\n", label, i, y[i]);
}

#if !JBM_AVX512

static inline __m256d
_mm256_cvtepi64_pd (const __m256i x)
{
  const __m256i i = _mm256_setr_epi32 (0, 2, 4, 6, 0, 0, 0, 0);
  return
    _mm256_cvtepi32_pd
    (_mm256_castsi256_si128 (_mm256_permutevar8x32_epi32 (x, i)));
}

static inline __m256i
_mm256_cvtpd_epi64 (const __m256d x)
{
  return _mm256_set_m128i (_mm_cvtpd_epi64 (_mm256_extractf128_pd (x, 1)),
                           _mm_cvtpd_epi64 (_mm256_castpd256_pd128 (x)));
}

#endif

/**
 * Function to calculate the additive reduction value of a __m256 vector.
 *
 * \return additive reduction (float).
 */
static inline float
jbm_8xf32_reduce_add (const __m256 x)   ///< __m256 vector.
{
  __m128 h, l;
  h = _mm256_extractf128_ps (x, 1);
  l = _mm256_castps256_ps128 (x);
  return jbm_4xf32_reduce_add (_mm_add_ps (h, l));
}

/**
 * Function to calculate the maximum reduction value of a __m256 vector.
 *
 * \return maximum reduction (float).
 */
static inline float
jbm_8xf32_reduce_max (const __m256 x)   ///< __m256 vector.
{
  __m128 h, l;
  h = _mm256_extractf128_ps (x, 1);
  l = _mm256_castps256_ps128 (x);
  return jbm_4xf32_reduce_max (_mm_max_ps (h, l));
}

/**
 * Function to calculate the minimum reduction value of a __m256 vector.
 *
 * \return minimum reduction (float).
 */
static inline float
jbm_8xf32_reduce_min (const __m256 x)   ///< __m256 vector.
{
  __m128 h, l;
  h = _mm256_extractf128_ps (x, 1);
  l = _mm256_castps256_ps128 (x);
  return jbm_4xf32_reduce_min (_mm_min_ps (h, l));
}

/**
 * Function to calculate the maximum and minimum reduction value of a __m256
 * vector.
 */
static inline void
jbm_8xf32_reduce_maxmin (const __m256 x,        ///< __m256 vector.
                         float *max,    ///< pointer to the maximum value
                         float *min)    ///< pointer to the minimum value
{
  __m128 h, l, v;
  h = _mm256_extractf128_ps (x, 1);
  l = _mm256_castps256_ps128 (x);
  v = _mm_max_ps (h, l);
  v = _mm_max_ps (v, _mm_shuffle_ps (v, v, _MM_SHUFFLE (1, 0, 3, 2)));
  *max =
    _mm_cvtss_f32 (_mm_max_ps (v, _mm_shuffle_ps (v, v,
                                                  _MM_SHUFFLE (2, 3, 0, 1))));
  v = _mm_min_ps (h, l);
  v = _mm_min_ps (v, _mm_shuffle_ps (v, v, _MM_SHUFFLE (1, 0, 3, 2)));
  *min =
    _mm_cvtss_f32 (_mm_min_ps (v, _mm_shuffle_ps (v, v,
                                                  _MM_SHUFFLE (2, 3, 0, 1))));
}

/**
 * Function to calculate the additive inverse value of a __m256 vector.
 *
 * \return opposite value vector (__m256).
 */
static inline __m256
jbm_8xf32_opposite (const __m256 x)     ///< __m256 vector.
{
  const JBM8xF32 y = {.i = JBM_8xF32_BITS_SIGN };
  return _mm256_xor_ps (x, y.x);
}

/**
 * Function to calculate the multiplicative inverse value of a __m256 vector.
 *
 * \return reciprocal value vector (__m256).
 */
static inline __m256
jbm_8xf32_reciprocal (const __m256 x)   ///< __m256 vector.
{
  return _mm256_div_ps (_mm256_set1_ps (1.f), x);
}

/**
 * Function to calculate the double of a __m256 vector.
 *
 * \return __m256 double.
 */
static inline __m256
jbm_8xf32_dbl (const __m256 x)  ///< __m256d vector.
{
  return _mm256_add_ps (x, x);
}

/**
 * Function to calculate the square of the components of a __m256 vector.
 *
 * \return __m256 vector square.
 */
static inline __m256
jbm_8xf32_sqr (const __m256 x)  ///< __m256 vector.
{
  return _mm256_mul_ps (x, x);
}

/**
 * Function to calculate the sign of a __m256 vector.
 *
 * \return sign vector (__m256).
 */
static inline __m256
jbm_8xf32_sign (const __m256 x) ///< __m256 vector.
{
  const JBM8xF32 s = {.i = JBM_8xF32_BITS_SIGN };
  const JBM8xF32 o = {.i = JBM_8xF32_BITS_1 };
  return _mm256_or_ps (_mm256_and_ps (x, s.x), o.x);
}

/**
 * Function to calculate the absolute value of a __m256 vector.
 *
 * \return absolute value vector (__m256).
 */
static inline __m256
jbm_8xf32_abs (const __m256 x)  ///< __m256 vector.
{
  const JBM8xF32 y = {.i = JBM_8xF32_BITS_SIGN };
  return _mm256_andnot_ps (y.x, x);
}

/**
 * Function to copy the sign of a __m256 vector to another __m256 vector.
 *
 * \return __m256 vector with magnitud of 1st vector and sign of 2nd vector.
 */
static inline __m256
jbm_8xf32_copysign (const __m256 x,
///< __m256 vector to preserve magnitude.
                    const __m256 y)     ///< __m256 vector to preserve sign.
{
  const JBM8xF32 m = {.i = JBM_8xF32_BITS_SIGN };
  return _mm256_or_ps (jbm_8xf32_abs (x), _mm256_and_ps (y, m.x));
}

/**
 * Function to calculate the hypot function (__m256).
 *
 * \return function value vector (__m256).
 */
static inline __m256
jbm_8xf32_hypot (const __m256 x,        ///< 1st __m256 vector.
                 const __m256 y)        ///< 2nd __m256 vector.
{
  const __m256 vinf = _mm256_set1_ps (INFINITY);
  const __m256 ax = jbm_8xf32_abs (x);
  const __m256 ay = jbm_8xf32_abs (y);
  const __m256 a = _mm256_max_ps (ax, ay);
  const __m256 b = _mm256_min_ps (ax, ay);
  const __m256 t
    = _mm256_andnot_ps (_mm256_cmp_ps (a, _mm256_setzero_ps (), _CMP_EQ_OQ),
                        _mm256_div_ps (b, a));
  return
    _mm256_blendv_ps
    (_mm256_blendv_ps
     (_mm256_mul_ps (a,
                     _mm256_sqrt_ps (_mm256_fmadd_ps (t, t,
                                                      _mm256_set1_ps (1.f)))),
      _mm256_add_ps (ax, ay), _mm256_cmp_ps (ax, ay, _CMP_UNORD_Q)), vinf,
     _mm256_or_ps (_mm256_cmp_ps (ax, vinf, _CMP_EQ_OQ),
                   _mm256_cmp_ps (ay, vinf, _CMP_EQ_OQ)));
}

/**
 * Function to calculate the rest of a division (__m256).
 *
 * \return rest value vector (in [0,|divisor|) interval).
 */
static inline __m256
jbm_8xf32_mod (const __m256 x,  ///< dividend (__m256).
               const __m256 d)  ///< divisor (__m256).
{
  const __m256 r = _mm256_floor_ps (_mm256_div_ps (x, d));
  __m256 rem = _mm256_fnmadd_ps (d, r, x);
  rem
    = _mm256_add_ps (rem,
                     _mm256_and_ps (d, _mm256_cmp_ps (rem, _mm256_setzero_ps (),
                                    _CMP_LT_OQ)));
  rem = _mm256_andnot_ps (_mm256_cmp_ps (rem, d, _CMP_EQ_OQ), rem);
  return
    _mm256_blendv_ps (rem, _mm256_mul_ps (_mm256_set1_ps (0.5f), d),
                      _mm256_cmp_ps (jbm_8xf32_abs (r),
                                     _mm256_set1_ps (0x1p23f), _CMP_GT_OQ));
}

/**
 * Function to implement the standard frexp function (__m256).
 *
 * \return normalized fraction value in [1/2,1) (__m256).
 */
static inline __m256
jbm_8xf32_frexp (const __m256 x,        ///< __m256 vector.
                 __m256i *e)    ///< pointer to the extracted exponents vector.
{
#if JBM_AVX512
  const __mmask8 is_special = _mm256_fpclass_ps_mask (x, 0x9f);
  const __m256 m = _mm256_getmant_ps (x, _MM_MANT_NORM_p5_1, _MM_MANT_SIGN_src);
  const __m256 exp = _mm256_add_ps (_mm256_getexp_ps (x), _mm256_set1_ps (1.f));
  *e = _mm256_maskz_cvtps_epi32 (~is_special, exp);
  return _mm256_mask_mov_ps (m, is_special, x);
#else
  const __m256i zi = _mm256_setzero_si256 ();
  const __m256i vbias = _mm256_set1_epi32 ((int32_t) (JBM_F32_BIAS << 23u));
  JBM8xF32 y;
  __m256i exp, is_sub, is_finite;
  // y=abs(x)
  y.x = jbm_8xf32_abs (x);
  // mask
  is_finite
    = _mm256_cmpgt_epi32
    (_mm256_set1_epi32 ((int32_t)
                        ((JBM_F32_BITS_EXPONENT - 1u) ^ JBM_F32_BITS_SIGN)),
     _mm256_xor_si256 (_mm256_sub_epi32 (y.i, _mm256_set1_epi32 (1)),
                       JBM_8xF32_BITS_SIGN));
  // extract exponent
  exp = _mm256_srli_epi32 (y.i, 23);
  // subnormals
  is_sub = _mm256_and_si256 (is_finite, _mm256_cmpeq_epi32 (exp, zi));
  y.x = _mm256_blendv_ps (y.x,
                          _mm256_mul_ps (y.x, _mm256_set1_ps (0x1p23f)),
                          (__m256) is_sub);
  exp = _mm256_blendv_epi8 (exp,
                            _mm256_sub_epi32 (_mm256_srli_epi32 (y.i, 23),
                                              _mm256_set1_epi32 (23)), is_sub);
  // exponent
  *e = _mm256_and_si256 (is_finite, _mm256_sub_epi32 (exp, JBM_8xF32_BIAS));
  // build mantissa in [0.5,1)
  y.i
    = _mm256_or_si256 (vbias, _mm256_and_si256 (y.i, JBM_8xF32_BITS_MANTISSA));
  y.x = jbm_8xf32_copysign (y.x, x);
  return _mm256_blendv_ps (x, y.x, (__m256) is_finite);
#endif
}

/**
 * Function to calculate the function \f$2^n\f$ with n an integer vector
 * (__m256i).
 *
 * \return function value (__m256).
 */
static inline __m256
jbm_8xf32_exp2n (const __m256i e)       ///< exponent vector (__m256i).
{
#if JBM_AVX512
  return _mm256_scalef_ps (_mm256_set1_ps (1.f), _mm256_cvtepi32_ps (e));
#else
  const __m256i v127 = _mm256_set1_epi32 (127);
  JBM8xF32 x;
  // normal and subnormal
  x.i = _mm256_blendv_epi8 (_mm256_sllv_epi32 (_mm256_set1_epi32 (1),
                                               _mm256_add_epi32
                                               (_mm256_set1_epi32 (149), e)),
                            _mm256_slli_epi32 (_mm256_add_epi32 (e, v127), 23),
                            _mm256_cmpgt_epi32 (e, _mm256_set1_epi32 (-127)));
  // zero
  x.i = _mm256_andnot_si256 (_mm256_cmpgt_epi32 (_mm256_set1_epi32 (-149), e),
                             x.i);
  // infinity
  x.i = _mm256_blendv_epi8 (x.i, JBM_8xF32_BITS_EXPONENT,
                            _mm256_cmpgt_epi32 (e, v127));
  return x.x;
#endif
}

/**
 * Function to implement the standard ldexp function (__m256).
 *
 * \return function value (__m256).
 */
static inline __m256
jbm_8xf32_ldexp (const __m256 x,        ///< __m256 vector.
                 const __m256i e)       ///< exponent vector (__m256i).
{
#if JBM_AVX512
  return _mm256_scalef_ps (x, _mm256_cvtepi32_ps (e));
#else
  const __m256i vn126 = _mm256_set1_epi32 (-126);
  const __m256i v127 = _mm256_set1_epi32 (127);
  const __m256i e1
    = _mm256_max_epi32 (_mm256_min_epi32 (_mm256_srai_epi32 (e, 1), v127),
                        vn126);
  const __m256i e2
    = _mm256_max_epi32 (_mm256_min_epi32 (_mm256_sub_epi32 (e, e1), v127),
                        vn126);
  JBM8xF32 s1, s2;
  s1.i = _mm256_slli_epi32 (_mm256_add_epi32 (e1, v127), 23);
  s2.i = _mm256_slli_epi32 (_mm256_add_epi32 (e2, v127), 23);
  return _mm256_mul_ps (_mm256_mul_ps (x, s1.x), s2.x);
#endif
}

/**
 * Function to calculate a 1st order polynomial (__m256).
 *
 * \return __m256 vector of polynomial values.
 */
static inline __m256
jbm_8xf32_polynomial_1 (const __m256 x, ///< __m256 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm256_fmadd_ps (x, _mm256_set1_ps (p[1]), _mm256_set1_ps (p[0]));
}

/**
 * Function to calculate a 2nd order polynomial (__m256).
 *
 * \return __m256 vector of polynomial values.
 */
static inline __m256
jbm_8xf32_polynomial_2 (const __m256 x, ///< __m256 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm256_fmadd_ps (x, jbm_8xf32_polynomial_1 (x, p + 1),
                          _mm256_set1_ps (p[0]));
}

/**
 * Function to calculate a 3rd order polynomial (__m256).
 *
 * \return __m256 vector of polynomial values.
 */
static inline __m256
jbm_8xf32_polynomial_3 (const __m256 x, ///< __m256 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm256_fmadd_ps (x, jbm_8xf32_polynomial_2 (x, p + 1),
                          _mm256_set1_ps (p[0]));
}

/**
 * Function to calculate a 4th order polynomial (__m256).
 *
 * \return __m256 vector of polynomial values.
 */
static inline __m256
jbm_8xf32_polynomial_4 (const __m256 x, ///< __m256 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm256_fmadd_ps (x, jbm_8xf32_polynomial_3 (x, p + 1),
                          _mm256_set1_ps (p[0]));
}

/**
 * Function to calculate a 5th order polynomial (__m256).
 *
 * \return __m256 vector of polynomial values.
 */
static inline __m256
jbm_8xf32_polynomial_5 (const __m256 x, ///< __m256 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm256_fmadd_ps (x, jbm_8xf32_polynomial_4 (x, p + 1),
                          _mm256_set1_ps (p[0]));
}

/**
 * Function to calculate a 6th order polynomial (__m256).
 *
 * \return __m256 vector of polynomial values.
 */
static inline __m256
jbm_8xf32_polynomial_6 (const __m256 x, ///< __m256 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm256_fmadd_ps (x, jbm_8xf32_polynomial_5 (x, p + 1),
                          _mm256_set1_ps (p[0]));
}

/**
 * Function to calculate a 7th order polynomial (__m256).
 *
 * \return __m256 vector of polynomial values.
 */
static inline __m256
jbm_8xf32_polynomial_7 (const __m256 x, ///< __m256 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm256_fmadd_ps (x, jbm_8xf32_polynomial_6 (x, p + 1),
                          _mm256_set1_ps (p[0]));
}

/**
 * Function to calculate a 8th order polynomial (__m256).
 *
 * \return __m256 vector of polynomial values.
 */
static inline __m256
jbm_8xf32_polynomial_8 (const __m256 x, ///< __m256 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm256_fmadd_ps (x, jbm_8xf32_polynomial_7 (x, p + 1),
                          _mm256_set1_ps (p[0]));
}

/**
 * Function to calculate a 9th order polynomial (__m256).
 *
 * \return __m256 vector of polynomial values.
 */
static inline __m256
jbm_8xf32_polynomial_9 (const __m256 x, ///< __m256 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm256_fmadd_ps (x, jbm_8xf32_polynomial_8 (x, p + 1),
                          _mm256_set1_ps (p[0]));
}

/**
 * Function to calculate a 10th order polynomial (__m256).
 *
 * \return __m256 vector of polynomial values.
 */
static inline __m256
jbm_8xf32_polynomial_10 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_fmadd_ps (x, jbm_8xf32_polynomial_9 (x, p + 1),
                          _mm256_set1_ps (p[0]));
}

/**
 * Function to calculate a 11th order polynomial (__m256).
 *
 * \return __m256 vector of polynomial values.
 */
static inline __m256
jbm_8xf32_polynomial_11 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_fmadd_ps (x, jbm_8xf32_polynomial_10 (x, p + 1),
                          _mm256_set1_ps (p[0]));
}

/**
 * Function to calculate a 12th order polynomial (__m256).
 *
 * \return __m256 vector of polynomial values.
 */
static inline __m256
jbm_8xf32_polynomial_12 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_fmadd_ps (x, jbm_8xf32_polynomial_11 (x, p + 1),
                          _mm256_set1_ps (p[0]));
}

/**
 * Function to calculate a 13th order polynomial (__m256).
 *
 * \return __m256 vector of polynomial values.
 */
static inline __m256
jbm_8xf32_polynomial_13 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_fmadd_ps (x, jbm_8xf32_polynomial_12 (x, p + 1),
                          _mm256_set1_ps (p[0]));
}

/**
 * Function to calculate a 14th order polynomial (__m256).
 *
 * \return __m256 vector of polynomial values.
 */
static inline __m256
jbm_8xf32_polynomial_14 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_fmadd_ps (x, jbm_8xf32_polynomial_13 (x, p + 1),
                          _mm256_set1_ps (p[0]));
}

/**
 * Function to calculate a 15th order polynomial (__m256).
 *
 * \return __m256 vector of polynomial values.
 */
static inline __m256
jbm_8xf32_polynomial_15 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_fmadd_ps (x, jbm_8xf32_polynomial_14 (x, p + 1),
                          _mm256_set1_ps (p[0]));
}

/**
 * Function to calculate a 16th order polynomial (__m256).
 *
 * \return __m256 vector of polynomial values.
 */
static inline __m256
jbm_8xf32_polynomial_16 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_fmadd_ps (x, jbm_8xf32_polynomial_15 (x, p + 1),
                          _mm256_set1_ps (p[0]));
}

/**
 * Function to calculate a 17th order polynomial (__m256).
 *
 * \return __m256 vector of polynomial values.
 */
static inline __m256
jbm_8xf32_polynomial_17 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_fmadd_ps (x, jbm_8xf32_polynomial_16 (x, p + 1),
                          _mm256_set1_ps (p[0]));
}

/**
 * Function to calculate a 18th order polynomial (__m256).
 *
 * \return __m256 vector of polynomial values.
 */
static inline __m256
jbm_8xf32_polynomial_18 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_fmadd_ps (x, jbm_8xf32_polynomial_17 (x, p + 1),
                          _mm256_set1_ps (p[0]));
}

/**
 * Function to calculate a 19th order polynomial (__m256).
 *
 * \return __m256 vector of polynomial values.
 */
static inline __m256
jbm_8xf32_polynomial_19 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_fmadd_ps (x, jbm_8xf32_polynomial_18 (x, p + 1),
                          _mm256_set1_ps (p[0]));
}

/**
 * Function to calculate a 20th order polynomial (__m256).
 *
 * \return __m256 vector of polynomial values.
 */
static inline __m256
jbm_8xf32_polynomial_20 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_fmadd_ps (x, jbm_8xf32_polynomial_19 (x, p + 1),
                          _mm256_set1_ps (p[0]));
}

/**
 * Function to calculate a 21th order polynomial (__m256).
 *
 * \return __m256 vector of polynomial values.
 */
static inline __m256
jbm_8xf32_polynomial_21 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_fmadd_ps (x, jbm_8xf32_polynomial_20 (x, p + 1),
                          _mm256_set1_ps (p[0]));
}

/**
 * Function to calculate a 22th order polynomial (__m256).
 *
 * \return __m256 vector of polynomial values.
 */
static inline __m256
jbm_8xf32_polynomial_22 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_fmadd_ps (x, jbm_8xf32_polynomial_21 (x, p + 1),
                          _mm256_set1_ps (p[0]));
}

/**
 * Function to calculate a 23th order polynomial (__m256).
 *
 * \return __m256 vector of polynomial values.
 */
static inline __m256
jbm_8xf32_polynomial_23 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_fmadd_ps (x, jbm_8xf32_polynomial_22 (x, p + 1),
                          _mm256_set1_ps (p[0]));
}

/**
 * Function to calculate a 24th order polynomial (__m256).
 *
 * \return __m256 vector of polynomial values.
 */
static inline __m256
jbm_8xf32_polynomial_24 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_fmadd_ps (x, jbm_8xf32_polynomial_23 (x, p + 1),
                          _mm256_set1_ps (p[0]));
}

/**
 * Function to calculate a 25th order polynomial (__m256).
 *
 * \return __m256 vector of polynomial values.
 */
static inline __m256
jbm_8xf32_polynomial_25 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_fmadd_ps (x, jbm_8xf32_polynomial_24 (x, p + 1),
                          _mm256_set1_ps (p[0]));
}

/**
 * Function to calculate a 26th order polynomial (__m256).
 *
 * \return __m256 vector of polynomial values.
 */
static inline __m256
jbm_8xf32_polynomial_26 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_fmadd_ps (x, jbm_8xf32_polynomial_25 (x, p + 1),
                          _mm256_set1_ps (p[0]));
}

/**
 * Function to calculate a 27th order polynomial (__m256).
 *
 * \return __m256 vector of polynomial values.
 */
static inline __m256
jbm_8xf32_polynomial_27 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_fmadd_ps (x, jbm_8xf32_polynomial_26 (x, p + 1),
                          _mm256_set1_ps (p[0]));
}

/**
 * Function to calculate a 28th order polynomial (__m256).
 *
 * \return __m256 vector of polynomial values.
 */
static inline __m256
jbm_8xf32_polynomial_28 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_fmadd_ps (x, jbm_8xf32_polynomial_27 (x, p + 1),
                          _mm256_set1_ps (p[0]));
}

/**
 * Function to calculate a 29th order polynomial (__m256).
 *
 * \return __m256 vector of polynomial values.
 */
static inline __m256
jbm_8xf32_polynomial_29 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_fmadd_ps (x, jbm_8xf32_polynomial_28 (x, p + 1),
                          _mm256_set1_ps (p[0]));
}

/**
 * Function to calculate a 0th+1st order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_1_0 (const __m256 x, ///< __m256 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm256_div_ps (_mm256_set1_ps (p[0]),
                        _mm256_fmadd_ps (x, _mm256_set1_ps (p[1]),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 0th+2nd order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_2_0 (const __m256 x, ///< __m256 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm256_div_ps (_mm256_set1_ps (p[0]),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_1 (x, p + 1),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+1st order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_2_1 (const __m256 x, ///< __m256 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_1 (x, p),
                        _mm256_fmadd_ps (x, _mm256_set1_ps (p[2]),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 0th+3rd order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_3_0 (const __m256 x, ///< __m256 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm256_div_ps (_mm256_set1_ps (p[0]),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_2 (x, p + 1),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 2nd+1st order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_3_1 (const __m256 x, ///< __m256 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_1 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_1 (x, p + 2),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+2nd order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_3_2 (const __m256 x, ///< __m256 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_2 (x, p),
                        _mm256_fmadd_ps (x, _mm256_set1_ps (p[3]),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 0th+4th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_4_0 (const __m256 x, ///< __m256 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm256_div_ps (_mm256_set1_ps (p[0]),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_3 (x, p + 1),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+3rd order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_4_1 (const __m256 x, ///< __m256 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_1 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_2 (x, p + 2),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 2nd+2nd order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_4_2 (const __m256 x, ///< __m256 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_2 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_1 (x, p + 3),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+3rd order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_4_3 (const __m256 x, ///< __m256 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_3 (x, p),
                        _mm256_fmadd_ps (x, _mm256_set1_ps (p[4]),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 0th+5th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_5_0 (const __m256 x, ///< __m256 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm256_div_ps (_mm256_set1_ps (p[0]),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_4 (x, p + 1),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+4th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_5_1 (const __m256 x, ///< __m256 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_1 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_3 (x, p + 2),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 2nd+3rd order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_5_2 (const __m256 x, ///< __m256 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_2 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_2 (x, p + 3),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 3rd+2nd order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_5_3 (const __m256 x, ///< __m256 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_3 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_1 (x, p + 4),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+4th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_5_4 (const __m256 x, ///< __m256 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_4 (x, p),
                        _mm256_fmadd_ps (x, _mm256_set1_ps (p[5]),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 0th+6th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_6_0 (const __m256 x, ///< __m256 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm256_div_ps (_mm256_set1_ps (p[0]),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_5 (x, p + 1),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+5th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_6_1 (const __m256 x, ///< __m256 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_1 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_4 (x, p + 2),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 2nd+4th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_6_2 (const __m256 x, ///< __m256 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_2 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_3 (x, p + 3),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 3rd+3rd order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_6_3 (const __m256 x, ///< __m256 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_3 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_2 (x, p + 4),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 4th+2nd order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_6_4 (const __m256 x, ///< __m256 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_4 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_1 (x, p + 5),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+5th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_6_5 (const __m256 x, ///< __m256 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_5 (x, p),
                        _mm256_fmadd_ps (x, _mm256_set1_ps (p[6]),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 0th+7th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_7_0 (const __m256 x, ///< __m256 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm256_div_ps (_mm256_set1_ps (p[0]),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_6 (x, p + 1),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+6th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_7_1 (const __m256 x, ///< __m256 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_1 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_5 (x, p + 2),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 2nd+5th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_7_2 (const __m256 x, ///< __m256 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_2 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_4 (x, p + 3),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 3rd+4th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_7_3 (const __m256 x, ///< __m256 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_3 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_3 (x, p + 4),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 4th+3rd order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_7_4 (const __m256 x, ///< __m256 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_4 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_2 (x, p + 5),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 5th+2nd order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_7_5 (const __m256 x, ///< __m256 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_5 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_1 (x, p + 6),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+6th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_7_6 (const __m256 x, ///< __m256 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_6 (x, p),
                        _mm256_fmadd_ps (x, _mm256_set1_ps (p[7]),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 0th+8th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_8_0 (const __m256 x, ///< __m256 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm256_div_ps (_mm256_set1_ps (p[0]),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_7 (x, p + 1),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+7th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_8_1 (const __m256 x, ///< __m256 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_1 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_6 (x, p + 2),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 2nd+6th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_8_2 (const __m256 x, ///< __m256 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_2 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_5 (x, p + 3),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 3rd+5th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_8_3 (const __m256 x, ///< __m256 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_3 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_4 (x, p + 4),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 4th+4th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_8_4 (const __m256 x, ///< __m256 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_4 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_3 (x, p + 5),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 5th+3rd order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_8_5 (const __m256 x, ///< __m256 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_5 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_2 (x, p + 6),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 6th+2nd order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_8_6 (const __m256 x, ///< __m256 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_6 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_1 (x, p + 7),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+7th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_8_7 (const __m256 x, ///< __m256 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_7 (x, p),
                        _mm256_fmadd_ps (x, _mm256_set1_ps (p[8]),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 0th+9th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_9_0 (const __m256 x, ///< __m256 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm256_div_ps (_mm256_set1_ps (p[0]),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_8 (x, p + 1),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+8th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_9_1 (const __m256 x, ///< __m256 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_1 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_7 (x, p + 2),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 2nd+7th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_9_2 (const __m256 x, ///< __m256 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_2 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_6 (x, p + 3),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 3rd+6th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_9_3 (const __m256 x, ///< __m256 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_3 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_5 (x, p + 4),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 4th+5th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_9_4 (const __m256 x, ///< __m256 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_4 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_4 (x, p + 5),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 5th+4th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_9_5 (const __m256 x, ///< __m256 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_5 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_3 (x, p + 6),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 6th+3rd order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_9_6 (const __m256 x, ///< __m256 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_6 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_2 (x, p + 7),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 7th+2nd order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_9_7 (const __m256 x, ///< __m256 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_7 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_1 (x, p + 8),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+8th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_9_8 (const __m256 x, ///< __m256 vector.
                        const float *p) ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_8 (x, p),
                        _mm256_fmadd_ps (x, _mm256_set1_ps (p[9]),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 0th+10th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_10_0 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (_mm256_set1_ps (p[0]),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_9 (x, p + 1),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+9th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_10_1 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_1 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_8 (x, p + 2),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 2nd+8th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_10_2 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_2 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_7 (x, p + 3),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 3rd+7th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_10_3 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_3 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_6 (x, p + 4),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 4th+6th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_10_4 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_4 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_5 (x, p + 5),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 5th+5th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_10_5 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_5 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_4 (x, p + 6),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 6th+4th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_10_6 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_6 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_3 (x, p + 7),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 7th+3rd order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_10_7 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_7 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_2 (x, p + 8),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 8th+2nd order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_10_8 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_8 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_1 (x, p + 9),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+9th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_10_9 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_9 (x, p),
                        _mm256_fmadd_ps (x, _mm256_set1_ps (p[10]),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 0th+11th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_11_0 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (_mm256_set1_ps (p[0]),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_10 (x, p + 1),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+10th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_11_1 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_1 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_9 (x, p + 2),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 2nd+9th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_11_2 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_2 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_8 (x, p + 3),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 3rd+8th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_11_3 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_3 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_7 (x, p + 4),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 4th+7th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_11_4 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_4 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_6 (x, p + 5),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 5th+6th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_11_5 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_5 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_5 (x, p + 6),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 6th+5th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_11_6 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_6 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_4 (x, p + 7),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 7th+4th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_11_7 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_7 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_3 (x, p + 8),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 8th+3rd order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_11_8 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_8 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_2 (x, p + 9),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 9th+2nd order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_11_9 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_9 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_1 (x, p + 10),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+10th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_11_10 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_10 (x, p),
                        _mm256_fmadd_ps (x, _mm256_set1_ps (p[11]),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 0th+12th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_12_0 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (_mm256_set1_ps (p[0]),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_11 (x, p + 1),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+11th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_12_1 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_1 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_10 (x, p + 2),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 2nd+10th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_12_2 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_2 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_9 (x, p + 3),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 3rd+9th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_12_3 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_3 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_8 (x, p + 4),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 4th+8th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_12_4 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_4 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_7 (x, p + 5),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 5th+7th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_12_5 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_5 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_6 (x, p + 6),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 6th+6th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_12_6 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_6 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_5 (x, p + 7),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 7th+5th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_12_7 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_7 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_4 (x, p + 8),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 8th+4th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_12_8 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_8 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_3 (x, p + 9),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 9th+3rd order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_12_9 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_9 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_2 (x, p + 10),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 10th+2nd order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_12_10 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_10 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_1 (x, p + 11),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+11th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_12_11 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_11 (x, p),
                        _mm256_fmadd_ps (x, _mm256_set1_ps (p[12]),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 0th+13th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_13_0 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (_mm256_set1_ps (p[0]),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_12 (x, p + 1),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+12th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_13_1 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_1 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_11 (x, p + 2),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 2nd+11th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_13_2 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_2 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_10 (x, p + 3),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 3rd+10th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_13_3 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_3 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_9 (x, p + 4),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 4th+9th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_13_4 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_4 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_8 (x, p + 5),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 5th+8th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_13_5 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_5 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_7 (x, p + 6),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 6th+7th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_13_6 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_6 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_6 (x, p + 7),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 7th+6th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_13_7 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_7 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_5 (x, p + 8),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 8th+5th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_13_8 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_8 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_4 (x, p + 9),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 9th+4th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_13_9 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_9 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_3 (x, p + 10),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 10th+3rd order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_13_10 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_10 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_2 (x, p + 11),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 11th+2nd order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_13_11 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_11 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_1 (x, p + 12),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+12th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_13_12 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_12 (x, p),
                        _mm256_fmadd_ps (x, _mm256_set1_ps (p[13]),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 0th+14th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_14_0 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (_mm256_set1_ps (p[0]),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_13 (x, p + 1),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+13th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_14_1 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_1 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_12 (x, p + 2),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 2nd+12th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_14_2 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_2 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_11 (x, p + 3),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 3rd+11th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_14_3 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_3 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_10 (x, p + 4),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 4th+10th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_14_4 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_4 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_9 (x, p + 5),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 5th+9th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_14_5 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_5 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_8 (x, p + 6),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 6th+8th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_14_6 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_6 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_7 (x, p + 7),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 7th+7th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_14_7 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_7 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_6 (x, p + 8),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 8th+6th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_14_8 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_8 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_5 (x, p + 9),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 9th+5th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_14_9 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_9 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_4 (x, p + 10),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 10th+4th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_14_10 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_10 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_3 (x, p + 11),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 11th+3rd order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_14_11 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_11 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_2 (x, p + 12),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 12th+2nd order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_14_12 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_12 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_1 (x, p + 13),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+13th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_14_13 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_13 (x, p),
                        _mm256_fmadd_ps (x, _mm256_set1_ps (p[14]),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 0th+15th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_15_0 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (_mm256_set1_ps (p[0]),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_14 (x, p + 1),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+14th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_15_1 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_1 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_13 (x, p + 2),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 2nd+13th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_15_2 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_2 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_12 (x, p + 3),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 3rd+12th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_15_3 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_3 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_11 (x, p + 4),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 4th+11th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_15_4 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_4 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_10 (x, p + 5),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 5th+10th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_15_5 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_5 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_9 (x, p + 6),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 6th+9th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_15_6 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_6 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_8 (x, p + 7),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 7th+8th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_15_7 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_7 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_7 (x, p + 8),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 8th+7th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_15_8 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_8 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_6 (x, p + 9),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 9th+6th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_15_9 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_9 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_5 (x, p + 10),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 10th+5th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_15_10 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_10 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_4 (x, p + 11),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 11th+4th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_15_11 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_11 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_3 (x, p + 12),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 12th+3rd order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_15_12 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_12 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_2 (x, p + 13),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 13th+2nd order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_15_13 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_13 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_1 (x, p + 14),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+14th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_15_14 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_14 (x, p),
                        _mm256_fmadd_ps (x, _mm256_set1_ps (p[15]),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 0th+16th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_16_0 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (_mm256_set1_ps (p[0]),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_15 (x, p + 1),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+15th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_16_1 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_1 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_14 (x, p + 2),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 2nd+14th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_16_2 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_2 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_13 (x, p + 3),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 3rd+13th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_16_3 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_3 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_12 (x, p + 4),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 4th+12th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_16_4 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_4 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_11 (x, p + 5),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 5th+11th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_16_5 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_5 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_10 (x, p + 6),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 6th+10th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_16_6 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_6 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_9 (x, p + 7),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 7th+9th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_16_7 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_7 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_8 (x, p + 8),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 8th+8th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_16_8 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_8 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_7 (x, p + 9),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 9th+7th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_16_9 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_9 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_6 (x, p + 10),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 10th+6th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_16_10 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_10 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_5 (x, p + 11),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 11th+5th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_16_11 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_11 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_4 (x, p + 12),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 12th+4th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_16_12 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_12 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_3 (x, p + 13),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 13th+3rd order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_16_13 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_13 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_2 (x, p + 14),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 14th+2nd order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_16_14 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_14 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_1 (x, p + 15),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+15th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_16_15 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_15 (x, p),
                        _mm256_fmadd_ps (x, _mm256_set1_ps (p[16]),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 0th+17th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_17_0 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (_mm256_set1_ps (p[0]),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_16 (x, p + 1),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+16th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_17_1 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_1 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_15 (x, p + 2),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 2nd+15th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_17_2 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_2 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_14 (x, p + 3),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 3rd+14th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_17_3 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_3 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_13 (x, p + 4),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 4th+13th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_17_4 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_4 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_12 (x, p + 5),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 5th+12th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_17_5 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_5 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_11 (x, p + 6),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 6th+11th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_17_6 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_6 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_10 (x, p + 7),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 7th+10th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_17_7 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_7 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_9 (x, p + 8),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 8th+9th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_17_8 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_8 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_8 (x, p + 9),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 9th+8th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_17_9 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_9 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_7 (x, p + 10),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 10th+7th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_17_10 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_10 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_6 (x, p + 11),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 11th+6th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_17_11 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_11 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_5 (x, p + 12),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 12th+5th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_17_12 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_12 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_4 (x, p + 13),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 13th+4th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_17_13 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_13 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_3 (x, p + 14),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 14th+3rd order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_17_14 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_14 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_2 (x, p + 15),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 15th+2nd order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_17_15 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_15 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_1 (x, p + 16),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+16th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_17_16 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_16 (x, p),
                        _mm256_fmadd_ps (x, _mm256_set1_ps (p[17]),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 0th+18th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_18_0 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (_mm256_set1_ps (p[0]),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_17 (x, p + 1),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+17th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_18_1 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_1 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_16 (x, p + 2),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 2nd+16th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_18_2 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_2 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_15 (x, p + 3),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 3rd+15th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_18_3 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_3 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_14 (x, p + 4),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 4th+14th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_18_4 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_4 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_13 (x, p + 5),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 5th+13th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_18_5 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_5 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_12 (x, p + 6),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 6th+12th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_18_6 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_6 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_11 (x, p + 7),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 7th+11th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_18_7 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_7 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_10 (x, p + 8),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 8th+10th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_18_8 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_8 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_9 (x, p + 9),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 9th+9th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_18_9 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_9 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_8 (x, p + 10),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 10th+8th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_18_10 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_10 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_7 (x, p + 11),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 11th+7th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_18_11 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_11 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_6 (x, p + 12),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 12th+6th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_18_12 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_12 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_5 (x, p + 13),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 13th+5th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_18_13 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_13 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_4 (x, p + 14),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 14th+4th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_18_14 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_14 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_3 (x, p + 15),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 15th+3rd order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_18_15 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_15 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_2 (x, p + 16),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 16th+2nd order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_18_16 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_16 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_1 (x, p + 17),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+17th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_18_17 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_17 (x, p),
                        _mm256_fmadd_ps (x, _mm256_set1_ps (p[18]),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 0th+19th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_19_0 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (_mm256_set1_ps (p[0]),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_18 (x, p + 1),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+18th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_19_1 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_1 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_17 (x, p + 2),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 2nd+17th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_19_2 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_2 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_16 (x, p + 3),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 3rd+16th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_19_3 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_3 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_15 (x, p + 4),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 4th+15th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_19_4 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_4 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_14 (x, p + 5),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 5th+14th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_19_5 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_5 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_13 (x, p + 6),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 6th+13th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_19_6 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_6 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_12 (x, p + 7),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 7th+12th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_19_7 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_7 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_11 (x, p + 8),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 8th+11th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_19_8 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_8 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_10 (x, p + 9),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 9th+10th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_19_9 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_9 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_9 (x, p + 10),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 10th+9th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_19_10 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_10 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_8 (x, p + 11),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 11th+8th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_19_11 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_11 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_7 (x, p + 12),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 12th+7th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_19_12 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_12 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_6 (x, p + 13),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 13th+6th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_19_13 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_13 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_5 (x, p + 14),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 14th+5th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_19_14 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_14 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_4 (x, p + 15),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 15th+4th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_19_15 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_15 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_3 (x, p + 16),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 16th+3rd order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_19_16 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_16 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_2 (x, p + 17),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 17th+2nd order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_19_17 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_17 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_1 (x, p + 18),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+18th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_19_18 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_18 (x, p),
                        _mm256_fmadd_ps (x, _mm256_set1_ps (p[19]),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 0th+20th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_20_0 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (_mm256_set1_ps (p[0]),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_19 (x, p + 1),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+19th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_20_1 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_1 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_18 (x, p + 2),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 2nd+18th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_20_2 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_2 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_17 (x, p + 3),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 3rd+17th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_20_3 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_3 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_16 (x, p + 4),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 4th+16th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_20_4 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_4 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_15 (x, p + 5),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 5th+15th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_20_5 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_5 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_14 (x, p + 6),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 6th+14th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_20_6 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_6 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_13 (x, p + 7),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 7th+13th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_20_7 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_7 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_12 (x, p + 8),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 8th+12th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_20_8 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_8 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_11 (x, p + 9),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 9th+11th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_20_9 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_9 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_10 (x, p + 10),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 10th+10th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_20_10 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_10 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_9 (x, p + 11),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 11th+9th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_20_11 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_11 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_8 (x, p + 12),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 12th+8th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_20_12 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_12 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_7 (x, p + 13),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 13th+7th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_20_13 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_13 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_6 (x, p + 14),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 14th+6th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_20_14 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_14 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_5 (x, p + 15),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 15th+5th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_20_15 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_15 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_4 (x, p + 16),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 16th+4th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_20_16 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_16 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_3 (x, p + 17),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 17th+3rd order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_20_17 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_17 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_2 (x, p + 18),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 18th+2nd order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_20_18 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_18 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_1 (x, p + 19),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+19th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_20_19 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_19 (x, p),
                        _mm256_fmadd_ps (x, _mm256_set1_ps (p[20]),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 0th+21th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_21_0 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (_mm256_set1_ps (p[0]),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_20 (x, p + 1),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+20th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_21_1 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_1 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_19 (x, p + 2),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 2nd+19th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_21_2 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_2 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_18 (x, p + 3),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 3rd+18th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_21_3 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_3 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_17 (x, p + 4),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 4th+17th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_21_4 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_4 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_16 (x, p + 5),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 5th+16th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_21_5 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_5 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_15 (x, p + 6),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 6th+15th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_21_6 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_6 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_14 (x, p + 7),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 7th+14th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_21_7 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_7 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_13 (x, p + 8),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 8th+13th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_21_8 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_8 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_12 (x, p + 9),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 9th+12th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_21_9 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_9 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_11 (x, p + 10),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 10th+11th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_21_10 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_10 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_10 (x, p + 11),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 11th+10th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_21_11 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_11 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_9 (x, p + 12),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 12th+9th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_21_12 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_12 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_8 (x, p + 13),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 13th+8th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_21_13 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_13 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_7 (x, p + 14),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 14th+7th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_21_14 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_14 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_6 (x, p + 15),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 15th+6th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_21_15 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_15 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_5 (x, p + 16),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 16th+5th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_21_16 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_16 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_4 (x, p + 17),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 17th+4th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_21_17 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_17 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_3 (x, p + 18),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 18th+3rd order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_21_18 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_18 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_2 (x, p + 19),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 19th+2nd order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_21_19 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_19 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_1 (x, p + 20),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+20th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_21_20 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_20 (x, p),
                        _mm256_fmadd_ps (x, _mm256_set1_ps (p[21]),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 0th+22th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_22_0 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (_mm256_set1_ps (p[0]),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_21 (x, p + 1),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+21th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_22_1 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_1 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_20 (x, p + 2),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 2nd+20th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_22_2 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_2 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_19 (x, p + 3),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 3rd+19th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_22_3 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_3 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_18 (x, p + 4),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 4th+18th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_22_4 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_4 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_17 (x, p + 5),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 5th+17th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_22_5 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_5 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_16 (x, p + 6),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 6th+16th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_22_6 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_6 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_15 (x, p + 7),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 7th+15th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_22_7 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_7 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_14 (x, p + 8),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 8th+14th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_22_8 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_8 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_13 (x, p + 9),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 9th+13th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_22_9 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_9 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_12 (x, p + 10),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 10th+12th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_22_10 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_10 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_11 (x, p + 11),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 11th+11th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_22_11 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_11 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_10 (x, p + 12),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 12th+10th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_22_12 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_12 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_9 (x, p + 13),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 13th+9th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_22_13 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_13 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_8 (x, p + 14),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 14th+8th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_22_14 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_14 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_7 (x, p + 15),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 15th+7th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_22_15 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_15 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_6 (x, p + 16),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 16th+6th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_22_16 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_16 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_5 (x, p + 17),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 17th+5th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_22_17 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_17 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_4 (x, p + 18),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 18th+4th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_22_18 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_18 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_3 (x, p + 19),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 19th+3rd order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_22_19 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_19 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_2 (x, p + 20),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 20th+2nd order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_22_20 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_20 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_1 (x, p + 21),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+21th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_22_21 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_21 (x, p),
                        _mm256_fmadd_ps (x, _mm256_set1_ps (p[22]),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 0th+23th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_23_0 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (_mm256_set1_ps (p[0]),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_22 (x, p + 1),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+22th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_23_1 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_1 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_21 (x, p + 2),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 2nd+21th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_23_2 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_2 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_20 (x, p + 3),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 3rd+20th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_23_3 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_3 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_19 (x, p + 4),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 4th+19th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_23_4 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_4 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_18 (x, p + 5),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 5th+18th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_23_5 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_5 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_17 (x, p + 6),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 6th+17th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_23_6 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_6 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_16 (x, p + 7),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 7th+16th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_23_7 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_7 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_15 (x, p + 8),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 8th+15th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_23_8 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_8 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_14 (x, p + 9),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 9th+14th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_23_9 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_9 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_13 (x, p + 10),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 10th+13th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_23_10 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_10 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_12 (x, p + 11),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 11th+12th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_23_11 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_11 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_11 (x, p + 12),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 12th+11th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_23_12 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_12 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_10 (x, p + 13),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 13th+10th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_23_13 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_13 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_9 (x, p + 14),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 14th+9th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_23_14 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_14 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_8 (x, p + 15),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 15th+8th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_23_15 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_15 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_7 (x, p + 16),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 16th+7th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_23_16 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_16 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_6 (x, p + 17),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 17th+6th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_23_17 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_17 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_5 (x, p + 18),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 18th+5th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_23_18 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_18 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_4 (x, p + 19),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 19th+4th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_23_19 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_19 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_3 (x, p + 20),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 20th+3rd order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_23_20 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_20 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_2 (x, p + 21),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 21th+2nd order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_23_21 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_21 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_1 (x, p + 22),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+22th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_23_22 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_22 (x, p),
                        _mm256_fmadd_ps (x, _mm256_set1_ps (p[23]),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 0th+24th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_24_0 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (_mm256_set1_ps (p[0]),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_23 (x, p + 1),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+23th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_24_1 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_1 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_22 (x, p + 2),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 2nd+22th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_24_2 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_2 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_21 (x, p + 3),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 3rd+21th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_24_3 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_3 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_20 (x, p + 4),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 4th+20th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_24_4 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_4 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_19 (x, p + 5),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 5th+19th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_24_5 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_5 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_18 (x, p + 6),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 6th+18th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_24_6 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_6 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_17 (x, p + 7),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 7th+17th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_24_7 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_7 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_16 (x, p + 8),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 8th+16th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_24_8 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_8 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_15 (x, p + 9),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 9th+15th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_24_9 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_9 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_14 (x, p + 10),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 10th+14th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_24_10 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_10 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_13 (x, p + 11),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 11th+13th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_24_11 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_11 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_12 (x, p + 12),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 12th+12th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_24_12 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_12 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_11 (x, p + 13),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 13th+11th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_24_13 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_13 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_10 (x, p + 14),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 14th+10th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_24_14 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_14 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_9 (x, p + 15),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 15th+9th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_24_15 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_15 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_8 (x, p + 16),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 16th+8th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_24_16 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_16 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_7 (x, p + 17),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 17th+7th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_24_17 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_17 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_6 (x, p + 18),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 18th+6th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_24_18 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_18 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_5 (x, p + 19),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 19th+5th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_24_19 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_19 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_4 (x, p + 20),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 20th+4th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_24_20 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_20 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_3 (x, p + 21),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 21th+3rd order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_24_21 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_21 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_2 (x, p + 22),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 22th+2nd order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_24_22 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_22 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_1 (x, p + 23),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+23th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_24_23 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_23 (x, p),
                        _mm256_fmadd_ps (x, _mm256_set1_ps (p[24]),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 0th+25th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_25_0 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (_mm256_set1_ps (p[0]),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_24 (x, p + 1),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+24th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_25_1 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_1 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_23 (x, p + 2),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 2nd+23th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_25_2 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_2 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_22 (x, p + 3),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 3rd+22th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_25_3 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_3 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_21 (x, p + 4),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 4th+21th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_25_4 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_4 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_20 (x, p + 5),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 5th+20th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_25_5 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_5 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_19 (x, p + 6),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 6th+19th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_25_6 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_6 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_18 (x, p + 7),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 7th+18th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_25_7 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_7 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_17 (x, p + 8),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 8th+17th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_25_8 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_8 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_16 (x, p + 9),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 9th+16th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_25_9 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_9 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_15 (x, p + 10),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 10th+15th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_25_10 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_10 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_14 (x, p + 11),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 11th+14th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_25_11 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_11 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_13 (x, p + 12),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 12th+13th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_25_12 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_12 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_12 (x, p + 13),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 13th+12th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_25_13 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_13 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_11 (x, p + 14),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 14th+11th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_25_14 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_14 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_10 (x, p + 15),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 15th+10th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_25_15 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_15 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_9 (x, p + 16),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 16th+9th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_25_16 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_16 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_8 (x, p + 17),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 17th+8th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_25_17 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_17 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_7 (x, p + 18),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 18th+7th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_25_18 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_18 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_6 (x, p + 19),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 19th+6th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_25_19 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_19 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_5 (x, p + 20),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 20th+5th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_25_20 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_20 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_4 (x, p + 21),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 21th+4th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_25_21 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_21 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_3 (x, p + 22),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 22th+3rd order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_25_22 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_22 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_2 (x, p + 23),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 23th+2nd order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_25_23 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_23 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_1 (x, p + 24),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+24th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_25_24 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_24 (x, p),
                        _mm256_fmadd_ps (x, _mm256_set1_ps (p[25]),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 0th+26th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_26_0 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (_mm256_set1_ps (p[0]),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_25 (x, p + 1),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+25th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_26_1 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_1 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_24 (x, p + 2),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 2nd+24th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_26_2 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_2 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_23 (x, p + 3),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 3rd+23th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_26_3 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_3 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_22 (x, p + 4),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 4th+22th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_26_4 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_4 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_21 (x, p + 5),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 5th+21th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_26_5 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_5 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_20 (x, p + 6),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 6th+20th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_26_6 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_6 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_19 (x, p + 7),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 7th+19th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_26_7 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_7 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_18 (x, p + 8),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 8th+18th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_26_8 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_8 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_17 (x, p + 9),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 9th+17th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_26_9 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_9 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_16 (x, p + 10),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 10th+16th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_26_10 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_10 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_15 (x, p + 11),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 11th+15th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_26_11 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_11 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_14 (x, p + 12),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 12th+14th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_26_12 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_12 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_13 (x, p + 13),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 13th+13th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_26_13 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_13 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_12 (x, p + 14),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 14th+12th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_26_14 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_14 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_11 (x, p + 15),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 15th+11th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_26_15 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_15 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_10 (x, p + 16),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 16th+10th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_26_16 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_16 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_9 (x, p + 17),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 17th+9th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_26_17 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_17 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_8 (x, p + 18),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 18th+8th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_26_18 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_18 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_7 (x, p + 19),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 19th+7th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_26_19 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_19 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_6 (x, p + 20),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 20th+6th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_26_20 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_20 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_5 (x, p + 21),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 21th+5th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_26_21 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_21 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_4 (x, p + 22),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 22th+4th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_26_22 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_22 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_3 (x, p + 23),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 23th+3rd order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_26_23 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_23 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_2 (x, p + 24),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 24th+2nd order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_26_24 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_24 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_1 (x, p + 25),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+25th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_26_25 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_25 (x, p),
                        _mm256_fmadd_ps (x, _mm256_set1_ps (p[26]),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 0th+27th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_27_0 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (_mm256_set1_ps (p[0]),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_26 (x, p + 1),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+26th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_27_1 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_1 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_25 (x, p + 2),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 2nd+25th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_27_2 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_2 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_24 (x, p + 3),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 3rd+24th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_27_3 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_3 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_23 (x, p + 4),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 4th+23th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_27_4 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_4 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_22 (x, p + 5),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 5th+22th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_27_5 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_5 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_21 (x, p + 6),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 6th+21th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_27_6 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_6 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_20 (x, p + 7),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 7th+20th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_27_7 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_7 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_19 (x, p + 8),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 8th+19th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_27_8 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_8 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_18 (x, p + 9),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 9th+18th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_27_9 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_9 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_17 (x, p + 10),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 10th+17th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_27_10 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_10 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_16 (x, p + 11),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 11th+16th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_27_11 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_11 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_15 (x, p + 12),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 12th+15th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_27_12 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_12 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_14 (x, p + 13),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 13th+14th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_27_13 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_13 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_13 (x, p + 14),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 14th+13th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_27_14 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_14 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_12 (x, p + 15),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 15th+12th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_27_15 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_15 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_11 (x, p + 16),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 16th+11th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_27_16 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_16 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_10 (x, p + 17),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 17th+10th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_27_17 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_17 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_9 (x, p + 18),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 18th+9th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_27_18 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_18 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_8 (x, p + 19),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 19th+8th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_27_19 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_19 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_7 (x, p + 20),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 20th+7th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_27_20 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_20 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_6 (x, p + 21),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 21th+6th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_27_21 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_21 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_5 (x, p + 22),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 22th+5th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_27_22 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_22 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_4 (x, p + 23),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 23th+4th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_27_23 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_23 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_3 (x, p + 24),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 24th+3rd order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_27_24 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_24 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_2 (x, p + 25),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 25th+2nd order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_27_25 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_25 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_1 (x, p + 26),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+26th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_27_26 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_26 (x, p),
                        _mm256_fmadd_ps (x, _mm256_set1_ps (p[27]),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 0th+28th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_28_0 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (_mm256_set1_ps (p[0]),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_27 (x, p + 1),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+27th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_28_1 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_1 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_26 (x, p + 2),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 2nd+26th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_28_2 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_2 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_25 (x, p + 3),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 3rd+25th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_28_3 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_3 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_24 (x, p + 4),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 4th+24th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_28_4 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_4 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_23 (x, p + 5),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 5th+23th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_28_5 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_5 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_22 (x, p + 6),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 6th+22th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_28_6 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_6 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_21 (x, p + 7),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 7th+21th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_28_7 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_7 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_20 (x, p + 8),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 8th+20th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_28_8 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_8 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_19 (x, p + 9),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 9th+19th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_28_9 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_9 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_18 (x, p + 10),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 10th+18th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_28_10 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_10 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_17 (x, p + 11),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 11th+17th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_28_11 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_11 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_16 (x, p + 12),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 12th+16th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_28_12 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_12 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_15 (x, p + 13),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 13th+15th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_28_13 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_13 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_14 (x, p + 14),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 14th+14th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_28_14 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_14 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_13 (x, p + 15),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 15th+13th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_28_15 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_15 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_12 (x, p + 16),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 16th+12th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_28_16 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_16 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_11 (x, p + 17),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 17th+11th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_28_17 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_17 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_10 (x, p + 18),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 18th+10th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_28_18 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_18 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_9 (x, p + 19),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 19th+9th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_28_19 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_19 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_8 (x, p + 20),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 20th+8th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_28_20 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_20 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_7 (x, p + 21),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 21th+7th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_28_21 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_21 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_6 (x, p + 22),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 22th+6th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_28_22 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_22 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_5 (x, p + 23),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 23th+5th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_28_23 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_23 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_4 (x, p + 24),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 24th+4th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_28_24 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_24 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_3 (x, p + 25),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 25th+3rd order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_28_25 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_25 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_2 (x, p + 26),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 26th+2nd order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_28_26 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_26 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_1 (x, p + 27),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+27th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_28_27 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_27 (x, p),
                        _mm256_fmadd_ps (x, _mm256_set1_ps (p[28]),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 0th+29th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_29_0 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (_mm256_set1_ps (p[0]),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_28 (x, p + 1),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+28th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_29_1 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_1 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_27 (x, p + 2),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 2nd+27th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_29_2 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_2 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_26 (x, p + 3),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 3rd+26th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_29_3 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_3 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_25 (x, p + 4),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 4th+25th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_29_4 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_4 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_24 (x, p + 5),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 5th+24th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_29_5 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_5 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_23 (x, p + 6),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 6th+23th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_29_6 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_6 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_22 (x, p + 7),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 7th+22th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_29_7 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_7 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_21 (x, p + 8),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 8th+21th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_29_8 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_8 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_20 (x, p + 9),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 9th+20th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_29_9 (const __m256 x,        ///< __m256 vector.
                         const float *p)        ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_9 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_19 (x, p + 10),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 10th+19th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_29_10 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_10 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_18 (x, p + 11),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 11th+18th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_29_11 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_11 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_17 (x, p + 12),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 12th+17th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_29_12 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_12 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_16 (x, p + 13),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 13th+16th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_29_13 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_13 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_15 (x, p + 14),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 14th+15th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_29_14 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_14 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_14 (x, p + 15),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 15th+14th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_29_15 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_15 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_13 (x, p + 16),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 16th+13th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_29_16 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_16 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_12 (x, p + 17),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 17th+12th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_29_17 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_17 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_11 (x, p + 18),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 18th+11th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_29_18 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_18 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_10 (x, p + 19),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 19th+10th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_29_19 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_19 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_9 (x, p + 20),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 20th+9th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_29_20 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_20 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_8 (x, p + 21),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 21th+8th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_29_21 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_21 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_7 (x, p + 22),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 22th+7th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_29_22 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_22 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_6 (x, p + 23),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 23th+6th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_29_23 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_23 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_5 (x, p + 24),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 24th+5th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_29_24 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_24 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_4 (x, p + 25),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 25th+4th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_29_25 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_25 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_3 (x, p + 26),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 26th+3rd order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_29_26 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_26 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_2 (x, p + 27),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 27th+2nd order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_29_27 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_27 (x, p),
                        _mm256_fmadd_ps (x, jbm_8xf32_polynomial_1 (x, p + 28),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate a 1st+28th order rational (__m256).
 *
 * \return __m256 vector of rational values.
 */
static inline __m256
jbm_8xf32_rational_29_28 (const __m256 x,       ///< __m256 vector.
                          const float *p)       ///< array of coefficients.
{
  return _mm256_div_ps (jbm_8xf32_polynomial_28 (x, p),
                        _mm256_fmadd_ps (x, _mm256_set1_ps (p[29]),
                                         _mm256_set1_ps (1.f)));
}

/**
 * Function to calculate the well-conditioned function cbrt(x) for x
 * \f$\in\left[\frac12\;,1\right]\f$ (__m256).
 *
 * \return function value (__m256).
 */
static inline __m256
jbm_8xf32_cbrtwc (const __m256 x)
                   ///< __m256 vector \f$\in\left[\frac12,\;1\right]\f$.
{
  return jbm_8xf32_rational_5_3 (x, K_CBRTWC_F32);
}

/**
 * Function to calculate the function cbrt(x) using the jbm_8xf32_cbrtwc
 * function (__m256).
 *
 * \return function value (__m256).
 */
static inline __m256
jbm_8xf32_cbrt (const __m256 x) ///< __m256 vector.
{
  __m256 xa, f, s;
  __m256i e, q, r;
  xa = jbm_8xf32_abs (x);
  f = jbm_8xf32_frexp (xa, &e);
  // q = floor(e / 3)
  q = _mm256_cvtps_epi32
    (_mm256_floor_ps (_mm256_mul_ps (_mm256_cvtepi32_ps (e),
                                     _mm256_set1_ps (1.f / 3.f))));
  // r = e - 3 * q
  r = _mm256_sub_epi32 (e, _mm256_add_epi32 (q, _mm256_add_epi32 (q, q)));
  s = _mm256_set1_ps (1.f);
#if JBM_AVX512
  s = _mm256_mask_blend_ps (_mm256_cmpeq_epi32_mask (r, _mm256_set1_epi32 (1)),
                            s, JBM_8xF32_CBRT2);
  s = _mm256_mask_blend_ps (_mm256_cmpeq_epi32_mask (r, _mm256_set1_epi32 (2)),
                            s, JBM_8xF32_CBRT4);
#else
  s = _mm256_blendv_ps (s, JBM_8xF32_CBRT2,
                        (__m256) _mm256_cmpeq_epi32 (r, _mm256_set1_epi32 (1)));
  s =
    _mm256_blendv_ps (s, JBM_8xF32_CBRT4,
                      (__m256) _mm256_cmpeq_epi32 (r, _mm256_set1_epi32 (2)));
#endif
  return
    _mm256_blendv_ps
    (jbm_8xf32_copysign (jbm_8xf32_ldexp (_mm256_mul_ps (jbm_8xf32_cbrtwc (f),
                                                         s), q), x), x,
     _mm256_or_ps (_mm256_cmp_ps (xa, _mm256_setzero_ps (), _CMP_EQ_OQ),
                   _mm256_or_ps (_mm256_cmp_ps (xa,
                                                _mm256_set1_ps (INFINITY),
                                                _CMP_EQ_OQ),
                                 _mm256_cmp_ps (xa, xa, _CMP_NEQ_UQ))));
}

/**
 * Function to calculate the well-conditioned function exp2(x) for x in
 * \f$\in\left[\frac12\;,1\right]\f$ (__m256).
 *
 * \return function value.
 */
static inline __m256
jbm_8xf32_exp2wc (const __m256 x)
                  ///< __m256 vector \f$\in\left[\frac12,1\right]\f$.
{
  return jbm_8xf32_polynomial_5 (x, K_EXP2WC_F32);
}

/**
 * Function to calculate the function exp2(x) using the jbm_expwc_8xf32 and
 * jbm_8xf32_exp2n functions (__m256).
 *
 * \return function value (__m256).
 */
static inline __m256
jbm_8xf32_exp2 (const __m256 x) ///< __m256 vector.
{
#if JBM_AVX512
  const __m256 y = _mm256_floor_ps (x);
  return
    _mm256_scalef_ps
    (jbm_8xf32_exp2wc
     (_mm256_mask_mov_ps (_mm256_sub_ps (x, y),
                          _mm256_cmp_ps_mask (jbm_8xf32_abs (y),
                                              _mm256_set1_ps (INFINITY),
                                              _CMP_EQ_OQ),
                          _mm256_setzero_ps ())), y);
#else
  const __m256 y = _mm256_floor_ps (x);
  return
    _mm256_mul_ps
    (jbm_8xf32_exp2n
     (_mm256_cvtps_epi32 (_mm256_max_ps (_mm256_min_ps (y,
                                                        _mm256_set1_ps (128.f)),
                                         _mm256_set1_ps (-150.f)))),
     jbm_8xf32_exp2wc
     (_mm256_andnot_ps (_mm256_cmp_ps (jbm_8xf32_abs (y),
                                       _mm256_set1_ps (INFINITY), _CMP_EQ_OQ),
                        _mm256_sub_ps (x, y))));
#endif
}

/**
 * Function to calculate the function exp(x) using the jbm_8xf32_exp2 function
 * (__m256).
 *
 * \return function value.
 */
static inline __m256
jbm_8xf32_exp (const __m256 x)  ///< __m256 vector.
{
  return jbm_8xf32_exp2 (_mm256_mul_ps (x, _mm256_set1_ps (M_LOG2Ef)));
}

/**
 * Function to calculate the function exp10(x) using the jbm_8xf32_exp2
 * function (__m256).
 *
 * \return function value.
 */
static inline __m256
jbm_8xf32_exp10 (const __m256 x)        ///< __m256 vector.
{
  return jbm_8xf32_exp2 (_mm256_mul_ps (x, _mm256_set1_ps (JBM_LOG2_10f)));
}

/**
 * Function to calculate the well-conditioned function expm1(x) for
 * \f$x\in\left[-\log(2)/2,\log(2)/2\right]\f$ (__m256).
 *
 * \return function value (__m256).
 */
static inline __m256
jbm_8xf32_expm1wc (const __m256 x)
///< __m256 vector \f$\in\left[-\log(2)/2,\log(2)/2\right]\f$.
{
  const float a1 = K_EXPM1WC_F32[0];
  const float b1 = K_EXPM1WC_F32[1];
  const float b2 = K_EXPM1WC_F32[2];
  const float b4 = K_EXPM1WC_F32[3];
  __m256 x2;
  x2 = jbm_8xf32_sqr (x);
  x2 = _mm256_fmadd_ps (x2, _mm256_set1_ps (b4), _mm256_set1_ps (b2));
  x2 = _mm256_fmadd_ps (x2, x, _mm256_set1_ps (b1));
  x2 = _mm256_fmadd_ps (x2, x, _mm256_set1_ps (1.f));
  return _mm256_mul_ps (x, _mm256_div_ps (_mm256_set1_ps (a1), x2));
}

/**
 * Function to calculate the function expm1(x) using the jbm_8xf32_expm1wc and
 * jbm_8xf32_exp functions (__m256).
 *
 * \return function value (__m256).
 */
static inline __m256
jbm_8xf32_expm1 (const __m256 x)        ///< __m128 vector.
{
  return
    _mm256_blendv_ps (_mm256_sub_ps (jbm_8xf32_exp (x), _mm256_set1_ps (1.f)),
                      jbm_8xf32_expm1wc (x),
                      _mm256_cmp_ps (jbm_8xf32_abs (x),
                                     _mm256_set1_ps (M_LN2f / 2.f),
                                     _CMP_LT_OS));
}

/**
 * Function to calculate the well-conditioned function log2(x) for x in
 * \f$[\sqrt{0.5}-1,\sqrt{2}-1]\f$ (__m256).
 *
 * \return function value (__m256).
 */
static inline __m256
jbm_8xf32_log2wc (const __m256 x)       ///< __m256 vector.
{
  return _mm256_mul_ps (x, jbm_8xf32_rational_5_2 (x, K_LOG2WC_F32));
}

/**
 * Function to calculate the function log2(x) using jbm_8xf32_log2wc and
 * jbm_8xf32_frexp (__m256).
 *
 * \return function value (__m256).
 */
static inline __m256
jbm_8xf32_log2 (const __m256 x) ///< __m256 vector.
{
  const __m256 v1 = _mm256_set1_ps (1.f);
  const __m256 z = _mm256_setzero_ps ();
#if JBM_AVX512
  __m256 e = _mm256_getexp_ps (x);
  __m256 m = _mm256_getmant_ps (x, _MM_MANT_NORM_1_2, _MM_MANT_SIGN_zero);
  const __mmask8
    gt = _mm256_cmp_ps_mask (m, _mm256_set1_ps (M_SQRT2f), _CMP_GT_OQ);
  m = _mm256_mask_mul_ps (m, gt, m, _mm256_set1_ps (0.5f));
  e = _mm256_mask_add_ps (e, gt, e, v1);
  const __m256 y
    = _mm256_mask_mov_ps (_mm256_add_ps (jbm_8xf32_log2wc (_mm256_sub_ps (m,
                                                                          v1)),
                                         e),
                         _mm256_cmp_ps_mask (x, z, _CMP_EQ_OQ),
                         _mm256_set1_ps (-INFINITY));
  return _mm256_mask_mov_ps (y, _mm256_cmp_ps_mask (x, z, _CMP_LT_OQ),
                          _mm256_set1_ps (NAN));
#else
  __m256 y;
  __m256i e;
  y = jbm_8xf32_frexp (x, &e);
  const __m256 m = _mm256_cmp_ps (y, _mm256_set1_ps (M_SQRT1_2f), _CMP_LT_OQ);
  y = _mm256_add_ps (y, _mm256_and_ps (m, y));
  e = _mm256_add_epi32 (e, (__m256i) m);
  y = _mm256_add_ps (jbm_8xf32_log2wc (_mm256_sub_ps (y, v1)),
                     _mm256_cvtepi32_ps (e));
  y = _mm256_blendv_ps (y, _mm256_set1_ps (-INFINITY),
                        _mm256_cmp_ps (x, z, _CMP_EQ_OQ));
  y = _mm256_blendv_ps (y, _mm256_set1_ps (NAN),
                        _mm256_cmp_ps (x, z, _CMP_LT_OQ));
  return
    _mm256_blendv_ps (y, x,
                      _mm256_or_ps (_mm256_cmp_ps (x, x, _CMP_UNORD_Q),
                                    _mm256_cmp_ps (x, _mm256_set1_ps (INFINITY),
                                                   _CMP_EQ_OQ));
#endif
}

/**
 * Function to calculate the function log(x) using jbm_8xf32_log2 (__m256).
 *
 * \return function value (__m256).
 */
static inline __m256
jbm_8xf32_log (const __m256 x)  ///< __m256 vector.
{
  return _mm256_mul_ps (jbm_8xf32_log2 (x), _mm256_set1_ps (M_LN2f));
}

/**
 * Function to calculate the function log10(x) using jbm_8xf32_log2.
 *
 * \return function value (__m256).
 */
static inline __m256
jbm_8xf32_log10 (const __m256 x)        ///< __m256 vector.
{
  return _mm256_mul_ps (jbm_8xf32_log2 (x), _mm256_set1_ps (JBM_LOG10_2f));
}

/**
 * Function to calculate the function log2(1+x) using jbm_8xf32_log2wc
 * (__m256).
 *
 * \return function value (__m256).
 */
static inline __m256
jbm_8xf32_log2p1 (const __m256 x)
{
  const __m256 v1 = _mm256_set1_ps (1.f);
  const __m256 vm1 = _mm256_set1_ps (-1.f);
#if JBM_AVX512
  const __mmask8 in_wc
    = _mm256_cmp_ps_mask (x, _mm256_set1_ps (M_SQRT1_2f - 1.f), _CMP_GE_OQ)
    & _mm256_cmp_ps_mask (x, _mm256_set1_ps (M_SQRT2f - 1.f), _CMP_LE_OQ);
  const __mmask8 huge
    = _mm256_cmp_ps_mask (x, _mm256_set1_ps (0x1p24f), _CMP_GT_OQ);
  const __m256 u = _mm256_mask_add_ps (x, ~huge, x, v1);
  __m256 e = _mm256_maskz_getexp_ps (~in_wc, u);
  __m256 m = _mm256_getmant_ps (u, _MM_MANT_NORM_1_2, _MM_MANT_SIGN_zero);
  const __mmask8
    gt = _mm256_cmp_ps_mask (m, _mm256_set1_ps (M_SQRT2f), _CMP_GT_OQ);
  m = _mm256_mask_mul_ps (m, gt, m, _mm256_set1_ps (0.5f));
  e = _mm256_mask_add_ps (e, gt, e, v1);
  e = _mm256_maskz_mov_ps (~in_wc, e);
  const __m256 arg = _mm256_mask_blend_ps (in_wc, _mm256_sub_ps (m, v1), x);
  const __m256
    y = _mm256_mask_mov_ps (_mm256_add_ps (jbm_8xf32_log2wc (arg), e),
                         _mm256_cmp_ps_mask (x, vm1, _CMP_EQ_OQ),
                          _mm256_set1_ps (-INFINITY));
  return _mm256_mask_mov_ps (y, _mm256_cmp_ps_mask (x, vm1, _CMP_LT_OQ),
                          _mm256_set1_ps (NAN));
#else
  const __m256 in_wc
    = _mm256_and_ps (_mm256_cmp_ps (x, _mm256_set1_ps (M_SQRT1_2f - 1.f),
                                    _CMP_GE_OQ),
                     _mm256_cmp_ps (x, _mm256_set1_ps (M_SQRT2f - 1.f),
                                    _CMP_LE_OQ));
  const __m256 huge
    = _mm256_cmp_ps (x, _mm256_set1_ps (0x1p24f), _CMP_GT_OQ);
  const __m256 u = _mm256_blendv_ps (_mm256_add_ps (x, v1), x, huge);
  __m256i ei;
  __m256 m = jbm_8xf32_frexp (u, &ei);
  const __m256 lt_sqrt
    = _mm256_cmp_ps (m, _mm256_set1_ps (M_SQRT1_2f), _CMP_LT_OQ);
  m = _mm256_add_ps (m, _mm256_and_ps (m, lt_sqrt));
  ei = _mm256_add_epi32 (ei, (__m256i) lt_sqrt);
  const __m256 e = _mm256_andnot_ps (in_wc, _mm256_cvtepi32_ps (ei));
  const __m256 arg = _mm256_blendv_ps (_mm256_sub_ps (m, v1), x, in_wc);
  __m256 y = _mm256_blendv_ps (jbm_8xf32_log2wc (arg), e),
                               _mm256_set1_ps (-INFINITY),
                               _mm256_cmp_ps (x, vm1, _CMP_EQ_OQ);
  y = _mm256_blendv_ps (y, _mm256_set1_ps (NAN),
                        _mm256_cmp_ps (x, vm1, _CMP_LT_OQ));
  return
    _mm256_blendv_ps (y, x,
                      _mm256_or_ps (_mm256_cmp_ps (x, x, _CMP_UNORD_Q),
                                    _mm256_cmp_ps (x, _mm256_set1_ps (INFINITY),
                                                   _CMP_EQ_OQ)));
#endif
}

/**
 * Function to calculate the function log(1+x) from jbm_8xf32_log2p1
 * (__m256).
 *
 * \return function value (__m256).
 */
static inline __m256
jbm_8xf32_log1p (const __m256 x)
{
  return _mm256_mul_ps (jbm_8xf32_log2p1 (x), _mm256_set1_ps (M_LN2f));
}

/**
 * Function to calculate the function log10(1+x) from jbm_8xf32_log2p1
 * (__m256).
 *
 * \return function value (__m256).
 */
static inline __m256
jbm_8xf32_log10p1 (const __m256 x)
{
  return _mm256_mul_ps (jbm_8xf32_log2p1 (x), _mm256_set1_ps (JBM_LOG10_2f));
}

/**
 * Function to calculate the function x^e with e an integer number (__m256).
 *
 * \return function value (__m256) (__m256).
 */
static inline __m256
jbm_8xf32_pown (const __m256 x, ///< __m256 vector.
                const int e)    ///< exponent (int).
{
  __m256 f, xn;
  unsigned int i;
  f = _mm256_set1_ps (1.f);
  if (e < 0)
    xn = _mm256_div_ps (f, x);
  else
    xn = x;
  for (i = (unsigned int) abs (e); i; i >>= 1, xn = jbm_8xf32_sqr (xn))
    if (i & 1)
      f = _mm256_mul_ps (f, xn);
  return f;
}

/**
 * Function to calculate the function pow using the jbm_8xf32_exp2 and
 * jbm_8xf32_log2 functions (__m256).
 *
 * \return function value (__m256).
 */
static inline __m256
jbm_8xf32_pow (const __m256 x,  ///< __m256 vector.
               const __m256 e)  ///< exponent (__m256).
{
  return jbm_8xf32_exp2 (_mm256_mul_ps (e, jbm_8xf32_log2 (x)));
}

/**
 * Function to calculate the well-conditioned function tan(x) for x in
 * [-pi/4,pi/4].
 *
 * \return function value (__m256).
 */
static inline __m256
jbm_8xf32_tanwc (const __m256 x)
                  ///< __m256 vector \f$\in\left[-\pi/4,\pi/4\right]\f$.
{
  return _mm256_mul_ps (x, jbm_8xf32_rational_3_1 (jbm_8xf32_sqr (x),
                                                   K_TANWC_F32));
}

/**
 * Function to calculate the well-conditioned functions sin(x) and cos(x) for
 * x in [-pi/4,pi/4] (__m256).
 */
static inline void
jbm_8xf32_sincoswc (const __m256 x,
                    ///< __m256 vector \f$\in\left[-\pi/4,\pi/4\right]\f$.
                    __m256 *s,  ///< pointer to the sin function value (__m256).
                    __m256 *c)  ///< pointer to the cos function value (__m256).
{
  const __m256 x2 = jbm_8xf32_sqr (x);
  *s = _mm256_mul_ps (x, jbm_8xf32_polynomial_3 (x2, K_SINWC_F32));
  *c = jbm_8xf32_polynomial_3 (x2, K_COSWC_F32);
}

/**
 * Function to calculate reduction to \f$2\,\pi\f$ in trigonometric functions
 * (__m256).
 *
 * \return reduced vector (__m256).
 */
static inline __m256
jbm_8xf32_trig (const __m256 x, ///< __m256 vector.
                __m256i *q)     ///< quadrant (__m256i).
{
  const __m256 r
    = _mm256_round_ps (_mm256_mul_ps (x, _mm256_set1_ps (M_2_PIf)),
                       _MM_FROUND_TO_NEAREST_INT | _MM_FROUND_NO_EXC);
#if JBM_AVX512
  const __mmask8 m
    = _mm256_cmp_ps_mask (jbm_8xf32_abs (r), _mm256_set1_ps (0x1p22f),
                          _CMP_LE_OQ);
  const __m256 rc = _mm256_maskz_mov_ps (m, r);
  *q = _mm256_cvtps_epi32 (rc);
  return
    _mm256_maskz_mov_ps (m,
                         _mm256_fnmadd_ps (rc, JBM_8xF32_PI_2_LO,
                                           _mm256_fnmadd_ps (rc,
                                                             JBM_8xF32_PI_2_HI,
                                                             x)));
#else
  const __m256 m
    = _mm256_cmp_ps (jbm_8xf32_abs (r), _mm256_set1_ps (0x1p22f), _CMP_LE_OQ);
  const __m256 rc = _mm256_and_ps (m, r);
  *q = _mm256_cvtps_epi32 (rc);
  return
    _mm256_and_ps (m,
                   _mm256_fnmadd_ps (rc, JBM_8xF32_PI_2_LO,
                                     _mm256_fnmadd_ps (rc, JBM_8xF32_PI_2_HI,
                                                       x)));
#endif
}

/**
 * Function to calculate the function sin(x) from jbm_8xf32_sincoswc
 * approximations (__m256).
 *
 * \return function value (__m256).
 */
static inline __m256
jbm_8xf32_sin (const __m256 x)  ///< __m256 vector.
{
  __m256 s, c, y;
  __m256i q;
  jbm_8xf32_sincoswc (jbm_8xf32_trig (x, &q), &s, &c);
#if JBM_AVX512
  y = _mm256_mask_blend_ps (_mm256_test_epi32_mask (q, _mm256_set1_epi32 (1)),
                            s, c);
  y = (__m256)
    _mm256_mask_xor_epi32 ((__m256i) y,
                           _mm256_test_epi32_mask (q, _mm256_set1_epi32 (2)),
                           (__m256i) y, JBM_8xF32_BITS_SIGN);
  return _mm256_mask_mov_ps (y, _mm256_fpclass_ps_mask (x, 0x99),
                             _mm256_set1_ps (NAN));
#else
  y = _mm256_blendv_ps (s, c, (__m256) _mm256_slli_epi32 (q, 31));
  y = _mm256_xor_ps (y,
                     _mm256_and_ps ((__m256) _mm256_slli_epi32 (q, 30),
                                    _mm256_set1_ps (-0.f)));
  const __m256 diff = _mm256_sub_ps (x, x);
  return
    _mm256_blendv_ps (y, _mm256_set1_ps (NAN),
                      _mm256_cmp_ps (diff, diff, _CMP_UNORD_Q));
#endif
}

/**
 * Function to calculate the function cos(x) from jbm_8xf32_sincoswc
 * approximations (__m256).
 *
 * \return function value (__m256).
 */
static inline __m256
jbm_8xf32_cos (const __m256 x)  ///< __m256 vector.
{
  __m256 s, c, y;
  __m256i q;
  jbm_8xf32_sincoswc (jbm_8xf32_trig (x, &q), &s, &c);
#if JBM_AVX512
  y = _mm256_mask_blend_ps (_mm256_test_epi32_mask (q, _mm256_set1_epi32 (1)),
                            c, s);
  y = (__m256)
    _mm256_mask_xor_epi32
    ((__m256i) y,
     _mm256_test_epi32_mask (_mm256_add_epi32 (q, _mm256_set1_epi32 (1)),
                             _mm256_set1_epi32 (2)),
     (__m256i) y, JBM_8xF32_BITS_SIGN);
  return _mm256_mask_mov_ps (y, _mm256_fpclass_ps_mask (x, 0x99),
                             _mm256_set1_ps (NAN));
#else
  y = _mm256_blendv_ps (c, s, (__m256) _mm256_slli_epi32 (q, 31));
  const __m256i q1 = _mm256_add_epi32 (q, _mm256_set1_epi32 (1));
  y = _mm256_xor_ps (y,
                     _mm256_and_ps ((__m256) _mm256_slli_epi32 (q1, 30),
                                    _mm256_set1_ps (-0.f)));
  const __m256 diff = _mm256_sub_ps (x, x);
  return
    _mm256_blendv_ps (y, _mm256_set1_ps (NAN),
                      _mm256_cmp_ps (diff, diff, _CMP_UNORD_Q));
#endif
}

/**
 * Function to calculate the functions sin(x) and cos(x) from jbm_8xf32_sincoswc
 * approximations (__m256).
 */
static inline void
jbm_8xf32_sincos (const __m256 x,
                  ///< __m256 vector \f$\in\left[-\pi/4,\pi/4\right]\f$.
                  __m256 *s,    ///< pointer to the sin function value (__m256).
                  __m256 *c)    ///< pointer to the cos function value (__m256).
{
  const __m256 vnan = _mm256_set1_ps (NAN);
  __m256 sr, cr, ys, yc;
  __m256i q;
  jbm_8xf32_sincoswc (jbm_8xf32_trig (x, &q), &sr, &cr);
#if JBM_AVX512
  const __m256i v1 = _mm256_set1_epi32 (1);
  const __mmask8 bad = _mm256_fpclass_ps_mask (x, 0x99);
  const __mmask8 mo = _mm256_test_epi32_mask (q, v1);
  ys = _mm256_mask_blend_ps (mo, sr, cr);
  yc = _mm256_mask_blend_ps (mo, cr, sr);
  ys = (__m256)
    _mm256_mask_xor_epi32 ((__m256i) ys,
                           _mm256_test_epi32_mask (q, _mm256_set1_epi32 (2)),
                           (__m256i) ys, JBM_8xF32_BITS_SIGN);
  yc = (__m256)
    _mm256_mask_xor_epi32 ((__m256i) yc,
                           _mm256_test_epi32_mask (_mm256_add_epi32 (q, v1),
                                                   _mm256_set1_epi32 (2)),
                           (__m256i) yc, JBM_8xF32_BITS_SIGN);
  *s = _mm256_mask_mov_ps (ys, bad, vnan);
  *c = _mm256_mask_mov_ps (yc, bad, vnan);
#else
  const __m256 vs = _mm256_set1_ps (-0.f);
  const __m256 diff = _mm256_sub_ps (x, x);
  const __m256 bad = _mm256_cmp_ps (diff, diff, _CMP_UNORD_Q);
  const __m256 mo = (__m256) _mm256_slli_epi32 (q, 31);
  ys = _mm256_blendv_ps (sr, cr, mo);
  yc = _mm256_blendv_ps (cr, sr, mo);
  ys = _mm256_xor_ps (ys,
                      _mm256_and_ps ((__m256) _mm256_slli_epi32 (q, 30), vs));
  const __m256i q1 = _mm256_add_epi32 (q, _mm256_set1_epi32 (1));
  yc = _mm256_xor_ps (yc,
                      _mm256_and_ps ((__m256) _mm256_slli_epi32 (q1, 30), vs));
  *s = _mm256_blendv_ps (ys, vnan, bad);
  *c = _mm256_blendv_ps (yc, vnan, bad);
#endif
}

/**
 * Function to calculate the function tan(x) from jbm_8xf32_sincos function
 * (__m256).
 *
 * \return function value (__m256).
 */
static inline __m256
jbm_8xf32_tan (const __m256 x)  ///< __m256 vector.
{
  __m256 y;
  __m256i q;
  y = jbm_8xf32_tanwc (jbm_8xf32_trig (x, &q));
#if JBM_AVX512
  const __mmask8 odd = _mm256_test_epi32_mask (q, _mm256_set1_epi32 (1));
  y = _mm256_mask_div_ps (y, odd, _mm256_set1_ps (-1.f), y);
  return _mm256_mask_mov_ps (y, _mm256_fpclass_ps_mask (x, 0x99),
                             _mm256_set1_ps (NAN));
#else
  const __m256 odd = (__m256) _mm256_slli_epi32 (q, 31);
  y = _mm256_blendv_ps (y, _mm256_div_ps (_mm256_set1_ps (-1.f), y), odd);
  const __m256 diff = _mm256_sub_ps (x, x);
  return
    _mm256_blendv_ps (y, _mm256_set1_ps (NAN),
                      _mm256_cmp_ps (diff, diff, _CMP_UNORD_Q));
#endif
}

/**
 * Function to calculate the well-conditioned function atan(x) for x in [-1,1]
 * (__m256).
 *
 * \return function value (__m256).
 */
static inline __m256
jbm_8xf32_atanwc (const __m256 x)
                  ///< __m256 vector \f$\in\left[-1,1\right]\f$.
{
  return
    _mm256_mul_ps (x, jbm_8xf32_rational_4_2 (jbm_8xf32_sqr (x), K_ATANWC_F32));
}

/**
 * Function to calculate the function atan(x) using the jbm_8xf32_atanwc
 * function (__m256).
 *
 * \return function value (in [-pi/2,pi/2]) (__m256).
 */
static inline __m256
jbm_8xf32_atan (const __m256 x) ///< __m256 vector.
{
  __m256 f, ax, m;
  ax = jbm_8xf32_abs (x);
  m = _mm256_cmp_ps (ax, _mm256_set1_ps (1.f), _CMP_GT_OS);
  ax = _mm256_blendv_ps (ax, jbm_8xf32_reciprocal (ax), m);
  f = jbm_8xf32_atanwc (ax);
  f = _mm256_blendv_ps (f, _mm256_sub_ps (_mm256_set1_ps (M_PI_2f), f), m);
  return jbm_8xf32_copysign (f, x);
}

/**
 * Function to calculate the function atan2(y,x) using the jbm_8xf32_atan
 * function (__m256).
 *
 * \return function value (in [-pi,pi]) (__m256).
 */
static inline __m256
jbm_8xf32_atan2 (const __m256 y,        ///< __m256 y component.
                 const __m256 x)        ///< __m256 x component.
{
  __m256 f, g;
  f = jbm_8xf32_atan (_mm256_div_ps (y, x));
  g = _mm256_add_ps (f, jbm_8xf32_copysign (_mm256_set1_ps (M_PIf), y));
  return
    _mm256_blendv_ps (f, g, _mm256_and_ps (x, (__m256) JBM_8xF32_BITS_SIGN));
}

/**
 * Function to calculate the function asin(x) using the jbm_8xf32_atan function
 * (__m256).
 *
 * \return function value (__m256 in [-pi/2,pi/2]).
 */
static inline __m256
jbm_8xf32_asin (const __m256 x) ///< __m256 vector.
{
  return
    jbm_8xf32_atan (_mm256_div_ps
                    (x,
                     _mm256_sqrt_ps (_mm256_fnmadd_ps
                                     (x, x, _mm256_set1_ps (1.f)))));
}

/**
 * Function to calculate the function acos(x) using the jbm_8xf32_atan function
 * (__m256).
 *
 * \return function value (in [0,pi]) (__m256).
 */
static inline __m256
jbm_8xf32_acos (const __m256 x) ///< __m256 vector.
{
  const __m256 k1 = _mm256_set1_ps (1.f);
  return
    jbm_8xf32_dbl
    (jbm_8xf32_atan (_mm256_sqrt_ps (_mm256_div_ps (_mm256_sub_ps (k1, x),
                                                    _mm256_add_ps (k1, x)))));
}

/**
 * Function to calculate the function sinh(x) of a __m256 vector.
 *
 * \return function value (__m256).
 */
static inline __m256
jbm_8xf32_sinh (const __m256 x) ///< __m256 vector.
{
  const __m256 ax = jbm_8xf32_abs (x);
  const __m256 f = jbm_8xf32_expm1wc (ax);
  const __m256 h = jbm_8xf32_exp (_mm256_sub_ps (ax, _mm256_set1_ps (M_LN2f)));
  return
    jbm_8xf32_copysign
    (_mm256_blendv_ps
     (_mm256_sub_ps (h, _mm256_div_ps (_mm256_set1_ps (0.25f), h)),
      _mm256_mul_ps
      (_mm256_set1_ps (0.5f),
       _mm256_add_ps (f,
                      _mm256_div_ps (f,
                                     _mm256_add_ps (_mm256_set1_ps (1.f), f)))),
      _mm256_cmp_ps (ax, _mm256_set1_ps (0.5f * M_LN2f), _CMP_LT_OQ)), x);
}

/**
 * Function to calculate the function cosh(x).
 *
 * \return function value (__m256).
 */
static inline __m256
jbm_8xf32_cosh (const __m256 x) ///< __m256 vector.
{
  const __m256 h = jbm_8xf32_exp (_mm256_sub_ps (jbm_8xf32_abs (x),
                                                 _mm256_set1_ps (M_LN2f)));
  return _mm256_add_ps (h, _mm256_div_ps (_mm256_set1_ps (0.25f), h));
}

/**
 * Function to calculate the function tanh(x).
 *
 * \return function value (__m256).
 */
static inline __m256
jbm_8xf32_tanh (const __m256 x) ///< __m256 vector.
{
  const __m256 x2 = jbm_8xf32_dbl (x);
  __m256 f = jbm_8xf32_expm1 (x2);
  f = _mm256_div_ps (f, _mm256_add_ps (f, _mm256_set1_ps (2.f)));
  f = _mm256_blendv_ps (f, _mm256_set1_ps (1.f),
                        _mm256_cmp_ps (x2,
                                       _mm256_set1_ps (JBM_FLT_MAX_E_EXP),
                                       _CMP_GT_OS));
  return
    _mm256_blendv_ps (f, _mm256_set1_ps (-1.f),
                      _mm256_cmp_ps (x2,
                                     _mm256_set1_ps (-JBM_FLT_MAX_E_EXP),
                                     _CMP_LT_OS));
}

/**
 * Function to calculate the function asinh(x) using jbm_8xf32_log1p and
 * jbm_8xf32_copysign (__m256).
 *
 * \return function value (__m256).
 */
static inline __m256
jbm_8xf32_asinh (const __m256 x)        ///< __m256 vector.
{
  const __m256 ax = jbm_8xf32_abs (x);
  const __m256 v1 = _mm256_set1_ps (1.f);
  const __m256 ax2 = _mm256_mul_ps (ax, ax);
  const __m256 d
    = _mm256_add_ps (_mm256_sqrt_ps (_mm256_add_ps (ax2, v1)), v1);
  const __m256 num = _mm256_add_ps (ax, _mm256_div_ps (ax2, d));
#if JBM_AVX512
  const __mmask8 big
    = _mm256_cmp_ps_mask (ax, _mm256_set1_ps (0x1p64f), _CMP_GT_OQ);
  const __m256 arg = _mm256_mask_blend_ps (big, num, ax);
  __m256 y = jbm_8xf32_log1p (arg);
  y = _mm256_mask_add_ps (y, big, y, _mm256_set1_ps (M_LN2f));
#else
  const __m256 big
    = _mm256_cmp_ps (ax, _mm256_set1_ps (0x1p64f), _CMP_GT_OQ);
  const __m256 arg = _mm256_blendv_ps (num, ax, big);
  __m256 y = jbm_8xf32_log1p (arg);
  y = _mm256_add_ps (y, _mm256_and_ps (big, _mm256_set1_ps (M_LN2f)));
#endif
  return jbm_8xf32_copysign (y, x);
}

/**
 * Function to calculate the function acosh(x) using jbm_8xf32_log1p
 * (__m256).
 *
 * \return function value (__m256).
 */
static inline __m256
jbm_8xf32_acosh (const __m256 x)        ///< __m256 vector.
{
  const __m256 v1 = _mm256_set1_ps (1.f);
  const __m256 t = _mm256_sub_ps (x, v1);
  const __m256 num
    = _mm256_add_ps (t, _mm256_sqrt_ps (_mm256_fmadd_ps (t, x, t)));
#if JBM_AVX512
  const __mmask8 big
    = _mm256_cmp_ps_mask (x, _mm256_set1_ps (0x1p64f), _CMP_GT_OQ);
  const __m256 arg = _mm256_mask_blend_ps (big, num, x);
  __m256 y = jbm_8xf32_log1p (arg);
  y = _mm256_mask_add_ps (y, big, y, _mm256_set1_ps (M_LN2f));
  return _mm256_mask_mov_ps (y, _mm256_cmp_ps_mask (x, v1, _CMP_LT_OQ),
                             _mm256_set1_ps (NAN));
#else
  const __m256 big
    = _mm256_cmp_ps (x, _mm256_set1_ps (0x1p64f), _CMP_GT_OQ);
  const __m256 arg = _mm256_blendv_ps (num, x, big);
  __m256 y = jbm_8xf32_log1p (arg);
  y = _mm256_add_ps (y, _mm256_and_ps (big, _mm256_set1_ps (M_LN2f)));
  return _mm256_blendv_ps (y, _mm256_set1_ps (NAN),
                           _mm256_cmp_ps (x, v1, _CMP_LT_OQ));
#endif
}

/**
 * Function to calculate the function atanh(x) using jbm_8xf32_log1p and
 * jbm_8xf32_copysign (__m256).
 *
 * \return function value (__m256).
 */
static inline __m256
jbm_8xf32_atanh (const __m256 x)        ///< __m256 vector.
{
  const __m256 ax = jbm_8xf32_abs (x);
  const __m256 v1 = _mm256_set1_ps (1.f);
  const __m256 y
    = _mm256_mul_ps (_mm256_set1_ps (0.5f),
                     jbm_8xf32_log1p (_mm256_div_ps
                                      (_mm256_add_ps (ax, ax),
                                       _mm256_sub_ps (v1, ax))));
  const __m256 res = jbm_8xf32_copysign (y, x);
#if JBM_AVX512
  return _mm256_mask_mov_ps (res, _mm256_cmp_ps_mask (ax, v1, _CMP_GT_OQ),
                             _mm256_set1_ps (NAN));
#else
  return _mm256_blendv_ps (res, _mm256_set1_ps (NAN),
                           _mm256_cmp_ps (ax, v1, _CMP_GT_OQ));
#endif
}

/**
 * Function to calculate the well-conditioned function erf(x) for x in
 * [-1,1] (__m256).
 *
 * \return function value (__m256).
 */
static inline __m256
jbm_8xf32_erfwc (const __m256 x)
                 ///< __m256 vector \f$\in\left[-1,1\right]\f$.
{
  return
    _mm256_mul_ps (x, jbm_8xf32_polynomial_5 (jbm_8xf32_sqr (x), K_ERFWC_F32));
}

/**
 * Function to calculate the well-conditioned function erfc(x) for
 * \f$x\in[1,\infty]\f$ (__m256).
 *
 * \return function value (__m256).
 */
static inline __m256
jbm_8xf32_erfcwc (const __m256 x)
                  ///< __m256 vector \f$\in\left[1,\infty\right]\f$.
{
  __m256 f, x2;
  x2 = jbm_8xf32_sqr (x);
  f = _mm256_mul_ps (jbm_8xf32_rational_7_4 (jbm_8xf32_reciprocal (x),
                                             K_ERFCWC_F32),
                     _mm256_div_ps (x, jbm_8xf32_exp (x2)));
  return
    _mm256_blendv_ps (f, _mm256_setzero_ps (),
                      _mm256_cmp_ps (x, _mm256_set1_ps (K_ERFC_MAX_F32),
                                     _CMP_GT_OS));
}

/**
 * Function to calculate the function erf(x) using jbm_8xf32_erfwc and
 * jbm_8xf32_erfcwc (__m256).
 *
 * \return function value (__m256).
 */
static inline __m256
jbm_8xf32_erf (const __m256 x)  ///< __m256 vector.
{
  const __m256 u = _mm256_set1_ps (1.f);
  __m256 ax, f;
  ax = jbm_8xf32_abs (x);
  f = jbm_8xf32_copysign (_mm256_sub_ps (u, jbm_8xf32_erfcwc (ax)), x);
  return _mm256_blendv_ps (f, jbm_8xf32_erfwc (x),
                           _mm256_cmp_ps (ax, u, _CMP_LT_OS));

}

/**
 * Function to calculate the function erfc(x) using jbm_8xf32_erfwc and
 * jbm_8xf32_erfcwc (__m256).
 *
 * \return function value (__m256).
 */
static inline __m256
jbm_8xf32_erfc (const __m256 x) ///< __m256 vector.
{
  const __m256 u2 = _mm256_set1_ps (2.f);
  const __m256 u = _mm256_set1_ps (1.f);
  __m256 ax, cwc, wc;
  ax = jbm_8xf32_abs (x);
  cwc = jbm_8xf32_erfcwc (ax);
  wc = _mm256_sub_ps (u, jbm_8xf32_erfwc (x));
  return
    _mm256_blendv_ps
    (_mm256_blendv_ps
     (wc, _mm256_sub_ps (u2, cwc), _mm256_cmp_ps (ax, u, _CMP_GT_OS)), cwc,
     _mm256_cmp_ps (x, u, _CMP_GT_OS));
}

/**
 * Function to check small __m256 vectors.
 *
 * \return 1 on small number, 0 otherwise.
 */
static inline __m256
jbm_8xf32_small (const __m256 x)        ///< __m256 vector.
{
  return _mm256_cmp_ps (jbm_8xf32_abs (x), _mm256_set1_ps (FLT_EPSILON),
                        _CMP_LT_OS);
}

/**
 * Function to calculate the __m256 vector with the components with lower
 * module in the [a, b] interval.
 * \f$\mathrm{modmin}(a, b)=\left\{\begin{array}{lc}
 * 0, & a\cdot b\le 0;\\
 * a, & a,b\ne 0,\;|a|<|b|;\\
 * b, & a,b\ne 0,\;|a|\ge|b|;
 * \end{array}\right.\f$.
 *
 * \return modmin __m256 vector.
 */
static inline __m256
jbm_8xf32_modmin (const __m256 a,       ///< 1st __m256d vector.
                  const __m256 b)       ///< 2nd __m256d vector.
{
  const __m256 z = _mm256_setzero_ps ();
  const __m256 aa = jbm_8xf32_abs (a);
  const __m256 ab = jbm_8xf32_abs (b);
  __m256 y = _mm256_blendv_ps (b, a, _mm256_cmp_ps (aa, ab, _CMP_LT_OQ));
  return _mm256_blendv_ps (y, z, _mm256_xor_ps (a, b));
}

/**
 * Function to interchange 2 __m256 vectors.
 */
static inline void
jbm_8xf32_change (__m256 *restrict a,   ///< 1st __m256 vector pointer.
                  __m256 *restrict b)   ///< 2nd __m256 vector pointer.
{
  __m256 c;
  JB_CHANGE (*a, *b, c);
}

/**
 * Function to perform an extrapolation between 2 __m256 vectors of 2D points.
 *
 * \return __m256 vector of y-coordinates of the extrapolated points.
 */
static inline __m256
jbm_8xf32_extrapolate (const __m256 x,
                       ///< __m256 vector of x-coordinates of the extrapolated
                       ///< points.
                       const __m256 x1,
                       ///< __m256 vector of x-coordinates of the 1st points.
                       const __m256 x2,
                       ///< __m256 vector of x-coordinates of the 2nd points.
                       const __m256 y1,
                       ///< __m256 vector of y-coordinates of the 1st points.
                       const __m256 y2)
                     ///< __m256 vector of y-coordinates of the 2nd points.
{
  return _mm256_fmadd_ps (_mm256_sub_ps (x, x1),
                          _mm256_div_ps (_mm256_sub_ps (y2, y1),
                                         _mm256_sub_ps (x2, x1)), y1);
}

/**
 * Function to perform an interpolation between 2 __m256 vectors of 2D points.
 *
 * \return __m256 vector of y-coordinates of the interpolated points.
 */
static inline __m256
jbm_8xf32_interpolate (const __m256 x,
                       ///< __m256 vector of x-coordinates of the interpolated
                       ///< points.
                       const __m256 x1,
                       ///< __m256 vector of x-coordinates of the 1st points.
                       const __m256 x2,
                       ///< __m256 vector of x-coordinates of the 2nd points.
                       const __m256 y1,
                       ///< __m256 vector of y-coordinates of the 1st points.
                       const __m256 y2)
                     ///< __m256 vector of y-coordinates of the 2nd points.
{
  __m256 k;
  k = jbm_8xf32_extrapolate (x, x1, x2, y1, y2);
  k = _mm256_blendv_ps (y1, k, _mm256_cmp_ps (x, x1, _CMP_GT_OS));
  return _mm256_blendv_ps (y2, k, _mm256_cmp_ps (x, x2, _CMP_LT_OS));
}

/**
 * Function to calculate the length of a __m256 vector of 2D segments.
 *
 * \return __m256 vector of segment lengths.
 */
static inline __m256
jbm_8xf32_v2_length (const __m256 x1,
///< __m256 vector of x-coordinates of the 1st points defining the segment.
                     const __m256 y1,
///< __m256 vector of y-coordinates of the 1st points defining the segment.
                     const __m256 x2,
///< __m256 vector of x-coordinates of the 2nd points defining the segment.
                     const __m256 y2)
///< __m256 vector of y-coordinates of the 2nd points defining the segment.
{
  return jbm_8xf32_hypot (_mm256_sub_ps (x2, x1), _mm256_sub_ps (y2, y1));
}

/**
 * Function to calculate the length of a __m256 vector of 3D segments.
 *
 * \return __m256 vector of segment lengths.
 */
static inline __m256
jbm_8xf32_v3_length (const __m256 x1,
///< __m256 vector of x-coordinates of the 1st points defining the segments.
                     const __m256 y1,
///< __m256 vector of y-coordinates of the 1st points defining the segments.
                     const __m256 z1,
///< __m256 vector of z-coordinates of the 1st points defining the segments.
                     const __m256 x2,
///< __m256 vector of x-coordinates of the 2nd points defining the segments.
                     const __m256 y2,
///< __m256 vector of y-coordinates of the 2nd points defining the segments.
                     const __m256 z2)
///< __m256 vector of z-coordinates of the 2nd points defining the segments.
{
  __m256 dx, dy, dz;
  dx = jbm_8xf32_sqr (_mm256_sub_ps (x2, x1));
  dy = _mm256_sub_ps (y2, y1);
  dy = _mm256_fmadd_ps (dy, dy, dx);
  dz = _mm256_sub_ps (z2, z1);
  return _mm256_sqrt_ps (_mm256_fmadd_ps (dz, dz, dy));
}

/**
 * Function to calculate the solution of a __m256 vector of reduced quadratic
 * equations in an interval \f$\left[x_1,x_2\right]\f$ in the form
 * \f$x^2+a\,x+b=0\f$.
 *
 * \return __m256 vector of solution values.
 */
static inline __m256
jbm_solve_quadratic_reduced_8xf32 (const __m256 a,
///< __m256 vector of 1st order coefficient of the equations.
                                   const __m256 b,
///< __m256 vector of 0th order coefficient of the equations.
                                   const __m256 x1,
///< __m256 vector of left limits of the solution intervals.
                                   const __m256 x2)
///< __m256 vector of right limits of the solution intervals.
{
  __m256 ka, kb, k1, k2;
  k1 = _mm256_set1_ps (-0.5f);
  ka = _mm256_mul_ps (a, k1);
  kb = _mm256_sqrt_ps (_mm256_sub_ps (jbm_8xf32_sqr (ka), b));
  k1 = _mm256_add_ps (ka, kb);
  k2 = _mm256_sub_ps (ka, kb);
  k1 = _mm256_blendv_ps (k1, k2, _mm256_cmp_ps (k1, x1, _CMP_LT_OS));
  return _mm256_blendv_ps (k1, k2, _mm256_cmp_ps (k1, x2, _CMP_GT_OS));
}

/**
 * Function to calculate the solution of a __m256 vector of quadratic equations
 * in an interval \f$\left[x_1,x_2\right]\f$ in the form \f$a\,x^2+b\,x+c=0\f$.
 *
 * \return __m256 vector of solution values.
 */
static inline __m256
jbm_8xf32_solve_quadratic (const __m256 a,
///< __m256 vector of 2nd order coefficient of the equations.
                           const __m256 b,
///< __m256 vector of 1st order coefficient of the equations.
                           const __m256 c,
///< __m256 vector of 0th order coefficient of the equations.
                           const __m256 x1,
///< __m256 vector of left limits of the solution intervals.
                           const __m256 x2)
///< __m256 vector of right limits of the solution intervals.
{
  __m256 k1, k2;
  k1 =
    jbm_solve_quadratic_reduced_8xf32 (_mm256_div_ps (b, a),
                                       _mm256_div_ps (c, a), x1, x2);
  k2 = _mm256_div_ps (jbm_8xf32_opposite (c), b);
  return _mm256_blendv_ps (k1, k2, jbm_8xf32_small (a));
}

/**
 * Function to calculate the solution of a __m256 vector of reduced cubic
 * equations in an interval \f$\left[x_1,x_2\right]\f$ in the form
 * \f$x^3+a\,x^2+b\,x+c=0\f$.
 *
 * \return __m256 vector of solution values.
 */
static inline __m256
jbm_8xf32_solve_cubic_reduced (const __m256 a,
                               ///< 2nd order coefficient of the equation.
                               const __m256 b,
                               ///< 1st order coefficient of the equation.
                               const __m256 c,
                               ///< 0th order coefficient of the equation.
                               const __m256 x1,
                               ///< left limit of the solution interval.
                               const __m256 x2)
                               ///< right limit of the solution interval.
{
  const __m256 c2p_3 = _mm256_set1_ps (2.f * M_PIf / 3.f);
  const __m256 c_3 = _mm256_set1_ps (1.f / 3.f);
  __m256 a3, k0, k1, k2, l0, l1, l2, l3, l4, l5;
  a3 = _mm256_mul_ps (a, c_3);
  k0 = _mm256_mul_ps (a3, a3);
  k1 = _mm256_fmsub_ps (b, c_3, k0);
  k0 = _mm256_fmsub_ps (_mm256_fmsub_ps (b, a3, c), _mm256_set1_ps (0.5f),
                        _mm256_mul_ps (a3, k0));
  k2 = _mm256_fmadd_ps (k0, k0, _mm256_mul_ps (k1, _mm256_mul_ps (k1, k1)));
  l1 = _mm256_sqrt_ps (jbm_8xf32_opposite (k1));
  l0 = _mm256_mul_ps
    (jbm_8xf32_acos (_mm256_div_ps (k0,
                                    _mm256_mul_ps (l1,
                                                   _mm256_mul_ps (l1, l1)))),
     c_3);
  l1 = _mm256_add_ps (l1, l1);
  l2 = _mm256_fmsub_ps (l1, jbm_8xf32_cos (l0), a3);
  l3 = _mm256_fmsub_ps (l1, jbm_8xf32_cos (_mm256_add_ps (l0, c2p_3)), a3);
  l3 = _mm256_blendv_ps (l3, l2,
                         _mm256_or_ps (_mm256_cmp_ps (l2, x1, _CMP_LT_OS),
                                       _mm256_cmp_ps (l2, x2, _CMP_GT_OS)));
  l4 = _mm256_fmsub_ps (l1, jbm_8xf32_cos (_mm256_sub_ps (l0, c2p_3)), a3);
  l4 = _mm256_blendv_ps (l4, l3,
                         _mm256_or_ps (_mm256_cmp_ps (l3, x1, _CMP_LT_OS),
                                       _mm256_cmp_ps (l3, x2, _CMP_GT_OS)));
  k1 = _mm256_sqrt_ps (k2);
  l5 = jbm_8xf32_cbrt (_mm256_add_ps (k0, k1));
  l5 = _mm256_add_ps (l5,
                      _mm256_sub_ps (jbm_8xf32_cbrt (_mm256_sub_ps (k0, k1)),
                                     a3));
  return _mm256_blendv_ps (l5, l4,
                           _mm256_cmp_ps (k2, _mm256_setzero_ps (),
                                          _CMP_LT_OS));
}

/**
 * Function to calculate the solution of a __m256 vector of cubic equations in
 * an interval \f$\left[x_1,x_2\right]\f$ in the form
 * \f$a\,x^3+b\,x^2+c\,x+d=0\f$.
 *
 * \return __m256 vector of solution values.
 */
static inline __m256
jbm_8xf32_solve_cubic (const __m256 a,
///< __m256 vector of 3rd order coefficient of the equations.
                       const __m256 b,
///< __m256 vector of 2nd order coefficient of the equations.
                       const __m256 c,
///< __m256 vector of 1st order coefficient of the equations.
                       const __m256 d,
///< __m256 vector of 0th order coefficient of the equations.
                       const __m256 x1,
///< __m256 vector of left limits of the solution intervals.
                       const __m256 x2)
///< __m256 vector of right limits of the solution intervals.
{
  return
    _mm256_blendv_ps (jbm_8xf32_solve_cubic_reduced (_mm256_div_ps (b, a),
                                                     _mm256_div_ps (c, a),
                                                     _mm256_div_ps (d, a), x1,
                                                     x2),
                      jbm_8xf32_solve_quadratic (b, c, d, x1, x2),
                      jbm_8xf32_small (a));
}

/**
 * Function to calculate the total (1st order upwind) flux limiter:
 * \f$\psi\left(d_1,\,d_2\right)=0\f$ (__m256).
 *
 * \return flux limiter function value.
 */
static inline __m256
jbm_8xf32_flux_limiter_total (const __m256 d1 __attribute__((unused)),
                              ///< 1st flux limiter function parameter.
                              const __m256 d2 __attribute__((unused)))
  ///< 2nd flux limiter function parameter.
{
  return _mm256_setzero_ps ();
}

/**
 * Function to calculate the null (2nd order upwind) flux limiter:
 * \f$\psi\left(d_1,\,d_2\right)=1\f$ (__m256).
 *
 * \return flux limiter function value.
 */
static inline __m256
jbm_8xf32_flux_limiter_null (const __m256 d1 __attribute__((unused)),
                             ///< 1st flux limiter function parameter.
                             const __m256 d2 __attribute__((unused)))
  ///< 2nd flux limiter function parameter.
{
  return _mm256_set1_ps (1.f);
}

/**
 * Function to calculate the centred (2nd order centred) flux limiter:
 * \f$\psi\left(d_1,\,d_2\right)=\frac{d_1}{d_2}\f$ (__m256).
 *
 * \return flux limiter function value.
 */
static inline __m256
jbm_8xf32_flux_limiter_centred (const __m256 d1,
                                ///< 1st flux limiter function parameter.
                                const __m256 d2)
                              ///< 2nd flux limiter function parameter.
{
  return _mm256_blendv_ps (_mm256_div_ps (d1, d2), _mm256_setzero_ps (),
                           jbm_8xf32_small (d2));
}

/**
 * Function to calculate the superbee flux limiter:
 * \f$\psi\left(d_1,\,d_2\right)=\max\left[0,\,
 * \min\left(1,\,\frac{2\,d_1}{d_2}\right),\,
 * \min\left(2,\,\frac{d_1}{d_2}\right)\right]\f$ (__m256).
 *
 * \return flux limiter function value.
 */
static inline __m256
jbm_8xf32_flux_limiter_superbee (const __m256 d1,
                                 ///< 1st flux limiter function parameter.
                                 const __m256 d2)
                               ///< 2nd flux limiter function parameter.
{
  __m256 r;
  r = _mm256_div_ps (d1, d2);
  r = _mm256_max_ps (_mm256_min_ps (jbm_8xf32_dbl (r), _mm256_set1_ps (1.f)),
                     _mm256_min_ps (r, _mm256_set1_ps (2.f)));
  return _mm256_blendv_ps (_mm256_setzero_ps (), r,
                           _mm256_cmp_ps (_mm256_mul_ps (d1, d2),
                                          _mm256_set1_ps (FLT_EPSILON),
                                          _CMP_GT_OS));
}

/**
 * Function to calculate the minmod flux limiter:
 * \f$\psi\left(d_1,\,d_2\right)=\max\left[0,\,
 * \min\left(1,\,\frac{d_1}{d_2}\right)\right]\f$ (__m256).
 *
 * \return flux limiter function value.
 */
static inline __m256
jbm_8xf32_flux_limiter_minmod (const __m256 d1,
                               ///< 1st flux limiter function parameter.
                               const __m256 d2)
                             ///< 2nd flux limiter function parameter.
{
  __m256 r;
  r = _mm256_min_ps (_mm256_div_ps (d1, d2), _mm256_set1_ps (1.f));
  return _mm256_blendv_ps (_mm256_setzero_ps (), r,
                           _mm256_cmp_ps (_mm256_mul_ps (d1, d2),
                                          _mm256_set1_ps (FLT_EPSILON),
                                          _CMP_GT_OS));
}

/**
 * Function to calculate the van Leer flux limiter:
 * \f$\psi\left(d_1,\,d_2\right)=
 * \frac{\frac{d_1}{d_2}+\left|\frac{d_1}{d_2}\right|}
 * {1+\left|\frac{d_1}{d_2}\right|}\f$ (__m256).
 *
 * \return flux limiter function value.
 */
static inline __m256
jbm_8xf32_flux_limiter_VanLeer (const __m256 d1,
                                ///< 1st flux limiter function parameter.
                                const __m256 d2)
    ///< 2nd flux limiter function parameter.
{
  __m256 r, k;
  r = _mm256_div_ps (d1, d2);
  k = jbm_8xf32_abs (r);
  r =
    _mm256_div_ps (_mm256_add_ps (r, k),
                   _mm256_add_ps (_mm256_set1_ps (1.f), k));
  return _mm256_blendv_ps (_mm256_setzero_ps (), r,
                           _mm256_cmp_ps (_mm256_mul_ps (d1, d2),
                                          _mm256_set1_ps (FLT_EPSILON),
                                          _CMP_GT_OS));
}

/**
 * Function to calculate the van Albada flux limiter:
 * \f$\psi\left(d_1,\,d_2\right)=\frac{\frac{d_1}{d_2}+\frac{d_1^2}{d_2^2}}
 * {1+\frac{d_1^2}{d_2^2}}\f$ (__m256).
 *
 * \return flux limiter function value.
 */
static inline __m256
jbm_8xf32_flux_limiter_VanAlbada (const __m256 d1,
                                  ///< 1st flux limiter function parameter.
                                  const __m256 d2)
    ///< 2nd flux limiter function parameter.
{
  __m256 r, k;
  r = _mm256_div_ps (d1, d2);
  k = jbm_8xf32_sqr (r);
  r =
    _mm256_div_ps (_mm256_add_ps (r, k),
                   _mm256_add_ps (_mm256_set1_ps (1.f), k));
  return _mm256_blendv_ps (_mm256_setzero_ps (), r,
                           _mm256_cmp_ps (_mm256_mul_ps (d1, d2),
                                          _mm256_set1_ps (FLT_EPSILON),
                                          _CMP_GT_OS));
}

/**
 * Function to calculate the minsuper flux limiter:
 * \f$\psi\left(d_1,\,d_2\right)=\max\left[0,\,
 * \min\left(2,\,\frac{d_1}{d_2}\right)\right]\f$ (__m256).
 *
 * \return flux limiter function value.
 */
static inline __m256
jbm_8xf32_flux_limiter_minsuper (const __m256 d1,
                                 ///< 1st flux limiter function parameter.
                                 const __m256 d2)
    ///< 2nd flux limiter function parameter.
{
  __m256 r;
  r = _mm256_min_ps (_mm256_div_ps (d1, d2), _mm256_set1_ps (2.f));
  return _mm256_blendv_ps (_mm256_setzero_ps (), r,
                           _mm256_cmp_ps (_mm256_mul_ps (d1, d2),
                                          _mm256_set1_ps (FLT_EPSILON),
                                          _CMP_GT_OS));
}

/**
 * Function to calculate the supermin flux limiter:
 * \f$\psi\left(d_1,\,d_2\right)=\max\left[0,\,
 * \min\left(1,\,\frac{2\,d_1}{d_2}\right)\right]\f$ (__m256).
 *
 * \return flux limiter function value.
 */
static inline __m256
jbm_8xf32_flux_limiter_supermin (const __m256 d1,
                                 ///< 1st flux limiter function parameter.
                                 const __m256 d2)
    ///< 2nd flux limiter function parameter.
{
  __m256 r;
  r = _mm256_div_ps (d1, d2);
  r = _mm256_min_ps (jbm_8xf32_dbl (r), _mm256_set1_ps (1.f));
  return _mm256_blendv_ps (_mm256_setzero_ps (), r,
                           _mm256_cmp_ps (_mm256_mul_ps (d1, d2),
                                          _mm256_set1_ps (FLT_EPSILON),
                                          _CMP_GT_OS));
}

/**
 * Function to calculate the monotonized central flux limiter:
 * \f$\psi\left(d_1,\,d_2\right)=\max\left[0,\,
 * \min\left(2,\,\frac{1+\frac{d_1}{d_2}}{2},\,\frac{2\,d_1}{d_2}\right)
 * \right]\f$ (__m256).
 *
 * \return flux limiter function value.
 */
static inline __m256
jbm_8xf32_flux_limiter_monotonized_central (const __m256 d1,
///< 1st flux limiter function parameter.
                                            const __m256 d2)
///< 2nd flux limiter function parameter.
{
  __m256 r, rm;
  r = _mm256_div_ps (d1, d2);
  rm = _mm256_mul_ps (_mm256_set1_ps (0.5f),
                      _mm256_add_ps (r, _mm256_set1_ps (1.f)));
  rm = _mm256_min_ps (_mm256_min_ps (_mm256_set1_ps (2.f), rm),
                      jbm_8xf32_dbl (r));
  return _mm256_blendv_ps (_mm256_setzero_ps (), r,
                           _mm256_cmp_ps (_mm256_mul_ps (d1, d2),
                                          _mm256_set1_ps (FLT_EPSILON),
                                          _CMP_GT_OS));
}

/**
 * Function to calculate the mean flux limiter:
 * \f$\psi\left(d_1,\,d_2\right)=
 * \max\left(0,\,\frac{1+\frac{d_1}{d_2}}{2}\right)\f$ (__m256).
 *
 * \return flux limiter function value.
 */
static inline __m256
jbm_8xf32_flux_limiter_mean (const __m256 d1,
                             ///< 1st flux limiter function parameter.
                             const __m256 d2)
    ///< 2nd flux limiter function parameter.
{
  __m256 r;
  r = _mm256_mul_ps (_mm256_set1_ps (0.5f),
                     _mm256_add_ps (_mm256_set1_ps (1.f),
                                    _mm256_div_ps (d1, d2)));
  return _mm256_blendv_ps (_mm256_setzero_ps (), r,
                           _mm256_cmp_ps (_mm256_mul_ps (d1, d2),
                                          _mm256_set1_ps (FLT_EPSILON),
                                          _CMP_GT_OS));
}

/**
 * Function to do a flux limiter function (__m256).
 *
 * \return flux limiter function value.
 */
static inline __m256
jbm_8xf32_flux_limiter (const __m256 d1,
                        ///< 1st flux limiter function parameter.
                        const __m256 d2,
                        ///< 2nd flux limiter function parameter.
                        unsigned int type)
    ///< type of flux limiter function.
{
  switch (type)
    {
    case JBM_FLUX_LIMITER_TYPE_TOTAL:
      return jbm_8xf32_flux_limiter_total (d1, d2);
    case JBM_FLUX_LIMITER_TYPE_NULL:
      return jbm_8xf32_flux_limiter_null (d1, d2);
    case JBM_FLUX_LIMITER_TYPE_CENTRED:
      return jbm_8xf32_flux_limiter_centred (d1, d2);
    case JBM_FLUX_LIMITER_TYPE_SUPERBEE:
      return jbm_8xf32_flux_limiter_superbee (d1, d2);
    case JBM_FLUX_LIMITER_TYPE_MINMOD:
      return jbm_8xf32_flux_limiter_minmod (d1, d2);
    case JBM_FLUX_LIMITER_TYPE_VAN_LEER:
      return jbm_8xf32_flux_limiter_VanLeer (d1, d2);
    case JBM_FLUX_LIMITER_TYPE_VAN_ALBADA:
      return jbm_8xf32_flux_limiter_VanAlbada (d1, d2);
    case JBM_FLUX_LIMITER_TYPE_MINSUPER:
      return jbm_8xf32_flux_limiter_minsuper (d1, d2);
    case JBM_FLUX_LIMITER_TYPE_SUPERMIN:
      return jbm_8xf32_flux_limiter_supermin (d1, d2);
    case JBM_FLUX_LIMITER_TYPE_MONOTONIZED_CENTRAL:
      return jbm_8xf32_flux_limiter_monotonized_central (d1, d2);
    }
  return jbm_8xf32_flux_limiter_mean (d1, d2);
}

/**
 * Function to approximate an integral of a function with the Gauss method
 * defined in an interval (__m256).
 *
 * \return __m256 vector of integral values.
 */
static inline __m256
jbm_8xf32_integral (__m256 (*f) (__m256),
                    ///< pointer to the function to integrate.
                    const __m256 x1,    ///< left limit of the interval.
                    const __m256 x2)    ///< right limit of the interval.
{
  __m256 k, x, dx, h;
#if JBM_INTEGRAL_GAUSS_N > 1
  __m256 k2, f1, f2;
#endif
  unsigned int i;
  h = _mm256_set1_ps (0.5f);
  dx = _mm256_mul_ps (h, _mm256_sub_ps (x2, x1));
  x = _mm256_mul_ps (h, _mm256_add_ps (x2, x1));
  k = _mm256_set1_ps (JBM_INTEGRAL_GAUSS_A_F32[0]);
  k = _mm256_mul_ps (k, f (x));
#if JBM_INTEGRAL_GAUSS_N > 1
  for (i = JBM_INTEGRAL_GAUSS_N; --i > 0;)
    {
      k2 = _mm256_mul_ps (_mm256_set1_ps (JBM_INTEGRAL_GAUSS_B_F32[i]), dx);
      f1 = f (_mm256_sub_ps (x, k2));
      f2 = f (_mm256_add_ps (x, k2));
      k = _mm256_fmadd_ps (_mm256_set1_ps (JBM_INTEGRAL_GAUSS_A_F32[i]),
                           _mm256_add_ps (f1, f2), k);
    }
#endif
  return _mm256_mul_ps (k, dx);
}

/**
 * Function to calculate the additive reduction value of a __m256d vector.
 *
 * \return additive reduction (double).
 */
static inline double
jbm_4xf64_reduce_add (const __m256d x)  ///< __m256d vector.
{
  __m128d h, l;
  h = _mm256_extractf128_pd (x, 1);
  l = _mm256_castpd256_pd128 (x);
  return jbm_2xf64_reduce_add (_mm_add_pd (h, l));
}

/**
 * Function to calculate the maximum reduction value of a __m256d vector.
 *
 * \return maximum reduction (double).
 */
static inline double
jbm_4xf64_reduce_max (const __m256d x)  ///< __m256d vector.
{
  __m128d h, l;
  h = _mm256_extractf128_pd (x, 1);
  l = _mm256_castpd256_pd128 (x);
  return jbm_2xf64_reduce_max (_mm_max_pd (h, l));
}

/**
 * Function to calculate the minimum reduction value of a __m256d vector.
 *
 * \return minimum reduction (double).
 */
static inline double
jbm_4xf64_reduce_min (const __m256d x)  ///< __m256d vector.
{
  __m128d h, l;
  h = _mm256_extractf128_pd (x, 1);
  l = _mm256_castpd256_pd128 (x);
  return jbm_2xf64_reduce_min (_mm_min_pd (h, l));
}

/**
 * Function to calculate the maximum and minimum reduction value of a __m256d
 * vector.
 */
static inline void
jbm_4xf64_reduce_maxmin (const __m256d x,       ///< __m256d vector.
                         double *max,   ///< pointer to the maximum value
                         double *min)   ///< pointer to the minimum value
{
  __m128d h, l;
  h = _mm256_extractf128_pd (x, 1);
  l = _mm256_castpd256_pd128 (x);
  *max = jbm_2xf64_reduce_max (_mm_max_pd (h, l));
  *min = jbm_2xf64_reduce_min (_mm_min_pd (h, l));
}

/**
 * Function to calculate the additive inverse value of a __m256d vector.
 *
 * \return negative value vector (__m256d).
 */
static inline __m256d
jbm_4xf64_opposite (const __m256d x)    ///< __m256d vector.
{
  const JBM4xF64 y = {.i = JBM_4xF64_BITS_SIGN };
  return _mm256_xor_pd (x, y.x);
}

/**
 * Function to calculate the multiplicative inverse value of a __m256d vector.
 *
 * \return reciprocal value vector (__m256d).
 */
static inline __m256d
jbm_4xf64_reciprocal (const __m256d x)  ///< __m256d vector.
{
  return _mm256_div_pd (_mm256_set1_pd (1.), x);
}

/**
 * Function to calculate the double of a __m256d vector.
 *
 * \return __m256d double.
 */
static inline __m256d
jbm_4xf64_dbl (const __m256d x) ///< __m256d vector.
{
  return _mm256_add_pd (x, x);
}

/**
 * Function to calculate the square of the components of a __m256d vector.
 *
 * \return __m256d vector square.
 */
static inline __m256d
jbm_4xf64_sqr (const __m256d x) ///< __m256d vector.
{
  return _mm256_mul_pd (x, x);
}

/**
 * Function to calculate the sign of a __m256d vector.
 *
 * \return sign vector (__m256d).
 */
static inline __m256d
jbm_4xf64_sign (const __m256d x)        ///< __m256d vector.
{
  const JBM4xF64 s = {.i = JBM_4xF64_BITS_SIGN };
  const JBM4xF64 o = {.i = JBM_4xF64_BITS_1 };
  return _mm256_or_pd (_mm256_and_pd (x, s.x), o.x);
}

/**
 * Function to calculate the absolute value of a __m256d vector.
 *
 * \return absolute value vector.
 */
static inline __m256d
jbm_4xf64_abs (const __m256d x)
{
  const JBM4xF64 y = {.i = JBM_4xF64_BITS_SIGN };
  return _mm256_andnot_pd (y.x, x);
}

/**
 * Function to copy the sign of a __m256d vector to another __m256d vector.
 *
 * \return __m256d vector with magnitud of 1st vector and sign of 2nd vector.
 */
static inline __m256d
jbm_4xf64_copysign (const __m256d x,
///< __m256d vector to preserve magnitude.
                    const __m256d y)    ///< __m256d vector to preserve sign.
{
  const JBM4xF64 m = {.i = JBM_4xF64_BITS_SIGN };
  return _mm256_or_pd (jbm_4xf64_abs (x), _mm256_and_pd (y, m.x));
}

/**
 * Function to calculate the hypot function (__m256d).
 *
 * \return function value vector (__m256d).
 */
static inline __m256d
jbm_4xf64_hypot (const __m256d x,       ///< 1st __m256d vector.
                 const __m256d y)       ///< 2nd __m256d vector.
{
  const __m256d vinf = _mm256_set1_pd (INFINITY);
  const __m256d ax = jbm_4xf64_abs (x);
  const __m256d ay = jbm_4xf64_abs (y);
  const __m256d a = _mm256_max_pd (ax, ay);
  const __m256d b = _mm256_min_pd (ax, ay);
  const __m256d t
    = _mm256_andnot_pd (_mm256_cmp_pd (a, _mm256_setzero_pd (), _CMP_EQ_OQ),
                        _mm256_div_pd (b, a));
  return
    _mm256_blendv_pd
    (_mm256_blendv_pd
     (_mm256_mul_pd (a,
                     _mm256_sqrt_pd (_mm256_fmadd_pd (t, t,
                                                      _mm256_set1_pd (1.)))),
      _mm256_add_pd (ax, ay), _mm256_cmp_pd (ax, ay, _CMP_UNORD_Q)), vinf,
     _mm256_or_pd (_mm256_cmp_pd (ax, vinf, _CMP_EQ_OQ),
                   _mm256_cmp_pd (ay, vinf, _CMP_EQ_OQ)));
}

/**
 * Function to calculate the rest of a division (__m256d).
 *
 * \return rest value (in [0,|divisor|) interval) (__m256d).
 */
static inline __m256d
jbm_4xf64_mod (const __m256d x, ///< dividend (__m256d).
               const __m256d d) ///< divisor (__m256d).
{
  const __m256d r = _mm256_floor_pd (_mm256_div_pd (x, d));
  __m256d rem = _mm256_fnmadd_pd (d, r, x);
  rem
    = _mm256_add_pd (rem,
                     _mm256_and_pd (d, _mm256_cmp_pd (rem, _mm256_setzero_pd (),
                                    _CMP_LT_OQ)));
  rem = _mm256_andnot_pd (_mm256_cmp_pd (rem, d, _CMP_EQ_OQ), rem);
  return
    _mm256_blendv_pd (rem, _mm256_mul_pd (_mm256_set1_pd (0.5), d),
                      _mm256_cmp_pd (jbm_4xf64_abs (r),
                                     _mm256_set1_pd (0x1p52), _CMP_GT_OQ));
}

/**
 * Function to implement the standard frexp function (__m256d).
 *
 * \return normalized fraction value in [1/2,1) (__m256d).
 */
static inline __m256d
jbm_4xf64_frexp (const __m256d x,       ///< __m256d vector.
                 __m256i *e)    ///< pointer to the extracted exponents vector.
{
#if JBM_AVX512
  const __mmask8 is_special = _mm256_fpclass_pd_mask (x, 0x9f);
  const __m256d m
    = _mm256_getmant_pd (x, _MM_MANT_NORM_p5_1, _MM_MANT_SIGN_src);
  const __m256d exp = _mm256_add_pd (_mm256_getexp_pd (x), _mm256_set1_pd (1.));
  *e = _mm256_maskz_cvtpd_epi64 (~is_special, exp);
  return _mm256_mask_mov_pd (m, is_special, x);
#else
  const __m256i zi = _mm256_setzero_si256 ();
  const __m256i vbias = _mm256_set1_epi64x ((int64_t) JBM_F64_BIAS << 52);
  JBM4xF64 y;
  __m256i exp, is_sub, is_finite;
  // y=abs(x)
  y.x = jbm_4xf64_abs (x);
  // mask
  is_finite
    = _mm256_cmpgt_epi64
    (_mm256_set1_epi64x ((int64_t)
                         ((JBM_F64_BITS_EXPONENT - 1ull) ^ JBM_F64_BITS_SIGN)),
     _mm256_xor_si256 (_mm256_sub_epi64 (y.i, _mm256_set1_epi64x (1ll)),
                       JBM_4xF64_BITS_SIGN));
  // extract exponent
  exp = _mm256_srli_epi64 (y.i, 52);
  // subnormals
  is_sub = _mm256_and_si256 (is_finite, _mm256_cmpeq_epi64 (exp, zi));
  y.x = _mm256_blendv_pd (y.x,
                          _mm256_mul_pd (y.x, _mm256_set1_pd (0x1p52)),
                          (__m256d) is_sub);
  exp = _mm256_blendv_epi8 (exp,
                            _mm256_sub_epi64 (_mm256_srli_epi64 (y.i, 52),
                                              _mm256_set1_epi64x (52ll)),
                            is_sub);
  // exponent
  *e = _mm256_and_si256 (is_finite, _mm256_sub_epi64 (exp, JBM_4xF64_BIAS));
  // build mantissa in [0.5,1)
  y.i
    = _mm256_or_si256 (vbias, _mm256_and_si256 (y.i, JBM_4xF64_BITS_MANTISSA));
  y.x = jbm_4xf64_copysign (y.x, x);
  return _mm256_blendv_pd (x, y.x, (__m256d) is_finite);
#endif
}

/**
 * Function to calculate the function \f$2^n\f$ with n an integer vector
 * (__m256i)
 *
 * \return function value (__m256d).
 */
static inline __m256d
jbm_4xf64_exp2n (const __m256i e)       ///< exponent vector (__m256i).
{
#if JBM_AVX512
  return _mm256_scalef_pd (_mm256_set1_pd (1.), _mm256_cvtepi64_pd (e));
#else
  const __m256i v1023 = _mm256_set1_epi64x (1023ll);
  JBM4xF64 x;
  // normal and subnormal
  x.i = _mm256_blendv_epi8 (_mm256_slli_epi64 (_mm256_add_epi64 (e, v1023), 52),
                            _mm256_sllv_epi64 (_mm256_set1_epi64x (1ll),
                                               _mm256_add_epi64 (e,
                                                                 _mm256_set1_epi64x
                                                                 (1074ll))),
                            _mm256_cmpgt_epi64 (_mm256_set1_epi64x (-1022ll),
                                                e));
  // zero
  x.i
    = _mm256_andnot_si256 (_mm256_cmpgt_epi64 (_mm256_set1_epi64x (-1074ll), e),
                           x.i);
  // infinity
  x.i = _mm256_blendv_epi8 (x.i, JBM_4xF64_BITS_EXPONENT,
                            _mm256_cmpgt_epi64 (e, v1023));
  return x.x;
#endif
}

/**
 * Function to implement the standard ldexp function (__m256d).
 *
 * \return function value (__m256d).
 */
static inline __m256d
jbm_4xf64_ldexp (const __m256d x,       ///< __m256d vector.
                 __m256i e)     ///< exponent vector (__m256i).
{
#if JBM_AVX512
  return _mm256_scalef_pd (x, _mm256_cvtepi64_pd (e));
#else
  const __m256i v0 = _mm256_setzero_si256 ();
  const __m256i v1022 = _mm256_set1_epi64x (1022ll);
  const __m256i v1023 = _mm256_set1_epi64x (1023ll);
  const __m256i v2044 = _mm256_set1_epi64x (2044ll);
  const __m256i v4090 = _mm256_set1_epi64x (4090ll);
  JBM4xF64 s1, s2;
  __m256i eb = _mm256_add_epi64 (e, v2044);
  eb = _mm256_andnot_si256 (_mm256_cmpgt_epi64 (v0, eb), eb);
  eb = _mm256_blendv_epi8 (eb, v4090, _mm256_cmpgt_epi64 (eb, v4090));
  s1.i
    = _mm256_slli_epi64
    (_mm256_add_epi64 (_mm256_sub_epi64 (_mm256_srli_epi64 (eb, 1), v1022),
                       v1023), 52);
  s2.i
    = _mm256_slli_epi64
    (_mm256_add_epi64 (_mm256_sub_epi64 (_mm256_sub_epi64 (eb, v2044), e1),
                       v1023), 52);
  return _mm256_mul_pd (_mm256_mul_pd (x, s1.x), s2.x);
#endif
}

/**
 * Function to calculate a 1st order polynomial (__m256d).
 *
 * \return __m256d vector of polynomial values.
 */
static inline __m256d
jbm_4xf64_polynomial_1 (const __m256d x,        ///< __m256d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm256_fmadd_pd (x, _mm256_set1_pd (p[1]), _mm256_set1_pd (p[0]));
}

/**
 * Function to calculate a 2nd order polynomial (__m256d).
 *
 * \return __m256d vector of polynomial values.
 */
static inline __m256d
jbm_4xf64_polynomial_2 (const __m256d x,        ///< __m256d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm256_fmadd_pd (x, jbm_4xf64_polynomial_1 (x, p + 1),
                          _mm256_set1_pd (p[0]));
}

/**
 * Function to calculate a 3rd order polynomial (__m256d).
 *
 * \return __m256d vector of polynomial values.
 */
static inline __m256d
jbm_4xf64_polynomial_3 (const __m256d x,        ///< __m256d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm256_fmadd_pd (x, jbm_4xf64_polynomial_2 (x, p + 1),
                          _mm256_set1_pd (p[0]));
}

/**
 * Function to calculate a 4th order polynomial (__m256d).
 *
 * \return __m256d vector of polynomial values.
 */
static inline __m256d
jbm_4xf64_polynomial_4 (const __m256d x,        ///< __m256d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm256_fmadd_pd (x, jbm_4xf64_polynomial_3 (x, p + 1),
                          _mm256_set1_pd (p[0]));
}

/**
 * Function to calculate a 5th order polynomial (__m256d).
 *
 * \return __m256d vector of polynomial values.
 */
static inline __m256d
jbm_4xf64_polynomial_5 (const __m256d x,        ///< __m256d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm256_fmadd_pd (x, jbm_4xf64_polynomial_4 (x, p + 1),
                          _mm256_set1_pd (p[0]));
}

/**
 * Function to calculate a 6th order polynomial (__m256d).
 *
 * \return __m256d vector of polynomial values.
 */
static inline __m256d
jbm_4xf64_polynomial_6 (const __m256d x,        ///< __m256d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm256_fmadd_pd (x, jbm_4xf64_polynomial_5 (x, p + 1),
                          _mm256_set1_pd (p[0]));
}

/**
 * Function to calculate a 7th order polynomial (__m256d).
 *
 * \return __m256d vector of polynomial values.
 */
static inline __m256d
jbm_4xf64_polynomial_7 (const __m256d x,        ///< __m256d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm256_fmadd_pd (x, jbm_4xf64_polynomial_6 (x, p + 1),
                          _mm256_set1_pd (p[0]));
}

/**
 * Function to calculate a 8th order polynomial (__m256d).
 *
 * \return __m256d vector of polynomial values.
 */
static inline __m256d
jbm_4xf64_polynomial_8 (const __m256d x,        ///< __m256d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm256_fmadd_pd (x, jbm_4xf64_polynomial_7 (x, p + 1),
                          _mm256_set1_pd (p[0]));
}

/**
 * Function to calculate a 9th order polynomial (__m256d).
 *
 * \return __m256d vector of polynomial values.
 */
static inline __m256d
jbm_4xf64_polynomial_9 (const __m256d x,        ///< __m256d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm256_fmadd_pd (x, jbm_4xf64_polynomial_8 (x, p + 1),
                          _mm256_set1_pd (p[0]));
}

/**
 * Function to calculate a 10th order polynomial (__m256d).
 *
 * \return __m256d vector of polynomial values.
 */
static inline __m256d
jbm_4xf64_polynomial_10 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_fmadd_pd (x, jbm_4xf64_polynomial_9 (x, p + 1),
                          _mm256_set1_pd (p[0]));
}

/**
 * Function to calculate a 11th order polynomial (__m256d).
 *
 * \return __m256d vector of polynomial values.
 */
static inline __m256d
jbm_4xf64_polynomial_11 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_fmadd_pd (x, jbm_4xf64_polynomial_10 (x, p + 1),
                          _mm256_set1_pd (p[0]));
}

/**
 * Function to calculate a 12th order polynomial (__m256d).
 *
 * \return __m256d vector of polynomial values.
 */
static inline __m256d
jbm_4xf64_polynomial_12 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_fmadd_pd (x, jbm_4xf64_polynomial_11 (x, p + 1),
                          _mm256_set1_pd (p[0]));
}

/**
 * Function to calculate a 13th order polynomial (__m256d).
 *
 * \return __m256d vector of polynomial values.
 */
static inline __m256d
jbm_4xf64_polynomial_13 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_fmadd_pd (x, jbm_4xf64_polynomial_12 (x, p + 1),
                          _mm256_set1_pd (p[0]));
}

/**
 * Function to calculate a 14th order polynomial (__m256d).
 *
 * \return __m256d vector of polynomial values.
 */
static inline __m256d
jbm_4xf64_polynomial_14 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_fmadd_pd (x, jbm_4xf64_polynomial_13 (x, p + 1),
                          _mm256_set1_pd (p[0]));
}

/**
 * Function to calculate a 15th order polynomial (__m256d).
 *
 * \return __m256d vector of polynomial values.
 */
static inline __m256d
jbm_4xf64_polynomial_15 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_fmadd_pd (x, jbm_4xf64_polynomial_14 (x, p + 1),
                          _mm256_set1_pd (p[0]));
}

/**
 * Function to calculate a 16th order polynomial (__m256d).
 *
 * \return __m256d vector of polynomial values.
 */
static inline __m256d
jbm_4xf64_polynomial_16 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_fmadd_pd (x, jbm_4xf64_polynomial_15 (x, p + 1),
                          _mm256_set1_pd (p[0]));
}

/**
 * Function to calculate a 17th order polynomial (__m256d).
 *
 * \return __m256d vector of polynomial values.
 */
static inline __m256d
jbm_4xf64_polynomial_17 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_fmadd_pd (x, jbm_4xf64_polynomial_16 (x, p + 1),
                          _mm256_set1_pd (p[0]));
}

/**
 * Function to calculate a 18th order polynomial (__m256d).
 *
 * \return __m256d vector of polynomial values.
 */
static inline __m256d
jbm_4xf64_polynomial_18 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_fmadd_pd (x, jbm_4xf64_polynomial_17 (x, p + 1),
                          _mm256_set1_pd (p[0]));
}

/**
 * Function to calculate a 19th order polynomial (__m256d).
 *
 * \return __m256d vector of polynomial values.
 */
static inline __m256d
jbm_4xf64_polynomial_19 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_fmadd_pd (x, jbm_4xf64_polynomial_18 (x, p + 1),
                          _mm256_set1_pd (p[0]));
}

/**
 * Function to calculate a 20th order polynomial (__m256d).
 *
 * \return __m256d vector of polynomial values.
 */
static inline __m256d
jbm_4xf64_polynomial_20 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_fmadd_pd (x, jbm_4xf64_polynomial_19 (x, p + 1),
                          _mm256_set1_pd (p[0]));
}

/**
 * Function to calculate a 21th order polynomial (__m256d).
 *
 * \return __m256d vector of polynomial values.
 */
static inline __m256d
jbm_4xf64_polynomial_21 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_fmadd_pd (x, jbm_4xf64_polynomial_20 (x, p + 1),
                          _mm256_set1_pd (p[0]));
}

/**
 * Function to calculate a 22th order polynomial (__m256d).
 *
 * \return __m256d vector of polynomial values.
 */
static inline __m256d
jbm_4xf64_polynomial_22 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_fmadd_pd (x, jbm_4xf64_polynomial_21 (x, p + 1),
                          _mm256_set1_pd (p[0]));
}

/**
 * Function to calculate a 23th order polynomial (__m256d).
 *
 * \return __m256d vector of polynomial values.
 */
static inline __m256d
jbm_4xf64_polynomial_23 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_fmadd_pd (x, jbm_4xf64_polynomial_22 (x, p + 1),
                          _mm256_set1_pd (p[0]));
}

/**
 * Function to calculate a 24th order polynomial (__m256d).
 *
 * \return __m256d vector of polynomial values.
 */
static inline __m256d
jbm_4xf64_polynomial_24 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_fmadd_pd (x, jbm_4xf64_polynomial_23 (x, p + 1),
                          _mm256_set1_pd (p[0]));
}

/**
 * Function to calculate a 25th order polynomial (__m256d).
 *
 * \return __m256d vector of polynomial values.
 */
static inline __m256d
jbm_4xf64_polynomial_25 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_fmadd_pd (x, jbm_4xf64_polynomial_24 (x, p + 1),
                          _mm256_set1_pd (p[0]));
}

/**
 * Function to calculate a 26th order polynomial (__m256d).
 *
 * \return __m256d vector of polynomial values.
 */
static inline __m256d
jbm_4xf64_polynomial_26 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_fmadd_pd (x, jbm_4xf64_polynomial_25 (x, p + 1),
                          _mm256_set1_pd (p[0]));
}

/**
 * Function to calculate a 27th order polynomial (__m256d).
 *
 * \return __m256d vector of polynomial values.
 */
static inline __m256d
jbm_4xf64_polynomial_27 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_fmadd_pd (x, jbm_4xf64_polynomial_26 (x, p + 1),
                          _mm256_set1_pd (p[0]));
}

/**
 * Function to calculate a 28th order polynomial (__m256d).
 *
 * \return __m256d vector of polynomial values.
 */
static inline __m256d
jbm_4xf64_polynomial_28 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_fmadd_pd (x, jbm_4xf64_polynomial_27 (x, p + 1),
                          _mm256_set1_pd (p[0]));
}

/**
 * Function to calculate a 29th order polynomial (__m256d).
 *
 * \return __m256d vector of polynomial values.
 */
static inline __m256d
jbm_4xf64_polynomial_29 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_fmadd_pd (x, jbm_4xf64_polynomial_28 (x, p + 1),
                          _mm256_set1_pd (p[0]));
}

/**
 * Function to calculate a 0th+1st order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_1_0 (const __m256d x,        ///< __m256d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm256_div_pd (_mm256_set1_pd (p[0]),
                        _mm256_fmadd_pd (x, _mm256_set1_pd (p[1]),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 0th+2nd order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_2_0 (const __m256d x,        ///< __m256d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm256_div_pd (_mm256_set1_pd (p[0]),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_1 (x, p + 1),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+1st order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_2_1 (const __m256d x,        ///< __m256d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_1 (x, p),
                        _mm256_fmadd_pd (x, _mm256_set1_pd (p[2]),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 0th+3rd order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_3_0 (const __m256d x,        ///< __m256d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm256_div_pd (_mm256_set1_pd (p[0]),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_2 (x, p + 1),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+2nd order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_3_1 (const __m256d x,        ///< __m256d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_1 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_1 (x, p + 2),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+2nd order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_3_2 (const __m256d x,        ///< __m256d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_2 (x, p),
                        _mm256_fmadd_pd (x, _mm256_set1_pd (p[3]),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 0th+4th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_4_0 (const __m256d x,        ///< __m256d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm256_div_pd (_mm256_set1_pd (p[0]),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_3 (x, p + 1),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+3rd order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_4_1 (const __m256d x,        ///< __m256d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_1 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_2 (x, p + 2),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 2nd+2nd order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_4_2 (const __m256d x,        ///< __m256d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_2 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_1 (x, p + 3),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+3rd order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_4_3 (const __m256d x,        ///< __m256d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_3 (x, p),
                        _mm256_fmadd_pd (x, _mm256_set1_pd (p[4]),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 0th+5th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_5_0 (const __m256d x,        ///< __m256d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm256_div_pd (_mm256_set1_pd (p[0]),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_4 (x, p + 1),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+4th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_5_1 (const __m256d x,        ///< __m256d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_1 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_3 (x, p + 2),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 2nd+3rd order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_5_2 (const __m256d x,        ///< __m256d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_2 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_2 (x, p + 3),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 3rd+2nd order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_5_3 (const __m256d x,        ///< __m256d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_3 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_1 (x, p + 4),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+4th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_5_4 (const __m256d x,        ///< __m256d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_4 (x, p),
                        _mm256_fmadd_pd (x, _mm256_set1_pd (p[5]),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 0th+6th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_6_0 (const __m256d x,        ///< __m256d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm256_div_pd (_mm256_set1_pd (p[0]),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_5 (x, p + 1),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+5th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_6_1 (const __m256d x,        ///< __m256d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_1 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_4 (x, p + 2),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 2nd+4th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_6_2 (const __m256d x,        ///< __m256d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_2 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_3 (x, p + 3),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 3rd+3rd order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_6_3 (const __m256d x,        ///< __m256d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_3 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_2 (x, p + 4),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 4th+2nd order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_6_4 (const __m256d x,        ///< __m256d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_4 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_1 (x, p + 5),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+5th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_6_5 (const __m256d x,        ///< __m256d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_5 (x, p),
                        _mm256_fmadd_pd (x, _mm256_set1_pd (p[6]),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 0th+7th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_7_0 (const __m256d x,        ///< __m256d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm256_div_pd (_mm256_set1_pd (p[0]),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_6 (x, p + 1),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+6th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_7_1 (const __m256d x,        ///< __m256d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_1 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_5 (x, p + 2),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 2nd+5th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_7_2 (const __m256d x,        ///< __m256d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_2 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_4 (x, p + 3),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 3rd+4th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_7_3 (const __m256d x,        ///< __m256d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_3 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_3 (x, p + 4),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 4th+3rd order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_7_4 (const __m256d x,        ///< __m256d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_4 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_2 (x, p + 5),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 5th+2nd order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_7_5 (const __m256d x,        ///< __m256d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_5 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_1 (x, p + 6),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+6th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_7_6 (const __m256d x,        ///< __m256d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_6 (x, p),
                        _mm256_fmadd_pd (x, _mm256_set1_pd (p[7]),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 0th+8th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_8_0 (const __m256d x,        ///< __m256d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm256_div_pd (_mm256_set1_pd (p[0]),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_7 (x, p + 1),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+7th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_8_1 (const __m256d x,        ///< __m256d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_1 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_6 (x, p + 2),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 2nd+6th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_8_2 (const __m256d x,        ///< __m256d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_2 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_5 (x, p + 3),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 3rd+5th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_8_3 (const __m256d x,        ///< __m256d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_3 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_4 (x, p + 4),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 4th+4th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_8_4 (const __m256d x,        ///< __m256d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_4 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_3 (x, p + 5),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 5th+3rd order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_8_5 (const __m256d x,        ///< __m256d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_5 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_2 (x, p + 6),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 6th+2nd order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_8_6 (const __m256d x,        ///< __m256d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_6 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_1 (x, p + 7),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+7th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_8_7 (const __m256d x,        ///< __m256d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_7 (x, p),
                        _mm256_fmadd_pd (x, _mm256_set1_pd (p[8]),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 0th+9th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_9_0 (const __m256d x,        ///< __m256d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm256_div_pd (_mm256_set1_pd (p[0]),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_8 (x, p + 1),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+8th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_9_1 (const __m256d x,        ///< __m256d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_1 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_7 (x, p + 2),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 2nd+7th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_9_2 (const __m256d x,        ///< __m256d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_2 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_6 (x, p + 3),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 3rd+6th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_9_3 (const __m256d x,        ///< __m256d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_3 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_5 (x, p + 4),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 4th+5th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_9_4 (const __m256d x,        ///< __m256d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_4 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_4 (x, p + 5),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 5th+4th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_9_5 (const __m256d x,        ///< __m256d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_5 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_3 (x, p + 6),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 6th+3rd order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_9_6 (const __m256d x,        ///< __m256d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_6 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_2 (x, p + 7),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 7th+2nd order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_9_7 (const __m256d x,        ///< __m256d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_7 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_1 (x, p + 8),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+8th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_9_8 (const __m256d x,        ///< __m256d vector.
                        const double *p)        ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_8 (x, p),
                        _mm256_fmadd_pd (x, _mm256_set1_pd (p[9]),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 0th+10th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_10_0 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (_mm256_set1_pd (p[0]),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_9 (x, p + 1),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+9th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_10_1 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_1 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_8 (x, p + 2),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 2nd+8th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_10_2 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_2 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_7 (x, p + 3),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 3rd+7th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_10_3 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_3 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_6 (x, p + 4),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 4th+6th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_10_4 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_4 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_5 (x, p + 5),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 5th+5th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_10_5 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_5 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_4 (x, p + 6),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 6th+4th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_10_6 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_6 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_3 (x, p + 7),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 7th+3rd order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_10_7 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_7 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_2 (x, p + 8),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 8th+2nd order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_10_8 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_8 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_1 (x, p + 9),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+9th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_10_9 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_9 (x, p),
                        _mm256_fmadd_pd (x, _mm256_set1_pd (p[10]),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 0th+11th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_11_0 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (_mm256_set1_pd (p[0]),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_10 (x, p + 1),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+10th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_11_1 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_1 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_9 (x, p + 2),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 2nd+9th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_11_2 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_2 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_8 (x, p + 3),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 3rd+8th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_11_3 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_3 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_7 (x, p + 4),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 4th+7th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_11_4 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_4 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_6 (x, p + 5),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 5th+6th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_11_5 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_5 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_5 (x, p + 6),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 6th+5th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_11_6 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_6 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_4 (x, p + 7),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 7th+4th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_11_7 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_7 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_3 (x, p + 8),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 8th+3rd order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_11_8 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_8 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_2 (x, p + 9),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 9th+2nd order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_11_9 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_9 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_1 (x, p + 10),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+10th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_11_10 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_10 (x, p),
                        _mm256_fmadd_pd (x, _mm256_set1_pd (p[11]),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 0th+12th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_12_0 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (_mm256_set1_pd (p[0]),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_11 (x, p + 1),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+11th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_12_1 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_1 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_10 (x, p + 2),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 2nd+10th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_12_2 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_2 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_9 (x, p + 3),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 3rd+9th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_12_3 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_3 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_8 (x, p + 4),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 4th+8th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_12_4 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_4 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_7 (x, p + 5),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 5th+7th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_12_5 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_5 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_6 (x, p + 6),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 6th+6th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_12_6 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_6 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_5 (x, p + 7),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 7th+5th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_12_7 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_7 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_4 (x, p + 8),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 8th+4th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_12_8 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_8 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_3 (x, p + 9),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 9th+3rd order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_12_9 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_9 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_2 (x, p + 10),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 10th+2nd order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_12_10 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_10 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_1 (x, p + 11),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+11th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_12_11 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_11 (x, p),
                        _mm256_fmadd_pd (x, _mm256_set1_pd (p[12]),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 0th+13th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_13_0 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (_mm256_set1_pd (p[0]),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_12 (x, p + 1),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+12th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_13_1 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_1 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_11 (x, p + 2),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 2nd+11th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_13_2 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_2 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_10 (x, p + 3),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 3rd+10th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_13_3 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_3 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_9 (x, p + 4),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 4th+9th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_13_4 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_4 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_8 (x, p + 5),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 5th+8th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_13_5 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_5 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_7 (x, p + 6),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 6th+7th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_13_6 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_6 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_6 (x, p + 7),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 7th+6th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_13_7 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_7 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_5 (x, p + 8),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 8th+5th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_13_8 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_8 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_4 (x, p + 9),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 9th+4th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_13_9 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_9 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_3 (x, p + 10),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 10th+3rd order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_13_10 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_10 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_2 (x, p + 11),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 11th+2nd order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_13_11 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_11 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_1 (x, p + 12),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+12th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_13_12 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_12 (x, p),
                        _mm256_fmadd_pd (x, _mm256_set1_pd (p[13]),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 0th+14th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_14_0 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (_mm256_set1_pd (p[0]),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_13 (x, p + 1),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+13th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_14_1 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_1 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_12 (x, p + 2),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 2nd+12th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_14_2 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_2 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_11 (x, p + 3),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 3rd+11th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_14_3 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_3 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_10 (x, p + 4),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 4th+10th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_14_4 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_4 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_9 (x, p + 5),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 5th+9th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_14_5 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_5 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_8 (x, p + 6),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 6th+8th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_14_6 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_6 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_7 (x, p + 7),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 7th+7th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_14_7 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_7 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_6 (x, p + 8),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 8th+6th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_14_8 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_8 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_5 (x, p + 9),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 9th+5th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_14_9 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_9 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_4 (x, p + 10),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 10th+4th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_14_10 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_10 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_3 (x, p + 11),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 11th+3rd order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_14_11 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_11 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_2 (x, p + 12),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 12th+2nd order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_14_12 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_12 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_1 (x, p + 13),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+13th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_14_13 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_13 (x, p),
                        _mm256_fmadd_pd (x, _mm256_set1_pd (p[14]),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 0th+15th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_15_0 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (_mm256_set1_pd (p[0]),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_14 (x, p + 1),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+14th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_15_1 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_1 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_13 (x, p + 2),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 2nd+13th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_15_2 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_2 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_12 (x, p + 3),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 3rd+12th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_15_3 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_3 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_11 (x, p + 4),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 4th+11th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_15_4 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_4 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_10 (x, p + 5),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 5th+10th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_15_5 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_5 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_9 (x, p + 6),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 6th+9th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_15_6 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_6 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_8 (x, p + 7),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 7th+8th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_15_7 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_7 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_7 (x, p + 8),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 8th+7th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_15_8 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_8 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_6 (x, p + 9),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 9th+6th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_15_9 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_9 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_5 (x, p + 10),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 10th+5th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_15_10 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_10 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_4 (x, p + 11),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 11th+4th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_15_11 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_11 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_3 (x, p + 12),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 12th+3rd order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_15_12 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_12 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_2 (x, p + 13),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 13th+2nd order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_15_13 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_13 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_1 (x, p + 14),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+14th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_15_14 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_14 (x, p),
                        _mm256_fmadd_pd (x, _mm256_set1_pd (p[15]),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 0th+16th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_16_0 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (_mm256_set1_pd (p[0]),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_15 (x, p + 1),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+15th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_16_1 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_1 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_14 (x, p + 2),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 2nd+14th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_16_2 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_2 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_13 (x, p + 3),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 3rd+13th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_16_3 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_3 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_12 (x, p + 4),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 4th+12th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_16_4 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_4 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_11 (x, p + 5),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 5th+11th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_16_5 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_5 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_10 (x, p + 6),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 6th+10th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_16_6 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_6 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_9 (x, p + 7),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 7th+9th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_16_7 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_7 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_8 (x, p + 8),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 8th+8th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_16_8 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_8 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_7 (x, p + 9),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 9th+7th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_16_9 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_9 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_6 (x, p + 10),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 10th+6th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_16_10 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_10 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_5 (x, p + 11),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 11th+5th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_16_11 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_11 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_4 (x, p + 12),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 12th+4th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_16_12 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_12 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_3 (x, p + 13),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 13th+3rd order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_16_13 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_13 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_2 (x, p + 14),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 14th+2nd order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_16_14 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_14 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_1 (x, p + 15),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+15th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_16_15 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_15 (x, p),
                        _mm256_fmadd_pd (x, _mm256_set1_pd (p[16]),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 0th+17th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_17_0 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (_mm256_set1_pd (p[0]),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_16 (x, p + 1),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+16th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_17_1 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_1 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_15 (x, p + 2),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 2nd+15th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_17_2 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_2 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_14 (x, p + 3),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 3rd+14th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_17_3 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_3 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_13 (x, p + 4),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 4th+13th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_17_4 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_4 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_12 (x, p + 5),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 5th+12th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_17_5 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_5 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_11 (x, p + 6),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 6th+11th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_17_6 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_6 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_10 (x, p + 7),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 7th+10th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_17_7 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_7 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_9 (x, p + 8),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 8th+9th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_17_8 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_8 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_8 (x, p + 9),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 9th+8th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_17_9 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_9 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_7 (x, p + 10),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 10th+7th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_17_10 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_10 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_6 (x, p + 11),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 11th+6th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_17_11 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_11 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_5 (x, p + 12),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 12th+5th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_17_12 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_12 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_4 (x, p + 13),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 13th+4th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_17_13 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_13 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_3 (x, p + 14),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 14th+3rd order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_17_14 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_14 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_2 (x, p + 15),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 15th+2nd order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_17_15 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_15 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_1 (x, p + 16),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+16th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_17_16 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_16 (x, p),
                        _mm256_fmadd_pd (x, _mm256_set1_pd (p[17]),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 0th+18th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_18_0 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (_mm256_set1_pd (p[0]),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_17 (x, p + 1),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+17th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_18_1 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_1 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_16 (x, p + 2),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 2nd+16th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_18_2 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_2 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_15 (x, p + 3),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 3rd+15th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_18_3 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_3 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_14 (x, p + 4),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 4th+14th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_18_4 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_4 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_13 (x, p + 5),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 5th+13th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_18_5 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_5 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_12 (x, p + 6),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 6th+12th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_18_6 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_6 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_11 (x, p + 7),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 7th+11th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_18_7 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_7 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_10 (x, p + 8),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 8th+10th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_18_8 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_8 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_9 (x, p + 9),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 9th+9th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_18_9 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_9 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_8 (x, p + 10),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 10th+8th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_18_10 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_10 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_7 (x, p + 11),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 11th+7th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_18_11 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_11 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_6 (x, p + 12),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 12th+6th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_18_12 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_12 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_5 (x, p + 13),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 13th+5th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_18_13 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_13 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_4 (x, p + 14),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 14th+4th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_18_14 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_14 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_3 (x, p + 15),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 15th+3rd order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_18_15 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_15 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_2 (x, p + 16),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 16th+2nd order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_18_16 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_16 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_1 (x, p + 17),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+17th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_18_17 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_17 (x, p),
                        _mm256_fmadd_pd (x, _mm256_set1_pd (p[18]),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 0th+19th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_19_0 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (_mm256_set1_pd (p[0]),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_18 (x, p + 1),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+18th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_19_1 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_1 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_17 (x, p + 2),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 2nd+17th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_19_2 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_2 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_16 (x, p + 3),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 3rd+16th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_19_3 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_3 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_15 (x, p + 4),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 4th+15th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_19_4 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_4 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_14 (x, p + 5),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 5th+14th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_19_5 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_5 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_13 (x, p + 6),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 6th+13th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_19_6 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_6 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_12 (x, p + 7),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 7th+12th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_19_7 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_7 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_11 (x, p + 8),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 8th+11th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_19_8 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_8 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_10 (x, p + 9),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 9th+10th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_19_9 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_9 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_9 (x, p + 10),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 10th+9th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_19_10 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_10 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_8 (x, p + 11),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 11th+8th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_19_11 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_11 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_7 (x, p + 12),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 12th+7th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_19_12 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_12 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_6 (x, p + 13),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 13th+6th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_19_13 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_13 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_5 (x, p + 14),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 14th+5th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_19_14 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_14 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_4 (x, p + 15),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 15th+4th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_19_15 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_15 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_3 (x, p + 16),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 16th+3rd order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_19_16 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_16 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_2 (x, p + 17),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 17th+2nd order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_19_17 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_17 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_1 (x, p + 18),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+18th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_19_18 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_18 (x, p),
                        _mm256_fmadd_pd (x, _mm256_set1_pd (p[19]),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 0th+20th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_20_0 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (_mm256_set1_pd (p[0]),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_19 (x, p + 1),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+19th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_20_1 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_1 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_18 (x, p + 2),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 2nd+18th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_20_2 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_2 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_17 (x, p + 3),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 3rd+17th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_20_3 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_3 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_16 (x, p + 4),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 4th+16th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_20_4 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_4 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_15 (x, p + 5),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 5th+15th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_20_5 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_5 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_14 (x, p + 6),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 6th+14th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_20_6 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_6 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_13 (x, p + 7),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 7th+13th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_20_7 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_7 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_12 (x, p + 8),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 8th+12th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_20_8 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_8 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_11 (x, p + 9),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 9th+11th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_20_9 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_9 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_10 (x, p + 10),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 10th+10th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_20_10 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_10 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_9 (x, p + 11),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 11th+9th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_20_11 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_11 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_8 (x, p + 12),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 12th+8th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_20_12 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_12 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_7 (x, p + 13),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 13th+7th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_20_13 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_13 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_6 (x, p + 14),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 14th+6th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_20_14 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_14 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_5 (x, p + 15),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 15th+5th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_20_15 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_15 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_4 (x, p + 16),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 16th+4th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_20_16 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_16 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_3 (x, p + 17),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 17th+3rd order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_20_17 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_17 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_2 (x, p + 18),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 18th+2nd order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_20_18 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_18 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_1 (x, p + 19),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+19th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_20_19 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_19 (x, p),
                        _mm256_fmadd_pd (x, _mm256_set1_pd (p[20]),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 0th+21th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_21_0 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (_mm256_set1_pd (p[0]),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_20 (x, p + 1),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+20th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_21_1 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_1 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_19 (x, p + 2),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 2nd+19th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_21_2 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_2 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_18 (x, p + 3),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 3rd+18th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_21_3 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_3 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_17 (x, p + 4),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 4th+17th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_21_4 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_4 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_16 (x, p + 5),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 5th+16th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_21_5 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_5 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_15 (x, p + 6),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 6th+15th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_21_6 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_6 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_14 (x, p + 7),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 7th+14th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_21_7 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_7 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_13 (x, p + 8),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 8th+13th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_21_8 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_8 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_12 (x, p + 9),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 9th+12th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_21_9 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_9 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_11 (x, p + 10),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 10th+11th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_21_10 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_10 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_10 (x, p + 11),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 11th+10th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_21_11 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_11 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_9 (x, p + 12),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 12th+9th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_21_12 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_12 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_8 (x, p + 13),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 13th+8th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_21_13 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_13 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_7 (x, p + 14),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 14th+7th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_21_14 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_14 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_6 (x, p + 15),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 15th+6th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_21_15 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_15 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_5 (x, p + 16),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 16th+5th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_21_16 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_16 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_4 (x, p + 17),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 17th+4th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_21_17 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_17 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_3 (x, p + 18),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 18th+3rd order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_21_18 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_18 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_2 (x, p + 19),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 19th+2nd order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_21_19 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_19 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_1 (x, p + 20),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+20th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_21_20 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_20 (x, p),
                        _mm256_fmadd_pd (x, _mm256_set1_pd (p[21]),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 0th+22th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_22_0 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (_mm256_set1_pd (p[0]),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_21 (x, p + 1),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+21th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_22_1 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_1 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_20 (x, p + 2),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 2nd+20th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_22_2 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_2 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_19 (x, p + 3),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 3rd+19th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_22_3 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_3 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_18 (x, p + 4),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 4th+18th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_22_4 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_4 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_17 (x, p + 5),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 5th+17th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_22_5 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_5 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_16 (x, p + 6),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 6th+16th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_22_6 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_6 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_15 (x, p + 7),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 7th+15th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_22_7 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_7 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_14 (x, p + 8),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 8th+14th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_22_8 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_8 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_13 (x, p + 9),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 9th+13th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_22_9 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_9 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_12 (x, p + 10),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 10th+12th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_22_10 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_10 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_11 (x, p + 11),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 11th+11th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_22_11 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_11 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_10 (x, p + 12),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 12th+10th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_22_12 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_12 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_9 (x, p + 13),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 13th+9th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_22_13 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_13 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_8 (x, p + 14),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 14th+8th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_22_14 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_14 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_7 (x, p + 15),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 15th+7th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_22_15 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_15 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_6 (x, p + 16),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 16th+6th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_22_16 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_16 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_5 (x, p + 17),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 17th+5th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_22_17 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_17 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_4 (x, p + 18),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 18th+4th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_22_18 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_18 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_3 (x, p + 19),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 19th+3rd order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_22_19 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_19 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_2 (x, p + 20),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 20th+2nd order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_22_20 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_20 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_1 (x, p + 21),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+21th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_22_21 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_21 (x, p),
                        _mm256_fmadd_pd (x, _mm256_set1_pd (p[22]),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 0th+23th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_23_0 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (_mm256_set1_pd (p[0]),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_22 (x, p + 1),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+22th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_23_1 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_1 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_21 (x, p + 2),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 2nd+21th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_23_2 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_2 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_20 (x, p + 3),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 3rd+20th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_23_3 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_3 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_19 (x, p + 4),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 4th+19th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_23_4 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_4 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_18 (x, p + 5),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 5th+18th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_23_5 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_5 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_17 (x, p + 6),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 6th+17th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_23_6 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_6 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_16 (x, p + 7),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 7th+16th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_23_7 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_7 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_15 (x, p + 8),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 8th+15th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_23_8 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_8 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_14 (x, p + 9),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 9th+14th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_23_9 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_9 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_13 (x, p + 10),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 10th+13th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_23_10 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_10 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_12 (x, p + 11),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 11th+12th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_23_11 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_11 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_11 (x, p + 12),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 12th+11th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_23_12 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_12 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_10 (x, p + 13),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 13th+10th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_23_13 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_13 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_9 (x, p + 14),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 14th+9th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_23_14 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_14 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_8 (x, p + 15),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 15th+8th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_23_15 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_15 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_7 (x, p + 16),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 16th+7th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_23_16 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_16 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_6 (x, p + 17),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 17th+6th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_23_17 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_17 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_5 (x, p + 18),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 18th+5th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_23_18 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_18 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_4 (x, p + 19),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 19th+4th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_23_19 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_19 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_3 (x, p + 20),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 20th+3rd order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_23_20 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_20 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_2 (x, p + 21),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 21th+2nd order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_23_21 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_21 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_1 (x, p + 22),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+22th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_23_22 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_22 (x, p),
                        _mm256_fmadd_pd (x, _mm256_set1_pd (p[23]),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 0th+24th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_24_0 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (_mm256_set1_pd (p[0]),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_23 (x, p + 1),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+23th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_24_1 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_1 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_22 (x, p + 2),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 2nd+22th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_24_2 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_2 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_21 (x, p + 3),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 3rd+21th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_24_3 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_3 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_20 (x, p + 4),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 4th+20th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_24_4 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_4 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_19 (x, p + 5),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 5th+19th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_24_5 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_5 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_18 (x, p + 6),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 6th+18th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_24_6 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_6 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_17 (x, p + 7),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 7th+17th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_24_7 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_7 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_16 (x, p + 8),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 8th+16th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_24_8 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_8 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_15 (x, p + 9),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 9th+15th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_24_9 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_9 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_14 (x, p + 10),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 10th+14th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_24_10 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_10 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_13 (x, p + 11),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 11th+13th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_24_11 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_11 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_12 (x, p + 12),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 12th+12th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_24_12 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_12 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_11 (x, p + 13),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 13th+11th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_24_13 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_13 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_10 (x, p + 14),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 14th+10th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_24_14 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_14 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_9 (x, p + 15),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 15th+9th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_24_15 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_15 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_8 (x, p + 16),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 16th+8th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_24_16 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_16 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_7 (x, p + 17),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 17th+7th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_24_17 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_17 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_6 (x, p + 18),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 18th+6th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_24_18 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_18 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_5 (x, p + 19),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 19th+5th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_24_19 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_19 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_4 (x, p + 20),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 20th+4th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_24_20 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_20 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_3 (x, p + 21),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 21th+3rd order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_24_21 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_21 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_2 (x, p + 22),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 22th+2nd order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_24_22 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_22 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_1 (x, p + 23),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+23th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_24_23 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_23 (x, p),
                        _mm256_fmadd_pd (x, _mm256_set1_pd (p[24]),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 0th+25th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_25_0 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (_mm256_set1_pd (p[0]),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_24 (x, p + 1),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+24th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_25_1 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_1 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_23 (x, p + 2),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 2nd+23th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_25_2 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_2 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_22 (x, p + 3),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 3rd+22th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_25_3 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_3 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_21 (x, p + 4),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 4th+21th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_25_4 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_4 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_20 (x, p + 5),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 5th+20th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_25_5 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_5 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_19 (x, p + 6),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 6th+19th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_25_6 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_6 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_18 (x, p + 7),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 7th+18th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_25_7 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_7 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_17 (x, p + 8),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 8th+17th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_25_8 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_8 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_16 (x, p + 9),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 9th+16th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_25_9 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_9 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_15 (x, p + 10),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 10th+15th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_25_10 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_10 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_14 (x, p + 11),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 11th+14th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_25_11 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_11 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_13 (x, p + 12),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 12th+13th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_25_12 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_12 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_12 (x, p + 13),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 13th+12th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_25_13 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_13 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_11 (x, p + 14),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 14th+11th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_25_14 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_14 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_10 (x, p + 15),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 15th+10th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_25_15 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_15 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_9 (x, p + 16),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 16th+9th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_25_16 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_16 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_8 (x, p + 17),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 17th+8th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_25_17 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_17 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_7 (x, p + 18),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 18th+7th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_25_18 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_18 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_6 (x, p + 19),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 19th+6th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_25_19 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_19 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_5 (x, p + 20),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 20th+5th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_25_20 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_20 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_4 (x, p + 21),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 21th+4th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_25_21 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_21 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_3 (x, p + 22),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 22th+3rd order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_25_22 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_22 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_2 (x, p + 23),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 23th+2nd order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_25_23 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_23 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_1 (x, p + 24),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+24th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_25_24 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_24 (x, p),
                        _mm256_fmadd_pd (x, _mm256_set1_pd (p[25]),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 0th+26th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_26_0 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (_mm256_set1_pd (p[0]),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_25 (x, p + 1),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+25th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_26_1 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_1 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_24 (x, p + 2),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 2nd+24th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_26_2 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_2 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_23 (x, p + 3),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 3rd+23th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_26_3 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_3 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_22 (x, p + 4),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 4th+22th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_26_4 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_4 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_21 (x, p + 5),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 5th+21th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_26_5 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_5 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_20 (x, p + 6),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 6th+20th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_26_6 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_6 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_19 (x, p + 7),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 7th+19th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_26_7 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_7 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_18 (x, p + 8),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 8th+18th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_26_8 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_8 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_17 (x, p + 9),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 9th+17th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_26_9 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_9 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_16 (x, p + 10),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 10th+16th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_26_10 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_10 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_15 (x, p + 11),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 11th+15th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_26_11 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_11 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_14 (x, p + 12),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 12th+14th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_26_12 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_12 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_13 (x, p + 13),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 13th+13th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_26_13 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_13 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_12 (x, p + 14),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 14th+12th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_26_14 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_14 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_11 (x, p + 15),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 15th+11th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_26_15 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_15 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_10 (x, p + 16),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 16th+10th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_26_16 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_16 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_9 (x, p + 17),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 17th+9th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_26_17 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_17 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_8 (x, p + 18),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 18th+8th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_26_18 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_18 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_7 (x, p + 19),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 19th+7th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_26_19 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_19 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_6 (x, p + 20),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 20th+6th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_26_20 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_20 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_5 (x, p + 21),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 21th+5th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_26_21 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_21 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_4 (x, p + 22),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 22th+4th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_26_22 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_22 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_3 (x, p + 23),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 23th+3rd order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_26_23 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_23 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_2 (x, p + 24),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 24th+2nd order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_26_24 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_24 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_1 (x, p + 25),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+25th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_26_25 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_25 (x, p),
                        _mm256_fmadd_pd (x, _mm256_set1_pd (p[26]),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 0th+27th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_27_0 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (_mm256_set1_pd (p[0]),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_26 (x, p + 1),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+26th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_27_1 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_1 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_25 (x, p + 2),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 2nd+25th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_27_2 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_2 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_24 (x, p + 3),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 3rd+24th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_27_3 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_3 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_23 (x, p + 4),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 4th+23th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_27_4 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_4 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_22 (x, p + 5),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 5th+22th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_27_5 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_5 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_21 (x, p + 6),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 6th+21th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_27_6 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_6 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_20 (x, p + 7),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 7th+20th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_27_7 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_7 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_19 (x, p + 8),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 8th+19th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_27_8 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_8 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_18 (x, p + 9),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 9th+18th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_27_9 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_9 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_17 (x, p + 10),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 10th+17th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_27_10 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_10 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_16 (x, p + 11),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 11th+16th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_27_11 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_11 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_15 (x, p + 12),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 12th+15th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_27_12 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_12 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_14 (x, p + 13),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 13th+14th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_27_13 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_13 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_13 (x, p + 14),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 14th+13th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_27_14 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_14 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_12 (x, p + 15),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 15th+12th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_27_15 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_15 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_11 (x, p + 16),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 16th+11th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_27_16 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_16 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_10 (x, p + 17),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 17th+10th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_27_17 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_17 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_9 (x, p + 18),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 18th+9th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_27_18 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_18 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_8 (x, p + 19),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 19th+8th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_27_19 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_19 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_7 (x, p + 20),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 20th+7th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_27_20 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_20 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_6 (x, p + 21),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 21th+6th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_27_21 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_21 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_5 (x, p + 22),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 22th+5th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_27_22 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_22 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_4 (x, p + 23),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 23th+4th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_27_23 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_23 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_3 (x, p + 24),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 24th+3rd order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_27_24 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_24 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_2 (x, p + 25),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 25th+2nd order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_27_25 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_25 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_1 (x, p + 26),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+26th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_27_26 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_26 (x, p),
                        _mm256_fmadd_pd (x, _mm256_set1_pd (p[27]),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 0th+28th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_28_0 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (_mm256_set1_pd (p[0]),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_27 (x, p + 1),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+27th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_28_1 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_1 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_26 (x, p + 2),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 2nd+26th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_28_2 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_2 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_25 (x, p + 3),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 3rd+25th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_28_3 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_3 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_24 (x, p + 4),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 4th+24th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_28_4 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_4 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_23 (x, p + 5),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 5th+23th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_28_5 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_5 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_22 (x, p + 6),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 6th+22th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_28_6 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_6 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_21 (x, p + 7),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 7th+21th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_28_7 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_7 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_20 (x, p + 8),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 8th+20th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_28_8 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_8 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_19 (x, p + 9),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 9th+19th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_28_9 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_9 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_18 (x, p + 10),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 10th+18th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_28_10 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_10 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_17 (x, p + 11),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 11th+17th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_28_11 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_11 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_16 (x, p + 12),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 12th+16th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_28_12 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_12 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_15 (x, p + 13),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 13th+15th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_28_13 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_13 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_14 (x, p + 14),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 14th+14th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_28_14 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_14 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_13 (x, p + 15),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 15th+13th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_28_15 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_15 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_12 (x, p + 16),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 16th+12th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_28_16 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_16 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_11 (x, p + 17),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 17th+11th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_28_17 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_17 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_10 (x, p + 18),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 18th+10th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_28_18 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_18 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_9 (x, p + 19),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 19th+9th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_28_19 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_19 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_8 (x, p + 20),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 20th+8th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_28_20 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_20 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_7 (x, p + 21),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 21th+7th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_28_21 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_21 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_6 (x, p + 22),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 22th+6th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_28_22 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_22 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_5 (x, p + 23),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 23th+5th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_28_23 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_23 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_4 (x, p + 24),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 24th+4th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_28_24 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_24 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_3 (x, p + 25),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 25th+3rd order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_28_25 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_25 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_2 (x, p + 26),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 26th+2nd order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_28_26 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_26 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_1 (x, p + 27),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+27th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_28_27 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_27 (x, p),
                        _mm256_fmadd_pd (x, _mm256_set1_pd (p[28]),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 0th+29th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_29_0 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (_mm256_set1_pd (p[0]),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_28 (x, p + 1),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+28th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_29_1 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_1 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_27 (x, p + 2),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 2nd+27th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_29_2 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_2 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_26 (x, p + 3),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 3rd+26th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_29_3 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_3 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_25 (x, p + 4),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 4th+25th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_29_4 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_4 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_24 (x, p + 5),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 5th+24th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_29_5 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_5 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_23 (x, p + 6),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 6th+23th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_29_6 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_6 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_22 (x, p + 7),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 7th+22th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_29_7 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_7 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_21 (x, p + 8),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 8th+21th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_29_8 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_8 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_20 (x, p + 9),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 9th+20th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_29_9 (const __m256d x,       ///< __m256d vector.
                         const double *p)       ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_9 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_19 (x, p + 10),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 10th+19th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_29_10 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_10 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_18 (x, p + 11),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 11th+18th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_29_11 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_11 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_17 (x, p + 12),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 12th+17th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_29_12 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_12 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_16 (x, p + 13),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 13th+16th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_29_13 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_13 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_15 (x, p + 14),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 14th+15th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_29_14 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_14 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_14 (x, p + 15),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 15th+14th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_29_15 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_15 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_13 (x, p + 16),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 16th+13th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_29_16 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_16 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_12 (x, p + 17),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 17th+12th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_29_17 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_17 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_11 (x, p + 18),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 18th+11th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_29_18 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_18 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_10 (x, p + 19),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 19th+10th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_29_19 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_19 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_9 (x, p + 20),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 20th+9th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_29_20 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_20 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_8 (x, p + 21),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 21th+8th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_29_21 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_21 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_7 (x, p + 22),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 22th+7th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_29_22 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_22 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_6 (x, p + 23),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 23th+6th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_29_23 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_23 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_5 (x, p + 24),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 24th+5th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_29_24 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_24 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_4 (x, p + 25),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 25th+4th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_29_25 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_25 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_3 (x, p + 26),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 26th+3rd order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_29_26 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_26 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_2 (x, p + 27),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 27th+2nd order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_29_27 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_27 (x, p),
                        _mm256_fmadd_pd (x, jbm_4xf64_polynomial_1 (x, p + 28),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate a 1st+28th order rational (__m256d).
 *
 * \return __m256d vector of rational values.
 */
static inline __m256d
jbm_4xf64_rational_29_28 (const __m256d x,      ///< __m256d vector.
                          const double *p)      ///< array of coefficients.
{
  return _mm256_div_pd (jbm_4xf64_polynomial_28 (x, p),
                        _mm256_fmadd_pd (x, _mm256_set1_pd (p[29]),
                                         _mm256_set1_pd (1.)));
}

/**
 * Function to calculate the well-conditioned function cbrt(x) for x
 * \f$\in\left[\frac12\;,1\right]\f$ (__m256d).
 *
 * \return function value (__m256d).
 */
static inline __m256d
jbm_4xf64_cbrtwc (const __m256d x)
                  ///< __m256d vector \f$\in\left[\frac12,\;1\right]\f$.
{
  return jbm_4xf64_rational_11_6 (x, K_CBRTWC_F64);
}

/**
 * Function to calculate the function cbrt(x) using the jbm_4xf64_abs and
 * jbm_4xf64_pow functions (__m256d).
 *
 * \return function value (__m256d).
 */
static inline __m256d
jbm_4xf64_cbrt (const __m256d x)        ///< __m256d vector.
{
  __m256d xa, f, s;
  __m256i e, q, r;
  xa = jbm_4xf64_abs (x);
  f = jbm_4xf64_frexp (xa, &e);
  q = _mm256_cvtepi32_epi64
    (_mm_cvtps_epi32
     (_mm_floor_ps
      (_mm_mul_ps
       (_mm_cvtepi32_ps
        (_mm256_castsi256_si128
         (_mm256_permutevar8x32_epi32 (e, _mm256_setr_epi32 (0, 2, 4, 6,
                                                             0, 0, 0, 0)))),
        _mm_set1_ps (1.f / 3.f)))));
  r = _mm256_sub_epi64 (e, _mm256_add_epi64 (q, _mm256_add_epi64 (q, q)));
  s = _mm256_set1_pd (1.);
#if JBM_AVX512
  s = _mm256_mask_blend_pd (_mm256_cmpeq_epi64_mask (r, _mm256_set1_epi64x (1)),
                            s, JBM_4xF64_CBRT2);
  s = _mm256_mask_blend_pd (_mm256_cmpeq_epi64_mask (r, _mm256_set1_epi64x (2)),
                            s, JBM_4xF64_CBRT4);
#else
  s = _mm256_blendv_pd
    (s, JBM_4xF64_CBRT2,
     (__m256d) _mm256_cmpeq_epi64 (r, _mm256_set1_epi64x (1)));
  s = _mm256_blendv_pd
    (s, JBM_4xF64_CBRT4,
     (__m256d) _mm256_cmpeq_epi64 (r, _mm256_set1_epi64x (2)));
#endif
  return
    _mm256_blendv_pd
    (jbm_4xf64_copysign (jbm_4xf64_ldexp (_mm256_mul_pd (jbm_4xf64_cbrtwc (f),
                                                         s), q), x), x,
     _mm256_or_pd (_mm256_cmp_pd (xa, _mm256_setzero_pd (), _CMP_EQ_OQ),
                   _mm256_or_pd (_mm256_cmp_pd (xa, _mm256_set1_pd (INFINITY),
                                                _CMP_EQ_OQ),
                                 _mm256_cmp_pd (xa, xa, _CMP_NEQ_UQ))));
}

/**
 * Function to calculate the well-conditioned function expm1(x) for x in
 * [-log(2)/2,log(2)/2] (__m256d).
 *
 * \return function value (__m256d).
 */
static inline __m256d
jbm_4xf64_expm1wc (const __m256d x)
///< __m256d vector \f$\in\left[-\log(2)/2,\log(2)/2\right]\f$.
{
  return _mm256_mul_pd (x, jbm_4xf64_rational_8_2 (x, K_EXPM1WC_F64));
}

/**
 * Function to calculate the well-conditioned function exp2(x) for x in
 * \f$\in\left[\frac12\;,1\right]\f$ (__m256d).
 *
 * \return function value.
 */
static inline __m256d
jbm_4xf64_exp2wc (const __m256d x)
    ///< __m256d vector \f$\in[\frac12,1]\f$.
{
  return jbm_4xf64_rational_9_4 (x, K_EXP2WC_F64);
}

/**
 * Function to calculate the function exp2(x) using the jbm_expwc_4xf64 and
 * jbm_4xf64_exp2n functions.
 *
 * \return function value (__m256d).
 */
static inline __m256d
jbm_4xf64_exp2 (const __m256d x)        ///< __m256d vector.
{
#if JBM_AVX512
  const __m256d y = _mm256_floor_pd (x);
  return
    _mm256_scalef_pd
    (jbm_4xf64_exp2wc
     (_mm256_mask_mov_pd (_mm256_sub_pd (x, y),
                          _mm256_cmp_pd_mask (jbm_4xf64_abs (y),
                                              _mm256_set1_pd (INFINITY),
                                              _CMP_EQ_OQ),
                          _mm256_setzero_pd ())), y);
#else
  const __m256d y = _mm256_floor_pd (x);
  return
    _mm256_mul_pd
    (jbm_4xf64_exp2n
     (_mm256_cvtpd_epi64 (_mm256_max_pd (_mm256_min_pd (y,
                                                        _mm256_set1_pd (1024.)),
                                         _mm256_set1_pd (-1075.)))),
     jbm_4xf64_exp2wc
     (_mm256_andnot_pd (_mm256_cmp_pd (jbm_4xf64_abs (y),
                                       _mm256_set1_pd (INFINITY), _CMP_EQ_OQ),
                        _mm256_sub_pd (x, y))));
#endif
}

/**
 * Function to calculate the function exp(x) using the jbm_4xf64_exp2 function.
 *
 * \return function value (__m256d).
 */
static inline __m256d
jbm_4xf64_exp (const __m256d x) ///< __m256d vector.
{
  return jbm_4xf64_exp2 (_mm256_mul_pd (x, _mm256_set1_pd (M_LOG2E)));
}

/**
 * Function to calculate the function exp10(x) using the jbm_4xf64_exp2
 * function (__m256d).
 *
 * \return function value (__m256d).
 */
static inline __m256d
jbm_4xf64_exp10 (const __m256d x)       ///< __m256d vector.
{
  return jbm_4xf64_exp2 (_mm256_mul_pd (x, _mm256_set1_pd (JBM_LOG2_10)));
}

/**
 * Function to calculate the function expm1(x) using the jbm_4xf64_expm1wc and
 * jbm_4xf64_exp functions (__m256d).
 *
 * \return function value (__m256d).
 */
static inline __m256d
jbm_4xf64_expm1 (const __m256d x)       ///< __m256d vector.
{
  return
    _mm256_blendv_pd (_mm256_sub_pd (jbm_4xf64_exp (x), _mm256_set1_pd (1.)),
                      jbm_4xf64_expm1wc (x),
                      _mm256_cmp_pd (jbm_4xf64_abs (x),
                                     _mm256_set1_pd (M_LN2 / 2.), _CMP_LT_OS));
}

/**
 * Function to calculate the well-conditioned function log2(1+x) for x in
 * \f$[\sqrt{0.5}-1,\sqrt{2}-1]\f$ (__m256d).
 *
 * \return function value (__m256d).
 */
static inline __m256d
jbm_4xf64_log2wc (const __m256d x)      ///< __m256d vector \f$\in[0.5,1]\f$.
{
  return _mm256_mul_pd (x, jbm_4xf64_rational_11_5 (x, K_LOG2WC_F64));
}

/**
 * Function to calculate the function log_2(x) using jbm_logwc_4xf64 and
 * jbm_4xf64_frexp.
 *
 * \return function value (__m256d).
 */
static inline __m256d
jbm_4xf64_log2 (const __m256d x)        ///< __m256d vector.
{
  const __m256d v1 = _mm256_set1_pd (1.);
  const __m256d z = _mm256_setzero_pd ();
#if JBM_AVX512
  __m256d e = _mm256_getexp_pd (x);
  __m256d m = _mm256_getmant_pd (x, _MM_MANT_NORM_1_2, _MM_MANT_SIGN_zero);
  const __mmask8 gt = _mm256_cmp_pd_mask (m, _mm256_set1_pd (M_SQRT2),
                                          _CMP_GT_OQ);
  m = _mm256_mask_mul_pd (m, gt, m, _mm256_set1_pd (0.5));
  e = _mm256_mask_add_pd (e, gt, e, v1);
  const __m256d y
    = _mm256_mask_mov_pd (_mm256_add_pd (jbm_4xf64_log2wc (_mm256_sub_pd (m,
                                                                          v1)),
                                         e),
                          _mm256_cmp_pd_mask (x, z, _CMP_EQ_OQ),
                          _mm256_set1_pd (-INFINITY));
  return _mm256_mask_mov_pd (y, _mm256_cmp_pd_mask (x, z, _CMP_LT_OQ),
                             _mm256_set1_pd (NAN));
#else
  __m256d y;
  __m256i e;
  y = jbm_4xf64_frexp (x, &e);
  const __m256d m = _mm256_cmp_pd (y, _mm256_set1_pd (M_SQRT1_2), _CMP_LT_OQ);
  y = _mm256_add_pd (y, _mm256_and_pd (m, y));
  e = _mm256_add_epi64 (e, (__m256i) m);
  const __m256i perm
    = _mm256_permutevar8x32_epi32 (e,
                                   _mm256_setr_epi32 (0, 2, 4, 6, 0, 0, 0, 0));
  y = _mm256_add_pd (jbm_4xf64_log2wc (_mm256_sub_pd (y, v1)),
                     _mm256_cvtepi32_pd (_mm256_castsi256_si128 (perm)));
  y = _mm256_blendv_pd (y, _mm256_set1_pd (-INFINITY),
                        _mm256_cmp_pd (x, z, _CMP_EQ_OQ));
  y = _mm256_blendv_pd (y, _mm256_set1_pd (NAN),
                        _mm256_cmp_pd (x, z, _CMP_LT_OQ));
  return
    _mm256_blendv_pd (y, x,
                      _mm256_or_pd (_mm256_cmp_pd (x, x, _CMP_UNORD_Q),
                                    _mm256_cmp_pd (x, _mm256_set1_pd (INFINITY),
                                                   _CMP_EQ_OQ)));
#endif
}

/**
 * Function to calculate the function log(x) using jbm_4xf64_log2 (__m256d).
 *
 * \return function value (__m256d).
 */
static inline __m256d
jbm_4xf64_log (const __m256d x) ///< __m256d vector.
{
  return _mm256_mul_pd (jbm_4xf64_log2 (x), _mm256_set1_pd (M_LN2));
}

/**
 * Function to calculate the function log10(x) using jbm_4xf64_log2 (__m256d).
 *
 * \return function value (__m256d).
 */
static inline __m256d
jbm_4xf64_log10 (const __m256d x)       ///< __m256d vector.
{
  return _mm256_mul_pd (jbm_4xf64_log2 (x), _mm256_set1_pd (JBM_LOG10_2));
}

/**
 * Function to calculate the function log2(1+x) using jbm_4xf64_log2wc
 * (__m256d).
 *
 * \return function value (__m256d).
 */
static inline __m256d
jbm_4xf64_log2p1 (const __m256d x)      ///< __m256d vector.
{
  const __m256d v1 = _mm256_set1_pd (1.);
  const __m256d vm1 = _mm256_set1_pd (-1.);
#if JBM_AVX512
  const __mmask8 in_wc
    = _mm256_cmp_pd_mask (x, _mm256_set1_pd (M_SQRT1_2 - 1.), _CMP_GE_OQ)
    & _mm256_cmp_pd_mask (x, _mm256_set1_pd (M_SQRT2 - 1.), _CMP_LE_OQ);
  const __mmask8 huge
    = _mm256_cmp_pd_mask (x, _mm256_set1_pd (0x1p53), _CMP_GT_OQ);
  const __m256d u = _mm256_mask_add_pd (x, ~huge, x, v1);

  __m256d e = _mm256_getexp_pd (u);
  __m256d m = _mm256_getmant_pd (u, _MM_MANT_NORM_1_2, _MM_MANT_SIGN_zero);
  const __mmask8 gt = _mm256_cmp_pd_mask (m, _mm256_set1_pd (M_SQRT2),
                                          _CMP_GT_OQ);
  m = _mm256_mask_mul_pd (m, gt, m, _mm256_set1_pd (0.5));
  e = _mm256_mask_add_pd (e, gt, e, v1);
  e = _mm256_maskz_mov_pd (~in_wc, e);
  const __m256d arg = _mm256_mask_blend_pd (in_wc, _mm256_sub_pd (m, v1), x);
  const __m256d y
    = _mm256_mask_mov_pd (_mm256_add_pd (jbm_4xf64_log2wc (arg), e),
                          _mm256_cmp_pd_mask (x, vm1, _CMP_EQ_OQ),
                          _mm256_set1_pd (-INFINITY));
  return _mm256_mask_mov_pd (y, _mm256_cmp_pd_mask (x, vm1, _CMP_LT_OQ),
                             _mm256_set1_pd (NAN));
#else
  const __m256d in_wc
    = _mm256_and_pd (_mm256_cmp_pd (x, _mm256_set1_pd (M_SQRT1_2 - 1.),
                                    _CMP_GE_OQ),
                     _mm256_cmp_pd (x, _mm256_set1_pd (M_SQRT2 - 1.),
                                    _CMP_LE_OQ));
  const __m256d huge
    = _mm256_cmp_pd (x, _mm256_set1_pd (0x1p53), _CMP_GT_OQ);
  const __m256d u = _mm256_blendv_pd (_mm256_add_pd (x, v1), x, huge);
  __m256i ei;
  __m256d m = jbm_4xf64_frexp (u, &ei);
  const __m256d lt_sqrt
    = _mm256_cmp_pd (m, _mm256_set1_pd (M_SQRT1_2), _CMP_LT_OQ);
  m = _mm256_add_pd (m, _mm256_and_pd (m, lt_sqrt));
  ei = _mm256_add_epi64 (ei, (__m256i) lt_sqrt);
  const __m256i perm
    = _mm256_permutevar8x32_epi32 (ei,
                                   _mm256_setr_epi32 (0, 2, 4, 6, 0, 0, 0, 0));
  const __m256d e
    = _mm256_andnot_pd (in_wc,
                        _mm256_cvtepi32_pd (_mm256_castsi256_si128 (perm)));
  const __m256d arg = _mm256_blendv_pd (_mm256_sub_pd (m, v1), x, in_wc);
  __m256d
    y = _mm256_blendv_pd (_mm256_add_pd (jbm_4xf64_log2wc (arg), e),
                          _mm256_set1_pd (-INFINITY),
                          _mm256_cmp_pd (x, vm1, _CMP_EQ_OQ));
  y = _mm256_blendv_pd (y, _mm256_set1_pd (NAN),
                        _mm256_cmp_pd (x, vm1, _CMP_LT_OQ));
  return
    _mm256_blendv_pd (y, x,
                      _mm256_or_pd (_mm256_cmp_pd (x, x, _CMP_UNORD_Q),
                                    _mm256_cmp_pd (x, _mm256_set1_pd (INFINITY),
                                                   _CMP_EQ_OQ)));
#endif
}

/**
 * Function to calculate the function log(1+x) from jbm_4xf64_log2p1
 * (__m256d).
 *
 * \return function value (__m256d).
 */
static inline __m256d
jbm_4xf64_log1p (const __m256d x)       ///< __m256d vector.
{
  return _mm256_mul_pd (jbm_4xf64_log2p1 (x), _mm256_set1_pd (M_LN2));
}

/**
 * Function to calculate the function log10(1+x) from jbm_4xf64_log2p1
 * (__m256d).
 *
 * \return function value (__m256d).
 */
static inline __m256d
jbm_4xf64_log10p1 (const __m256d x)     ///< __m256d vector.
{
  return _mm256_mul_pd (jbm_4xf64_log2p1 (x), _mm256_set1_pd (JBM_LOG10_2));
}

/**
 * Function to calculate the function x^e with e an integer number (__m256d).
 *
 * \return function value (__m256d) (__m256d).
 */
static inline __m256d
jbm_4xf64_pown (const __m256d x,        ///< __m256d vector.
                const int e)    ///< exponent (int).
{
  __m256d f, xn;
  unsigned int i;
  f = _mm256_set1_pd (1.);
  if (e < 0)
    xn = _mm256_div_pd (f, x);
  else
    xn = x;
  for (i = (unsigned int) abs (e); i; i >>= 1, xn = jbm_4xf64_sqr (xn))
    if (i & 1)
      f = _mm256_mul_pd (f, xn);
  return f;
}

/**
 * Function to calculate the function f32 using the jbm_4xf64_exp2 and
 * jbm_4xf64_log2 functions.
 *
 * \return function value (__m256d).
 */
static inline __m256d
jbm_4xf64_pow (const __m256d x, ///< __m256d vector.
               const __m256d e) ///< exponent (__m256d).
{
  return jbm_4xf64_exp2 (_mm256_mul_pd (e, jbm_4xf64_log2 (x)));
}

/**
 * Function to calculate the well-conditioned function tann(x) for x in
 * [-pi/4,pi/4] (__m256d)
 *
 * \return function value (__m256d).
 */
static inline __m256d
jbm_4xf64_tanwc (const __m256d x)
    ///< __m256d vector \f$\in\left[-\pi/4,\pi/4\right]\f$.
{
  return
    _mm256_mul_pd (x, jbm_4xf64_rational_6_3 (jbm_4xf64_sqr (x), K_TANWC_F64));
}

/**
 * Function to calculate the well-conditioned functions sin(x) and cos(x) for
 * x in [-pi/4,pi/4] (__m256d).
 */
static inline void
jbm_4xf64_sincoswc (const __m256d x,
                    ///< __m256d vector \f$\in\left[-\pi/4,\pi/4\right]\f$.
                    __m256d *s,
                    ///< pointer to the f32 function value (__m256d).
                    __m256d *c)
    ///< pointer to the f32 function value (__m256d).
{
  const __m256d x2 = jbm_4xf64_sqr (x);
  *s = _mm256_mul_pd (x, jbm_4xf64_polynomial_6 (x2, K_SINWC_F64));
  *c = jbm_4xf64_polynomial_6 (x2, K_COSWC_F64);
}

/**
 * Function to calculate reduction to \f$2\,\pi\f$ in trigonometric functions
 * (__m256d).
 *
 * \return reduced vector (__m256d).
 */
static inline __m256d
jbm_4xf64_trig (const __m256d x,        ///< __m256d vector.
                __m256i *q)     ///< quadrant (__m256i).
{
  const __m256d r
    = _mm256_round_pd (_mm256_mul_pd (x, _mm256_set1_pd (M_2_PI)),
                       _MM_FROUND_TO_NEAREST_INT | _MM_FROUND_NO_EXC);
#if JBM_AVX512
  const __mmask8 m
    = _mm256_cmp_pd_mask (jbm_4xf64_abs (r), _mm256_set1_pd (0x1p51),
                          _CMP_LE_OQ);
  const __m256d rc = _mm256_maskz_mov_pd (m, r);
  *q = _mm256_cvtpd_epi64 (rc);
  return
    _mm256_maskz_mov_pd (m,
                         _mm256_fnmadd_pd (rc, JBM_4xF64_PI_2_LO,
                                           _mm256_fnmadd_pd (rc,
                                                             JBM_4xF64_PI_2_HI,
                                                             x)));
#else
  const __m256d m
    = _mm256_cmp_pd (jbm_4xf64_abs (r), _mm256_set1_pd (0x1p30), _CMP_LE_OQ);
  const __m256d rc = _mm256_and_pd (m, r);
  *q = _mm256_cvtepi32_epi64 (_mm256_cvtpd_epi32 (rc));
  return
    _mm256_and_pd (m,
                   _mm256_fnmadd_pd (rc, JBM_4xF64_PI_2_LO,
                                     _mm256_fnmadd_pd (rc, JBM_4xF64_PI_2_HI,
                                                       x)));
#endif
}

/**
 * Function to calculate the function sin(x) from jbm_4xf64_sincoswc
 * approximations (__m256d).
 *
 * \return function value (__m256d).
 */
static inline __m256d
jbm_4xf64_sin (const __m256d x) ///< __m256d vector.
{
  __m256d s, c, y;
  __m256i q;
  jbm_4xf64_sincoswc (jbm_4xf64_trig (x, &q), &s, &c);
#if JBM_AVX512
  y = _mm256_mask_blend_pd (_mm256_test_epi64_mask (q, _mm256_set1_epi64x (1)),
                            s, c);
  y = (__m256d)
    _mm256_mask_xor_epi64 ((__m256i) y,
                           _mm256_test_epi64_mask (q, _mm256_set1_epi64x (2)),
                           (__m256i) y, JBM_4xF64_BITS_SIGN);
  return _mm256_mask_mov_pd (y, _mm256_fpclass_pd_mask (x, 0x99),
                             _mm256_set1_pd (NAN));
#else
  y = _mm256_blendv_pd (s, c, (__m256d) _mm256_slli_epi64 (q, 63));
  y = _mm256_xor_pd (y,
                     _mm256_and_pd ((__m256d) _mm256_slli_epi64 (q, 62),
                                    _mm256_set1_pd (-0.)));
  const __m256d diff = _mm256_sub_pd (x, x);
  return
    _mm256_blendv_pd (y, _mm256_set1_pd (NAN),
                      _mm256_cmp_pd (diff, diff, _CMP_UNORD_Q));
#endif
}

/**
 * Function to calculate the function cos(x) from jbm_4xf64_sincoswc
 * approximations (__m256).
 *
 * \return function value (__m256d).
 */
static inline __m256d
jbm_4xf64_cos (const __m256d x) ///< __m256d vector.
{
  __m256d s, c, y;
  __m256i q;
  jbm_4xf64_sincoswc (jbm_4xf64_trig (x, &q), &s, &c);
#if JBM_AVX512
  y = _mm256_mask_blend_pd (_mm256_test_epi64_mask (q, _mm256_set1_epi64x (1)),
                            c, s);
  y = (__m256d)
    _mm256_mask_xor_epi64
    ((__m256i) y,
     _mm256_test_epi64_mask (_mm256_add_epi64 (q, _mm256_set1_epi64x (1)),
                             _mm256_set1_epi64x (2)),
     (__m256i) y, JBM_4xF64_BITS_SIGN);
  return _mm256_mask_mov_pd (y, _mm256_fpclass_pd_mask (x, 0x99),
                             _mm256_set1_pd (NAN));
#else
  y = _mm256_blendv_pd (c, s, (__m256d) _mm256_slli_epi64 (q, 63));
  const __m256i q1 = _mm256_add_epi64 (q, _mm256_set1_epi64x (1));
  y = _mm256_xor_pd (y,
                     _mm256_and_pd ((__m256d) _mm256_slli_epi64 (q1, 62),
                                    _mm256_set1_pd (-0.)));
  const __m256d diff = _mm256_sub_pd (x, x);
  return
    _mm256_blendv_pd (y, _mm256_set1_pd (NAN),
                      _mm256_cmp_pd (diff, diff, _CMP_UNORD_Q));
#endif
}

/**
 * Function to calculate the functions sin(x) and cos(x) from jbm_4xf64_sincoswc
 * approximations (__m256d).
 */
static inline void
bm_4xf64_sincos (const __m256d x,
                  ///< __m256d vector \f$\in\left[-\pi/4,\pi/4\right]\f$.
                  __m256d *s,
                  ///< pointer to the sin function value (__m256d).
                  __m256d *c)
                  ///< pointer to the cos function value (__m256d).
{
  const __m256d vnan = _mm256_set1_pd (NAN);
  const __m256i v1 = _mm256_set1_epi64x (1);
  const __m256i v2 = _mm256_set1_epi64x (2);
  __m256d sr, cr, ys, yc;
  __m256i q;
  jbm_4xf64_sincoswc (jbm_4xf64_trig (x, &q), &sr, &cr);
#if JBM_AVX512
  const __mmask8 bad = _mm256_fpclass_pd_mask (x, 0x99);
  const __mmask8 mo = _mm256_test_epi64_mask (q, v1);
  ys = _mm256_mask_blend_pd (mo, sr, cr);
  yc = _mm256_mask_blend_pd (mo, cr, sr);
  ys = (__m256d)
    _mm256_mask_xor_epi64 ((__m256i) ys,
                           _mm256_test_epi64_mask (q, v2),
                           (__m256i) ys, JBM_4xF64_BITS_SIGN);
  yc = (__m256d)
    _mm256_mask_xor_epi64 ((__m256i) yc,
                           _mm256_test_epi64_mask (_mm256_add_epi64 (q, v1),
                                                   v2),
                           (__m256i) yc, JBM_4xF64_BITS_SIGN);
  *s = _mm256_mask_mov_pd (ys, bad, vnan);
  *c = _mm256_mask_mov_pd (yc, bad, vnan);
#else
  const __m256d vs = _mm256_set1_pd (-0.);
  const __m256d diff = _mm256_sub_pd (x, x);
  const __m256d bad = _mm256_cmp_pd (diff, diff, _CMP_UNORD_Q);
  const __m256d mo = (__m256d) _mm256_slli_epi64 (q, 63);
  ys = _mm256_blendv_pd (sr, cr, mo);
  yc = _mm256_blendv_pd (cr, sr, mo);
  ys = _mm256_xor_pd (ys,
                      _mm256_and_pd ((__m256d) _mm256_slli_epi64 (q, 62), vs));
  const __m256i q1 = _mm256_add_epi64 (q, v1);
  yc = _mm256_xor_pd (yc,
                      _mm256_and_pd ((__m256d) _mm256_slli_epi64 (q1, 62), vs));
  *s = _mm256_blendv_pd (ys, vnan, bad);
  *c = _mm256_blendv_pd (yc, vnan, bad);
#endif
}

/**
 * Function to calculate the function tan(x) from jbm_4xf64_tanwc approximation
 * (__m256d).
 *
 * \return function value (__m256d).
 */
static inline __m256d
jbm_4xf64_tan (const __m256d x) ///< __m256d vector.
{
  __m256d y;
  __m256i q;
  y = jbm_4xf64_tanwc (jbm_4xf64_trig (x, &q));
#if JBM_AVX512
  const __mmask8 odd = _mm256_test_epi64_mask (q, _mm256_set1_epi64x (1));
  y = _mm256_mask_div_pd (y, odd, _mm256_set1_pd (-1.), y);
  return _mm256_mask_mov_pd (y, _mm256_fpclass_pd_mask (x, 0x99),
                             _mm256_set1_pd (NAN));
#else
  const __m256d odd = (__m256d) _mm256_slli_epi64 (q, 63);
  y = _mm256_blendv_pd (y, _mm256_div_pd (_mm256_set1_pd (-1.), y), odd);
  const __m256d diff = _mm256_sub_pd (x, x);
  return
    _mm256_blendv_pd (y, _mm256_set1_pd (NAN),
                      _mm256_cmp_pd (diff, diff, _CMP_UNORD_Q));
#endif
}

/**
 * Function to calculate the well-conditioned function atan(x) for x in [-1,1]
 * (__m256d).
 *
 * \return function value (__m256d).
 */
static inline __m256d
jbm_4xf64_atanwc (const __m256d x)
                  ///< __m256d vector \f$\in\left[0,\frac12\right]\f$.
{
  return
    _mm256_mul_pd (x,
                   jbm_4xf64_rational_11_5 (jbm_4xf64_sqr (x), K_ATANWC_F64));
}

/**
 * Function to calculate the function atan(x) using the jbm_4xf64_atanwc and
 * function (__m256d).
 *
 * \return function value (__m256d in [-pi/2,pi/2]).
 */
static inline __m256d
jbm_4xf64_atan (const __m256d x)        ///< __m256d vector.
{
  __m256d f, ax, m;
  ax = jbm_4xf64_abs (x);
  m = _mm256_cmp_pd (ax, _mm256_set1_pd (1.), _CMP_GT_OS);
  ax = _mm256_blendv_pd (ax, jbm_4xf64_reciprocal (ax), m);
  f = jbm_4xf64_atanwc (ax);
  f = _mm256_blendv_pd (f, _mm256_sub_pd (_mm256_set1_pd (M_PI_2), f), m);
  return jbm_4xf64_copysign (f, x);
}

/**
 * Function to calculate the function atan2(y,x) using the jbm_4xf64_atan
 * function (__m256d).
 *
 * \return function value (__m256d in [-pi,pi]).
 */
static inline __m256d
jbm_4xf64_atan2 (const __m256d y,       ///< __m256d y component.
                 const __m256d x)       ///< __m256d x component.
{
  __m256d f, g;
  f = jbm_4xf64_atan (_mm256_div_pd (y, x));
  g = _mm256_add_pd (f, jbm_4xf64_copysign (_mm256_set1_pd (M_PI), y));
  return
    _mm256_blendv_pd (f, g, _mm256_and_pd (x, (__m256d) JBM_4xF64_BITS_SIGN));
}

/**
 * Function to calculate the function asin(x) using the jbm_4xf64_atan function
 * (__m256d).
 *
 * \return function value (__m256d in [-pi/2,pi/2]).
 */
static inline __m256d
jbm_4xf64_asin (const __m256d x)        ///< __m256d vector.
{
  return
    jbm_4xf64_atan (_mm256_div_pd
                    (x,
                     _mm256_sqrt_pd (_mm256_fnmadd_pd
                                     (x, x, _mm256_set1_pd (1.)))));
}

/**
 * Function to calculate the function acos(x) using the jbm_4xf64_atan function
 * (__m256d).
 *
 * \return function value (__m256d in [0,pi]).
 */
static inline __m256d
jbm_4xf64_acos (const __m256d x)        ///< __m256d vector.
{
  const __m256d k1 = _mm256_set1_pd (1.);
  return
    jbm_4xf64_dbl
    (jbm_4xf64_atan (_mm256_sqrt_pd (_mm256_div_pd (_mm256_sub_pd (k1, x),
                                                    _mm256_add_pd (k1, x)))));
}

/**
 * Function to calculate the function sinh(x) of a __m256d vector.
 *
 * \return function value (__m256d).
 */
static inline __m256d
jbm_4xf64_sinh (const __m256d x)        ///< __m256d vector.
{
  const __m256d ax = jbm_4xf64_abs (x);
  const __m256d f = jbm_4xf64_expm1wc (ax);
  const __m256d h = jbm_4xf64_exp (_mm256_sub_pd (ax, _mm256_set1_pd (M_LN2)));
  return
    jbm_4xf64_copysign
    (_mm256_blendv_pd
     (_mm256_sub_pd (h, _mm256_div_pd (_mm256_set1_pd (0.25), h)),
      _mm256_mul_pd
      (_mm256_set1_pd (0.5),
       _mm256_add_pd (f,
                      _mm256_div_pd (f,
                                     _mm256_add_pd (_mm256_set1_pd (1.), f)))),
      _mm256_cmp_pd (ax, _mm256_set1_pd (0.5 * M_LN2), _CMP_LT_OQ)), x);
}


/**
 * Function to calculate the function cosh(x).
 *
 * \return function value (__m256d).
 */
static inline __m256d
jbm_4xf64_cosh (const __m256d x)        ///< __m256d vector.
{
  const __m256d h
    = jbm_4xf64_exp (_mm256_sub_pd (jbm_4xf64_abs (x), _mm256_set1_pd (M_LN2)));
  return _mm256_add_pd (h, _mm256_div_pd (_mm256_set1_pd (0.25), h));
}

/**
 * Function to calculate the function tanh(x).
 *
 * \return function value (__m256d).
 */
static inline __m256d
jbm_4xf64_tanh (const __m256d x)        ///< __m256d vector.
{
  const __m256d x2 = jbm_4xf64_dbl (x);
  __m256d f = jbm_4xf64_expm1 (x2);
  f = _mm256_div_pd (f, _mm256_add_pd (f, _mm256_set1_pd (2.)));
  f = _mm256_blendv_pd (f, _mm256_set1_pd (1.),
                        _mm256_cmp_pd (x2,
                                       _mm256_set1_pd (JBM_DBL_MAX_E_EXP),
                                       _CMP_GT_OS));
  return
    _mm256_blendv_pd (f, _mm256_set1_pd (-1.),
                      _mm256_cmp_pd (x2,
                                     _mm256_set1_pd (-JBM_DBL_MAX_E_EXP),
                                     _CMP_LT_OS));
}

/**
 * Function to calculate the function asinh(x) using jbm_4xf64_log1p and
 * jbm_4xf64_copysign (__m256d).
 *
 * \return function value (__m256d).
 */
static inline __m256d
jbm_4xf64_asinh (const __m256d x)       ///< __m256d vector.
{
  const __m256d ax = jbm_4xf64_abs (x);
  const __m256d v1 = _mm256_set1_pd (1.);
  const __m256d ax2 = _mm256_mul_pd (ax, ax);
  const __m256d d
    = _mm256_add_pd (_mm256_sqrt_pd (_mm256_add_pd (ax2, v1)), v1);
  const __m256d num = _mm256_add_pd (ax, _mm256_div_pd (ax2, d));
#if JBM_AVX512
  const __mmask8 big
    = _mm256_cmp_pd_mask (ax, _mm256_set1_pd (0x1p512), _CMP_GT_OQ);
  const __m256d arg = _mm256_mask_blend_pd (big, num, ax);
  __m256d y = jbm_4xf64_log1p (arg);
  y = _mm256_mask_add_pd (y, big, y, _mm256_set1_pd (M_LN2));
#else
  const __m256d big
    = _mm256_cmp_pd (ax, _mm256_set1_pd (0x1p512), _CMP_GT_OQ);
  const __m256d arg = _mm256_blendv_pd (num, ax, big);
  __m256d y = jbm_4xf64_log1p (arg);
  y = _mm256_add_pd (y, _mm256_and_pd (big, _mm256_set1_pd (M_LN2)));
#endif
  return jbm_4xf64_copysign (y, x);
}

/**
 * Function to calculate the function acosh(x) using jbm_4xf64_log1p
 * (__m256d).
 *
 * \return function value (__m256d).
 */
static inline __m256d
jbm_4xf64_acosh (const __m256d x)       ///< __m256d vector.
{
  const __m256d v1 = _mm256_set1_pd (1.);
  const __m256d t = _mm256_sub_pd (x, v1);
  const __m256d num
    = _mm256_add_pd (t, _mm256_sqrt_pd (_mm256_fmadd_pd (t, x, t)));
#if JBM_AVX512
  const __mmask8 big
    = _mm256_cmp_pd_mask (x, _mm256_set1_pd (0x1p512), _CMP_GT_OQ);
  const __m256d arg = _mm256_mask_blend_pd (big, num, x);
  __m256d y = jbm_4xf64_log1p (arg);
  y = _mm256_mask_add_pd (y, big, y, _mm256_set1_pd (M_LN2));
  return _mm256_mask_mov_pd (y, _mm256_cmp_pd_mask (x, v1, _CMP_LT_OQ),
                             _mm256_set1_pd (NAN));
#else
  const __m256d big
    = _mm256_cmp_pd (x, _mm256_set1_pd (0x1p512), _CMP_GT_OQ);
  const __m256d arg = _mm256_blendv_pd (num, x, big);
  __m256d y = jbm_4xf64_log1p (arg);
  y = _mm256_add_pd (y, _mm256_and_pd (big, _mm256_set1_pd (M_LN2)));
  return _mm256_blendv_pd (y, _mm256_set1_pd (NAN),
                           _mm256_cmp_pd (x, v1, _CMP_LT_OQ));
#endif
}

/**
 * Function to calculate the function atanh(x) using jbm_4xf64_log1p and
 * jbm_4xf64_copysign (__m256d).
 *
 * \return function value (__m256d).
 */
static inline __m256d
jbm_4xf64_atanh (const __m256d x)       ///< __m256d vector.
{
  const __m256d ax = jbm_4xf64_abs (x);
  const __m256d v1 = _mm256_set1_pd (1.);
  const __m256d y
    = _mm256_mul_pd (_mm256_set1_pd (0.5),
                     jbm_4xf64_log1p (_mm256_div_pd
                                      (_mm256_add_pd (ax, ax),
                                       _mm256_sub_pd (v1, ax))));
  const __m256d res = jbm_4xf64_copysign (y, x);
#if JBM_AVX512
  return _mm256_mask_mov_pd (res, _mm256_cmp_pd_mask (ax, v1, _CMP_GT_OQ),
                             _mm256_set1_pd (NAN));
#else
  return _mm256_blendv_pd (res, _mm256_set1_pd (NAN),
                           _mm256_cmp_pd (ax, v1, _CMP_GT_OQ));
#endif
}

/**
 * Function to calculate the well-conditioned function erf(x) for x in
 * [-1,1] (__m256d).
 *
 * \return function value (__m256d).
 */
static inline __m256d
jbm_4xf64_erfwc (const __m256d x)
    ///< __m256d vector \f$\in\left[-1,1\right]\f$.
{
  return
    _mm256_mul_pd (x, jbm_4xf64_rational_9_4 (jbm_4xf64_sqr (x), K_ERFWC_F64));
}

/**
 * Function to calculate the well-conditioned function erfc(x) for
 * \f$x\in[1,\infty]\f$ (__m256d).
 *
 * \return function value (__m256d).
 */
static inline __m256d
jbm_4xf64_erfcwc (const __m256d x)
    ///< __m256d vector \f$\in\left[1,\infty\right]\f$.
{
  __m256d f, x2;
  x2 = jbm_4xf64_sqr (x);
  f = _mm256_mul_pd (jbm_4xf64_rational_16_8 (jbm_4xf64_reciprocal (x),
                                              K_ERFCWC_F64),
                     _mm256_div_pd (x, jbm_4xf64_exp (x2)));
  return
    _mm256_blendv_pd (f, _mm256_setzero_pd (),
                      _mm256_cmp_pd (x, _mm256_set1_pd (K_ERFC_MAX_F64),
                                     _CMP_GT_OS));
}

/**
 * Function to calculate the function erf(x) using jbm_4xf64_erfwc and
 * jbm_4xf64_erfcwc (__m256d).
 *
 * \return function value (__m256d).
 */
static inline __m256d
jbm_4xf64_erf (const __m256d x) ///< __m256d vector.
{
  const __m256d u = _mm256_set1_pd (1.);
  __m256d ax, f;
  ax = jbm_4xf64_abs (x);
  f = jbm_4xf64_copysign (_mm256_sub_pd (u, jbm_4xf64_erfcwc (ax)), x);
  return _mm256_blendv_pd (f, jbm_4xf64_erfwc (x),
                           _mm256_cmp_pd (ax, u, _CMP_LT_OS));

}

/**
 * Function to calculate the function erfc(x) using jbm_4xf64_erfwc and
 * jbm_4xf64_erfcwc (__m256).
 *
 * \return function value (__m256d).
 */
static inline __m256d
jbm_4xf64_erfc (const __m256d x)        ///< __m256d vector.
{
  const __m256d u2 = _mm256_set1_pd (2.);
  const __m256d u = _mm256_set1_pd (1.);
  __m256d ax, cwc, wc;
  ax = jbm_4xf64_abs (x);
  cwc = jbm_4xf64_erfcwc (ax);
  wc = _mm256_sub_pd (u, jbm_4xf64_erfwc (x));
  return
    _mm256_blendv_pd
    (_mm256_blendv_pd
     (wc, _mm256_sub_pd (u2, cwc), _mm256_cmp_pd (ax, u, _CMP_GT_OS)), cwc,
     _mm256_cmp_pd (x, u, _CMP_GT_OS));
}

/**
 * Function to check small __m256d vectors.
 *
 * \return 1 on small number, 0 otherwise.
 */
static inline __m256d
jbm_4xf64_small (const __m256d x)       ///< __m256d vector.
{
  return _mm256_cmp_pd (jbm_4xf64_abs (x), _mm256_set1_pd (DBL_EPSILON),
                        _CMP_LT_OS);
}

/**
 * Function to calculate the __m256d vector with the components with lower
 * module in the [a, b] interval.
 * \f$\mathrm{modmin}(a, b)=\left\{\begin{array}{lc}
 * 0, & a\cdot b\le 0;\\
 * a, & a,b\ne 0,\;|a|<|b|;\\
 * b, & a,b\ne 0,\;|a|\ge|b|;
 * \end{array}\right.\f$.
 *
 * \return modmin __m256d vector.
 */
static inline __m256d
jbm_4xf64_modmin (const __m256d a,      ///< 1st __m256d vector.
                  const __m256d b)      ///< 2nd __m256d vector.
{
  const __m256d z = _mm256_setzero_pd ();
  const __m256d aa = jbm_4xf64_abs (a);
  const __m256d ab = jbm_4xf64_abs (b);
  __m256d y = _mm256_blendv_pd (b, a, _mm256_cmp_pd (aa, ab, _CMP_LT_OQ));
  return _mm256_blendv_pd (y, z, _mm256_xor_pd (a, b));
}

/**
 * Function to interchange 2 __m256d vectors.
 */
static inline void
jbm_4xf64_change (__m256d *restrict a,  ///< 1st __m256d vector pointer.
                  __m256d *restrict b)  ///< 2nd __m256d vector pointer.
{
  __m256d c;
  JB_CHANGE (*a, *b, c);
}

/**
 * Function to perform an extrapolation between 2 __m256d vectors of 2D points.
 *
 * \return __m256d vector of y-coordinates of the extrapolated points.
 */
static inline __m256d
jbm_4xf64_extrapolate (const __m256d x,
                       ///< __m256d vector of x-coordinates of the extrapolated
                       ///< points.
                       const __m256d x1,
                       ///< __m256d vector of x-coordinates of the 1st points.
                       const __m256d x2,
                       ///< __m256d vector of x-coordinates of the 2nd points.
                       const __m256d y1,
                       ///< __m256d vector of y-coordinates of the 1st points.
                       const __m256d y2)
    ///< __m256d vector of y-coordinates of the 2nd points.
{
  __m256d d;
  d = _mm256_sub_pd (x, x1);
  return _mm256_fmadd_pd (d, _mm256_div_pd (_mm256_sub_pd (y2, y1),
                                            _mm256_sub_pd (x2, x1)), y1);
}

/**
 * Function to perform an interpolation between 2 __m256d vectors of 2D points.
 *
 * \return __m256d vector of y-coordinates of the interpolated points.
 */
static inline __m256d
jbm_4xf64_interpolate (const __m256d x,
                       ///< __m256d vector of x-coordinates of the interpolated
                       ///< points.
                       const __m256d x1,
                       ///< __m256d vector of x-coordinates of the 1st points.
                       const __m256d x2,
                       ///< __m256d vector of x-coordinates of the 2nd points.
                       const __m256d y1,
                       ///< __m256d vector of y-coordinates of the 1st points.
                       const __m256d y2)
    ///< __m256d vector of y-coordinates of the 2nd points.
{
  __m256d k;
  k = jbm_4xf64_extrapolate (x, x1, x2, y1, y2);
  k = _mm256_blendv_pd (y1, k, _mm256_cmp_pd (x, x1, _CMP_GT_OQ));
  return _mm256_blendv_pd (y2, k, _mm256_cmp_pd (x, x2, _CMP_LT_OQ));
}

/**
 * Function to calculate the length of a __m256d vector of 2D segments.
 *
 * \return __m256d vector of segment lengths.
 */
static inline __m256d
jbm_4xf64_v2_length (const __m256d x1,
///< __m256d vector of x-coordinates of the 1st points defining the segment.
                     const __m256d y1,
///< __m256d vector of y-coordinates of the 1st points defining the segment.
                     const __m256d x2,
///< __m256d vector of x-coordinates of the 2nd points defining the segment.
                     const __m256d y2)
///< __m256d vector of y-coordinates of the 2nd points defining the segment.
{
  return jbm_4xf64_hypot (_mm256_sub_pd (x2, x1), _mm256_sub_pd (y2, y1));
}

/**
 * Function to calculate the length of a __m256d vector of 3D segments.
 *
 * \return __m256d vector of segment lengths.
 */
static inline __m256d
jbm_4xf64_v3_length (const __m256d x1,
///< __m256d vector of x-coordinates of the 1st points defining the segments.
                     const __m256d y1,
///< __m256d vector of y-coordinates of the 1st points defining the segments.
                     const __m256d z1,
///< __m256d vector of z-coordinates of the 1st points defining the segments.
                     const __m256d x2,
///< __m256d vector of x-coordinates of the 2nd points defining the segments.
                     const __m256d y2,
///< __m256d vector of y-coordinates of the 2nd points defining the segments.
                     const __m256d z2)
///< __m256d vector of z-coordinates of the 2nd points defining the segments.
{
  __m256d dx, dy, dz;
  dx = jbm_4xf64_sqr (_mm256_sub_pd (x2, x1));
  dy = _mm256_sub_pd (y2, y1);
  dy = _mm256_fmadd_pd (dy, dy, dx);
  dz = _mm256_sub_pd (z2, z1);
  return _mm256_sqrt_pd (_mm256_fmadd_pd (dz, dz, dy));
}

/**
 * Function to calculate the solution of a __m256d vector of reduced quadratic
 * equations in an interval \f$\left[x_1,x_2\right]\f$ in the form
 * \f$x^2+a\,x+b=0\f$.
 *
 * \return __m256d vector of solution values.
 */
static inline __m256d
jbm_solve_quadratic_reduced_4xf64 (const __m256d a,
///< __m256d vector of 1st order coefficient of the equations.
                                   const __m256d b,
///< __m256d vector of 0th order coefficient of the equations.
                                   const __m256d x1,
///< __m256d vector of left limits of the solution intervals.
                                   const __m256d x2)
///< __m256d vector of right limits of the solution intervals.
{
  __m256d ka, kb, k1, k2;
  k1 = _mm256_set1_pd (-0.5);
  ka = _mm256_mul_pd (a, k1);
  kb = _mm256_sqrt_pd (_mm256_sub_pd (jbm_4xf64_sqr (ka), b));
  k1 = _mm256_add_pd (ka, kb);
  k2 = _mm256_sub_pd (ka, kb);
  k1 = _mm256_blendv_pd (k1, k2, _mm256_cmp_pd (k1, x1, _CMP_LT_OS));
  return _mm256_blendv_pd (k1, k2, _mm256_cmp_pd (k1, x2, _CMP_GT_OS));
}

/**
 * Function to calculate the solution of a __m256d vector of quadratic equations
 * in an interval \f$\left[x_1,x_2\right]\f$ in the form \f$a\,x^2+b\,x+c=0\f$.
 *
 * \return __m256d vector of solution values.
 */
static inline __m256d
jbm_4xf64_solve_quadratic (const __m256d a,
///< __m256d vector of 2nd order coefficient of the equations.
                           const __m256d b,
///< __m256d vector of 1st order coefficient of the equations.
                           const __m256d c,
///< __m256d vector of 0th order coefficient of the equations.
                           const __m256d x1,
///< __m256d vector of left limits of the solution intervals.
                           const __m256d x2)
///< __m256d vector of right limits of the solution intervals.
{
  __m256d k1, k2;
  k1 = jbm_solve_quadratic_reduced_4xf64 (_mm256_div_pd (b, a),
                                          _mm256_div_pd (c, a), x1, x2);
  k2 = _mm256_div_pd (jbm_4xf64_opposite (c), b);
  return _mm256_blendv_pd (k1, k2, jbm_4xf64_small (a));
}

/**
 * Function to calculate the solution of a __m256d vector of reduced cubic
 * equations in an interval \f$\left[x_1,x_2\right]\f$ in the form
 * \f$x^3+a\,x^2+b\,x+c=0\f$.
 *
 * \return __m256d vector of solution values.
 */
static inline __m256d
jbm_4xf64_solve_cubic_reduced (const __m256d a,
///< __m256d vector of 2nd order coefficient of the equations.
                               const __m256d b,
///< __m256d vector of 1st order coefficient of the equations.
                               const __m256d c,
///< __m256d vector of 0th order coefficient of the equations.
                               const __m256d x1,
///< __m256d vector of left limits of the solution intervals.
                               const __m256d x2)
///< __m256d vector of right limits of the solution intervals.
{
  const __m256d c2p_3 = _mm256_set1_pd (2. * M_PI / 3.);
  const __m256d c_3 = _mm256_set1_pd (1. / 3.);
  __m256d a3, k0, k1, k2, l0, l1, l2, l3, l4, l5;
  a3 = _mm256_mul_pd (a, c_3);
  k0 = _mm256_mul_pd (a3, a3);
  k1 = _mm256_fmsub_pd (b, c_3, k0);
  k0 = _mm256_fmsub_pd (_mm256_fmsub_pd (b, a3, c), _mm256_set1_pd (0.5),
                        _mm256_mul_pd (a3, k0));
  k2 = _mm256_fmadd_pd (k0, k0, _mm256_mul_pd (k1, _mm256_mul_pd (k1, k1)));
  l1 = _mm256_sqrt_pd (jbm_4xf64_opposite (k1));
  l0 = _mm256_mul_pd
    (jbm_4xf64_acos (_mm256_div_pd (k0,
                                    _mm256_mul_pd (l1,
                                                   _mm256_mul_pd (l1, l1)))),
     c_3);
  l1 = _mm256_add_pd (l1, l1);
  l2 = _mm256_fmsub_pd (l1, jbm_4xf64_cos (l0), a3);
  l3 = _mm256_fmsub_pd (l1, jbm_4xf64_cos (_mm256_add_pd (l0, c2p_3)), a3);
  l3 = _mm256_blendv_pd (l3, l2,
                         _mm256_or_pd (_mm256_cmp_pd (l2, x1, _CMP_LT_OS),
                                       _mm256_cmp_pd (l2, x2, _CMP_GT_OS)));
  l4 = _mm256_fmsub_pd (l1, jbm_4xf64_cos (_mm256_sub_pd (l0, c2p_3)), a3);
  l4 = _mm256_blendv_pd (l4, l3,
                         _mm256_or_pd (_mm256_cmp_pd (l3, x1, _CMP_LT_OS),
                                       _mm256_cmp_pd (l3, x2, _CMP_GT_OS)));
  k1 = _mm256_sqrt_pd (k2);
  l5 = jbm_4xf64_cbrt (_mm256_add_pd (k0, k1));
  l5 = _mm256_add_pd (l5,
                      _mm256_sub_pd (jbm_4xf64_cbrt (_mm256_sub_pd (k0, k1)),
                                     a3));
  return _mm256_blendv_pd (l5, l4,
                           _mm256_cmp_pd (k2, _mm256_setzero_pd (),
                                          _CMP_LT_OS));
}

/**
 * Function to calculate the solution of a __m256d vector of cubic equations in
 * an interval \f$\left[x_1,x_2\right]\f$ in the form
 * \f$a\,x^3+b\,x^2+c\,x+d=0\f$.
 *
 * \return __m256d vector of solution values.
 */
static inline __m256d
jbm_4xf64_solve_cubic (const __m256d a,
///< __m256d vector of 3rd order coefficient of the equations.
                       const __m256d b,
///< __m256d vector of 2nd order coefficient of the equations.
                       const __m256d c,
///< __m256d vector of 1st order coefficient of the equations.
                       const __m256d d,
///< __m256d vector of 0th order coefficient of the equations.
                       const __m256d x1,
///< __m256d vector of left limits of the solution intervals.
                       const __m256d x2)
///< __m256d vector of right limits of the solution intervals.
{
  return
    _mm256_blendv_pd (jbm_4xf64_solve_cubic_reduced (_mm256_div_pd (b, a),
                                                     _mm256_div_pd (c, a),
                                                     _mm256_div_pd (d, a), x1,
                                                     x2),
                      jbm_4xf64_solve_quadratic (b, c, d, x1, x2),
                      jbm_4xf64_small (a));
}

/**
 * Function to calculate the total (1st order upwind) flux limiter:
 * \f$\psi\left(d_1,\,d_2\right)=0\f$ (__m256d).
 *
 * \return flux limiter function value.
 */
static inline __m256d
jbm_4xf64_flux_limiter_total (const __m256d d1 __attribute__((unused)),
                              ///< 1st flux limiter function parameter.
                              const __m256d d2 __attribute__((unused)))
  ///< 2nd flux limiter function parameter.
{
  return _mm256_setzero_pd ();
}

/**
 * Function to calculate the null (2nd order upwind) flux limiter:
 * \f$\psi\left(d_1,\,d_2\right)=1\f$ (__m256d).
 *
 * \return flux limiter function value.
 */
static inline __m256d
jbm_4xf64_flux_limiter_null (const __m256d d1 __attribute__((unused)),
                             ///< 1st flux limiter function parameter.
                             const __m256d d2 __attribute__((unused)))
  ///< 2nd flux limiter function parameter.
{
  return _mm256_set1_pd (1.);
}

/**
 * Function to calculate the centred (2nd order centred) flux limiter:
 * \f$\psi\left(d_1,\,d_2\right)=\frac{d_1}{d_2}\f$ (__m256d).
 *
 * \return flux limiter function value.
 */
static inline __m256d
jbm_4xf64_flux_limiter_centred (const __m256d d1,
                                ///< 1st flux limiter function parameter.
                                const __m256d d2)
    ///< 2nd flux limiter function parameter.
{
  return _mm256_blendv_pd (_mm256_div_pd (d1, d2), _mm256_setzero_pd (),
                           jbm_4xf64_small (d2));
}

/**
 * Function to calculate the superbee flux limiter:
 * \f$\psi\left(d_1,\,d_2\right)=\max\left[0,\,
 * \min\left(1,\,\frac{2\,d_1}{d_2}\right),\,
 * \min\left(2,\,\frac{d_1}{d_2}\right)\right]\f$ (__m256d).
 *
 * \return flux limiter function value.
 */
static inline __m256d
jbm_4xf64_flux_limiter_superbee (const __m256d d1,
                                 ///< 1st flux limiter function parameter.
                                 const __m256d d2)
    ///< 2nd flux limiter function parameter.
{
  __m256d r;
  r = _mm256_div_pd (d1, d2);
  r = _mm256_max_pd (_mm256_min_pd (jbm_4xf64_dbl (r), _mm256_set1_pd (1.)),
                     _mm256_min_pd (r, _mm256_set1_pd (2.)));
  return _mm256_blendv_pd (_mm256_setzero_pd (), r,
                           _mm256_cmp_pd (_mm256_mul_pd (d1, d2),
                                          _mm256_set1_pd (DBL_EPSILON),
                                          _CMP_GT_OS));
}

/**
 * Function to calculate the minmod flux limiter:
 * \f$\psi\left(d_1,\,d_2\right)=\max\left[0,\,
 * \min\left(1,\,\frac{d_1}{d_2}\right)\right]\f$ (__m256d).
 *
 * \return flux limiter function value.
 */
static inline __m256d
jbm_4xf64_flux_limiter_minmod (const __m256d d1,
                               ///< 1st flux limiter function parameter.
                               const __m256d d2)
    ///< 2nd flux limiter function parameter.
{
  __m256d r;
  r = _mm256_min_pd (_mm256_div_pd (d1, d2), _mm256_set1_pd (1.));
  return _mm256_blendv_pd (_mm256_setzero_pd (), r,
                           _mm256_cmp_pd (_mm256_mul_pd (d1, d2),
                                          _mm256_set1_pd (DBL_EPSILON),
                                          _CMP_GT_OS));
}

/**
 * Function to calculate the van Leer flux limiter:
 * \f$\psi\left(d_1,\,d_2\right)=
 * \frac{\frac{d_1}{d_2}+\left|\frac{d_1}{d_2}\right|}
 * {1+\left|\frac{d_1}{d_2}\right|}\f$ (__m256d).
 *
 * \return flux limiter function value.
 */
static inline __m256d
jbm_4xf64_flux_limiter_VanLeer (const __m256d d1,
                                ///< 1st flux limiter function parameter.
                                const __m256d d2)
    ///< 2nd flux limiter function parameter.
{
  __m256d r, k;
  r = _mm256_div_pd (d1, d2);
  k = jbm_4xf64_abs (r);
  r = _mm256_div_pd (_mm256_add_pd (r, k),
                     _mm256_add_pd (_mm256_set1_pd (1.), k));
  return _mm256_blendv_pd (_mm256_setzero_pd (), r,
                           _mm256_cmp_pd (_mm256_mul_pd (d1, d2),
                                          _mm256_set1_pd (DBL_EPSILON),
                                          _CMP_GT_OS));
}

/**
 * Function to calculate the van Albada flux limiter:
 * \f$\psi\left(d_1,\,d_2\right)=\frac{\frac{d_1}{d_2}+\frac{d_1^2}{d_2^2}}
 * {1+\frac{d_1^2}{d_2^2}}\f$ (__m256d).
 *
 * \return flux limiter function value.
 */
static inline __m256d
jbm_4xf64_flux_limiter_VanAlbada (const __m256d d1,
                                  ///< 1st flux limiter function parameter.
                                  const __m256d d2)
    ///< 2nd flux limiter function parameter.
{
  __m256d r, k;
  r = _mm256_div_pd (d1, d2);
  k = jbm_4xf64_sqr (r);
  r = _mm256_div_pd (_mm256_add_pd (r, k),
                     _mm256_add_pd (_mm256_set1_pd (1.), k));
  return _mm256_blendv_pd (_mm256_setzero_pd (), r,
                           _mm256_cmp_pd (_mm256_mul_pd (d1, d2),
                                          _mm256_set1_pd (DBL_EPSILON),
                                          _CMP_GT_OS));
}

/**
 * Function to calculate the minsuper flux limiter:
 * \f$\psi\left(d_1,\,d_2\right)=\max\left[0,\,
 * \min\left(2,\,\frac{d_1}{d_2}\right)\right]\f$ (__m256d).
 *
 * \return flux limiter function value.
 */
static inline __m256d
jbm_4xf64_flux_limiter_minsuper (const __m256d d1,
                                 ///< 1st flux limiter function parameter.
                                 const __m256d d2)
    ///< 2nd flux limiter function parameter.
{
  __m256d r;
  r = _mm256_min_pd (_mm256_div_pd (d1, d2), _mm256_set1_pd (2.));
  return _mm256_blendv_pd (_mm256_setzero_pd (), r,
                           _mm256_cmp_pd (_mm256_mul_pd (d1, d2),
                                          _mm256_set1_pd (DBL_EPSILON),
                                          _CMP_GT_OS));
}

/**
 * Function to calculate the supermin flux limiter:
 * \f$\psi\left(d_1,\,d_2\right)=\max\left[0,\,
 * \min\left(1,\,\frac{2\,d_1}{d_2}\right)\right]\f$ (__m256d).
 *
 * \return flux limiter function value.
 */
static inline __m256d
jbm_4xf64_flux_limiter_supermin (const __m256d d1,
                                 ///< 1st flux limiter function parameter.
                                 const __m256d d2)
    ///< 2nd flux limiter function parameter.
{
  __m256d r;
  r = _mm256_div_pd (d1, d2);
  r = _mm256_min_pd (jbm_4xf64_dbl (r), _mm256_set1_pd (1.));
  return _mm256_blendv_pd (_mm256_setzero_pd (), r,
                           _mm256_cmp_pd (_mm256_mul_pd (d1, d2),
                                          _mm256_set1_pd (DBL_EPSILON),
                                          _CMP_GT_OS));
}

/**
 * Function to calculate the monotonized central flux limiter:
 * \f$\psi\left(d_1,\,d_2\right)=\max\left[0,\,
 * \min\left(2,\,\frac{1+\frac{d_1}{d_2}}{2},\,\frac{2\,d_1}{d_2}\right)
 * \right]\f$ (__m256d).
 *
 * \return flux limiter function value.
 */
static inline __m256d
jbm_4xf64_flux_limiter_monotonized_central (const __m256d d1,
///< 1st flux limiter function parameter.
                                            const __m256d d2)
///< 2nd flux limiter function parameter.
{
  __m256d r, rm;
  r = _mm256_div_pd (d1, d2);
  rm = _mm256_mul_pd (_mm256_set1_pd (0.5),
                      _mm256_add_pd (r, _mm256_set1_pd (1.)));
  rm = _mm256_min_pd (_mm256_min_pd (_mm256_set1_pd (2.), rm),
                      jbm_4xf64_dbl (r));
  return _mm256_blendv_pd (_mm256_setzero_pd (), rm,
                           _mm256_cmp_pd (_mm256_mul_pd (d1, d2),
                                          _mm256_set1_pd (DBL_EPSILON),
                                          _CMP_GT_OS));
}

/**
 * Function to calculate the mean flux limiter:
 * \f$\psi\left(d_1,\,d_2\right)=
 * \max\left(0,\,\frac{1+\frac{d_1}{d_2}}{2}\right)\f$ (__m256d).
 *
 * \return flux limiter function value.
 */
static inline __m256d
jbm_4xf64_flux_limiter_mean (const __m256d d1,
                             ///< 1st flux limiter function parameter.
                             const __m256d d2)
    ///< 2nd flux limiter function parameter.
{
  __m256d r;
  r = _mm256_mul_pd (_mm256_set1_pd (0.5),
                     _mm256_add_pd (_mm256_set1_pd (1.),
                                    _mm256_div_pd (d1, d2)));
  return _mm256_blendv_pd (_mm256_setzero_pd (), r,
                           _mm256_cmp_pd (_mm256_mul_pd (d1, d2),
                                          _mm256_set1_pd (DBL_EPSILON),
                                          _CMP_GT_OS));
}

/**
 * Function to do a flux limiter function (__m256d).
 *
 * \return flux limiter function value.
 */
static inline __m256d
jbm_4xf64_flux_limiter (const __m256d d1,
                        ///< 1st flux limiter function parameter.
                        const __m256d d2,
                        ///< 2nd flux limiter function parameter.
                        unsigned int type)
    ///< type of flux limiter function.
{
  switch (type)
    {
    case JBM_FLUX_LIMITER_TYPE_TOTAL:
      return jbm_4xf64_flux_limiter_total (d1, d2);
    case JBM_FLUX_LIMITER_TYPE_NULL:
      return jbm_4xf64_flux_limiter_null (d1, d2);
    case JBM_FLUX_LIMITER_TYPE_CENTRED:
      return jbm_4xf64_flux_limiter_centred (d1, d2);
    case JBM_FLUX_LIMITER_TYPE_SUPERBEE:
      return jbm_4xf64_flux_limiter_superbee (d1, d2);
    case JBM_FLUX_LIMITER_TYPE_MINMOD:
      return jbm_4xf64_flux_limiter_minmod (d1, d2);
    case JBM_FLUX_LIMITER_TYPE_VAN_LEER:
      return jbm_4xf64_flux_limiter_VanLeer (d1, d2);
    case JBM_FLUX_LIMITER_TYPE_VAN_ALBADA:
      return jbm_4xf64_flux_limiter_VanAlbada (d1, d2);
    case JBM_FLUX_LIMITER_TYPE_MINSUPER:
      return jbm_4xf64_flux_limiter_minsuper (d1, d2);
    case JBM_FLUX_LIMITER_TYPE_SUPERMIN:
      return jbm_4xf64_flux_limiter_supermin (d1, d2);
    case JBM_FLUX_LIMITER_TYPE_MONOTONIZED_CENTRAL:
      return jbm_4xf64_flux_limiter_monotonized_central (d1, d2);
    }
  return jbm_4xf64_flux_limiter_mean (d1, d2);
}

/**
 * Function to approximate an integral of a function with the Gauss method
 * defined in an interval (__m256d).
 *
 * \return __m256d vector of integral values.
 */
static inline __m256d
jbm_4xf64_integral (__m256d (*f) (__m256d),
                    ///< pointer to the function to integrate.
                    const __m256d x1,   ///< left limit of the interval.
                    const __m256d x2)   ///< right limit of the interval.
{
  __m256d k, x, dx, h;
#if JBM_INTEGRAL_GAUSS_N > 1
  __m256d k2, f1, f2;
#endif
  unsigned int i;
  h = _mm256_set1_pd (0.5);
  dx = _mm256_mul_pd (h, _mm256_sub_pd (x2, x1));
  x = _mm256_mul_pd (h, _mm256_add_pd (x2, x1));
  k = _mm256_set1_pd (JBM_INTEGRAL_GAUSS_A_F64[0]);
  k = _mm256_mul_pd (k, f (x));
#if JBM_INTEGRAL_GAUSS_N > 1
  for (i = JBM_INTEGRAL_GAUSS_N; --i > 0;)
    {
      k2 = _mm256_mul_pd (_mm256_set1_pd (JBM_INTEGRAL_GAUSS_B_F64[i]), dx);
      f1 = f (_mm256_sub_pd (x, k2));
      f2 = f (_mm256_add_pd (x, k2));
      k = _mm256_fmadd_pd (_mm256_set1_pd (JBM_INTEGRAL_GAUSS_A_F64[i]),
                           _mm256_add_pd (f1, f2), k);
    }
#endif
  return _mm256_mul_pd (k, dx);
}

#if !JBM_AVX512

///> macro to automatize sets on one array.
#define JBM_ARRAY_SET(xr, xd, n, type, load256, load128, store256, store128) \
  unsigned int i, j; \
  for (i = 0, j = n >> (3 + 8 / sizeof (type)); j > 0; --j) \
    { \
      store256 (xr + i, load256 (xd + i)); \
      i += 32 / sizeof (type); \
      store256 (xr + i, load256 (xd + i)); \
      i += 32 / sizeof (type); \
      store256 (xr + i, load256 (xd + i)); \
      i += 32 / sizeof (type); \
      store256 (xr + i, load256 (xd + i)); \
      i += 32 / sizeof (type); \
    } \
  if ((n - i) >> (2 + 8 / sizeof (type))) \
    { \
      store256 (xr + i, load256 (xd + i)); \
      i += 32 / sizeof (type); \
      store256 (xr + i, load256 (xd + i)); \
      i += 32 / sizeof (type); \
    } \
  if ((n - i) >> (1 + 8 / sizeof (type))) \
    { \
      store256 (xr + i, load256 (xd + i)); \
      i += 32 / sizeof (type); \
    } \
  if ((n - i) >> (8 / sizeof (type))) \
    { \
      store128 (xr + i, load128 (xd + i)); \
      i += 16 / sizeof (type); \
    } \
  for (; i < n; ++i) \
    xr[i] = xd[i];

///> macro to automatize sets on one array and one number.
#define JBM_ARRAY_SET1(xr, xd, n, type, set256, set128, store256, store128) \
  unsigned int i, j; \
  for (i = 0, j = n >> (3 + 8 / sizeof (type)); j > 0; --j) \
    { \
      store256 (xr + i, set256 (xd)); \
      i += 32 / sizeof (type); \
      store256 (xr + i, set256 (xd)); \
      i += 32 / sizeof (type); \
      store256 (xr + i, set256 (xd)); \
      i += 32 / sizeof (type); \
      store256 (xr + i, set256 (xd)); \
      i += 32 / sizeof (type); \
    } \
  if ((n - i) >> (2 + 8 / sizeof (type))) \
    { \
      store256 (xr + i, set256 (xd)); \
      i += 32 / sizeof (type); \
      store256 (xr + i, set256 (xd)); \
      i += 32 / sizeof (type); \
    } \
  if ((n - i) >> (1 + 8 / sizeof (type))) \
    { \
      store256 (xr + i, set256 (xd)); \
      i += 32 / sizeof (type); \
    } \
  if ((n - i) >> (8 / sizeof (type))) \
    { \
      store128 (xr + i, set128 (xd)); \
      i += 16 / sizeof (type); \
    } \
  for (; i < n; ++i) \
    xr[i] = xd;

///> macro to automatize operations on one array.
#define JBM_ARRAY_OP(xr, xd, n, type, load256, load128, store256, store128, \
                     op256, op128, op) \
  unsigned int i, j; \
  for (i = 0, j = n >> (3 + 8 / sizeof (type)); j > 0; --j) \
    { \
      store256 (xr + i, op256 (load256 (xd + i))); \
      i += 32 / sizeof (type); \
      store256 (xr + i, op256 (load256 (xd + i))); \
      i += 32 / sizeof (type); \
      store256 (xr + i, op256 (load256 (xd + i))); \
      i += 32 / sizeof (type); \
      store256 (xr + i, op256 (load256 (xd + i))); \
      i += 32 / sizeof (type); \
    } \
  if ((n - i) >> (2 + 8 / sizeof (type))) \
    { \
      store256 (xr + i, op256 (load256 (xd + i))); \
      i += 32 / sizeof (type); \
      store256 (xr + i, op256 (load256 (xd + i))); \
      i += 32 / sizeof (type); \
    } \
  if ((n - i) >> (1 + 8 / sizeof (type))) \
    { \
      store256 (xr + i, op256 (load256 (xd + i))); \
      i += 32 / sizeof (type); \
    } \
  if ((n - i) >> (8 / sizeof (type))) \
    { \
      store128 (xr + i, op128 (load128 (xd + i))); \
      i += 16 / sizeof (type); \
    } \
  for (; i < n; ++i) \
    xr[i] = op (xd[i]);

///> macro to automatize operations on one array and one number.
#define JBM_ARRAY_OP1(xr, x1, x2, n, type256, type128, type, load256, load128, \
                      store256, store128, set256, set128, op256, op128, op) \
  const type256 x256 = set256 (x2); \
  const type128 x128 = set128 (x2); \
  unsigned int i, j; \
  for (i = 0, j = n >> (3 + 8 / sizeof (type)); j > 0; --j) \
    { \
      store256 (xr + i, op256 (load256 (x1 + i), x256)); \
      i += 32 / sizeof (type); \
      store256 (xr + i, op256 (load256 (x1 + i), x256)); \
      i += 32 / sizeof (type); \
      store256 (xr + i, op256 (load256 (x1 + i), x256)); \
      i += 32 / sizeof (type); \
      store256 (xr + i, op256 (load256 (x1 + i), x256)); \
      i += 32 / sizeof (type); \
    } \
  if ((n - i) >> (2 + 8 / sizeof (type))) \
    { \
      store256 (xr + i, op256 (load256 (x1 + i), x256)); \
      i += 32 / sizeof (type); \
      store256 (xr + i, op256 (load256 (x1 + i), x256)); \
      i += 32 / sizeof (type); \
    } \
  if ((n - i) >> (1 + 8 / sizeof (type))) \
    { \
      store256 (xr + i, op256 (load256 (x1 + i), x256)); \
      i += 32 / sizeof (type); \
    } \
  if ((n - i) >> (8 / sizeof (type))) \
    { \
      store128 (xr + i, op128 (load128 (x1 + i), x128)); \
      i += 16 / sizeof (type); \
    } \
  for (; i < n; ++i) \
    xr[i] = op (x1[i], x2);

///> macro to automatize operations on two arrays.
#define JBM_ARRAY_OP2(xr, x1, x2, n, type, load256, load128, store256, \
                      store128, op256, op128, op) \
  unsigned int i, j; \
  for (i = 0, j = n >> (3 + 8 / sizeof (type)); j > 0; --j) \
    { \
      store256 (xr + i, op256 (load256 (x1 + i), load256 (x2 + i))); \
      i += 32 / sizeof (type); \
      store256 (xr + i, op256 (load256 (x1 + i), load256 (x2 + i))); \
      i += 32 / sizeof (type); \
      store256 (xr + i, op256 (load256 (x1 + i), load256 (x2 + i))); \
      i += 32 / sizeof (type); \
      store256 (xr + i, op256 (load256 (x1 + i), load256 (x2 + i))); \
      i += 32 / sizeof (type); \
    } \
  if ((n - i) >> (2 + 8 / sizeof (type))) \
    { \
      store256 (xr + i, op256 (load256 (x1 + i), load256 (x2 + i))); \
      i += 32 / sizeof (type); \
      store256 (xr + i, op256 (load256 (x1 + i), load256 (x2 + i))); \
      i += 32 / sizeof (type); \
    } \
  if ((n - i) >> (1 + 8 / sizeof (type))) \
    { \
      store256 (xr + i, op256 (load256 (x1 + i), load256 (x2 + i))); \
      i += 32 / sizeof (type); \
    } \
  if ((n - i) >> (8 / sizeof (type))) \
    { \
      store128 (xr + i, op128 (load128 (x1 + i), load128 (x2 + i))); \
      i += 16 / sizeof (type); \
    } \
  for (; i < n; ++i) \
    xr[i] = op (x1[i], x2[i]);

///> macro to automatize operations on two arrays and one number.
#define JBM_ARRAY_OP21(xr, x1, x2, x3, n, type256, type128, type, load256, \
                      load128, store256, store128, set256, set128, op256, \
		      op128, op) \
  const type256 x256 = set256 (x2); \
  const type128 x128 = set128 (x2); \
  unsigned int i, j; \
  for (i = 0, j = n >> (3 + 8 / sizeof (type)); j > 0; --j) \
    { \
      store256 (xr + i, op256 (load256 (x1 + i), x256, load256 (x3 + i))); \
      i += 32 / sizeof (type); \
      store256 (xr + i, op256 (load256 (x1 + i), x256, load256 (x3 + i))); \
      i += 32 / sizeof (type); \
      store256 (xr + i, op256 (load256 (x1 + i), x256, load256 (x3 + i))); \
      i += 32 / sizeof (type); \
      store256 (xr + i, op256 (load256 (x1 + i), x256, load256 (x3 + i))); \
      i += 32 / sizeof (type); \
    } \
  if ((n - i) >> (2 + 8 / sizeof (type))) \
    { \
      store256 (xr + i, op256 (load256 (x1 + i), x256, load256 (x3 + i))); \
      i += 32 / sizeof (type); \
      store256 (xr + i, op256 (load256 (x1 + i), x256, load256 (x3 + i))); \
      i += 32 / sizeof (type); \
    } \
  if ((n - i) >> (1 + 8 / sizeof (type))) \
    { \
      store256 (xr + i, op256 (load256 (x1 + i), x256, load256 (x3 + i))); \
      i += 32 / sizeof (type); \
    } \
  if ((n - i) >> (8 / sizeof (type))) \
    { \
      store128 (xr + i, op128 (load128 (x1 + i), x128, load128 (x3 + i))); \
      i += 16 / sizeof (type); \
    } \
  for (; i < n; ++i) \
    xr[i] = op (x1[i], x2, x3[i]);

///> macro to automatize operations on three arrays.
#define JBM_ARRAY_OP3(xr, x1, x2, x3, n, type, load256, load128, store256, \
                      store128, op256, op128, op) \
  unsigned int i, j; \
  for (i = 0, j = n >> (3 + 8 / sizeof (type)); j > 0; --j) \
    { \
      store256 (xr + i, op256 (load256 (x1 + i), load256 (x2 + i), \
                               load256 (x3 + i))); \
      i += 32 / sizeof (type); \
      store256 (xr + i, op256 (load256 (x1 + i), load256 (x2 + i), \
                               load256 (x3 + i))); \
      i += 32 / sizeof (type); \
      store256 (xr + i, op256 (load256 (x1 + i), load256 (x2 + i), \
                               load256 (x3 + i))); \
      i += 32 / sizeof (type); \
      store256 (xr + i, op256 (load256 (x1 + i), load256 (x2 + i), \
                               load256 (x3 + i))); \
      i += 32 / sizeof (type); \
    } \
  if ((n - i) >> (2 + 8 / sizeof (type))) \
    { \
      store256 (xr + i, op256 (load256 (x1 + i), load256 (x2 + i), \
                               load256 (x3 + i))); \
      i += 32 / sizeof (type); \
      store256 (xr + i, op256 (load256 (x1 + i), load256 (x2 + i), \
                               load256 (x3 + i))); \
      i += 32 / sizeof (type); \
    } \
  if ((n - i) >> (1 + 8 / sizeof (type))) \
    { \
      store256 (xr + i, op256 (load256 (x1 + i), load256 (x2 + i), \
                               load256 (x3 + i))); \
      i += 32 / sizeof (type); \
    } \
  if ((n - i) >> (8 / sizeof (type))) \
    { \
      store128 (xr + i, op128 (load128 (x1 + i), load128 (x2 + i), \
                               load128 (x3 + i))); \
      i += 16 / sizeof (type); \
    } \
  for (; i < n; ++i) \
    xr[i] = op (x1[i], x2[i], x3[i]);

///> macro to automatize reduction operations on arrays.
#define JBM_ARRAY_REDUCE_OP(x, n, type256, type128, type, load256, load128, \
                            op256, op128, op, reduce256, reduce128, \
			    initial_value) \
  type256 a256, b256, c256, d256; \
  type128 a128; \
  type a = initial_value; \
  unsigned int i, j; \
  i = 0; \
  j = n >> (3 + 8 / sizeof (type)); \
  if (j) \
    { \
      a256 = load256 (x + i); \
      i += 32 / sizeof (type); \
      b256 = load256 (x + i); \
      i += 32 / sizeof (type); \
      c256 = load256 (x + i); \
      i += 32 / sizeof (type); \
      d256 = load256 (x + i); \
      i += 32 / sizeof (type); \
      while (--j) \
        { \
          a256 = op256 (a256, load256 (x + i)); \
          i += 32 / sizeof (type); \
          b256 = op256 (b256, load256 (x + i)); \
          i += 32 / sizeof (type); \
          c256 = op256 (c256, load256 (x + i)); \
          i += 32 / sizeof (type); \
          d256 = op256 (d256, load256 (x + i)); \
          i += 32 / sizeof (type); \
        } \
      a256 = op256 (a256, b256); \
      c256 = op256 (c256, d256); \
      a = op (a, reduce256 (op256 (a256, c256))); \
    } \
  j = (n - i) >> (1 + 8 / sizeof (type)); \
  if (j) \
    { \
      a256 = load256 (x + i); \
      i += 32 / sizeof (type); \
      while (--j) \
        { \
          a256 = op256 (a256, load256 (x + i)); \
          i += 32 / sizeof (type); \
        } \
      a = op (a, reduce256 (a256)); \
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
#define JBM_ARRAY_DOT(x1, x2, n, type256, type128, type, load256, load128, \
                      mul256, mul128, add256, add128, ma256, ma128, reduce256, \
                      reduce128) \
  type256 a256, b256, c256, d256; \
  type128 a128; \
  type a = (type) 0.; \
  unsigned int i, j; \
  i = 0; \
  j = n >> (3 + 8 / sizeof (type)); \
  if (j) \
    { \
      a256 = mul256 (load256 (x1 + i), load256 (x2 + i)); \
      i += 32 / sizeof (type); \
      b256 = mul256 (load256 (x1 + i), load256 (x2 + i)); \
      i += 32 / sizeof (type); \
      c256 = mul256 (load256 (x1 + i), load256 (x2 + i)); \
      i += 32 / sizeof (type); \
      d256 = mul256 (load256 (x1 + i), load256 (x2 + i)); \
      i += 32 / sizeof (type); \
      while (--j) \
        { \
          a256 = ma256 (load256 (x1 + i), load256 (x2 + i), a256); \
          i += 32 / sizeof (type); \
          b256 = ma256 (load256 (x1 + i), load256 (x2 + i), b256); \
          i += 32 / sizeof (type); \
          c256 = ma256 (load256 (x1 + i), load256 (x2 + i), c256); \
          i += 32 / sizeof (type); \
          d256 = ma256 (load256 (x1 + i), load256 (x2 + i), d256); \
          i += 32 / sizeof (type); \
        } \
      a256 = add256 (a256, b256); \
      c256 = add256 (c256, d256); \
      a += reduce256 (add256 (a256, c256)); \
    } \
  j = (n - i) >> (1 + 8 / sizeof (type)); \
  if (j) \
    { \
      a256 = mul256 (load256 (x1 + i), load256 (x2 + i)); \
      i += 32 / sizeof (type); \
      while (--j) \
        { \
          a256 = ma256 (load256 (x1 + i), load256 (x2 + i), a256); \
          i += 32 / sizeof (type); \
        } \
      a += reduce256 (a256); \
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
#define JBM_ARRAY_MAXMIN(x, n, type256, type128, type, load256, load128, \
                         max256, max128, max, min256, min128, min, redmax256, \
                         redmax128, redmin256, redmin128, mx, mn) \
  type256 x256, mxa256, mxb256, mna256, mnb256; \
  type128 x128, mx128, mn128; \
  type mx = -INFINITY, mn = INFINITY; \
  unsigned int i, j; \
  i = 0; \
  j = n >> (2 + 8 / sizeof (type)); \
  if (j) \
    { \
      mxa256 = mna256 = load256 (x + i); \
      i += 32 / sizeof (type); \
      mxb256 = mnb256 = load256 (x + i); \
      i += 32 / sizeof (type); \
      while (--j) \
        { \
          x256 = load256 (x + i); \
          mxa256 = max256 (mxa256, x256); \
          mna256 = min256 (mna256, x256); \
          i += 32 / sizeof (type); \
          x256 = load256 (x + i); \
          mxb256 = max256 (mxb256, x256); \
          mnb256 = min256 (mnb256, x256); \
          i += 32 / sizeof (type); \
        } \
      mx = max (mx, redmax256 (max256 (mxa256, mxb256))); \
      mn = min (mn, redmin256 (min256 (mna256, mnb256))); \
    } \
  j = (n - i) >> (1 + 8 / sizeof (type)); \
  if (j) \
    { \
      mxa256 = mna256 = load256 (x + i); \
      i += 32 / sizeof (type); \
      while (--j) \
        { \
          x256 = load256 (x + i); \
          mxa256 = max256 (mxa256, x256); \
          mna256 = min256 (mna256, x256); \
          i += 32 / sizeof (type); \
        } \
      mx = max (mx, redmax256 (mxa256)); \
      mn = min (mn, redmin256 (mna256)); \
    } \
  j = (n - i) >> (8 / sizeof (type)); \
  if (j) \
    { \
      mx128 = mn128 = load128 (x + i); \
      i += 32 / sizeof (type); \
      while (--j) \
        { \
          x128 = load128 (x + i); \
          mx128 = max128 (mx128, x128); \
          mn128 = min128 (mn128, x128); \
          i += 32 / sizeof (type); \
        } \
      mx = max (mx, redmax128 (mx128)); \
      mn = min (mn, redmin128 (mn128)); \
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
  JBM_ARRAY_SET (xr, xd, n, float, _mm256_loadu_ps, _mm_loadu_ps,
                 _mm256_storeu_ps, _mm_storeu_ps);
}

/**
 * Function to calculate the root square of a float array.
 */
static inline void
jbm_array_f32_sqrt (float *xr,  ///< result float array.
                    const float *xd,    ///< data float array.
                    const unsigned int n)       ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, float, _mm256_loadu_ps, _mm_loadu_ps,
                _mm256_storeu_ps, _mm_storeu_ps, _mm256_sqrt_ps, _mm_sqrt_ps,
                sqrtf);
}

/**
 * Function to calculate the square of a float array.
 */
static inline void
jbm_array_f32_opposite (float *xr,      ///< result float array.
                        const float *xd,        ///< data float array.
                        const unsigned int n)   ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, float, _mm256_loadu_ps, _mm_loadu_ps,
                _mm256_storeu_ps, _mm_storeu_ps, jbm_8xf32_opposite,
                jbm_4xf32_opposite, jbm_f32_opposite);
}

/**
 * Function to calculate the square of a float array.
 */
static inline void
jbm_array_f32_reciprocal (float *xr,    ///< result float array.
                          const float *xd,      ///< data float array.
                          const unsigned int n) ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, float, _mm256_loadu_ps, _mm_loadu_ps,
                _mm256_storeu_ps, _mm_storeu_ps, jbm_8xf32_reciprocal,
                jbm_4xf32_reciprocal, jbm_f32_reciprocal);
}

/**
 * Function to calculate the double of a float array.
 */
static inline void
jbm_array_f32_dbl (float *xr,   ///< result float array.
                   const float *xd,     ///< data float array.
                   const unsigned int n)        ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, float, _mm256_loadu_ps, _mm_loadu_ps,
                _mm256_storeu_ps, _mm_storeu_ps, jbm_8xf32_dbl, jbm_4xf32_dbl,
                jbm_f32_dbl);
}

/**
 * Function to calculate the square of a float array.
 */
static inline void
jbm_array_f32_sqr (float *xr,   ///< result float array.
                   const float *xd,     ///< data float array.
                   const unsigned int n)        ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, float, _mm256_loadu_ps, _mm_loadu_ps,
                _mm256_storeu_ps, _mm_storeu_ps, jbm_8xf32_sqr, jbm_4xf32_sqr,
                jbm_f32_sqr);
}

/**
 * Function to calculate the abs function of a float array.
 */
static inline void
jbm_array_f32_abs (float *xr,   ///< result float array.
                   const float *xd,     ///< data float array.
                   const unsigned int n)        ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, float, _mm256_loadu_ps, _mm_loadu_ps,
                _mm256_storeu_ps, _mm_storeu_ps, jbm_8xf32_abs, jbm_4xf32_abs,
                jbm_f32_abs);
}

/**
 * Function to calculate the cbrt function of a float array.
 */
static inline void
jbm_array_f32_cbrt (float *xr,  ///< result float array.
                    const float *xd,    ///< data float array.
                    const unsigned int n)       ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, float, _mm256_loadu_ps, _mm_loadu_ps,
                _mm256_storeu_ps, _mm_storeu_ps, jbm_8xf32_cbrt, jbm_4xf32_cbrt,
                jbm_f32_cbrt);
}

/**
 * Function to calculate the exp2 function a float array.
 */
static inline void
jbm_array_f32_exp2 (float *xr,  ///< result float array.
                    const float *xd,    ///< data float array.
                    const unsigned int n)       ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, float, _mm256_loadu_ps, _mm_loadu_ps,
                _mm256_storeu_ps, _mm_storeu_ps, jbm_8xf32_exp2, jbm_4xf32_exp2,
                jbm_f32_exp2);
}

/**
 * Function to calculate the exp function a float array.
 */
static inline void
jbm_array_f32_exp (float *xr,   ///< result float array.
                   const float *xd,     ///< data float array.
                   const unsigned int n)        ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, float, _mm256_loadu_ps, _mm_loadu_ps,
                _mm256_storeu_ps, _mm_storeu_ps, jbm_8xf32_exp, jbm_4xf32_exp,
                jbm_f32_exp);
}

/**
 * Function to calculate the exp10 function a float array.
 */
static inline void
jbm_array_f32_exp10 (float *xr, ///< result float array.
                     const float *xd,   ///< data float array.
                     const unsigned int n)      ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, float, _mm256_loadu_ps, _mm_loadu_ps,
                _mm256_storeu_ps, _mm_storeu_ps, jbm_8xf32_exp10,
                jbm_4xf32_exp10, jbm_f32_exp10);
}

/**
 * Function to calculate the expm1 function a float array.
 */
static inline void
jbm_array_f32_expm1 (float *xr, ///< result float array.
                     const float *xd,   ///< data float array.
                     const unsigned int n)      ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, float, _mm256_loadu_ps, _mm_loadu_ps,
                _mm256_storeu_ps, _mm_storeu_ps, jbm_8xf32_expm1,
                jbm_4xf32_expm1, jbm_f32_expm1);
}

/**
 * Function to calculate the log2 function a float array.
 */
static inline void
jbm_array_f32_log2 (float *xr,  ///< result float array.
                    const float *xd,    ///< data float array.
                    const unsigned int n)       ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, float, _mm256_loadu_ps, _mm_loadu_ps,
                _mm256_storeu_ps, _mm_storeu_ps, jbm_8xf32_log2, jbm_4xf32_log2,
                jbm_f32_log2);
}

/**
 * Function to calculate the log function a float array.
 */
static inline void
jbm_array_f32_log (float *xr,   ///< result float array.
                   const float *xd,     ///< data float array.
                   const unsigned int n)        ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, float, _mm256_loadu_ps, _mm_loadu_ps,
                _mm256_storeu_ps, _mm_storeu_ps, jbm_8xf32_log, jbm_4xf32_log,
                jbm_f32_log);
}

/**
 * Function to calculate the log10 function a float array.
 */
static inline void
jbm_array_f32_log10 (float *xr, ///< result float array.
                     const float *xd,   ///< data float array.
                     const unsigned int n)      ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, float, _mm256_loadu_ps, _mm_loadu_ps,
                _mm256_storeu_ps, _mm_storeu_ps, jbm_8xf32_log10,
                jbm_4xf32_log10, jbm_f32_log10);
}

/**
 * Function to calculate the sin function a float array.
 */
static inline void
jbm_array_f32_sin (float *xr,   ///< result float array.
                   const float *xd,     ///< data float array.
                   const unsigned int n)        ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, float, _mm256_loadu_ps, _mm_loadu_ps,
                _mm256_storeu_ps, _mm_storeu_ps, jbm_8xf32_sin, jbm_4xf32_sin,
                jbm_f32_sin);
}

/**
 * Function to calculate the cos function a float array.
 */
static inline void
jbm_array_f32_cos (float *xr,   ///< result float array.
                   const float *xd,     ///< data float array.
                   const unsigned int n)        ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, float, _mm256_loadu_ps, _mm_loadu_ps,
                _mm256_storeu_ps, _mm_storeu_ps, jbm_8xf32_cos, jbm_4xf32_cos,
                jbm_f32_cos);
}

/**
 * Function to calculate the tan function a float array.
 */
static inline void
jbm_array_f32_tan (float *xr,   ///< result float array.
                   const float *xd,     ///< data float array.
                   const unsigned int n)        ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, float, _mm256_loadu_ps, _mm_loadu_ps,
                _mm256_storeu_ps, _mm_storeu_ps, jbm_8xf32_tan, jbm_4xf32_tan,
                jbm_f32_tan);
}

/**
 * Function to calculate the asin function a float array.
 */
static inline void
jbm_array_f32_asin (float *xr,  ///< result float array.
                    const float *xd,    ///< data float array.
                    const unsigned int n)       ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, float, _mm256_loadu_ps, _mm_loadu_ps,
                _mm256_storeu_ps, _mm_storeu_ps, jbm_8xf32_asin, jbm_4xf32_asin,
                jbm_f32_asin);
}

/**
 * Function to calculate the acos function a float array.
 */
static inline void
jbm_array_f32_acos (float *xr,  ///< result float array.
                    const float *xd,    ///< data float array.
                    const unsigned int n)       ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, float, _mm256_loadu_ps, _mm_loadu_ps,
                _mm256_storeu_ps, _mm_storeu_ps, jbm_8xf32_acos, jbm_4xf32_acos,
                jbm_f32_acos);
}

/**
 * Function to calculate the atan function a float array.
 */
static inline void
jbm_array_f32_atan (float *xr,  ///< result float array.
                    const float *xd,    ///< data float array.
                    const unsigned int n)       ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, float, _mm256_loadu_ps, _mm_loadu_ps,
                _mm256_storeu_ps, _mm_storeu_ps, jbm_8xf32_atan, jbm_4xf32_atan,
                jbm_f32_atan);
}

/**
 * Function to calculate the sinh function a float array.
 */
static inline void
jbm_array_f32_sinh (float *xr,  ///< result float array.
                    const float *xd,    ///< data float array.
                    const unsigned int n)       ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, float, _mm256_loadu_ps, _mm_loadu_ps,
                _mm256_storeu_ps, _mm_storeu_ps, jbm_8xf32_sinh, jbm_4xf32_sinh,
                jbm_f32_sinh);
}

/**
 * Function to calculate the cosh function a float array.
 */
static inline void
jbm_array_f32_cosh (float *xr,  ///< result float array.
                    const float *xd,    ///< data float array.
                    const unsigned int n)       ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, float, _mm256_loadu_ps, _mm_loadu_ps,
                _mm256_storeu_ps, _mm_storeu_ps, jbm_8xf32_cosh, jbm_4xf32_cosh,
                jbm_f32_cosh);
}

/**
 * Function to calculate the tanh function a float array.
 */
static inline void
jbm_array_f32_tanh (float *xr,  ///< result float array.
                    const float *xd,    ///< data float array.
                    const unsigned int n)       ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, float, _mm256_loadu_ps, _mm_loadu_ps,
                _mm256_storeu_ps, _mm_storeu_ps, jbm_8xf32_tanh, jbm_4xf32_tanh,
                jbm_f32_tanh);
}

/**
 * Function to calculate the asinh function a float array.
 */
static inline void
jbm_array_f32_asinh (float *xr, ///< result float array.
                     const float *xd,   ///< data float array.
                     const unsigned int n)      ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, float, _mm256_loadu_ps, _mm_loadu_ps,
                _mm256_storeu_ps, _mm_storeu_ps, jbm_8xf32_asinh,
                jbm_4xf32_asinh, jbm_f32_asinh);
}

/**
 * Function to calculate the acosh function a float array.
 */
static inline void
jbm_array_f32_acosh (float *xr, ///< result float array.
                     const float *xd,   ///< data float array.
                     const unsigned int n)      ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, float, _mm256_loadu_ps, _mm_loadu_ps,
                _mm256_storeu_ps, _mm_storeu_ps, jbm_8xf32_acosh,
                jbm_4xf32_acosh, jbm_f32_acosh);
}

/**
 * Function to calculate the atanh function a float array.
 */
static inline void
jbm_array_f32_atanh (float *xr, ///< result float array.
                     const float *xd,   ///< data float array.
                     const unsigned int n)      ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, float, _mm256_loadu_ps, _mm_loadu_ps,
                _mm256_storeu_ps, _mm_storeu_ps, jbm_8xf32_atanh,
                jbm_4xf32_atanh, jbm_f32_atanh);
}

/**
 * Function to calculate the erf function a float array.
 */
static inline void
jbm_array_f32_erf (float *xr,   ///< result float array.
                   const float *xd,     ///< data float array.
                   const unsigned int n)        ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, float, _mm256_loadu_ps, _mm_loadu_ps,
                _mm256_storeu_ps, _mm_storeu_ps, jbm_8xf32_erf, jbm_4xf32_erf,
                jbm_f32_erf);
}

/**
 * Function to calculate the erfc function a float array.
 */
static inline void
jbm_array_f32_erfc (float *xr,  ///< result float array.
                    const float *xd,    ///< data float array.
                    const unsigned int n)       ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, float, _mm256_loadu_ps, _mm_loadu_ps,
                _mm256_storeu_ps, _mm_storeu_ps, jbm_8xf32_erfc, jbm_4xf32_erfc,
                jbm_f32_erfc);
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
  JBM_ARRAY_REDUCE_OP (x, n, __m256, __m128, float, _mm256_loadu_ps,
                       _mm_loadu_ps, _mm256_add_ps, _mm_add_ps, JBM_ADD,
                       jbm_8xf32_reduce_add, jbm_4xf32_reduce_add, 0.f);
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
  JBM_ARRAY_REDUCE_OP (x, n, __m256, __m128, float, _mm256_loadu_ps,
                       _mm_loadu_ps, _mm256_max_ps, _mm_max_ps, fmaxf,
                       jbm_8xf32_reduce_max, jbm_4xf32_reduce_max, -INFINITY);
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
  JBM_ARRAY_REDUCE_OP (x, n, __m256, __m128, float, _mm256_loadu_ps,
                       _mm_loadu_ps, _mm256_min_ps, _mm_min_ps, fminf,
                       jbm_8xf32_reduce_min, jbm_4xf32_reduce_min, INFINITY);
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
  JBM_ARRAY_MAXMIN (x, n, __m256, __m128, float, _mm256_loadu_ps, _mm_loadu_ps,
                    _mm256_max_ps, _mm_max_ps, fmaxf, _mm256_min_ps, _mm_min_ps,
                    fmin, jbm_8xf32_reduce_max, jbm_4xf32_reduce_max,
                    jbm_8xf32_reduce_min, jbm_4xf32_reduce_min, mx, mn);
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
  JBM_ARRAY_SET1 (xr, xd, n, float, _mm256_set1_ps, _mm_set1_ps,
                  _mm256_storeu_ps, _mm_storeu_ps);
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
  JBM_ARRAY_OP1 (xr, x1, x2, n, __m256, __m128, float, _mm256_loadu_ps,
                 _mm_loadu_ps, _mm256_storeu_ps, _mm_storeu_ps, _mm256_set1_ps,
                 _mm_set1_ps, _mm256_add_ps, _mm_add_ps, JBM_ADD);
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
  JBM_ARRAY_OP1 (xr, x1, x2, n, __m256, __m128, float, _mm256_loadu_ps,
                 _mm_loadu_ps, _mm256_storeu_ps, _mm_storeu_ps, _mm256_set1_ps,
                 _mm_set1_ps, _mm256_sub_ps, _mm_sub_ps, JBM_SUB);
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
  JBM_ARRAY_OP1 (xr, x1, x2, n, __m256, __m128, float, _mm256_loadu_ps,
                 _mm_loadu_ps, _mm256_storeu_ps, _mm_storeu_ps, _mm256_set1_ps,
                 _mm_set1_ps, _mm256_mul_ps, _mm_mul_ps, JBM_MUL);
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
  JBM_ARRAY_OP1 (xr, x1, x2, n, __m256, __m128, float, _mm256_loadu_ps,
                 _mm_loadu_ps, _mm256_storeu_ps, _mm_storeu_ps, _mm256_set1_ps,
                 _mm_set1_ps, _mm256_div_ps, _mm_div_ps, JBM_DIV);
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
  JBM_ARRAY_OP1 (xr, x1, x2, n, __m256, __m128, float, _mm256_loadu_ps,
                 _mm_loadu_ps, _mm256_storeu_ps, _mm_storeu_ps, _mm256_set1_ps,
                 _mm_set1_ps, _mm256_max_ps, _mm_max_ps, fmaxf);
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
  JBM_ARRAY_OP1 (xr, x1, x2, n, __m256, __m128, float, _mm256_loadu_ps,
                 _mm_loadu_ps, _mm256_storeu_ps, _mm_storeu_ps, _mm256_set1_ps,
                 _mm_set1_ps, _mm256_min_ps, _mm_min_ps, fminf);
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
  JBM_ARRAY_OP1 (xr, x1, x2, n, __m256, __m128, float, _mm256_loadu_ps,
                 _mm_loadu_ps, _mm256_storeu_ps, _mm_storeu_ps, _mm256_set1_ps,
                 _mm_set1_ps, jbm_8xf32_mod, jbm_4xf32_mod, jbm_f32_mod);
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
  JBM_ARRAY_OP1 (xr, x1, x2, n, __m256, __m128, float, _mm256_loadu_ps,
                 _mm_loadu_ps, _mm256_storeu_ps, _mm_storeu_ps, _mm256_set1_ps,
                 _mm_set1_ps, jbm_8xf32_pow, jbm_4xf32_pow, jbm_f32_pow);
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
  JBM_ARRAY_OP2 (xr, x1, x2, n, float, _mm256_loadu_ps, _mm_loadu_ps,
                 _mm256_storeu_ps, _mm_storeu_ps, _mm256_add_ps, _mm_add_ps,
                 JBM_ADD);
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
  JBM_ARRAY_OP2 (xr, x1, x2, n, float, _mm256_loadu_ps, _mm_loadu_ps,
                 _mm256_storeu_ps, _mm_storeu_ps, _mm256_sub_ps, _mm_sub_ps,
                 JBM_SUB);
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
  JBM_ARRAY_OP2 (xr, x1, x2, n, float, _mm256_loadu_ps, _mm_loadu_ps,
                 _mm256_storeu_ps, _mm_storeu_ps, _mm256_mul_ps, _mm_mul_ps,
                 JBM_MUL);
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
  JBM_ARRAY_OP2 (xr, x1, x2, n, float, _mm256_loadu_ps, _mm_loadu_ps,
                 _mm256_storeu_ps, _mm_storeu_ps, _mm256_div_ps, _mm_div_ps,
                 JBM_DIV);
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
  JBM_ARRAY_OP2 (xr, x1, x2, n, float, _mm256_loadu_ps, _mm_loadu_ps,
                 _mm256_storeu_ps, _mm_storeu_ps, _mm256_max_ps, _mm_max_ps,
                 fmax);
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
  JBM_ARRAY_OP2 (xr, x1, x2, n, float, _mm256_loadu_ps, _mm_loadu_ps,
                 _mm256_storeu_ps, _mm_storeu_ps, _mm256_min_ps, _mm_min_ps,
                 fmin);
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
  JBM_ARRAY_OP2 (xr, x1, x2, n, float, _mm256_loadu_ps, _mm_loadu_ps,
                 _mm256_storeu_ps, _mm_storeu_ps, jbm_8xf32_mod, jbm_4xf32_mod,
                 jbm_f32_mod);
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
  JBM_ARRAY_OP2 (xr, x1, x2, n, float, _mm256_loadu_ps, _mm_loadu_ps,
                 _mm256_storeu_ps, _mm_storeu_ps, jbm_8xf32_pow, jbm_4xf32_pow,
                 jbm_f32_pow);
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
  JBM_ARRAY_DOT (x1, x2, n, __m256, __m128, float, _mm256_loadu_ps,
                 _mm_loadu_ps, _mm256_mul_ps, _mm_mul_ps, _mm256_add_ps,
                 _mm_add_ps, _mm256_fmadd_ps, _mm_fmadd_ps,
                 jbm_8xf32_reduce_add, jbm_4xf32_reduce_add);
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
  JBM_ARRAY_OP21 (xr, x1, x2, x3, n, __m256, __m128, float, _mm256_loadu_ps,
                  _mm_loadu_ps, _mm256_storeu_ps, _mm_storeu_ps, _mm256_set1_ps,
                  _mm_set1_ps, _mm256_fmadd_ps, _mm_fmadd_ps, fmaf);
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
  JBM_ARRAY_OP21 (xr, x1, x2, x3, n, __m256, __m128, float, _mm256_loadu_ps,
                  _mm_loadu_ps, _mm256_storeu_ps, _mm_storeu_ps, _mm256_set1_ps,
                  _mm_set1_ps, _mm256_fnmadd_ps, _mm_fnmadd_ps, jbm_f32_fnmadd);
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
  JBM_ARRAY_OP21 (xr, x1, x2, x3, n, __m256, __m128, float, _mm256_loadu_ps,
                  _mm_loadu_ps, _mm256_storeu_ps, _mm_storeu_ps, _mm256_set1_ps,
                  _mm_set1_ps, _mm256_fmsub_ps, _mm_fmsub_ps, jbm_f32_fmsub);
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
  JBM_ARRAY_OP21 (xr, x1, x2, x3, n, __m256, __m128, float, _mm256_loadu_ps,
                  _mm_loadu_ps, _mm256_storeu_ps, _mm_storeu_ps, _mm256_set1_ps,
                  _mm_set1_ps, _mm256_fnmsub_ps, _mm_fnmsub_ps, jbm_f32_fnmsub);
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
  __m256 x8, y8, mx8, my8, sx8, sy8, sx8b, sy8b, sx8c, sy8c, sx8d, sy8d;
  __m128 x2, y2, mx2, my2, sx2, sy2;
  float mx, my, sx, sy, dx, dy;
  unsigned int i, nn;
  mx = jbm_array_f32_sum (x, n) / (float) n;
  my = jbm_array_f32_sum (y, n) / (float) n;
  mx8 = _mm256_set1_ps (mx);
  my8 = _mm256_set1_ps (my);
  mx2 = _mm_set1_ps (mx);
  my2 = _mm_set1_ps (my);
  sx8 = sy8 = sx8b = sy8b = sx8c = sy8c = sx8d = sy8d = _mm256_setzero_ps ();
  i = 0;
  nn = n >> 5;
  if (nn)
    {
      for (; nn > 0; --nn, i += 8)
        {
          x8 = _mm256_sub_ps (_mm256_loadu_ps (x + i), mx8);
          y8 = _mm256_sub_ps (_mm256_loadu_ps (y + i), my8);
          sx8 = _mm256_fmadd_ps (x8, x8, sx8);
          sy8 = _mm256_fmadd_ps (x8, y8, sy8);
          i += 8;
          x8 = _mm256_sub_ps (_mm256_loadu_ps (x + i), mx8);
          y8 = _mm256_sub_ps (_mm256_loadu_ps (y + i), my8);
          sx8b = _mm256_fmadd_ps (x8, x8, sx8b);
          sy8b = _mm256_fmadd_ps (x8, y8, sy8b);
          i += 8;
          x8 = _mm256_sub_ps (_mm256_loadu_ps (x + i), mx8);
          y8 = _mm256_sub_ps (_mm256_loadu_ps (y + i), my8);
          sx8c = _mm256_fmadd_ps (x8, x8, sx8c);
          sy8c = _mm256_fmadd_ps (x8, y8, sy8c);
          i += 8;
          x8 = _mm256_sub_ps (_mm256_loadu_ps (x + i), mx8);
          y8 = _mm256_sub_ps (_mm256_loadu_ps (y + i), my8);
          sx8d = _mm256_fmadd_ps (x8, x8, sx8d);
          sy8d = _mm256_fmadd_ps (x8, y8, sy8d);
        }
      sx8 = _mm256_add_ps (sx8, sx8b);
      sy8 = _mm256_add_ps (sy8, sy8b);
      sx8c = _mm256_add_ps (sx8c, sx8d);
      sy8c = _mm256_add_ps (sy8c, sy8d);
      sx8 = _mm256_add_ps (sx8, sx8c);
      sy8 = _mm256_add_ps (sy8, sy8c);
    }
  nn = (n - i) >> 4;
  if (nn)
    {
      x8 = _mm256_sub_ps (_mm256_loadu_ps (x + i), mx8);
      y8 = _mm256_sub_ps (_mm256_loadu_ps (y + i), my8);
      sx8 = _mm256_fmadd_ps (x8, x8, sx8);
      sy8 = _mm256_fmadd_ps (x8, y8, sy8);
      i += 8;
      x8 = _mm256_sub_ps (_mm256_loadu_ps (x + i), mx8);
      y8 = _mm256_sub_ps (_mm256_loadu_ps (y + i), my8);
      sx8 = _mm256_fmadd_ps (x8, x8, sx8);
      sy8 = _mm256_fmadd_ps (x8, y8, sy8);
      i += 8;
    }
  nn = (n - i) >> 3;
  if (nn)
    {
      x8 = _mm256_sub_ps (_mm256_loadu_ps (x + i), mx8);
      y8 = _mm256_sub_ps (_mm256_loadu_ps (y + i), my8);
      sx8 = _mm256_fmadd_ps (x8, x8, sx8);
      sy8 = _mm256_fmadd_ps (x8, y8, sy8);
      i += 8;
    }
  sx2 = _mm_add_ps (_mm256_castps256_ps128 (sx8),
                    _mm256_extractf128_ps (sx8, 1));
  sy2 = _mm_add_ps (_mm256_castps256_ps128 (sy8),
                    _mm256_extractf128_ps (sy8, 1));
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
  JBM_ARRAY_SET (xr, xd, n, double, _mm256_loadu_pd, _mm_loadu_pd,
                 _mm256_storeu_pd, _mm_storeu_pd);
}

/**
 * Function to calculate the root square of a double array.
 */
static inline void
jbm_array_f64_sqrt (double *xr, ///< result double array.
                    const double *xd,   ///< data double array.
                    const unsigned int n)       ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, double, _mm256_loadu_pd, _mm_loadu_pd,
                _mm256_storeu_pd, _mm_storeu_pd, _mm256_sqrt_pd, _mm_sqrt_pd,
                sqrt);
}

/**
 * Function to calculate the opposite of a double array.
 */
static inline void
jbm_array_f64_opposite (double *xr,     ///< result double array.
                        const double *xd,       ///< data double array.
                        const unsigned int n)   ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, double, _mm256_loadu_pd, _mm_loadu_pd,
                _mm256_storeu_pd, _mm_storeu_pd, jbm_4xf64_opposite,
                jbm_2xf64_opposite, jbm_f64_opposite);
}

/**
 * Function to calculate the reciprocal of a double array.
 */
static inline void
jbm_array_f64_reciprocal (double *xr,   ///< result double array.
                          const double *xd,     ///< data double array.
                          const unsigned int n) ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, double, _mm256_loadu_pd, _mm_loadu_pd,
                _mm256_storeu_pd, _mm_storeu_pd, jbm_4xf64_reciprocal,
                jbm_2xf64_reciprocal, jbm_f64_reciprocal);
}

/**
 * Function to calculate the double of a double array.
 */
static inline void
jbm_array_f64_dbl (double *xr,  ///< result double array.
                   const double *xd,    ///< data double array.
                   const unsigned int n)        ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, double, _mm256_loadu_pd, _mm_loadu_pd,
                _mm256_storeu_pd, _mm_storeu_pd, jbm_4xf64_dbl, jbm_2xf64_dbl,
                jbm_f64_dbl);
}

/**
 * Function to calculate the square of a double array.
 */
static inline void
jbm_array_f64_sqr (double *xr,  ///< result double array.
                   const double *xd,    ///< data double array.
                   const unsigned int n)        ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, double, _mm256_loadu_pd, _mm_loadu_pd,
                _mm256_storeu_pd, _mm_storeu_pd, jbm_4xf64_sqr, jbm_2xf64_sqr,
                jbm_f64_sqr);
}

/**
 * Function to calculate the abs function of a double array.
 */
static inline void
jbm_array_f64_abs (double *xr,  ///< result double array.
                   const double *xd,    ///< data double array.
                   const unsigned int n)        ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, double, _mm256_loadu_pd, _mm_loadu_pd,
                _mm256_storeu_pd, _mm_storeu_pd, jbm_4xf64_abs, jbm_2xf64_abs,
                jbm_f64_abs);
}

/**
 * Function to calculate the cbrt function of a double array.
 */
static inline void
jbm_array_f64_cbrt (double *xr, ///< result double array.
                    const double *xd,   ///< data double array.
                    const unsigned int n)       ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, double, _mm256_loadu_pd, _mm_loadu_pd,
                _mm256_storeu_pd, _mm_storeu_pd, jbm_4xf64_cbrt, jbm_2xf64_cbrt,
                jbm_f64_cbrt);
}

/**
 * Function to calculate the exp2 function a double array.
 */
static inline void
jbm_array_f64_exp2 (double *xr, ///< result double array.
                    const double *xd,   ///< data double array.
                    const unsigned int n)       ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, double, _mm256_loadu_pd, _mm_loadu_pd,
                _mm256_storeu_pd, _mm_storeu_pd, jbm_4xf64_exp2, jbm_2xf64_exp2,
                jbm_f64_exp2);
}

/**
 * Function to calculate the exp function a double array.
 */
static inline void
jbm_array_f64_exp (double *xr,  ///< result double array.
                   const double *xd,    ///< data double array.
                   const unsigned int n)        ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, double, _mm256_loadu_pd, _mm_loadu_pd,
                _mm256_storeu_pd, _mm_storeu_pd, jbm_4xf64_exp, jbm_2xf64_exp,
                jbm_f64_exp);
}

/**
 * Function to calculate the exp10 function a double array.
 */
static inline void
jbm_array_f64_exp10 (double *xr,        ///< result double array.
                     const double *xd,  ///< data double array.
                     const unsigned int n)      ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, double, _mm256_loadu_pd, _mm_loadu_pd,
                _mm256_storeu_pd, _mm_storeu_pd, jbm_4xf64_exp10,
                jbm_2xf64_exp10, jbm_f64_exp10);
}

/**
 * Function to calculate the expm1 function a double array.
 */
static inline void
jbm_array_f64_expm1 (double *xr,        ///< result double array.
                     const double *xd,  ///< data double array.
                     const unsigned int n)      ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, double, _mm256_loadu_pd, _mm_loadu_pd,
                _mm256_storeu_pd, _mm_storeu_pd, jbm_4xf64_expm1,
                jbm_2xf64_expm1, jbm_f64_expm1);
}

/**
 * Function to calculate the log2 function a double array.
 */
static inline void
jbm_array_f64_log2 (double *xr, ///< result double array.
                    const double *xd,   ///< data double array.
                    const unsigned int n)       ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, double, _mm256_loadu_pd, _mm_loadu_pd,
                _mm256_storeu_pd, _mm_storeu_pd, jbm_4xf64_log2, jbm_2xf64_log2,
                jbm_f64_log2);
}

/**
 * Function to calculate the log function a double array.
 */
static inline void
jbm_array_f64_log (double *xr,  ///< result double array.
                   const double *xd,    ///< data double array.
                   const unsigned int n)        ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, double, _mm256_loadu_pd, _mm_loadu_pd,
                _mm256_storeu_pd, _mm_storeu_pd, jbm_4xf64_log, jbm_2xf64_log,
                jbm_f64_log);
}

/**
 * Function to calculate the log10 function a double array.
 */
static inline void
jbm_array_f64_log10 (double *xr,        ///< result double array.
                     const double *xd,  ///< data double array.
                     const unsigned int n)      ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, double, _mm256_loadu_pd, _mm_loadu_pd,
                _mm256_storeu_pd, _mm_storeu_pd, jbm_4xf64_log10,
                jbm_2xf64_log10, jbm_f64_log10);
}

/**
 * Function to calculate the sin function a double array.
 */
static inline void
jbm_array_f64_sin (double *xr,  ///< result double array.
                   const double *xd,    ///< data double array.
                   const unsigned int n)        ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, double, _mm256_loadu_pd, _mm_loadu_pd,
                _mm256_storeu_pd, _mm_storeu_pd, jbm_4xf64_sin, jbm_2xf64_sin,
                jbm_f64_sin);
}

/**
 * Function to calculate the cos function a double array.
 */
static inline void
jbm_array_f64_cos (double *xr,  ///< result double array.
                   const double *xd,    ///< data double array.
                   const unsigned int n)        ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, double, _mm256_loadu_pd, _mm_loadu_pd,
                _mm256_storeu_pd, _mm_storeu_pd, jbm_4xf64_cos, jbm_2xf64_cos,
                jbm_f64_cos);
}

/**
 * Function to calculate the tan function a double array.
 */
static inline void
jbm_array_f64_tan (double *xr,  ///< result double array.
                   const double *xd,    ///< data double array.
                   const unsigned int n)        ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, double, _mm256_loadu_pd, _mm_loadu_pd,
                _mm256_storeu_pd, _mm_storeu_pd, jbm_4xf64_tan, jbm_2xf64_tan,
                jbm_f64_tan);
}

/**
 * Function to calculate the asin function a double array.
 */
static inline void
jbm_array_f64_asin (double *xr, ///< result double array.
                    const double *xd,   ///< data double array.
                    const unsigned int n)       ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, double, _mm256_loadu_pd, _mm_loadu_pd,
                _mm256_storeu_pd, _mm_storeu_pd, jbm_4xf64_asin, jbm_2xf64_asin,
                jbm_f64_asin);
}

/**
 * Function to calculate the acos function a double array.
 */
static inline void
jbm_array_f64_acos (double *xr, ///< result double array.
                    const double *xd,   ///< data double array.
                    const unsigned int n)       ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, double, _mm256_loadu_pd, _mm_loadu_pd,
                _mm256_storeu_pd, _mm_storeu_pd, jbm_4xf64_acos, jbm_2xf64_acos,
                jbm_f64_acos);
}

/**
 * Function to calculate the atan function a double array.
 */
static inline void
jbm_array_f64_atan (double *xr, ///< result double array.
                    const double *xd,   ///< data double array.
                    const unsigned int n)       ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, double, _mm256_loadu_pd, _mm_loadu_pd,
                _mm256_storeu_pd, _mm_storeu_pd, jbm_4xf64_atan, jbm_2xf64_atan,
                jbm_f64_atan);
}

/**
 * Function to calculate the sinh function a double array.
 */
static inline void
jbm_array_f64_sinh (double *xr, ///< result double array.
                    const double *xd,   ///< data double array.
                    const unsigned int n)       ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, double, _mm256_loadu_pd, _mm_loadu_pd,
                _mm256_storeu_pd, _mm_storeu_pd, jbm_4xf64_sinh, jbm_2xf64_sinh,
                jbm_f64_sinh);
}

/**
 * Function to calculate the cosh function a double array.
 */
static inline void
jbm_array_f64_cosh (double *xr, ///< result double array.
                    const double *xd,   ///< data double array.
                    const unsigned int n)       ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, double, _mm256_loadu_pd, _mm_loadu_pd,
                _mm256_storeu_pd, _mm_storeu_pd, jbm_4xf64_cosh, jbm_2xf64_cosh,
                jbm_f64_cosh);
}

/**
 * Function to calculate the tanh function a double array.
 */
static inline void
jbm_array_f64_tanh (double *xr, ///< result double array.
                    const double *xd,   ///< data double array.
                    const unsigned int n)       ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, double, _mm256_loadu_pd, _mm_loadu_pd,
                _mm256_storeu_pd, _mm_storeu_pd, jbm_4xf64_tanh, jbm_2xf64_tanh,
                jbm_f64_tanh);
}

/**
 * Function to calculate the asinh function a double array.
 */
static inline void
jbm_array_f64_asinh (double *xr,        ///< result double array.
                     const double *xd,  ///< data double array.
                     const unsigned int n)      ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, double, _mm256_loadu_pd, _mm_loadu_pd,
                _mm256_storeu_pd, _mm_storeu_pd, jbm_4xf64_asinh,
                jbm_2xf64_asinh, jbm_f64_asinh);
}

/**
 * Function to calculate the acosh function a double array.
 */
static inline void
jbm_array_f64_acosh (double *xr,        ///< result double array.
                     const double *xd,  ///< data double array.
                     const unsigned int n)      ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, double, _mm256_loadu_pd, _mm_loadu_pd,
                _mm256_storeu_pd, _mm_storeu_pd, jbm_4xf64_acosh,
                jbm_2xf64_acosh, jbm_f64_acosh);
}

/**
 * Function to calculate the atanh function a double array.
 */
static inline void
jbm_array_f64_atanh (double *xr,        ///< result double array.
                     const double *xd,  ///< data double array.
                     const unsigned int n)      ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, double, _mm256_loadu_pd, _mm_loadu_pd,
                _mm256_storeu_pd, _mm_storeu_pd, jbm_4xf64_atanh,
                jbm_2xf64_atanh, jbm_f64_atanh);
}

/**
 * Function to calculate the erf function a double array.
 */
static inline void
jbm_array_f64_erf (double *xr,  ///< result double array.
                   const double *xd,    ///< data double array.
                   const unsigned int n)        ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, double, _mm256_loadu_pd, _mm_loadu_pd,
                _mm256_storeu_pd, _mm_storeu_pd, jbm_4xf64_erf, jbm_2xf64_erf,
                jbm_f64_erf);
}

/**
 * Function to calculate the erfc function a double array.
 */
static inline void
jbm_array_f64_erfc (double *xr, ///< result double array.
                    const double *xd,   ///< data double array.
                    const unsigned int n)       ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, double, _mm256_loadu_pd, _mm_loadu_pd,
                _mm256_storeu_pd, _mm_storeu_pd, jbm_4xf64_erfc, jbm_2xf64_erfc,
                jbm_f64_erfc);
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
  JBM_ARRAY_REDUCE_OP (x, n, __m256d, __m128d, double, _mm256_loadu_pd,
                       _mm_loadu_pd, _mm256_add_pd, _mm_add_pd, JBM_ADD,
                       jbm_4xf64_reduce_add, jbm_2xf64_reduce_add, 0.);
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
  JBM_ARRAY_REDUCE_OP (x, n, __m256d, __m128d, double, _mm256_loadu_pd,
                       _mm_loadu_pd, _mm256_max_pd, _mm_max_pd, fmaxf,
                       jbm_4xf64_reduce_max, jbm_2xf64_reduce_max, -INFINITY);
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
  JBM_ARRAY_REDUCE_OP (x, n, __m256d, __m128d, double,
                       _mm256_loadu_pd, _mm_loadu_pd,
                       _mm256_min_pd, _mm_min_pd, fminf,
                       jbm_4xf64_reduce_min, jbm_2xf64_reduce_min, INFINITY);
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
  JBM_ARRAY_MAXMIN (x, n, __m256d, __m128d, double,
                    _mm256_loadu_pd, _mm_loadu_pd, _mm256_max_pd,
                    _mm_max_pd, fmaxf, _mm256_min_pd, _mm_min_pd,
                    fmin, jbm_4xf64_reduce_max,
                    jbm_2xf64_reduce_max,
                    jbm_4xf64_reduce_min, jbm_2xf64_reduce_min, mx, mn);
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
  JBM_ARRAY_SET1 (xr, xd, n, double, _mm256_set1_pd, _mm_set1_pd,
                  _mm256_storeu_pd, _mm_storeu_pd);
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
  JBM_ARRAY_OP1 (xr, x1, x2, n, __m256d, __m128d, double,
                 _mm256_loadu_pd, _mm_loadu_pd,
                 _mm256_storeu_pd, _mm_storeu_pd, _mm256_set1_pd,
                 _mm_set1_pd, _mm256_add_pd, _mm_add_pd, JBM_ADD);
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
  JBM_ARRAY_OP1 (xr, x1, x2, n, __m256d, __m128d, double,
                 _mm256_loadu_pd, _mm_loadu_pd,
                 _mm256_storeu_pd, _mm_storeu_pd, _mm256_set1_pd,
                 _mm_set1_pd, _mm256_sub_pd, _mm_sub_pd, JBM_SUB);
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
  JBM_ARRAY_OP1 (xr, x1, x2, n, __m256d, __m128d, double,
                 _mm256_loadu_pd, _mm_loadu_pd,
                 _mm256_storeu_pd, _mm_storeu_pd, _mm256_set1_pd,
                 _mm_set1_pd, _mm256_mul_pd, _mm_mul_pd, JBM_MUL);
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
  JBM_ARRAY_OP1 (xr, x1, x2, n, __m256d, __m128d, double,
                 _mm256_loadu_pd, _mm_loadu_pd,
                 _mm256_storeu_pd, _mm_storeu_pd, _mm256_set1_pd,
                 _mm_set1_pd, _mm256_div_pd, _mm_div_pd, JBM_DIV);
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
  JBM_ARRAY_OP1 (xr, x1, x2, n, __m256d, __m128d, double,
                 _mm256_loadu_pd, _mm_loadu_pd,
                 _mm256_storeu_pd, _mm_storeu_pd, _mm256_set1_pd,
                 _mm_set1_pd, _mm256_max_pd, _mm_max_pd, fmax);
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
  JBM_ARRAY_OP1 (xr, x1, x2, n, __m256d, __m128d, double,
                 _mm256_loadu_pd, _mm_loadu_pd,
                 _mm256_storeu_pd, _mm_storeu_pd, _mm256_set1_pd,
                 _mm_set1_pd, _mm256_min_pd, _mm_min_pd, fmin);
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
  JBM_ARRAY_OP1 (xr, x1, x2, n, __m256d, __m128d, double,
                 _mm256_loadu_pd, _mm_loadu_pd,
                 _mm256_storeu_pd, _mm_storeu_pd, _mm256_set1_pd,
                 _mm_set1_pd, jbm_4xf64_mod, jbm_2xf64_mod, jbm_f64_mod);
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
  JBM_ARRAY_OP1 (xr, x1, x2, n, __m256d, __m128d, double,
                 _mm256_loadu_pd, _mm_loadu_pd,
                 _mm256_storeu_pd, _mm_storeu_pd, _mm256_set1_pd,
                 _mm_set1_pd, jbm_4xf64_pow, jbm_2xf64_pow, jbm_f64_pow);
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
  JBM_ARRAY_OP2 (xr, x1, x2, n, double, _mm256_loadu_pd,
                 _mm_loadu_pd, _mm256_storeu_pd, _mm_storeu_pd,
                 _mm256_add_pd, _mm_add_pd, JBM_ADD);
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
  JBM_ARRAY_OP2 (xr, x1, x2, n, double, _mm256_loadu_pd,
                 _mm_loadu_pd, _mm256_storeu_pd, _mm_storeu_pd,
                 _mm256_sub_pd, _mm_sub_pd, JBM_SUB);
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
  JBM_ARRAY_OP2 (xr, x1, x2, n, double, _mm256_loadu_pd,
                 _mm_loadu_pd, _mm256_storeu_pd, _mm_storeu_pd,
                 _mm256_mul_pd, _mm_mul_pd, JBM_MUL);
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
  JBM_ARRAY_OP2 (xr, x1, x2, n, double, _mm256_loadu_pd,
                 _mm_loadu_pd, _mm256_storeu_pd, _mm_storeu_pd,
                 _mm256_div_pd, _mm_div_pd, JBM_DIV);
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
  JBM_ARRAY_OP2 (xr, x1, x2, n, double, _mm256_loadu_pd,
                 _mm_loadu_pd, _mm256_storeu_pd, _mm_storeu_pd,
                 _mm256_max_pd, _mm_max_pd, fmax);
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
  JBM_ARRAY_OP2 (xr, x1, x2, n, double, _mm256_loadu_pd,
                 _mm_loadu_pd, _mm256_storeu_pd, _mm_storeu_pd,
                 _mm256_min_pd, _mm_min_pd, fmin);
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
  JBM_ARRAY_OP2 (xr, x1, x2, n, double, _mm256_loadu_pd,
                 _mm_loadu_pd, _mm256_storeu_pd, _mm_storeu_pd,
                 jbm_4xf64_mod, jbm_2xf64_mod, jbm_f64_mod);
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
  JBM_ARRAY_OP2 (xr, x1, x2, n, double, _mm256_loadu_pd,
                 _mm_loadu_pd, _mm256_storeu_pd, _mm_storeu_pd,
                 jbm_4xf64_pow, jbm_2xf64_pow, jbm_f64_pow);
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
  JBM_ARRAY_DOT (x1, x2, n, __m256d, __m128d, double, _mm256_loadu_pd,
                 _mm_loadu_pd, _mm256_mul_pd, _mm_mul_pd, _mm256_add_pd,
                 _mm_add_pd, _mm256_fmadd_pd, _mm_fmadd_pd,
                 jbm_4xf64_reduce_add, jbm_2xf64_reduce_add);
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
  JBM_ARRAY_OP21 (xr, x1, x2, x3, n, __m256d, __m128d, double, _mm256_loadu_pd,
                  _mm_loadu_pd, _mm256_storeu_pd, _mm_storeu_pd, _mm256_set1_pd,
                  _mm_set1_pd, _mm256_fmadd_pd, _mm_fmadd_pd, fma);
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
  JBM_ARRAY_OP21 (xr, x1, x2, x3, n, __m256d, __m128d, double, _mm256_loadu_pd,
                  _mm_loadu_pd, _mm256_storeu_pd, _mm_storeu_pd, _mm256_set1_pd,
                  _mm_set1_pd, _mm256_fnmadd_pd, _mm_fnmadd_pd, jbm_f64_fnmadd);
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
  JBM_ARRAY_OP21 (xr, x1, x2, x3, n, __m256d, __m128d, double, _mm256_loadu_pd,
                  _mm_loadu_pd, _mm256_storeu_pd, _mm_storeu_pd, _mm256_set1_pd,
                  _mm_set1_pd, _mm256_fmsub_pd, _mm_fmsub_pd, jbm_f64_fmsub);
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
  JBM_ARRAY_OP21 (xr, x1, x2, x3, n, __m256d, __m128d, double, _mm256_loadu_pd,
                  _mm_loadu_pd, _mm256_storeu_pd, _mm_storeu_pd, _mm256_set1_pd,
                  _mm_set1_pd, _mm256_fnmsub_pd, _mm_fnmsub_pd, jbm_f64_fnmsub);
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
  JBM_ARRAY_OP3 (xr, x1, x2, x3, n, double, _mm256_loadu_pd, _mm_loadu_pd,
                 _mm256_storeu_pd, _mm_storeu_pd, _mm256_fmadd_pd, _mm_fmadd_pd,
                 fma);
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
  JBM_ARRAY_OP3 (xr, x1, x2, x3, n, double, _mm256_loadu_pd, _mm_loadu_pd,
                 _mm256_storeu_pd, _mm_storeu_pd, _mm256_fnmadd_pd,
                 _mm_fnmadd_pd, jbm_f64_fnmadd);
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
  JBM_ARRAY_OP3 (xr, x1, x2, x3, n, double, _mm256_loadu_pd, _mm_loadu_pd,
                 _mm256_storeu_pd, _mm_storeu_pd, _mm256_fmsub_pd, _mm_fmsub_pd,
                 jbm_f64_fmsub);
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
  JBM_ARRAY_OP3 (xr, x1, x2, x3, n, double, _mm256_loadu_pd, _mm_loadu_pd,
                 _mm256_storeu_pd, _mm_storeu_pd, _mm256_fnmsub_pd,
                 _mm_fnmsub_pd, jbm_f64_fnmsub);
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
  __m256d x8, y8, mx8, my8, sx8, sy8, sx8b, sy8b, sx8c, sy8c, sx8d, sy8d;
  __m128d x2, y2, mx2, my2, sx2, sy2;
  double mx, my, sx, sy, dx, dy;
  unsigned int i, nn;
  mx = jbm_array_f64_sum (x, n) / (double) n;
  my = jbm_array_f64_sum (y, n) / (double) n;
  mx8 = _mm256_set1_pd (mx);
  my8 = _mm256_set1_pd (my);
  mx2 = _mm_set1_pd (mx);
  my2 = _mm_set1_pd (my);
  sx8 = sy8 = sx8b = sy8b = sx8c = sy8c = sx8d = sy8d = _mm256_setzero_pd ();
  i = 0;
  nn = n >> 4;
  if (nn)
    {
      for (; nn > 0; --nn, i += 4)
        {
          x8 = _mm256_sub_pd (_mm256_loadu_pd (x + i), mx8);
          y8 = _mm256_sub_pd (_mm256_loadu_pd (y + i), my8);
          sx8 = _mm256_fmadd_pd (x8, x8, sx8);
          sy8 = _mm256_fmadd_pd (x8, y8, sy8);
          i += 4;
          x8 = _mm256_sub_pd (_mm256_loadu_pd (x + i), mx8);
          y8 = _mm256_sub_pd (_mm256_loadu_pd (y + i), my8);
          sx8b = _mm256_fmadd_pd (x8, x8, sx8b);
          sy8b = _mm256_fmadd_pd (x8, y8, sy8b);
          i += 4;
          x8 = _mm256_sub_pd (_mm256_loadu_pd (x + i), mx8);
          y8 = _mm256_sub_pd (_mm256_loadu_pd (y + i), my8);
          sx8c = _mm256_fmadd_pd (x8, x8, sx8c);
          sy8c = _mm256_fmadd_pd (x8, y8, sy8c);
          i += 4;
          x8 = _mm256_sub_pd (_mm256_loadu_pd (x + i), mx8);
          y8 = _mm256_sub_pd (_mm256_loadu_pd (y + i), my8);
          sx8d = _mm256_fmadd_pd (x8, x8, sx8d);
          sy8d = _mm256_fmadd_pd (x8, y8, sy8d);
        }
      sx8 = _mm256_add_pd (sx8, sx8b);
      sy8 = _mm256_add_pd (sy8, sy8b);
      sx8c = _mm256_add_pd (sx8c, sx8d);
      sy8c = _mm256_add_pd (sy8c, sy8d);
      sx8 = _mm256_add_pd (sx8, sx8c);
      sy8 = _mm256_add_pd (sy8, sy8c);
    }
  nn = (n - i) >> 3;
  if (nn)
    {
      x8 = _mm256_sub_pd (_mm256_loadu_pd (x + i), mx8);
      y8 = _mm256_sub_pd (_mm256_loadu_pd (y + i), my8);
      sx8 = _mm256_fmadd_pd (x8, x8, sx8);
      sy8 = _mm256_fmadd_pd (x8, y8, sy8);
      i += 4;
      x8 = _mm256_sub_pd (_mm256_loadu_pd (x + i), mx8);
      y8 = _mm256_sub_pd (_mm256_loadu_pd (y + i), my8);
      sx8 = _mm256_fmadd_pd (x8, x8, sx8);
      sy8 = _mm256_fmadd_pd (x8, y8, sy8);
      i += 4;
    }
  nn = (n - i) >> 2;
  if (nn)
    {
      x8 = _mm256_sub_pd (_mm256_loadu_pd (x + i), mx8);
      y8 = _mm256_sub_pd (_mm256_loadu_pd (y + i), my8);
      sx8 = _mm256_fmadd_pd (x8, x8, sx8);
      sy8 = _mm256_fmadd_pd (x8, y8, sy8);
      i += 4;
    }
  sx2 = _mm_add_pd (_mm256_castpd256_pd128 (sx8),
                    _mm256_extractf128_pd (sx8, 1));
  sy2 = _mm_add_pd (_mm256_castpd256_pd128 (sy8),
                    _mm256_extractf128_pd (sy8, 1));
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
