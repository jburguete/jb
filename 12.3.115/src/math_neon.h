/* JB - A library with useful mathematical, XML, JSON, GTK and OpenGL functions.
 *
 * Copyright 2005-2027, Javier Burguete Tolosa.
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
 * \file math_neon.h
 * \brief Header file with useful mathematical functions for ARM NEON.
 * \author Javier Burguete Tolosa.
 * \copyright Copyright 2005-2027, Javier Burguete Tolosa.
 */
#ifndef JB_MATH_NEON__H
#define JB_MATH_NEON__H 1

#include "math_f32.h"
#include "math_f64.h"

#if !HAVE_VMVNQ_U64
#define vmvnq_u64(x) (veorq_u64 (x, vdupq_n_u64 (~0ull)))
#endif

/**
 * union to work with bits in 4 packed float numbers.
 */
typedef union
{
  float32x4_t x;                ///< floating point.
  uint32x4_t i;                 ///< bits.
} JBM4xF32;

/**
 * union to work with bits in 2 packed double numbers.
 */
typedef union
{
  float64x2_t x;                ///< floating point.
  uint64x2_t i;                 ///< bits.
} JBM2xF64;

// float constants

#define JBM_4xF32_BIAS vdupq_n_u32 (JBM_F32_BIAS)
///< bias for floats.
#define JBM_4xF32_BITS_1 vdupq_n_u32 (JBM_F32_BITS_1)
///< 1 bits for floats.
#define JBM_4xF32_BITS_EXPONENT vdupq_n_u32 (JBM_F32_BITS_EXPONENT)
///< exponent bits for floats.
#define JBM_4xF32_BITS_MANTISSA vdupq_n_u32 (JBM_F32_BITS_MANTISSA)
///< mantissa bits for floats.
#define JBM_4xF32_BITS_SIGN vdupq_n_u32 (JBM_F32_BITS_SIGN)
///< sign bits for floats.
#define JBM_4xF32_CBRT2 vdupq_n_f32 (JBM_F32_CBRT2)
///< cbrt(2) for floats.
#define JBM_4xF32_CBRT4 vdupq_n_f32 (JBM_F32_CBRT4)
///< cbrt(4) for floats.

// double constants

#define JBM_2xF64_BIAS vdupq_n_u64 (JBM_F64_BIAS)
///< bias for doubles.
#define JBM_2xF64_BITS_1 vdupq_n_u64 (JBM_F64_BITS_1)
///< 1 bits for doubles.
#define JBM_2xF64_BITS_EXPONENT vdupq_n_u64 (JBM_F64_BITS_EXPONENT)
///< exponent bits for doubles.
#define JBM_2xF64_BITS_MANTISSA vdupq_n_u64 (JBM_F64_BITS_MANTISSA)
///< mantissa bits for doubles.
#define JBM_2xF64_BITS_SIGN vdupq_n_u64 (JBM_F64_BITS_SIGN)
///< sign bits for floats.
#define JBM_2xF64_CBRT2 vdupq_n_f64 (JBM_F64_CBRT2)
///< cbrt(2) for doubles.
#define JBM_2xF64_CBRT4 vdupq_n_f64 (JBM_F64_CBRT4)
///< cbrt(4) for doubles.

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
      store128 (xr + i, op128 (load128 (x3 + i), x128, load128 (x1 + i))); \
      i += 16 / sizeof (type); \
      store128 (xr + i, op128 (load128 (x3 + i), x128, load128 (x1 + i))); \
      i += 16 / sizeof (type); \
      store128 (xr + i, op128 (load128 (x3 + i), x128, load128 (x1 + i))); \
      i += 16 / sizeof (type); \
      store128 (xr + i, op128 (load128 (x3 + i), x128, load128 (x1 + i))); \
      i += 16 / sizeof (type); \
    } \
  if ((n - i) >> (1 + 8 / sizeof (type))) \
    { \
      store128 (xr + i, op128 (load128 (x3 + i), x128, load128 (x1 + i))); \
      i += 16 / sizeof (type); \
      store128 (xr + i, op128 (load128 (x3 + i), x128, load128 (x1 + i))); \
      i += 16 / sizeof (type); \
    } \
  if ((n - i) >> (8 / sizeof (type))) \
    { \
      store128 (xr + i, op128 (load128 (x3 + i), x128, load128 (x1 + i))); \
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
      if (--j) \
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
      if (--j) \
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
      if (--j) \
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

// Debug functions
/** @cond INTERNAL */

static inline void
print_bit32x4_t (FILE *file, const char *label, uint32x4_t x)
{
  unsigned int y[4] JB_ALIGNED;
  unsigned int i;
  vst1q_u32 (y, x);
  for (i = 0; i < 4; ++i)
    fprintf (file, "%s[%u]=%08x\n", label, i, y[i]);
}

static inline void
print_bit64x2_t (FILE *file, const char *label, uint64x2_t x)
{
  uint64_t y[2] JB_ALIGNED;
  unsigned int i;
  vst1q_u64 (y, x);
  for (i = 0; i < 2; ++i)
    fprintf (file, "%s[%u]=%016" PRIx64 "\n", label, i, y[i]);
}

static inline void
print_uint32x4_t (FILE *file, const char *label, uint32x4_t x)
{
  unsigned int y[4] JB_ALIGNED;
  unsigned int i;
  vst1q_u32 (y, x);
  for (i = 0; i < 4; ++i)
    fprintf (file, "%s[%u]=%u\n", label, i, y[i]);
}

static inline void
print_uint64x2_t (FILE *file, const char *label, uint64x2_t x)
{
  uint64_t y[2] JB_ALIGNED;
  unsigned int i;
  vst1q_u64 (y, x);
  for (i = 0; i < 2; ++i)
    fprintf (file, "%s[%u]=%" PRIu64 "\n", label, i, y[i]);
}

static inline void
print_int32x4_t (FILE *file, const char *label, int32x4_t x)
{
  int y[4] JB_ALIGNED;
  unsigned int i;
  vst1q_s32 (y, x);
  for (i = 0; i < 4; ++i)
    fprintf (file, "%s[%u]=%d\n", label, i, y[i]);
}

static inline void
print_int64x2_t (FILE *file, const char *label, int64x2_t x)
{
  int64_t y[2] JB_ALIGNED;
  unsigned int i;
  vst1q_s64 (y, x);
  for (i = 0; i < 2; ++i)
    fprintf (file, "%s[%u]=%" PRId64 "\n", label, i, y[i]);
}

static inline void
print_float32x4_t (FILE *file, const char *label, float32x4_t x)
{
  float y[4] JB_ALIGNED;
  unsigned int i;
  vst1q_f32 (y, x);
  for (i = 0; i < 4; ++i)
    fprintf (file, "%s[%u]=%.8g\n", label, i, y[i]);
}

static inline void
print_float64x2_t (FILE *file, const char *label, float64x2_t x)
{
  double y[2] JB_ALIGNED;
  unsigned int i;
  vst1q_f64 (y, x);
  for (i = 0; i < 2; ++i)
    fprintf (file, "%s[%u]=%.17lg\n", label, i, y[i]);
}

/** @endcond */

#define jbm_4xf32_reduce_add vaddvq_f32
#define jbm_4xf32_reduce_max vmaxvq_f32
#define jbm_4xf32_reduce_min vminvq_f32

/**
 * Function to calculate the maximum and minimum reduction value of a
 * float32x4_t vector.
 */
static inline void
jbm_4xf32_reduce_maxmin (const float32x4_t x,   ///< float32x4_t vector.
                         float *max,
                         ///< pointer to the maximum value (float).
                         float *min)
                         ///< pointer to the minimum value (float).
{
  *max = vmaxvq_f32 (x);
  *min = vminvq_f32 (x);
}

/**
 * Function to calculate the additive inverse value of a float32x4_t vector.
 *
 * \return opposite value vector (float32x4_t).
 */
static inline float32x4_t
jbm_4xf32_opposite (const float32x4_t x)        ///< float32x4_t vector.
{
  return vnegq_f32 (x);
}

/**
 * Function to calculate the multiplicative inverse value of a float32x4_t
 * vector.
 *
 * \return reciprocal value vector (float32x4_t).
 */
static inline float32x4_t
jbm_4xf32_reciprocal (const float32x4_t x)      ///< float32x4_t vector.
{
  return vdivq_f32 (vdupq_n_f32 (1.f), x);
}

/**
 * Function to calculate the double of a float32x4_t vector.
 *
 * \return float32x4_t double.
 */
static inline float32x4_t
jbm_4xf32_dbl (const float32x4_t x)     ///< float64x2_t vector.
{
  return vaddq_f32 (x, x);
}

/**
 * Function to calculate the square of the components of a float32x4_t vector.
 *
 * \return float32x4_t vector square.
 */
static inline float32x4_t
jbm_4xf32_sqr (const float32x4_t x)     ///< float32x4_t vector.
{
  return vmulq_f32 (x, x);
}

/**
 * Function to calculate the sign of a float32x4_t vector.
 *
 * \return sign vector (float32x4_t).
 */
static inline float32x4_t
jbm_4xf32_sign (const float32x4_t x)    ///< float32x4_t vector.
{
  JBM4xF32 y;
  y.x = x;
  y.i = vandq_u32 (y.i, JBM_4xF32_BITS_SIGN);
  y.i = vorrq_u32 (y.i, JBM_4xF32_BITS_1);
  return y.x;
}

/**
 * Function to calculate the absolute value of a float32x4_t vector.
 *
 * \return absolute value vector (float32x4_t).
 */
static inline float32x4_t
jbm_4xf32_abs (const float32x4_t x)     ///< float32x4_t vector.
{
  return vabsq_f32 (x);
}

/**
 * Function to copy the sign of a float32x4_t vector to another float32x4_t
 * vector.
 *
 * \return float32x4_t vector with magnitud of 1st vector and sign of 2nd
 * vector.
 */
static inline float32x4_t
jbm_4xf32_copysign (const float32x4_t x,
                    ///< float32x4_t vector to preserve magnitude.
                    const float32x4_t y)
                    ///< float32x4_t vector to preserve sign.
{
  JBM4xF32 mx, my;
  my.x = y;
  my.i = vandq_u32 (my.i, JBM_4xF32_BITS_SIGN);
  mx.x = jbm_4xf32_abs (x);
  mx.i = vorrq_u32 (mx.i, my.i);
  return mx.x;
}

/**
 * Function to do the fmsub function (float32x4_t).
 *
 * \return \f$-x+(y*z)\f$ (float32x4_t).
 */
static inline float32x4_t
jbm_4xf32_fmsub (float32x4_t x, ///< substrahend (float32x4_t).
                 float32x4_t y, ///< 1st multiplier (float32x4_t).
                 float32x4_t z) ///< 2nd multiplier (float32x4_t).
{
  return vfmaq_f32 (jbm_4xf32_opposite (x), y, z);
}

/**
 * Function to do the fnmsub function (float32x4_t).
 *
 * \return \f$-x-(y*z)\f$ (float32x4_t).
 */
static inline float32x4_t
jbm_4xf32_fnmsub (float32x4_t x,        ///< substrahend (float32x4_t).
                  float32x4_t y,        ///< 1st multiplier (float32x4_t).
                  float32x4_t z)        ///< 2nd multiplier (float32x4_t).
{
  return vfmsq_f32 (jbm_4xf32_opposite (x), y, z);
}

/**
 * Function to calculate the hypot function (float32x4_t).
 *
 * \return function value vector (float32x4_t).
 */
static inline float32x4_t
jbm_4xf32_hypot (const float32x4_t x,   ///< 1st float32x4_t vector.
                 const float32x4_t y)   ///< 2nd float32x4_t vector.
{
  const float32x4_t vinf = vdupq_n_f32 (INFINITY);
  const float32x4_t ax = jbm_4xf32_abs (x);
  const float32x4_t ay = jbm_4xf32_abs (y);
  const float32x4_t vnan = vaddq_f32 (ax, ay);
  const float32x4_t a = vmaxq_f32 (ax, ay);
  const float32x4_t b = vminq_f32 (ax, ay);
  const float32x4_t t
    = vreinterpretq_f32_u32 (vbicq_u32 (vreinterpretq_u32_f32 (vdivq_f32 (b,
                                                                          a)),
                                        vceqq_f32 (a, vdupq_n_f32 (0.f))));
  return
    vbslq_f32
    (vorrq_u32 (vceqq_f32 (ax, vinf), vceqq_f32 (ay, vinf)), vinf,
     vbslq_f32 (vceqq_f32 (ay, ay),
                vbslq_f32 (vceqq_f32 (ax, ax),
                           vmulq_f32 (a,
                                      vsqrtq_f32 (vfmaq_f32 (vdupq_n_f32 (1.f),
                                                             t, t))), vnan),
                vnan));
}

/**
 * Function to calculate the rest of a division (float32x4_t).
 *
 * \return rest value vector (in [0,|divisor|) interval).
 */
static inline float32x4_t
jbm_4xf32_mod (const float32x4_t x,     ///< dividend (float32x4_t).
               const float32x4_t d)     ///< divisor (float32x4_t).
{
  const float32x4_t r = vrndmq_f32 (vdivq_f32 (x, d));
  float32x4_t rem = vfmsq_f32 (x, d, r);
  rem = vaddq_f32
    (rem,
     vreinterpretq_f32_u32 (vandq_u32 (vreinterpretq_u32_f32 (d),
                                       vcltq_f32 (rem, vdupq_n_f32 (0.f)))));
  rem = vreinterpretq_f32_u32 (vbicq_u32 (vreinterpretq_u32_f32 (rem),
                                          vceqq_f32 (rem, d)));
  return vbslq_f32 (vcgtq_f32 (jbm_4xf32_abs (r), vdupq_n_f32 (0x1p23f)),
                    vmulq_n_f32 (d, 0.5f), rem);
}

/**
 * Function to implement the standard frexp function (float32x4_t).
 *
 * \return normalized fraction value in [1/2,1) (float32x4_t).
 */
static inline float32x4_t
jbm_4xf32_frexp (const float32x4_t x,   ///< float32x4_t vector.
                 int32x4_t *e)  ///< pointer to the extracted exponents vector.
{
  const uint32x4_t zi = vdupq_n_u32 (0u);
  const uint32x4_t vbias = vdupq_n_u32 (JBM_F32_BIAS << 23u);
  JBM4xF32 y, z;
  uint32x4_t exp, is_sub, is_finite;
  // y=abs(x)
  y.x = jbm_4xf32_abs (x);
  // mask
  is_finite = vcltq_u32 (vsubq_u32 (y.i, vdupq_n_u32 (1u)),
                         vdupq_n_u32 (JBM_F32_BITS_EXPONENT - 1u));
  // extract exponent
  exp = vshrq_n_u32 (y.i, 23);
  // subnormals
  is_sub = vandq_u32 (is_finite, vceqq_u32 (exp, zi));
  y.x = vbslq_f32 (is_sub, vmulq_n_f32 (y.x, 0x1p23f), y.x);
  exp = vbslq_u32 (is_sub, vsubq_u32 (vshrq_n_u32 (y.i, 23), vdupq_n_u32 (23u)),
                   exp);
  // exponent
  *e = vreinterpretq_s32_u32 (vandq_u32 (is_finite,
                                         vsubq_u32 (exp, JBM_4xF32_BIAS)));
  // build mantissa in [0.5,1)
  z.x = x;
  y.i = vbslq_u32 (JBM_4xF32_BITS_MANTISSA, y.i, vbias);
  y.i = vbslq_u32 (JBM_4xF32_BITS_SIGN, z.i, y.i);
  return vbslq_f32 (is_finite, y.x, x);
}

/**
 * Function to implement the standard ldexp function (float32x4_t).
 *
 * \return function value (float32x4_t).
 */
static inline float32x4_t
jbm_4xf32_ldexp (const float32x4_t x,   ///< float32x4_t vector.
                 int32x4_t e)   ///< exponent vector (int32x4_t).
{
  const int32x4_t bias = vdupq_n_s32 (127);
  const int32x4_t e1 = vshrq_n_s32 (e, 1);
  const int32x4_t e2 = vsubq_s32 (e, e1);
  const float32x4_t s1
    = vreinterpretq_f32_s32 (vshlq_n_s32 (vaddq_s32 (e1, bias), 23));
  const float32x4_t s2
    = vreinterpretq_f32_s32 (vshlq_n_s32 (vaddq_s32 (e2, bias), 23));
  return vmulq_f32 (vmulq_f32 (x, s1), s2);
}

/**
 * Function to calculate a 1st order polynomial (float32x4_t).
 *
 * \return float32x4_t vector of polynomial values.
 */
static inline float32x4_t
jbm_4xf32_polynomial_1 (const float32x4_t x,    ///< float32x4_t vector.
                        const float *p) ///< array of coefficients.
{
  return vmlaq_f32 (vdupq_n_f32 (p[0]), x, vdupq_n_f32 (p[1]));
}

/**
 * Function to calculate a 2nd order polynomial (float32x4_t).
 *
 * \return float32x4_t vector of polynomial values.
 */
static inline float32x4_t
jbm_4xf32_polynomial_2 (const float32x4_t x,    ///< float32x4_t vector.
                        const float *p) ///< array of coefficients.
{
  return vmlaq_f32 (vdupq_n_f32 (p[0]), x, jbm_4xf32_polynomial_1 (x, p + 1));
}

/**
 * Function to calculate a 3rd order polynomial (float32x4_t).
 *
 * \return float32x4_t vector of polynomial values.
 */
static inline float32x4_t
jbm_4xf32_polynomial_3 (const float32x4_t x,    ///< float32x4_t vector.
                        const float *p) ///< array of coefficients.
{
  return vmlaq_f32 (vdupq_n_f32 (p[0]), x, jbm_4xf32_polynomial_2 (x, p + 1));
}

/**
 * Function to calculate a 4th order polynomial (float32x4_t).
 *
 * \return float32x4_t vector of polynomial values.
 */
static inline float32x4_t
jbm_4xf32_polynomial_4 (const float32x4_t x,    ///< float32x4_t vector.
                        const float *p) ///< array of coefficients.
{
  return vmlaq_f32 (vdupq_n_f32 (p[0]), x, jbm_4xf32_polynomial_3 (x, p + 1));
}

/**
 * Function to calculate a 5th order polynomial (float32x4_t).
 *
 * \return float32x4_t vector of polynomial values.
 */
static inline float32x4_t
jbm_4xf32_polynomial_5 (const float32x4_t x,    ///< float32x4_t vector.
                        const float *p) ///< array of coefficients.
{
  return vmlaq_f32 (vdupq_n_f32 (p[0]), x, jbm_4xf32_polynomial_4 (x, p + 1));
}

/**
 * Function to calculate a 6th order polynomial (float32x4_t).
 *
 * \return float32x4_t vector of polynomial values.
 */
static inline float32x4_t
jbm_4xf32_polynomial_6 (const float32x4_t x,    ///< float32x4_t vector.
                        const float *p) ///< array of coefficients.
{
  return vmlaq_f32 (vdupq_n_f32 (p[0]), x, jbm_4xf32_polynomial_5 (x, p + 1));
}

/**
 * Function to calculate a 7th order polynomial (float32x4_t).
 *
 * \return float32x4_t vector of polynomial values.
 */
static inline float32x4_t
jbm_4xf32_polynomial_7 (const float32x4_t x,    ///< float32x4_t vector.
                        const float *p) ///< array of coefficients.
{
  return vmlaq_f32 (vdupq_n_f32 (p[0]), x, jbm_4xf32_polynomial_6 (x, p + 1));
}

/**
 * Function to calculate a 8th order polynomial (float32x4_t).
 *
 * \return float32x4_t vector of polynomial values.
 */
static inline float32x4_t
jbm_4xf32_polynomial_8 (const float32x4_t x,    ///< float32x4_t vector.
                        const float *p) ///< array of coefficients.
{
  return vmlaq_f32 (vdupq_n_f32 (p[0]), x, jbm_4xf32_polynomial_7 (x, p + 1));
}

/**
 * Function to calculate a 9th order polynomial (float32x4_t).
 *
 * \return float32x4_t vector of polynomial values.
 */
static inline float32x4_t
jbm_4xf32_polynomial_9 (const float32x4_t x,    ///< float32x4_t vector.
                        const float *p) ///< array of coefficients.
{
  return vmlaq_f32 (vdupq_n_f32 (p[0]), x, jbm_4xf32_polynomial_8 (x, p + 1));
}

/**
 * Function to calculate a 10th order polynomial (float32x4_t).
 *
 * \return float32x4_t vector of polynomial values.
 */
static inline float32x4_t
jbm_4xf32_polynomial_10 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vmlaq_f32 (vdupq_n_f32 (p[0]), x, jbm_4xf32_polynomial_9 (x, p + 1));
}

/**
 * Function to calculate a 11th order polynomial (float32x4_t).
 *
 * \return float32x4_t vector of polynomial values.
 */
static inline float32x4_t
jbm_4xf32_polynomial_11 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vmlaq_f32 (vdupq_n_f32 (p[0]), x, jbm_4xf32_polynomial_10 (x, p + 1));
}

/**
 * Function to calculate a 12th order polynomial (float32x4_t).
 *
 * \return float32x4_t vector of polynomial values.
 */
static inline float32x4_t
jbm_4xf32_polynomial_12 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vmlaq_f32 (vdupq_n_f32 (p[0]), x, jbm_4xf32_polynomial_11 (x, p + 1));
}

/**
 * Function to calculate a 13th order polynomial (float32x4_t).
 *
 * \return float32x4_t vector of polynomial values.
 */
static inline float32x4_t
jbm_4xf32_polynomial_13 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vmlaq_f32 (vdupq_n_f32 (p[0]), x, jbm_4xf32_polynomial_12 (x, p + 1));
}

/**
 * Function to calculate a 14th order polynomial (float32x4_t).
 *
 * \return float32x4_t vector of polynomial values.
 */
static inline float32x4_t
jbm_4xf32_polynomial_14 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vmlaq_f32 (vdupq_n_f32 (p[0]), x, jbm_4xf32_polynomial_13 (x, p + 1));
}

/**
 * Function to calculate a 15th order polynomial (float32x4_t).
 *
 * \return float32x4_t vector of polynomial values.
 */
static inline float32x4_t
jbm_4xf32_polynomial_15 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vmlaq_f32 (vdupq_n_f32 (p[0]), x, jbm_4xf32_polynomial_14 (x, p + 1));
}

/**
 * Function to calculate a 16th order polynomial (float32x4_t).
 *
 * \return float32x4_t vector of polynomial values.
 */
static inline float32x4_t
jbm_4xf32_polynomial_16 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vmlaq_f32 (vdupq_n_f32 (p[0]), x, jbm_4xf32_polynomial_15 (x, p + 1));
}

/**
 * Function to calculate a 17th order polynomial (float32x4_t).
 *
 * \return float32x4_t vector of polynomial values.
 */
static inline float32x4_t
jbm_4xf32_polynomial_17 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vmlaq_f32 (vdupq_n_f32 (p[0]), x, jbm_4xf32_polynomial_16 (x, p + 1));
}

/**
 * Function to calculate a 18th order polynomial (float32x4_t).
 *
 * \return float32x4_t vector of polynomial values.
 */
static inline float32x4_t
jbm_4xf32_polynomial_18 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vmlaq_f32 (vdupq_n_f32 (p[0]), x, jbm_4xf32_polynomial_17 (x, p + 1));
}

/**
 * Function to calculate a 19th order polynomial (float32x4_t).
 *
 * \return float32x4_t vector of polynomial values.
 */
static inline float32x4_t
jbm_4xf32_polynomial_19 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vmlaq_f32 (vdupq_n_f32 (p[0]), x, jbm_4xf32_polynomial_18 (x, p + 1));
}

/**
 * Function to calculate a 20th order polynomial (float32x4_t).
 *
 * \return float32x4_t vector of polynomial values.
 */
static inline float32x4_t
jbm_4xf32_polynomial_20 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vmlaq_f32 (vdupq_n_f32 (p[0]), x, jbm_4xf32_polynomial_19 (x, p + 1));
}

/**
 * Function to calculate a 21th order polynomial (float32x4_t).
 *
 * \return float32x4_t vector of polynomial values.
 */
static inline float32x4_t
jbm_4xf32_polynomial_21 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vmlaq_f32 (vdupq_n_f32 (p[0]), x, jbm_4xf32_polynomial_20 (x, p + 1));
}

/**
 * Function to calculate a 22th order polynomial (float32x4_t).
 *
 * \return float32x4_t vector of polynomial values.
 */
static inline float32x4_t
jbm_4xf32_polynomial_22 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vmlaq_f32 (vdupq_n_f32 (p[0]), x, jbm_4xf32_polynomial_21 (x, p + 1));
}

/**
 * Function to calculate a 23th order polynomial (float32x4_t).
 *
 * \return float32x4_t vector of polynomial values.
 */
static inline float32x4_t
jbm_4xf32_polynomial_23 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vmlaq_f32 (vdupq_n_f32 (p[0]), x, jbm_4xf32_polynomial_22 (x, p + 1));
}

/**
 * Function to calculate a 24th order polynomial (float32x4_t).
 *
 * \return float32x4_t vector of polynomial values.
 */
static inline float32x4_t
jbm_4xf32_polynomial_24 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vmlaq_f32 (vdupq_n_f32 (p[0]), x, jbm_4xf32_polynomial_23 (x, p + 1));
}

/**
 * Function to calculate a 25th order polynomial (float32x4_t).
 *
 * \return float32x4_t vector of polynomial values.
 */
static inline float32x4_t
jbm_4xf32_polynomial_25 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vmlaq_f32 (vdupq_n_f32 (p[0]), x, jbm_4xf32_polynomial_24 (x, p + 1));
}

/**
 * Function to calculate a 26th order polynomial (float32x4_t).
 *
 * \return float32x4_t vector of polynomial values.
 */
static inline float32x4_t
jbm_4xf32_polynomial_26 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vmlaq_f32 (vdupq_n_f32 (p[0]), x, jbm_4xf32_polynomial_25 (x, p + 1));
}

/**
 * Function to calculate a 27th order polynomial (float32x4_t).
 *
 * \return float32x4_t vector of polynomial values.
 */
static inline float32x4_t
jbm_4xf32_polynomial_27 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vmlaq_f32 (vdupq_n_f32 (p[0]), x, jbm_4xf32_polynomial_26 (x, p + 1));
}

/**
 * Function to calculate a 28th order polynomial (float32x4_t).
 *
 * \return float32x4_t vector of polynomial values.
 */
static inline float32x4_t
jbm_4xf32_polynomial_28 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vmlaq_f32 (vdupq_n_f32 (p[0]), x, jbm_4xf32_polynomial_27 (x, p + 1));
}

/**
 * Function to calculate a 29th order polynomial (float32x4_t).
 *
 * \return float32x4_t vector of polynomial values.
 */
static inline float32x4_t
jbm_4xf32_polynomial_29 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vmlaq_f32 (vdupq_n_f32 (p[0]), x, jbm_4xf32_polynomial_28 (x, p + 1));
}

/**
 * Function to calculate a 0th+1st order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_1_0 (const float32x4_t x,    ///< float32x4_t vector.
                        const float *p) ///< array of coefficients.
{
  return vdivq_f32 (vdupq_n_f32 (p[0]),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x, vdupq_n_f32 (p[1])));
}

/**
 * Function to calculate a 0th+2nd order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_2_0 (const float32x4_t x,    ///< float32x4_t vector.
                        const float *p) ///< array of coefficients.
{
  return vdivq_f32 (vdupq_n_f32 (p[0]),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_1 (x, p + 1)));
}

/**
 * Function to calculate a 1st+1st order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_2_1 (const float32x4_t x,    ///< float32x4_t vector.
                        const float *p) ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_1 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x, vdupq_n_f32 (p[2])));
}

/**
 * Function to calculate a 0th+3rd order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_3_0 (const float32x4_t x,    ///< float32x4_t vector.
                        const float *p) ///< array of coefficients.
{
  return vdivq_f32 (vdupq_n_f32 (p[0]),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_2 (x, p + 1)));
}

/**
 * Function to calculate a 2nd+1st order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_3_1 (const float32x4_t x,    ///< float32x4_t vector.
                        const float *p) ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_1 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_1 (x, p + 2)));
}

/**
 * Function to calculate a 1st+2nd order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_3_2 (const float32x4_t x,    ///< float32x4_t vector.
                        const float *p) ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_2 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x, vdupq_n_f32 (p[3])));
}

/**
 * Function to calculate a 0th+4th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_4_0 (const float32x4_t x,    ///< float32x4_t vector.
                        const float *p) ///< array of coefficients.
{
  return vdivq_f32 (vdupq_n_f32 (p[0]),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_3 (x, p + 1)));
}

/**
 * Function to calculate a 1st+3rd order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_4_1 (const float32x4_t x,    ///< float32x4_t vector.
                        const float *p) ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_1 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_2 (x, p + 2)));
}

/**
 * Function to calculate a 2nd+2nd order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_4_2 (const float32x4_t x,    ///< float32x4_t vector.
                        const float *p) ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_2 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_1 (x, p + 3)));
}

/**
 * Function to calculate a 1st+3rd order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_4_3 (const float32x4_t x,    ///< float32x4_t vector.
                        const float *p) ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_3 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x, vdupq_n_f32 (p[4])));
}

/**
 * Function to calculate a 0th+5th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_5_0 (const float32x4_t x,    ///< float32x4_t vector.
                        const float *p) ///< array of coefficients.
{
  return vdivq_f32 (vdupq_n_f32 (p[0]),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_4 (x, p + 1)));
}

/**
 * Function to calculate a 1st+4th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_5_1 (const float32x4_t x,    ///< float32x4_t vector.
                        const float *p) ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_1 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_3 (x, p + 2)));
}

/**
 * Function to calculate a 2nd+3rd order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_5_2 (const float32x4_t x,    ///< float32x4_t vector.
                        const float *p) ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_2 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_2 (x, p + 3)));
}

/**
 * Function to calculate a 3rd+2nd order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_5_3 (const float32x4_t x,    ///< float32x4_t vector.
                        const float *p) ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_3 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_1 (x, p + 4)));
}

/**
 * Function to calculate a 1st+4th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_5_4 (const float32x4_t x,    ///< float32x4_t vector.
                        const float *p) ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_4 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x, vdupq_n_f32 (p[5])));
}

/**
 * Function to calculate a 0th+6th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_6_0 (const float32x4_t x,    ///< float32x4_t vector.
                        const float *p) ///< array of coefficients.
{
  return vdivq_f32 (vdupq_n_f32 (p[0]),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_5 (x, p + 1)));
}

/**
 * Function to calculate a 1st+5th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_6_1 (const float32x4_t x,    ///< float32x4_t vector.
                        const float *p) ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_1 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_4 (x, p + 2)));
}

/**
 * Function to calculate a 2nd+4th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_6_2 (const float32x4_t x,    ///< float32x4_t vector.
                        const float *p) ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_2 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_3 (x, p + 3)));
}

/**
 * Function to calculate a 3rd+3rd order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_6_3 (const float32x4_t x,    ///< float32x4_t vector.
                        const float *p) ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_3 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_2 (x, p + 4)));
}

/**
 * Function to calculate a 4th+2nd order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_6_4 (const float32x4_t x,    ///< float32x4_t vector.
                        const float *p) ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_4 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_1 (x, p + 5)));
}

/**
 * Function to calculate a 1st+5th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_6_5 (const float32x4_t x,    ///< float32x4_t vector.
                        const float *p) ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_5 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x, vdupq_n_f32 (p[6])));
}

/**
 * Function to calculate a 0th+7th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_7_0 (const float32x4_t x,    ///< float32x4_t vector.
                        const float *p) ///< array of coefficients.
{
  return vdivq_f32 (vdupq_n_f32 (p[0]),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_6 (x, p + 1)));
}

/**
 * Function to calculate a 1st+6th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_7_1 (const float32x4_t x,    ///< float32x4_t vector.
                        const float *p) ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_1 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_5 (x, p + 2)));
}

/**
 * Function to calculate a 2nd+5th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_7_2 (const float32x4_t x,    ///< float32x4_t vector.
                        const float *p) ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_2 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_4 (x, p + 3)));
}

/**
 * Function to calculate a 3rd+4th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_7_3 (const float32x4_t x,    ///< float32x4_t vector.
                        const float *p) ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_3 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_3 (x, p + 4)));
}

/**
 * Function to calculate a 4th+3rd order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_7_4 (const float32x4_t x,    ///< float32x4_t vector.
                        const float *p) ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_4 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_2 (x, p + 5)));
}

/**
 * Function to calculate a 5th+2nd order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_7_5 (const float32x4_t x,    ///< float32x4_t vector.
                        const float *p) ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_5 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_1 (x, p + 6)));
}

/**
 * Function to calculate a 1st+6th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_7_6 (const float32x4_t x,    ///< float32x4_t vector.
                        const float *p) ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_6 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x, vdupq_n_f32 (p[7])));
}

/**
 * Function to calculate a 0th+8th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_8_0 (const float32x4_t x,    ///< float32x4_t vector.
                        const float *p) ///< array of coefficients.
{
  return vdivq_f32 (vdupq_n_f32 (p[0]),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_7 (x, p + 1)));
}

/**
 * Function to calculate a 1st+7th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_8_1 (const float32x4_t x,    ///< float32x4_t vector.
                        const float *p) ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_1 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_6 (x, p + 2)));
}

/**
 * Function to calculate a 2nd+6th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_8_2 (const float32x4_t x,    ///< float32x4_t vector.
                        const float *p) ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_2 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_5 (x, p + 3)));
}

/**
 * Function to calculate a 3rd+5th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_8_3 (const float32x4_t x,    ///< float32x4_t vector.
                        const float *p) ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_3 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_4 (x, p + 4)));
}

/**
 * Function to calculate a 4th+4th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_8_4 (const float32x4_t x,    ///< float32x4_t vector.
                        const float *p) ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_4 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_3 (x, p + 5)));
}

/**
 * Function to calculate a 5th+3rd order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_8_5 (const float32x4_t x,    ///< float32x4_t vector.
                        const float *p) ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_5 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_2 (x, p + 6)));
}

/**
 * Function to calculate a 6th+2nd order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_8_6 (const float32x4_t x,    ///< float32x4_t vector.
                        const float *p) ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_6 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_1 (x, p + 7)));
}

/**
 * Function to calculate a 1st+7th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_8_7 (const float32x4_t x,    ///< float32x4_t vector.
                        const float *p) ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_7 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x, vdupq_n_f32 (p[8])));
}

/**
 * Function to calculate a 0th+9th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_9_0 (const float32x4_t x,    ///< float32x4_t vector.
                        const float *p) ///< array of coefficients.
{
  return vdivq_f32 (vdupq_n_f32 (p[0]),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_8 (x, p + 1)));
}

/**
 * Function to calculate a 1st+8th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_9_1 (const float32x4_t x,    ///< float32x4_t vector.
                        const float *p) ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_1 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_7 (x, p + 2)));
}

/**
 * Function to calculate a 2nd+7th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_9_2 (const float32x4_t x,    ///< float32x4_t vector.
                        const float *p) ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_2 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_6 (x, p + 3)));
}

/**
 * Function to calculate a 3rd+6th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_9_3 (const float32x4_t x,    ///< float32x4_t vector.
                        const float *p) ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_3 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_5 (x, p + 4)));
}

/**
 * Function to calculate a 4th+5th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_9_4 (const float32x4_t x,    ///< float32x4_t vector.
                        const float *p) ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_4 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_4 (x, p + 5)));
}

/**
 * Function to calculate a 5th+4th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_9_5 (const float32x4_t x,    ///< float32x4_t vector.
                        const float *p) ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_5 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_3 (x, p + 6)));
}

/**
 * Function to calculate a 6th+3rd order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_9_6 (const float32x4_t x,    ///< float32x4_t vector.
                        const float *p) ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_6 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_2 (x, p + 7)));
}

/**
 * Function to calculate a 7th+2nd order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_9_7 (const float32x4_t x,    ///< float32x4_t vector.
                        const float *p) ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_7 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_1 (x, p + 8)));
}

/**
 * Function to calculate a 1st+8th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_9_8 (const float32x4_t x,    ///< float32x4_t vector.
                        const float *p) ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_8 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x, vdupq_n_f32 (p[9])));
}

/**
 * Function to calculate a 0th+10th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_10_0 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (vdupq_n_f32 (p[0]),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_9 (x, p + 1)));
}

/**
 * Function to calculate a 1st+9th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_10_1 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_1 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_8 (x, p + 2)));
}

/**
 * Function to calculate a 2nd+8th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_10_2 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_2 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_7 (x, p + 3)));
}

/**
 * Function to calculate a 3rd+7th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_10_3 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_3 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_6 (x, p + 4)));
}

/**
 * Function to calculate a 4th+6th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_10_4 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_4 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_5 (x, p + 5)));
}

/**
 * Function to calculate a 5th+5th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_10_5 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_5 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_4 (x, p + 6)));
}

/**
 * Function to calculate a 6th+4th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_10_6 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_6 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_3 (x, p + 7)));
}

/**
 * Function to calculate a 7th+3rd order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_10_7 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_7 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_2 (x, p + 8)));
}

/**
 * Function to calculate a 8th+2nd order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_10_8 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_8 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_1 (x, p + 9)));
}

/**
 * Function to calculate a 1st+9th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_10_9 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_9 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x, vdupq_n_f32 (p[10])));
}

/**
 * Function to calculate a 0th+11th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_11_0 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (vdupq_n_f32 (p[0]),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_10 (x, p + 1)));
}

/**
 * Function to calculate a 1st+10th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_11_1 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_1 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_9 (x, p + 2)));
}

/**
 * Function to calculate a 2nd+9th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_11_2 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_2 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_8 (x, p + 3)));
}

/**
 * Function to calculate a 3rd+8th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_11_3 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_3 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_7 (x, p + 4)));
}

/**
 * Function to calculate a 4th+7th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_11_4 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_4 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_6 (x, p + 5)));
}

/**
 * Function to calculate a 5th+6th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_11_5 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_5 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_5 (x, p + 6)));
}

/**
 * Function to calculate a 6th+5th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_11_6 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_6 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_4 (x, p + 7)));
}

/**
 * Function to calculate a 7th+4th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_11_7 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_7 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_3 (x, p + 8)));
}

/**
 * Function to calculate a 8th+3rd order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_11_8 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_8 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_2 (x, p + 9)));
}

/**
 * Function to calculate a 9th+2nd order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_11_9 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_9 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_1 (x, p + 10)));
}

/**
 * Function to calculate a 1st+10th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_11_10 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_10 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x, vdupq_n_f32 (p[11])));
}

/**
 * Function to calculate a 0th+12th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_12_0 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (vdupq_n_f32 (p[0]),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_11 (x, p + 1)));
}

/**
 * Function to calculate a 1st+11th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_12_1 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_1 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_10 (x, p + 2)));
}

/**
 * Function to calculate a 2nd+10th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_12_2 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_2 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_9 (x, p + 3)));
}

/**
 * Function to calculate a 3rd+9th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_12_3 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_3 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_8 (x, p + 4)));
}

/**
 * Function to calculate a 4th+8th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_12_4 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_4 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_7 (x, p + 5)));
}

/**
 * Function to calculate a 5th+7th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_12_5 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_5 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_6 (x, p + 6)));
}

/**
 * Function to calculate a 6th+6th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_12_6 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_6 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_5 (x, p + 7)));
}

/**
 * Function to calculate a 7th+5th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_12_7 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_7 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_4 (x, p + 8)));
}

/**
 * Function to calculate a 8th+4th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_12_8 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_8 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_3 (x, p + 9)));
}

/**
 * Function to calculate a 9th+3rd order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_12_9 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_9 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_2 (x, p + 10)));
}

/**
 * Function to calculate a 10th+2nd order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_12_10 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_10 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_1 (x, p + 11)));
}

/**
 * Function to calculate a 1st+11th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_12_11 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_11 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x, vdupq_n_f32 (p[12])));
}

/**
 * Function to calculate a 0th+13th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_13_0 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (vdupq_n_f32 (p[0]),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_12 (x, p + 1)));
}

/**
 * Function to calculate a 1st+12th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_13_1 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_1 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_11 (x, p + 2)));
}

/**
 * Function to calculate a 2nd+11th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_13_2 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_2 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_10 (x, p + 3)));
}

/**
 * Function to calculate a 3rd+10th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_13_3 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_3 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_9 (x, p + 4)));
}

/**
 * Function to calculate a 4th+9th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_13_4 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_4 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_8 (x, p + 5)));
}

/**
 * Function to calculate a 5th+8th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_13_5 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_5 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_7 (x, p + 6)));
}

/**
 * Function to calculate a 6th+7th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_13_6 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_6 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_6 (x, p + 7)));
}

/**
 * Function to calculate a 7th+6th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_13_7 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_7 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_5 (x, p + 8)));
}

/**
 * Function to calculate a 8th+5th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_13_8 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_8 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_4 (x, p + 9)));
}

/**
 * Function to calculate a 9th+4th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_13_9 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_9 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_3 (x, p + 10)));
}

/**
 * Function to calculate a 10th+3rd order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_13_10 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_10 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_2 (x, p + 11)));
}

/**
 * Function to calculate a 11th+2nd order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_13_11 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_11 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_1 (x, p + 12)));
}

/**
 * Function to calculate a 1st+12th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_13_12 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_12 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x, vdupq_n_f32 (p[13])));
}

/**
 * Function to calculate a 0th+14th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_14_0 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (vdupq_n_f32 (p[0]),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_13 (x, p + 1)));
}

/**
 * Function to calculate a 1st+13th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_14_1 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_1 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_12 (x, p + 2)));
}

/**
 * Function to calculate a 2nd+12th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_14_2 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_2 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_11 (x, p + 3)));
}

/**
 * Function to calculate a 3rd+11th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_14_3 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_3 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_10 (x, p + 4)));
}

/**
 * Function to calculate a 4th+10th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_14_4 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_4 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_9 (x, p + 5)));
}

/**
 * Function to calculate a 5th+9th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_14_5 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_5 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_8 (x, p + 6)));
}

/**
 * Function to calculate a 6th+8th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_14_6 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_6 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_7 (x, p + 7)));
}

/**
 * Function to calculate a 7th+7th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_14_7 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_7 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_6 (x, p + 8)));
}

/**
 * Function to calculate a 8th+6th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_14_8 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_8 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_5 (x, p + 9)));
}

/**
 * Function to calculate a 9th+5th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_14_9 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_9 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_4 (x, p + 10)));
}

/**
 * Function to calculate a 10th+4th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_14_10 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_10 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_3 (x, p + 11)));
}

/**
 * Function to calculate a 11th+3rd order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_14_11 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_11 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_2 (x, p + 12)));
}

/**
 * Function to calculate a 12th+2nd order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_14_12 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_12 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_1 (x, p + 13)));
}

/**
 * Function to calculate a 1st+13th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_14_13 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_13 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x, vdupq_n_f32 (p[14])));
}

/**
 * Function to calculate a 0th+15th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_15_0 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (vdupq_n_f32 (p[0]),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_14 (x, p + 1)));
}

/**
 * Function to calculate a 1st+14th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_15_1 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_1 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_13 (x, p + 2)));
}

/**
 * Function to calculate a 2nd+13th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_15_2 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_2 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_12 (x, p + 3)));
}

/**
 * Function to calculate a 3rd+12th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_15_3 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_3 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_11 (x, p + 4)));
}

/**
 * Function to calculate a 4th+11th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_15_4 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_4 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_10 (x, p + 5)));
}

/**
 * Function to calculate a 5th+10th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_15_5 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_5 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_9 (x, p + 6)));
}

/**
 * Function to calculate a 6th+9th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_15_6 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_6 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_8 (x, p + 7)));
}

/**
 * Function to calculate a 7th+8th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_15_7 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_7 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_7 (x, p + 8)));
}

/**
 * Function to calculate a 8th+7th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_15_8 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_8 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_6 (x, p + 9)));
}

/**
 * Function to calculate a 9th+6th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_15_9 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_9 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_5 (x, p + 10)));
}

/**
 * Function to calculate a 10th+5th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_15_10 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_10 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_4 (x, p + 11)));
}

/**
 * Function to calculate a 11th+4th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_15_11 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_11 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_3 (x, p + 12)));
}

/**
 * Function to calculate a 12th+3rd order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_15_12 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_12 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_2 (x, p + 13)));
}

/**
 * Function to calculate a 13th+2nd order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_15_13 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_13 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_1 (x, p + 14)));
}

/**
 * Function to calculate a 1st+14th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_15_14 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_14 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x, vdupq_n_f32 (p[15])));
}

/**
 * Function to calculate a 0th+16th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_16_0 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (vdupq_n_f32 (p[0]),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_15 (x, p + 1)));
}

/**
 * Function to calculate a 1st+15th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_16_1 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_1 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_14 (x, p + 2)));
}

/**
 * Function to calculate a 2nd+14th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_16_2 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_2 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_13 (x, p + 3)));
}

/**
 * Function to calculate a 3rd+13th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_16_3 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_3 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_12 (x, p + 4)));
}

/**
 * Function to calculate a 4th+12th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_16_4 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_4 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_11 (x, p + 5)));
}

/**
 * Function to calculate a 5th+11th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_16_5 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_5 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_10 (x, p + 6)));
}

/**
 * Function to calculate a 6th+10th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_16_6 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_6 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_9 (x, p + 7)));
}

/**
 * Function to calculate a 7th+9th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_16_7 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_7 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_8 (x, p + 8)));
}

/**
 * Function to calculate a 8th+8th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_16_8 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_8 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_7 (x, p + 9)));
}

/**
 * Function to calculate a 9th+7th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_16_9 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_9 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_6 (x, p + 10)));
}

/**
 * Function to calculate a 10th+6th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_16_10 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_10 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_5 (x, p + 11)));
}

/**
 * Function to calculate a 11th+5th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_16_11 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_11 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_4 (x, p + 12)));
}

/**
 * Function to calculate a 12th+4th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_16_12 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_12 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_3 (x, p + 13)));
}

/**
 * Function to calculate a 13th+3rd order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_16_13 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_13 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_2 (x, p + 14)));
}

/**
 * Function to calculate a 14th+2nd order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_16_14 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_14 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_1 (x, p + 15)));
}

/**
 * Function to calculate a 1st+15th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_16_15 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_15 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x, vdupq_n_f32 (p[16])));
}

/**
 * Function to calculate a 0th+17th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_17_0 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (vdupq_n_f32 (p[0]),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_16 (x, p + 1)));
}

/**
 * Function to calculate a 1st+16th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_17_1 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_1 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_15 (x, p + 2)));
}

/**
 * Function to calculate a 2nd+15th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_17_2 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_2 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_14 (x, p + 3)));
}

/**
 * Function to calculate a 3rd+14th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_17_3 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_3 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_13 (x, p + 4)));
}

/**
 * Function to calculate a 4th+13th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_17_4 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_4 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_12 (x, p + 5)));
}

/**
 * Function to calculate a 5th+12th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_17_5 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_5 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_11 (x, p + 6)));
}

/**
 * Function to calculate a 6th+11th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_17_6 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_6 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_10 (x, p + 7)));
}

/**
 * Function to calculate a 7th+10th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_17_7 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_7 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_9 (x, p + 8)));
}

/**
 * Function to calculate a 8th+9th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_17_8 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_8 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_8 (x, p + 9)));
}

/**
 * Function to calculate a 9th+8th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_17_9 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_9 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_7 (x, p + 10)));
}

/**
 * Function to calculate a 10th+7th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_17_10 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_10 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_6 (x, p + 11)));
}

/**
 * Function to calculate a 11th+6th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_17_11 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_11 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_5 (x, p + 12)));
}

/**
 * Function to calculate a 12th+5th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_17_12 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_12 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_4 (x, p + 13)));
}

/**
 * Function to calculate a 13th+4th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_17_13 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_13 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_3 (x, p + 14)));
}

/**
 * Function to calculate a 14th+3rd order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_17_14 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_14 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_2 (x, p + 15)));
}

/**
 * Function to calculate a 15th+2nd order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_17_15 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_15 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_1 (x, p + 16)));
}

/**
 * Function to calculate a 1st+16th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_17_16 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_16 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x, vdupq_n_f32 (p[17])));
}

/**
 * Function to calculate a 0th+18th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_18_0 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (vdupq_n_f32 (p[0]),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_17 (x, p + 1)));
}

/**
 * Function to calculate a 1st+17th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_18_1 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_1 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_16 (x, p + 2)));
}

/**
 * Function to calculate a 2nd+16th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_18_2 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_2 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_15 (x, p + 3)));
}

/**
 * Function to calculate a 3rd+15th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_18_3 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_3 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_14 (x, p + 4)));
}

/**
 * Function to calculate a 4th+14th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_18_4 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_4 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_13 (x, p + 5)));
}

/**
 * Function to calculate a 5th+13th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_18_5 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_5 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_12 (x, p + 6)));
}

/**
 * Function to calculate a 6th+12th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_18_6 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_6 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_11 (x, p + 7)));
}

/**
 * Function to calculate a 7th+11th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_18_7 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_7 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_10 (x, p + 8)));
}

/**
 * Function to calculate a 8th+10th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_18_8 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_8 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_9 (x, p + 9)));
}

/**
 * Function to calculate a 9th+9th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_18_9 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_9 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_8 (x, p + 10)));
}

/**
 * Function to calculate a 10th+8th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_18_10 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_10 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_7 (x, p + 11)));
}

/**
 * Function to calculate a 11th+7th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_18_11 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_11 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_6 (x, p + 12)));
}

/**
 * Function to calculate a 12th+6th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_18_12 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_12 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_5 (x, p + 13)));
}

/**
 * Function to calculate a 13th+5th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_18_13 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_13 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_4 (x, p + 14)));
}

/**
 * Function to calculate a 14th+4th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_18_14 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_14 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_3 (x, p + 15)));
}

/**
 * Function to calculate a 15th+3rd order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_18_15 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_15 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_2 (x, p + 16)));
}

/**
 * Function to calculate a 16th+2nd order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_18_16 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_16 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_1 (x, p + 17)));
}

/**
 * Function to calculate a 1st+17th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_18_17 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_17 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x, vdupq_n_f32 (p[18])));
}

/**
 * Function to calculate a 0th+19th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_19_0 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (vdupq_n_f32 (p[0]),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_18 (x, p + 1)));
}

/**
 * Function to calculate a 1st+18th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_19_1 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_1 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_17 (x, p + 2)));
}

/**
 * Function to calculate a 2nd+17th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_19_2 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_2 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_16 (x, p + 3)));
}

/**
 * Function to calculate a 3rd+16th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_19_3 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_3 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_15 (x, p + 4)));
}

/**
 * Function to calculate a 4th+15th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_19_4 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_4 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_14 (x, p + 5)));
}

/**
 * Function to calculate a 5th+14th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_19_5 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_5 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_13 (x, p + 6)));
}

/**
 * Function to calculate a 6th+13th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_19_6 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_6 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_12 (x, p + 7)));
}

/**
 * Function to calculate a 7th+12th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_19_7 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_7 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_11 (x, p + 8)));
}

/**
 * Function to calculate a 8th+11th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_19_8 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_8 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_10 (x, p + 9)));
}

/**
 * Function to calculate a 9th+10th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_19_9 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_9 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_9 (x, p + 10)));
}

/**
 * Function to calculate a 10th+9th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_19_10 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_10 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_8 (x, p + 11)));
}

/**
 * Function to calculate a 11th+8th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_19_11 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_11 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_7 (x, p + 12)));
}

/**
 * Function to calculate a 12th+7th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_19_12 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_12 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_6 (x, p + 13)));
}

/**
 * Function to calculate a 13th+6th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_19_13 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_13 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_5 (x, p + 14)));
}

/**
 * Function to calculate a 14th+5th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_19_14 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_14 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_4 (x, p + 15)));
}

/**
 * Function to calculate a 15th+4th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_19_15 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_15 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_3 (x, p + 16)));
}

/**
 * Function to calculate a 16th+3rd order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_19_16 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_16 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_2 (x, p + 17)));
}

/**
 * Function to calculate a 17th+2nd order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_19_17 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_17 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_1 (x, p + 18)));
}

/**
 * Function to calculate a 1st+18th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_19_18 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_18 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x, vdupq_n_f32 (p[19])));
}

/**
 * Function to calculate a 0th+20th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_20_0 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (vdupq_n_f32 (p[0]),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_19 (x, p + 1)));
}

/**
 * Function to calculate a 1st+19th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_20_1 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_1 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_18 (x, p + 2)));
}

/**
 * Function to calculate a 2nd+18th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_20_2 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_2 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_17 (x, p + 3)));
}

/**
 * Function to calculate a 3rd+17th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_20_3 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_3 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_16 (x, p + 4)));
}

/**
 * Function to calculate a 4th+16th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_20_4 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_4 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_15 (x, p + 5)));
}

/**
 * Function to calculate a 5th+15th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_20_5 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_5 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_14 (x, p + 6)));
}

/**
 * Function to calculate a 6th+14th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_20_6 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_6 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_13 (x, p + 7)));
}

/**
 * Function to calculate a 7th+13th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_20_7 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_7 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_12 (x, p + 8)));
}

/**
 * Function to calculate a 8th+12th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_20_8 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_8 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_11 (x, p + 9)));
}

/**
 * Function to calculate a 9th+11th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_20_9 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_9 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_10 (x, p + 10)));
}

/**
 * Function to calculate a 10th+10th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_20_10 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_10 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_9 (x, p + 11)));
}

/**
 * Function to calculate a 11th+9th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_20_11 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_11 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_8 (x, p + 12)));
}

/**
 * Function to calculate a 12th+8th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_20_12 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_12 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_7 (x, p + 13)));
}

/**
 * Function to calculate a 13th+7th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_20_13 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_13 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_6 (x, p + 14)));
}

/**
 * Function to calculate a 14th+6th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_20_14 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_14 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_5 (x, p + 15)));
}

/**
 * Function to calculate a 15th+5th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_20_15 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_15 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_4 (x, p + 16)));
}

/**
 * Function to calculate a 16th+4th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_20_16 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_16 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_3 (x, p + 17)));
}

/**
 * Function to calculate a 17th+3rd order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_20_17 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_17 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_2 (x, p + 18)));
}

/**
 * Function to calculate a 18th+2nd order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_20_18 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_18 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_1 (x, p + 19)));
}

/**
 * Function to calculate a 1st+19th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_20_19 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_19 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x, vdupq_n_f32 (p[20])));
}

/**
 * Function to calculate a 0th+21th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_21_0 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (vdupq_n_f32 (p[0]),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_20 (x, p + 1)));
}

/**
 * Function to calculate a 1st+20th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_21_1 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_1 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_19 (x, p + 2)));
}

/**
 * Function to calculate a 2nd+19th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_21_2 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_2 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_18 (x, p + 3)));
}

/**
 * Function to calculate a 3rd+18th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_21_3 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_3 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_17 (x, p + 4)));
}

/**
 * Function to calculate a 4th+17th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_21_4 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_4 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_16 (x, p + 5)));
}

/**
 * Function to calculate a 5th+16th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_21_5 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_5 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_15 (x, p + 6)));
}

/**
 * Function to calculate a 6th+15th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_21_6 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_6 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_14 (x, p + 7)));
}

/**
 * Function to calculate a 7th+14th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_21_7 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_7 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_13 (x, p + 8)));
}

/**
 * Function to calculate a 8th+13th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_21_8 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_8 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_12 (x, p + 9)));
}

/**
 * Function to calculate a 9th+12th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_21_9 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_9 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_11 (x, p + 10)));
}

/**
 * Function to calculate a 10th+11th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_21_10 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_10 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_10 (x, p + 11)));
}

/**
 * Function to calculate a 11th+10th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_21_11 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_11 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_9 (x, p + 12)));
}

/**
 * Function to calculate a 12th+9th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_21_12 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_12 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_8 (x, p + 13)));
}

/**
 * Function to calculate a 13th+8th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_21_13 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_13 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_7 (x, p + 14)));
}

/**
 * Function to calculate a 14th+7th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_21_14 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_14 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_6 (x, p + 15)));
}

/**
 * Function to calculate a 15th+6th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_21_15 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_15 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_5 (x, p + 16)));
}

/**
 * Function to calculate a 16th+5th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_21_16 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_16 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_4 (x, p + 17)));
}

/**
 * Function to calculate a 17th+4th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_21_17 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_17 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_3 (x, p + 18)));
}

/**
 * Function to calculate a 18th+3rd order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_21_18 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_18 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_2 (x, p + 19)));
}

/**
 * Function to calculate a 19th+2nd order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_21_19 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_19 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_1 (x, p + 20)));
}

/**
 * Function to calculate a 1st+20th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_21_20 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_20 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x, vdupq_n_f32 (p[21])));
}

/**
 * Function to calculate a 0th+22th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_22_0 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (vdupq_n_f32 (p[0]),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_21 (x, p + 1)));
}

/**
 * Function to calculate a 1st+21th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_22_1 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_1 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_20 (x, p + 2)));
}

/**
 * Function to calculate a 2nd+20th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_22_2 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_2 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_19 (x, p + 3)));
}

/**
 * Function to calculate a 3rd+19th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_22_3 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_3 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_18 (x, p + 4)));
}

/**
 * Function to calculate a 4th+18th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_22_4 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_4 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_17 (x, p + 5)));
}

/**
 * Function to calculate a 5th+17th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_22_5 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_5 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_16 (x, p + 6)));
}

/**
 * Function to calculate a 6th+16th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_22_6 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_6 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_15 (x, p + 7)));
}

/**
 * Function to calculate a 7th+15th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_22_7 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_7 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_14 (x, p + 8)));
}

/**
 * Function to calculate a 8th+14th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_22_8 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_8 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_13 (x, p + 9)));
}

/**
 * Function to calculate a 9th+13th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_22_9 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_9 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_12 (x, p + 10)));
}

/**
 * Function to calculate a 10th+12th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_22_10 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_10 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_11 (x, p + 11)));
}

/**
 * Function to calculate a 11th+11th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_22_11 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_11 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_10 (x, p + 12)));
}

/**
 * Function to calculate a 12th+10th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_22_12 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_12 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_9 (x, p + 13)));
}

/**
 * Function to calculate a 13th+9th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_22_13 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_13 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_8 (x, p + 14)));
}

/**
 * Function to calculate a 14th+8th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_22_14 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_14 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_7 (x, p + 15)));
}

/**
 * Function to calculate a 15th+7th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_22_15 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_15 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_6 (x, p + 16)));
}

/**
 * Function to calculate a 16th+6th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_22_16 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_16 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_5 (x, p + 17)));
}

/**
 * Function to calculate a 17th+5th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_22_17 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_17 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_4 (x, p + 18)));
}

/**
 * Function to calculate a 18th+4th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_22_18 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_18 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_3 (x, p + 19)));
}

/**
 * Function to calculate a 19th+3rd order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_22_19 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_19 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_2 (x, p + 20)));
}

/**
 * Function to calculate a 20th+2nd order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_22_20 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_20 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_1 (x, p + 21)));
}

/**
 * Function to calculate a 1st+21th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_22_21 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_21 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x, vdupq_n_f32 (p[22])));
}

/**
 * Function to calculate a 0th+23th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_23_0 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (vdupq_n_f32 (p[0]),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_22 (x, p + 1)));
}

/**
 * Function to calculate a 1st+22th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_23_1 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_1 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_21 (x, p + 2)));
}

/**
 * Function to calculate a 2nd+21th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_23_2 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_2 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_20 (x, p + 3)));
}

/**
 * Function to calculate a 3rd+20th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_23_3 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_3 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_19 (x, p + 4)));
}

/**
 * Function to calculate a 4th+19th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_23_4 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_4 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_18 (x, p + 5)));
}

/**
 * Function to calculate a 5th+18th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_23_5 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_5 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_17 (x, p + 6)));
}

/**
 * Function to calculate a 6th+17th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_23_6 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_6 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_16 (x, p + 7)));
}

/**
 * Function to calculate a 7th+16th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_23_7 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_7 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_15 (x, p + 8)));
}

/**
 * Function to calculate a 8th+15th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_23_8 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_8 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_14 (x, p + 9)));
}

/**
 * Function to calculate a 9th+14th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_23_9 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_9 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_13 (x, p + 10)));
}

/**
 * Function to calculate a 10th+13th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_23_10 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_10 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_12 (x, p + 11)));
}

/**
 * Function to calculate a 11th+12th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_23_11 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_11 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_11 (x, p + 12)));
}

/**
 * Function to calculate a 12th+11th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_23_12 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_12 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_10 (x, p + 13)));
}

/**
 * Function to calculate a 13th+10th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_23_13 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_13 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_9 (x, p + 14)));
}

/**
 * Function to calculate a 14th+9th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_23_14 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_14 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_8 (x, p + 15)));
}

/**
 * Function to calculate a 15th+8th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_23_15 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_15 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_7 (x, p + 16)));
}

/**
 * Function to calculate a 16th+7th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_23_16 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_16 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_6 (x, p + 17)));
}

/**
 * Function to calculate a 17th+6th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_23_17 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_17 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_5 (x, p + 18)));
}

/**
 * Function to calculate a 18th+5th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_23_18 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_18 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_4 (x, p + 19)));
}

/**
 * Function to calculate a 19th+4th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_23_19 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_19 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_3 (x, p + 20)));
}

/**
 * Function to calculate a 20th+3rd order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_23_20 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_20 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_2 (x, p + 21)));
}

/**
 * Function to calculate a 21th+2nd order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_23_21 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_21 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_1 (x, p + 22)));
}

/**
 * Function to calculate a 1st+22th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_23_22 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_22 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x, vdupq_n_f32 (p[23])));
}

/**
 * Function to calculate a 0th+24th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_24_0 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (vdupq_n_f32 (p[0]),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_23 (x, p + 1)));
}

/**
 * Function to calculate a 1st+23th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_24_1 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_1 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_22 (x, p + 2)));
}

/**
 * Function to calculate a 2nd+22th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_24_2 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_2 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_21 (x, p + 3)));
}

/**
 * Function to calculate a 3rd+21th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_24_3 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_3 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_20 (x, p + 4)));
}

/**
 * Function to calculate a 4th+20th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_24_4 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_4 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_19 (x, p + 5)));
}

/**
 * Function to calculate a 5th+19th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_24_5 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_5 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_18 (x, p + 6)));
}

/**
 * Function to calculate a 6th+18th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_24_6 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_6 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_17 (x, p + 7)));
}

/**
 * Function to calculate a 7th+17th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_24_7 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_7 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_16 (x, p + 8)));
}

/**
 * Function to calculate a 8th+16th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_24_8 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_8 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_15 (x, p + 9)));
}

/**
 * Function to calculate a 9th+15th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_24_9 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_9 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_14 (x, p + 10)));
}

/**
 * Function to calculate a 10th+14th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_24_10 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_10 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_13 (x, p + 11)));
}

/**
 * Function to calculate a 11th+13th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_24_11 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_11 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_12 (x, p + 12)));
}

/**
 * Function to calculate a 12th+12th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_24_12 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_12 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_11 (x, p + 13)));
}

/**
 * Function to calculate a 13th+11th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_24_13 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_13 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_10 (x, p + 14)));
}

/**
 * Function to calculate a 14th+10th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_24_14 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_14 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_9 (x, p + 15)));
}

/**
 * Function to calculate a 15th+9th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_24_15 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_15 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_8 (x, p + 16)));
}

/**
 * Function to calculate a 16th+8th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_24_16 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_16 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_7 (x, p + 17)));
}

/**
 * Function to calculate a 17th+7th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_24_17 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_17 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_6 (x, p + 18)));
}

/**
 * Function to calculate a 18th+6th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_24_18 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_18 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_5 (x, p + 19)));
}

/**
 * Function to calculate a 19th+5th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_24_19 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_19 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_4 (x, p + 20)));
}

/**
 * Function to calculate a 20th+4th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_24_20 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_20 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_3 (x, p + 21)));
}

/**
 * Function to calculate a 21th+3rd order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_24_21 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_21 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_2 (x, p + 22)));
}

/**
 * Function to calculate a 22th+2nd order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_24_22 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_22 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_1 (x, p + 23)));
}

/**
 * Function to calculate a 1st+23th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_24_23 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_23 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x, vdupq_n_f32 (p[24])));
}

/**
 * Function to calculate a 0th+25th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_25_0 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (vdupq_n_f32 (p[0]),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_24 (x, p + 1)));
}

/**
 * Function to calculate a 1st+24th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_25_1 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_1 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_23 (x, p + 2)));
}

/**
 * Function to calculate a 2nd+23th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_25_2 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_2 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_22 (x, p + 3)));
}

/**
 * Function to calculate a 3rd+22th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_25_3 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_3 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_21 (x, p + 4)));
}

/**
 * Function to calculate a 4th+21th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_25_4 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_4 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_20 (x, p + 5)));
}

/**
 * Function to calculate a 5th+20th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_25_5 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_5 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_19 (x, p + 6)));
}

/**
 * Function to calculate a 6th+19th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_25_6 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_6 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_18 (x, p + 7)));
}

/**
 * Function to calculate a 7th+18th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_25_7 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_7 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_17 (x, p + 8)));
}

/**
 * Function to calculate a 8th+17th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_25_8 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_8 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_16 (x, p + 9)));
}

/**
 * Function to calculate a 9th+16th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_25_9 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_9 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_15 (x, p + 10)));
}

/**
 * Function to calculate a 10th+15th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_25_10 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_10 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_14 (x, p + 11)));
}

/**
 * Function to calculate a 11th+14th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_25_11 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_11 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_13 (x, p + 12)));
}

/**
 * Function to calculate a 12th+13th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_25_12 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_12 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_12 (x, p + 13)));
}

/**
 * Function to calculate a 13th+12th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_25_13 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_13 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_11 (x, p + 14)));
}

/**
 * Function to calculate a 14th+11th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_25_14 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_14 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_10 (x, p + 15)));
}

/**
 * Function to calculate a 15th+10th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_25_15 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_15 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_9 (x, p + 16)));
}

/**
 * Function to calculate a 16th+9th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_25_16 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_16 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_8 (x, p + 17)));
}

/**
 * Function to calculate a 17th+8th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_25_17 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_17 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_7 (x, p + 18)));
}

/**
 * Function to calculate a 18th+7th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_25_18 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_18 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_6 (x, p + 19)));
}

/**
 * Function to calculate a 19th+6th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_25_19 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_19 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_5 (x, p + 20)));
}

/**
 * Function to calculate a 20th+5th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_25_20 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_20 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_4 (x, p + 21)));
}

/**
 * Function to calculate a 21th+4th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_25_21 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_21 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_3 (x, p + 22)));
}

/**
 * Function to calculate a 22th+3rd order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_25_22 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_22 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_2 (x, p + 23)));
}

/**
 * Function to calculate a 23th+2nd order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_25_23 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_23 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_1 (x, p + 24)));
}

/**
 * Function to calculate a 1st+24th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_25_24 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_24 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x, vdupq_n_f32 (p[25])));
}

/**
 * Function to calculate a 0th+26th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_26_0 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (vdupq_n_f32 (p[0]),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_25 (x, p + 1)));
}

/**
 * Function to calculate a 1st+25th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_26_1 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_1 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_24 (x, p + 2)));
}

/**
 * Function to calculate a 2nd+24th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_26_2 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_2 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_23 (x, p + 3)));
}

/**
 * Function to calculate a 3rd+23th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_26_3 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_3 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_22 (x, p + 4)));
}

/**
 * Function to calculate a 4th+22th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_26_4 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_4 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_21 (x, p + 5)));
}

/**
 * Function to calculate a 5th+21th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_26_5 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_5 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_20 (x, p + 6)));
}

/**
 * Function to calculate a 6th+20th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_26_6 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_6 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_19 (x, p + 7)));
}

/**
 * Function to calculate a 7th+19th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_26_7 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_7 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_18 (x, p + 8)));
}

/**
 * Function to calculate a 8th+18th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_26_8 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_8 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_17 (x, p + 9)));
}

/**
 * Function to calculate a 9th+17th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_26_9 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_9 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_16 (x, p + 10)));
}

/**
 * Function to calculate a 10th+16th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_26_10 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_10 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_15 (x, p + 11)));
}

/**
 * Function to calculate a 11th+15th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_26_11 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_11 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_14 (x, p + 12)));
}

/**
 * Function to calculate a 12th+14th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_26_12 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_12 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_13 (x, p + 13)));
}

/**
 * Function to calculate a 13th+13th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_26_13 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_13 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_12 (x, p + 14)));
}

/**
 * Function to calculate a 14th+12th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_26_14 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_14 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_11 (x, p + 15)));
}

/**
 * Function to calculate a 15th+11th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_26_15 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_15 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_10 (x, p + 16)));
}

/**
 * Function to calculate a 16th+10th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_26_16 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_16 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_9 (x, p + 17)));
}

/**
 * Function to calculate a 17th+9th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_26_17 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_17 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_8 (x, p + 18)));
}

/**
 * Function to calculate a 18th+8th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_26_18 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_18 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_7 (x, p + 19)));
}

/**
 * Function to calculate a 19th+7th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_26_19 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_19 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_6 (x, p + 20)));
}

/**
 * Function to calculate a 20th+6th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_26_20 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_20 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_5 (x, p + 21)));
}

/**
 * Function to calculate a 21th+5th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_26_21 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_21 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_4 (x, p + 22)));
}

/**
 * Function to calculate a 22th+4th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_26_22 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_22 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_3 (x, p + 23)));
}

/**
 * Function to calculate a 23th+3rd order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_26_23 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_23 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_2 (x, p + 24)));
}

/**
 * Function to calculate a 24th+2nd order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_26_24 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_24 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_1 (x, p + 25)));
}

/**
 * Function to calculate a 1st+25th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_26_25 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_25 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x, vdupq_n_f32 (p[26])));
}

/**
 * Function to calculate a 0th+27th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_27_0 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (vdupq_n_f32 (p[0]),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_26 (x, p + 1)));
}

/**
 * Function to calculate a 1st+26th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_27_1 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_1 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_25 (x, p + 2)));
}

/**
 * Function to calculate a 2nd+25th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_27_2 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_2 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_24 (x, p + 3)));
}

/**
 * Function to calculate a 3rd+24th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_27_3 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_3 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_23 (x, p + 4)));
}

/**
 * Function to calculate a 4th+23th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_27_4 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_4 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_22 (x, p + 5)));
}

/**
 * Function to calculate a 5th+22th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_27_5 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_5 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_21 (x, p + 6)));
}

/**
 * Function to calculate a 6th+21th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_27_6 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_6 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_20 (x, p + 7)));
}

/**
 * Function to calculate a 7th+20th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_27_7 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_7 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_19 (x, p + 8)));
}

/**
 * Function to calculate a 8th+19th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_27_8 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_8 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_18 (x, p + 9)));
}

/**
 * Function to calculate a 9th+18th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_27_9 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_9 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_17 (x, p + 10)));
}

/**
 * Function to calculate a 10th+17th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_27_10 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_10 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_16 (x, p + 11)));
}

/**
 * Function to calculate a 11th+16th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_27_11 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_11 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_15 (x, p + 12)));
}

/**
 * Function to calculate a 12th+15th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_27_12 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_12 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_14 (x, p + 13)));
}

/**
 * Function to calculate a 13th+14th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_27_13 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_13 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_13 (x, p + 14)));
}

/**
 * Function to calculate a 14th+13th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_27_14 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_14 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_12 (x, p + 15)));
}

/**
 * Function to calculate a 15th+12th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_27_15 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_15 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_11 (x, p + 16)));
}

/**
 * Function to calculate a 16th+11th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_27_16 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_16 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_10 (x, p + 17)));
}

/**
 * Function to calculate a 17th+10th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_27_17 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_17 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_9 (x, p + 18)));
}

/**
 * Function to calculate a 18th+9th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_27_18 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_18 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_8 (x, p + 19)));
}

/**
 * Function to calculate a 19th+8th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_27_19 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_19 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_7 (x, p + 20)));
}

/**
 * Function to calculate a 20th+7th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_27_20 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_20 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_6 (x, p + 21)));
}

/**
 * Function to calculate a 21th+6th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_27_21 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_21 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_5 (x, p + 22)));
}

/**
 * Function to calculate a 22th+5th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_27_22 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_22 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_4 (x, p + 23)));
}

/**
 * Function to calculate a 23th+4th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_27_23 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_23 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_3 (x, p + 24)));
}

/**
 * Function to calculate a 24th+3rd order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_27_24 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_24 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_2 (x, p + 25)));
}

/**
 * Function to calculate a 25th+2nd order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_27_25 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_25 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_1 (x, p + 26)));
}

/**
 * Function to calculate a 1st+26th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_27_26 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_26 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x, vdupq_n_f32 (p[27])));
}

/**
 * Function to calculate a 0th+28th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_28_0 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (vdupq_n_f32 (p[0]),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_27 (x, p + 1)));
}

/**
 * Function to calculate a 1st+27th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_28_1 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_1 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_26 (x, p + 2)));
}

/**
 * Function to calculate a 2nd+26th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_28_2 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_2 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_25 (x, p + 3)));
}

/**
 * Function to calculate a 3rd+25th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_28_3 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_3 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_24 (x, p + 4)));
}

/**
 * Function to calculate a 4th+24th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_28_4 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_4 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_23 (x, p + 5)));
}

/**
 * Function to calculate a 5th+23th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_28_5 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_5 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_22 (x, p + 6)));
}

/**
 * Function to calculate a 6th+22th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_28_6 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_6 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_21 (x, p + 7)));
}

/**
 * Function to calculate a 7th+21th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_28_7 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_7 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_20 (x, p + 8)));
}

/**
 * Function to calculate a 8th+20th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_28_8 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_8 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_19 (x, p + 9)));
}

/**
 * Function to calculate a 9th+19th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_28_9 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_9 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_18 (x, p + 10)));
}

/**
 * Function to calculate a 10th+18th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_28_10 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_10 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_17 (x, p + 11)));
}

/**
 * Function to calculate a 11th+17th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_28_11 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_11 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_16 (x, p + 12)));
}

/**
 * Function to calculate a 12th+16th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_28_12 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_12 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_15 (x, p + 13)));
}

/**
 * Function to calculate a 13th+15th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_28_13 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_13 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_14 (x, p + 14)));
}

/**
 * Function to calculate a 14th+14th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_28_14 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_14 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_13 (x, p + 15)));
}

/**
 * Function to calculate a 15th+13th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_28_15 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_15 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_12 (x, p + 16)));
}

/**
 * Function to calculate a 16th+12th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_28_16 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_16 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_11 (x, p + 17)));
}

/**
 * Function to calculate a 17th+11th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_28_17 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_17 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_10 (x, p + 18)));
}

/**
 * Function to calculate a 18th+10th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_28_18 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_18 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_9 (x, p + 19)));
}

/**
 * Function to calculate a 19th+9th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_28_19 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_19 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_8 (x, p + 20)));
}

/**
 * Function to calculate a 20th+8th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_28_20 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_20 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_7 (x, p + 21)));
}

/**
 * Function to calculate a 21th+7th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_28_21 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_21 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_6 (x, p + 22)));
}

/**
 * Function to calculate a 22th+6th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_28_22 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_22 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_5 (x, p + 23)));
}

/**
 * Function to calculate a 23th+5th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_28_23 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_23 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_4 (x, p + 24)));
}

/**
 * Function to calculate a 24th+4th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_28_24 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_24 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_3 (x, p + 25)));
}

/**
 * Function to calculate a 25th+3rd order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_28_25 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_25 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_2 (x, p + 26)));
}

/**
 * Function to calculate a 26th+2nd order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_28_26 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_26 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_1 (x, p + 27)));
}

/**
 * Function to calculate a 1st+27th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_28_27 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_27 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x, vdupq_n_f32 (p[28])));
}

/**
 * Function to calculate a 0th+29th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_29_0 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (vdupq_n_f32 (p[0]),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_28 (x, p + 1)));
}

/**
 * Function to calculate a 1st+28th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_29_1 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_1 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_27 (x, p + 2)));
}

/**
 * Function to calculate a 2nd+27th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_29_2 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_2 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_26 (x, p + 3)));
}

/**
 * Function to calculate a 3rd+26th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_29_3 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_3 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_25 (x, p + 4)));
}

/**
 * Function to calculate a 4th+25th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_29_4 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_4 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_24 (x, p + 5)));
}

/**
 * Function to calculate a 5th+24th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_29_5 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_5 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_23 (x, p + 6)));
}

/**
 * Function to calculate a 6th+23th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_29_6 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_6 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_22 (x, p + 7)));
}

/**
 * Function to calculate a 7th+22th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_29_7 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_7 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_21 (x, p + 8)));
}

/**
 * Function to calculate a 8th+21th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_29_8 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_8 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_20 (x, p + 9)));
}

/**
 * Function to calculate a 9th+20th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_29_9 (const float32x4_t x,   ///< float32x4_t vector.
                         const float *p)        ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_9 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_19 (x, p + 10)));
}

/**
 * Function to calculate a 10th+19th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_29_10 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_10 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_18 (x, p + 11)));
}

/**
 * Function to calculate a 11th+18th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_29_11 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_11 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_17 (x, p + 12)));
}

/**
 * Function to calculate a 12th+17th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_29_12 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_12 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_16 (x, p + 13)));
}

/**
 * Function to calculate a 13th+16th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_29_13 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_13 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_15 (x, p + 14)));
}

/**
 * Function to calculate a 14th+15th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_29_14 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_14 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_14 (x, p + 15)));
}

/**
 * Function to calculate a 15th+14th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_29_15 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_15 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_13 (x, p + 16)));
}

/**
 * Function to calculate a 16th+13th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_29_16 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_16 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_12 (x, p + 17)));
}

/**
 * Function to calculate a 17th+12th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_29_17 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_17 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_11 (x, p + 18)));
}

/**
 * Function to calculate a 18th+11th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_29_18 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_18 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_10 (x, p + 19)));
}

/**
 * Function to calculate a 19th+10th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_29_19 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_19 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_9 (x, p + 20)));
}

/**
 * Function to calculate a 20th+9th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_29_20 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_20 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_8 (x, p + 21)));
}

/**
 * Function to calculate a 21th+8th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_29_21 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_21 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_7 (x, p + 22)));
}

/**
 * Function to calculate a 22th+7th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_29_22 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_22 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_6 (x, p + 23)));
}

/**
 * Function to calculate a 23th+6th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_29_23 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_23 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_5 (x, p + 24)));
}

/**
 * Function to calculate a 24th+5th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_29_24 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_24 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_4 (x, p + 25)));
}

/**
 * Function to calculate a 25th+4th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_29_25 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_25 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_3 (x, p + 26)));
}

/**
 * Function to calculate a 26th+3rd order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_29_26 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_26 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_2 (x, p + 27)));
}

/**
 * Function to calculate a 27th+2nd order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_29_27 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_27 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x,
                               jbm_4xf32_polynomial_1 (x, p + 28)));
}

/**
 * Function to calculate a 1st+28th order rational (float32x4_t).
 *
 * \return float32x4_t vector of rational values.
 */
static inline float32x4_t
jbm_4xf32_rational_29_28 (const float32x4_t x,  ///< float32x4_t vector.
                          const float *p)       ///< array of coefficients.
{
  return vdivq_f32 (jbm_4xf32_polynomial_28 (x, p),
                    vmlaq_f32 (vdupq_n_f32 (1.f), x, vdupq_n_f32 (p[29])));
}

/**
 * Function to calculate the well-conditioned function cbrt(x) for x
 * \f$\in\left[\frac12\;,1\right]\f$ (float32x4_t).
 *
 * \return function value (float32x4_t).
 */
static inline float32x4_t
jbm_4xf32_cbrtwc (const float32x4_t x)
                  ///< float32x4_t vector \f$\in\left[\frac12,\;1\right]\f$.
{
  return jbm_4xf32_rational_5_3 (x, K_CBRTWC_F32);
}

/**
 * Function to calculate the function cbrt(x) using the jbm_cbrtwc_4xdbl
 * function (float32x4_t).
 *
 * \return function value (float32x4_t).
 */
static inline float32x4_t
jbm_4xf32_cbrt (const float32x4_t x)    ///< float32x4_t vector.
{
  float32x4_t xa, f, s;
  int32x4_t e, q, r;
  xa = jbm_4xf32_abs (x);
  f = jbm_4xf32_frexp (xa, &e);
  // q = floor (e / 3)
  q = vcvtmq_s32_f32 (vmulq_f32 (vcvtq_f32_s32 (e), vdupq_n_f32 (1.f / 3.f)));
  // r = e - 3 * q
  r = vsubq_s32 (e, vaddq_s32 (q, vaddq_s32 (q, q)));
  s = vdupq_n_f32 (1.f);
  s = vbslq_f32 (vceqq_s32 (r, vdupq_n_s32 (1)), JBM_4xF32_CBRT2, s);
  s = vbslq_f32 (vceqq_s32 (r, vdupq_n_s32 (2)), JBM_4xF32_CBRT4, s);
  f = vmulq_f32 (jbm_4xf32_cbrtwc (f), s);
  f = jbm_4xf32_ldexp (f, q);
  f = jbm_4xf32_copysign (f, x);
  return
    vbslq_f32 (vorrq_u32 (vceqq_f32 (xa, vdupq_n_f32 (0.f)),
                          vorrq_u32 (vceqq_f32 (xa, vdupq_n_f32 (INFINITY)),
                                     vmvnq_u32 (vceqq_f32 (xa, xa)))), x, f);
}

/**
 * Function to calculate the well-conditioned function exp2(x) for x in
 * \f$\in\left[\frac12\;,1\right]\f$ (float32x4_t).
 *
 * \return function value.
 */
static inline float32x4_t
jbm_4xf32_exp2wc (const float32x4_t x)
                  ///< float32x4_t vector \f$\in[\frac12,1]\f$.
{
  return jbm_4xf32_polynomial_5 (x, K_EXP2WC_F32);
}

/**
 * Function to calculate the function exp2(x) using the jbm_4xf32_expwc and
 * jbm_4xf32_ldexp functions (float32x4_t).
 *
 * \return function value (float32x4_t).
 */
static inline float32x4_t
jbm_4xf32_exp2 (const float32x4_t x)    ///< float32x4_t vector.
{
  const float32x4_t y = vrndmq_f32 (x);
  const float32x4_t yc
    = vmaxq_f32 (vminq_f32 (y, vdupq_n_f32 (128.f)), vdupq_n_f32 (-150.f));
  const uint32x4_t huge = vcgtq_f32 (jbm_4xf32_abs (x), vdupq_n_f32 (150.f));
  const float32x4_t r
    = vreinterpretq_f32_u32
    (vbicq_u32 (vreinterpretq_u32_f32 (vsubq_f32 (x, y)), huge));
  return jbm_4xf32_ldexp (jbm_4xf32_exp2wc (r), vcvtq_s32_f32 (yc));
}

/**
 * Function to calculate the function exp(x) using the jbm_4xf32_exp2 function
 * (float32x4_t).
 *
 * \return function value.
 */
static inline float32x4_t
jbm_4xf32_exp (const float32x4_t x)     ///< float32x4_t vector.
{
  return jbm_4xf32_exp2 (vmulq_f32 (x, vdupq_n_f32 (M_LOG2Ef)));
}

/**
 * Function to calculate the function exp10(x) using the jbm_4xf32_exp2
 * function (float32x4_t).
 *
 * \return function value.
 */
static inline float32x4_t
jbm_4xf32_exp10 (const float32x4_t x)   ///< float32x4_t vector.
{
  return jbm_4xf32_exp2 (vmulq_f32 (x, vdupq_n_f32 (JBM_LOG2_10f)));
}

/**
 * Function to calculate the well-conditioned function expm1(x) for
 * \f$x\in\left[-\log(2)/2,\log(2)/2\right]\f$ (float32x4_t).
 *
 * \return function value (float32x4_t).
 */
static inline float32x4_t
jbm_4xf32_expm1wc (const float32x4_t x)
///< float32x4_t vector \f$\in\left[-\log(2)/2,\log(2)/2\right]\f$.
{
  const float a1 = K_EXPM1WC_F32[0];
  const float b1 = K_EXPM1WC_F32[1];
  const float b2 = K_EXPM1WC_F32[2];
  const float b4 = K_EXPM1WC_F32[3];
  float32x4_t x2;
  x2 = jbm_4xf32_sqr (x);
  x2 = vmlaq_f32 (vdupq_n_f32 (b2), x2, vdupq_n_f32 (b4));
  x2 = vmlaq_f32 (vdupq_n_f32 (b1), x2, x);
  x2 = vmlaq_f32 (vdupq_n_f32 (1.f), x2, x);
  return vmulq_f32 (x, vdivq_f32 (vdupq_n_f32 (a1), x2));
}

/**
 * Function to calculate the function expm1(x) using the jbm_4xf32_expm1wc and
 * jbm_4xf32_exp functions (float32x4_t).
 *
 * \return function value (float32x4_t).
 */
static inline float32x4_t
jbm_4xf32_expm1 (const float32x4_t x)   ///< float32x4_t vector.
{
  return vbslq_f32 (vcltq_f32 (jbm_4xf32_abs (x),
                               vdupq_n_f32 (M_LN2f / 2.f)),
                    jbm_4xf32_expm1wc (x),
                    vsubq_f32 (jbm_4xf32_exp (x), vdupq_n_f32 (1.f)));
}

/**
 * Function to calculate the well-conditioned function log2(x) for x in
 * \f$[\sqrt{0.5}-1,\sqrt{2}-1]\f$ (float32x4_t).
 *
 * \return function value (float32x4_t).
 */
static inline float32x4_t
jbm_4xf32_log2wc (const float32x4_t x)
///< float32x4_t vector \f$\in[0.5,1]\f$.
{
  return vmulq_f32 (x, jbm_4xf32_rational_5_2 (x, K_LOG2WC_F32));
}

/**
 * Function to calculate the function log_2(x) using jbm_4xf32_log2wc and
 * jbm_4xf32_frexp (float32x4_t).
 *
 * \return function value (float32x4_t).
 */
static inline float32x4_t
jbm_4xf32_log2 (const float32x4_t x)    ///< float32x4_t vector.
{
  const float32x4_t z = vdupq_n_f32 (0.f);
  float32x4_t y;
  int32x4_t e;
  uint32x4_t m;
  y = jbm_4xf32_frexp (x, &e);
  m = vcltq_f32 (y, vdupq_n_f32 (M_SQRT1_2f));
  y = vbslq_f32 (m, vaddq_f32 (y, y), y);
  e = vbslq_s32 (m, vsubq_s32 (e, vdupq_n_s32 (1)), e);
  y = vaddq_f32 (jbm_4xf32_log2wc (vsubq_f32 (y, vdupq_n_f32 (1.f))),
                 vcvtq_f32_s32 (e));
  y = vbslq_f32 (vceqq_f32 (x, z), vdupq_n_f32 (-INFINITY), y);
  y = vbslq_f32 (vceqq_f32 (x, vdupq_n_f32 (INFINITY)), x, y);
  y = vbslq_f32 (vcltq_f32 (x, z), vdupq_n_f32 (NAN), y);
  return vbslq_f32 (vceqq_f32 (x, x), y, x);
}

/**
 * Function to calculate the function log(x) using jbm_4xf32_log2 (float32x4_t).
 *
 * \return function value (float32x4_t).
 */
static inline float32x4_t
jbm_4xf32_log (const float32x4_t x)     ///< float32x4_t vector.
{
  return vmulq_f32 (jbm_4xf32_log2 (x), vdupq_n_f32 (M_LN2f));
}

/**
 * Function to calculate the function log10(x) using jbm_4xf32_log2.
 *
 * \return function value (float32x4_t).
 */
static inline float32x4_t
jbm_4xf32_log10 (const float32x4_t x)   ///< float32x4_t vector.
{
  return vmulq_f32 (jbm_4xf32_log2 (x), vdupq_n_f32 (JBM_LOG10_2f));
}

/**
 * Function to calculate the function log2(1+x) from jbm_4xf32_log2wc and
 * jbm_4xf32_frexp (float32x4_t).
 *
 * \return function value (float32x4_t).
 */
static inline float32x4_t
jbm_4xf32_log2p1 (const float32x4_t x)  ///< float32x4_t vector.
{
  const float32x4_t v0 = vdupq_n_f32 (0.f);
  const float32x4_t v1 = vdupq_n_f32 (1.f);
  const uint32x4_t m_wc
    = vandq_u32 (vcgeq_f32 (x, vdupq_n_f32 (M_SQRT1_2f - 1.f)),
                 vcleq_f32 (x, vdupq_n_f32 (M_SQRT2f - 1.f)));
  const uint32x4_t m_ltm1 = vcltq_f32 (x, vdupq_n_f32 (-1.f));
  const uint32x4_t m_eqm1 = vceqq_f32 (x, vdupq_n_f32 (-1.f));
  const uint32x4_t m_inf = vceqq_f32 (x, vdupq_n_f32 (INFINITY));
  const uint32x4_t m_big = vcgtq_f32 (x, vdupq_n_f32 (0x1p24f));
  const float32x4_t u = vbslq_f32 (m_big, x, vaddq_f32 (v1, x));
  int32x4_t e;
  float32x4_t y = jbm_4xf32_frexp (u, &e);
  const uint32x4_t m_adj = vcltq_f32 (y, vdupq_n_f32 (M_SQRT1_2f));
  y = vbslq_f32 (m_adj, vaddq_f32 (y, y), y);
  e = vbslq_s32 (m_adj, vsubq_s32 (e, vdupq_n_s32 (1)), e);
  const float32x4_t arg = vbslq_f32 (m_wc, x, vsubq_f32 (y, v1));
  const float32x4_t ef = vbslq_f32 (m_wc, v0, vcvtq_f32_s32 (e));
  float32x4_t res = vaddq_f32 (jbm_4xf32_log2wc (arg), ef);
  res = vbslq_f32 (m_inf, vdupq_n_f32 (INFINITY), res);
  res = vbslq_f32 (m_eqm1, vdupq_n_f32 (-INFINITY), res);
  return
    vreinterpretq_f32_u32 (vorrq_u32 (vreinterpretq_u32_f32 (res), m_ltm1));
}

/**
 * Function to calculate the function log(1+x) from jbm_4xf32_log2p1
 * (float32x4_t).
 *
 * \return function value (float32x4_t).
 */
static inline float32x4_t
jbm_4xf32_log1p (const float32x4_t x)   ///< float32x4_t vector.
{
  return vmulq_n_f32 (jbm_4xf32_log2p1 (x), M_LN2f);
}

/**
 * Function to calculate the function log10(1+x) from jbm_4xf32_log2p1
 * (float32x4_t).
 *
 * \return function value (float32x4_t).
 */
static inline float32x4_t
jbm_4xf32_log10p1 (const float32x4_t x) ///< float32x4_t vector.
{
  return vmulq_n_f32 (jbm_4xf32_log2p1 (x), JBM_LOG10_2f);
}

/**
 * Function to calculate the function x^e with e an integer number
 * (float32x4_t).
 *
 * \return function value (float32x4_t) (float32x4_t).
 */
static inline float32x4_t
jbm_4xf32_pown (const float32x4_t x,    ///< float32x4_t vector.
                int e)          ///< exponent (int).
{
  float32x4_t f, xn;
  unsigned int i;
  f = vdupq_n_f32 (1.f);
  if (e < 0)
    {
      xn = vdivq_f32 (f, x);
      i = -(unsigned int) e;
    }
  else
    {
      xn = x;
      i = (unsigned int) e;
    }
  for (;;)
    {
      if (i & 1)
        f = vmulq_f32 (f, xn);
      i >>= 1;
      if (!i)
        break;
      xn = jbm_4xf32_sqr (xn);
    }
  return f;
}

/**
 * Function to calculate the function pow using the jbm_4xf32_exp2 and
 * jbm_4xf32_log2 functions (float32x4_t).
 *
 * \return function value (float32x4_t).
 */
static inline float32x4_t
jbm_4xf32_pow (const float32x4_t x,     ///< float32x4_t vector.
               const float32x4_t e)     ///< exponent (float32x4_t).
{
  return jbm_4xf32_exp2 (vmulq_f32 (e, jbm_4xf32_log2 (x)));
}

/**
 * Function to calculate the well-conditioned function tan(x) for x in
 * [-pi/4,pi/4].
 *
 * \return function value (float32x4_t).
 */
static inline float32x4_t
jbm_4xf32_tanwc (const float32x4_t x)
                 ///< float32x4_t vector \f$\in\left[-\pi/4,\pi/4\right]\f$.
{
  return vmulq_f32 (x, jbm_4xf32_rational_3_1 (jbm_4xf32_sqr (x), K_TANWC_F32));
}

/**
 * Function to calculate the well-conditioned functions sin(x) and cos(x) for
 * x in [-pi/4,pi/4] (float32x4_t).
 */
static inline void
jbm_4xf32_sincoswc (const float32x4_t x,
                    ///< float32x4_t vector \f$\in\left[-\pi/4,\pi/4\right]\f$.
                    float32x4_t *s,
                    ///< pointer to the sin function value (float32x4_t).
                    float32x4_t *c)
                    ///< pointer to the cos function value (float32x4_t).
{
  const float32x4_t x2 = jbm_4xf32_sqr (x);
  *s = vmulq_f32 (x, jbm_4xf32_polynomial_3 (x2, K_SINWC_F32));
  *c = jbm_4xf32_polynomial_3 (x2, K_COSWC_F32);
}

/**
 * Function to calculate reduction to \f$2\,\pi\f$ in trigonometric functions
 * (float32x4_t).
 *
 * \return reduced vector (float32x4_t).
 */
static inline float32x4_t
jbm_4xf32_trig (const float32x4_t x,    ///< float32x4_t vector.
                int32x4_t *q)   ///< quadrant (int32x4_t).
{
  const float32x4_t rf = vrndnq_f32 (vmulq_n_f32 (x, M_2_PIf));
  const uint32x4_t big = vcgtq_f32 (jbm_4xf32_abs (rf), vdupq_n_f32 (0x1p22f));
  const float32x4_t r = vbslq_f32 (big, vdupq_n_f32 (0.f), rf);
  *q = vcvtq_s32_f32 (r);
  const float32x4_t y = vfmsq_n_f32 (x, r, JBM_F32_PI_2_HI);
  return vfmsq_n_f32 (y, r, JBM_F32_PI_2_LO);
}

/**
 * Function to calculate the function sin(x) from jbm_4xf32_sincoswc
 * approximations (float32x4_t).
 *
 * \return function value (float32x4_t).
 */
static inline float32x4_t
jbm_4xf32_sin (const float32x4_t x)     ///< float32x4_t vector.
{
  float32x4_t s, c;
  int32x4_t q;
  uint32x4_t qu;
  jbm_4xf32_sincoswc (jbm_4xf32_trig (x, &q), &s, &c);
  qu = vreinterpretq_u32_s32 (q);
  return
    vbslq_f32
    (vceqq_f32 (jbm_4xf32_abs (x), vdupq_n_f32 (INFINITY)), vsubq_f32 (x, x),
     vreinterpretq_f32_u32
     (veorq_u32 (vreinterpretq_u32_f32 (vbslq_f32 (vtstq_u32 (qu,
                                                              vdupq_n_u32 (1u)),
                                                   c, s)),
                 vandq_u32 (vtstq_u32 (qu, vdupq_n_u32 (2u)),
                            vdupq_n_u32 (0x80000000u)))));
}

/**
 * Function to calculate the function cos(x) from jbm_4xf32_sincoswc
 * approximations (float32x4_t).
 *
 * \return function value (float32x4_t).
 */
static inline float32x4_t
jbm_4xf32_cos (const float32x4_t x)     ///< float32x4_t vector.
{
  const uint32x4_t v1 = vdupq_n_u32 (1u);
  float32x4_t s, c;
  int32x4_t q;
  uint32x4_t qu;
  jbm_4xf32_sincoswc (jbm_4xf32_trig (x, &q), &s, &c);
  qu = vreinterpretq_u32_s32 (q);
  return
    vbslq_f32
    (vceqq_f32 (jbm_4xf32_abs (x), vdupq_n_f32 (INFINITY)), vsubq_f32 (x, x),
     vreinterpretq_f32_u32
     (veorq_u32 (vreinterpretq_u32_f32 (vbslq_f32 (vtstq_u32 (qu, v1), s, c)),
                 vandq_u32 (vtstq_u32 (vaddq_u32 (qu, v1), vdupq_n_u32 (2u)),
                            vdupq_n_u32 (0x80000000u)))));
}

/**
 * Function to calculate the functions sin(x) and cos(x) from jbm_4xf32_sincoswc
 * approximations (float32x4_t).
 */
static inline void
jbm_4xf32_sincos (const float32x4_t x,
                  ///< float32x4_t vector \f$\in\left[-\pi/4,\pi/4\right]\f$.
                  float32x4_t *s,
                  ///< pointer to the sin function value (float32x4_t).
                  float32x4_t *c)
                  ///< pointer to the cos function value (float32x4_t).
{
  const uint32x4_t v1 = vdupq_n_u32 (1u);
  const uint32x4_t v2 = vdupq_n_u32 (2u);
  const uint32x4_t vs = vdupq_n_u32 (0x80000000u);
  const float32x4_t vnan = vsubq_f32 (x, x);
  const uint32x4_t is_inf
    = vceqq_f32 (jbm_4xf32_abs (x), vdupq_n_f32 (INFINITY));
  float32x4_t sr, cr;
  int32x4_t q;
  uint32x4_t qu, mo;
  jbm_4xf32_sincoswc (jbm_4xf32_trig (x, &q), &sr, &cr);
  qu = vreinterpretq_u32_s32 (q);
  mo = vtstq_u32 (qu, v1);
  *s = vbslq_f32
    (is_inf, vnan,
     vreinterpretq_f32_u32 (veorq_u32 (vreinterpretq_u32_f32 (vbslq_f32 (mo, cr,
                                                                         sr)),
                                       vandq_u32 (vtstq_u32 (qu, v2), vs))));
  *c = vbslq_f32
    (is_inf, vnan,
     vreinterpretq_f32_u32
     (veorq_u32 (vreinterpretq_u32_f32 (vbslq_f32 (mo, sr, cr)),
                 vandq_u32 (vtstq_u32 (vaddq_u32 (qu, v1), v2), vs))));
}

/**
 * Function to calculate the function tan(x) from jbm_4xf32_tanwc function
 * (float32x4_t).
 *
 * \return function value (float32x4_t).
 */
static inline float32x4_t
jbm_4xf32_tan (const float32x4_t x)     ///< float32x4_t vector.
{
  const int32x4_t v1 = vdupq_n_s32 (1);
  float32x4_t y;
  int32x4_t q;
  y = jbm_4xf32_tanwc (jbm_4xf32_trig (x, &q));
  y = vbslq_f32 (vceqq_s32 (vandq_s32 (q, v1), v1),
                 vdivq_f32 (vdupq_n_f32 (-1.f), y), y);
  return vbslq_f32 (vceqq_f32 (jbm_4xf32_abs (x), vdupq_n_f32 (INFINITY)),
                    vsubq_f32 (x, x), y);
}

/**
 * Function to calculate the well-conditioned function atan(x) for x in [-1,1]
 * (float32x4_t).
 *
 * \return function value (float32x4_t).
 */
static inline float32x4_t
jbm_4xf32_atanwc (const float32x4_t x)
                  ///< float32x4_t vector \f$\in\left[-1,1\right]\f$.
{
  return
    vmulq_f32 (x, jbm_4xf32_rational_4_2 (jbm_4xf32_sqr (x), K_ATANWC_F32));
}

/**
 * Function to calculate the function atan(x) using the jbm_4xf32_atanwc
 * function (float32x4_t).
 *
 * \return function value (in [-pi/2,pi/2]) (float32x4_t).
 */
static inline float32x4_t
jbm_4xf32_atan (const float32x4_t x)    ///< float32x4_t vector.
{
  float32x4_t f, ax;
  uint32x4_t m;
  ax = jbm_4xf32_abs (x);
  m = vcgtq_f32 (ax, vdupq_n_f32 (1.f));
  ax = vbslq_f32 (m, jbm_4xf32_reciprocal (ax), ax);
  f = jbm_4xf32_atanwc (ax);
  f = vbslq_f32 (m, vsubq_f32 (vdupq_n_f32 (M_PI_2f), f), f);
  return jbm_4xf32_copysign (f, x);
}

/**
 * Function to calculate the function atan2(y,x) using the jbm_4xf32_atan
 * function (float32x4_t).
 *
 * \return function value (in [-pi,pi]) (float32x4_t).
 */
static inline float32x4_t
jbm_4xf32_atan2 (const float32x4_t y,   ///< float32x4_t y component.
                 const float32x4_t x)   ///< float32x4_t x component.
{
  const uint32x4_t sx
    = vreinterpretq_u32_s32 (vshrq_n_s32 (vreinterpretq_s32_f32 (x), 31));
  const float32x4_t f = jbm_4xf32_atan (vdivq_f32 (y, x));
  const float32x4_t g
    = vaddq_f32 (f, jbm_4xf32_copysign (vdupq_n_f32 (M_PIf), y));
  return vbslq_f32 (sx, g, f);
}

/**
 * Function to calculate the function asin(x) using the jbm_4xf32_atan function
 * (float32x4_t).
 *
 * \return function value (float32x4_t in [-pi/2,pi/2]).
 */
static inline float32x4_t
jbm_4xf32_asin (const float32x4_t x)    ///< float32x4_t vector.
{
  return
    jbm_4xf32_atan (vdivq_f32
                    (x, vsqrtq_f32 (vfmsq_f32 (vdupq_n_f32 (1.f), x, x))));
}

/**
 * Function to calculate the function acos(x) using the jbm_4xf32_atan function
 * (float32x4_t).
 *
 * \return function value (in [0,pi]) (float32x4_t).
 */
static inline float32x4_t
jbm_4xf32_acos (const float32x4_t x)    ///< float32x4_t vector.
{
  const float32x4_t k1 = vdupq_n_f32 (1.f);
  return
    jbm_4xf32_dbl
    (jbm_4xf32_atan (vsqrtq_f32 (vdivq_f32 (vsubq_f32 (k1, x),
                                            vaddq_f32 (k1, x)))));
}

/**
 * Function to calculate the function sinh(x) of a float32x4_t vector.
 *
 * \return function value (float32x4_t).
 */
static inline float32x4_t
jbm_4xf32_sinh (const float32x4_t x)    ///< float32x4_t vector.
{
  const float32x4_t ax = jbm_4xf32_abs (x);
  const float32x4_t f = jbm_4xf32_expm1wc (ax);
  const float32x4_t h = jbm_4xf32_exp (vsubq_f32 (ax, vdupq_n_f32 (M_LN2f)));
  return
    jbm_4xf32_copysign
    (vbslq_f32 (vcltq_f32 (ax, vdupq_n_f32 (0.5f * M_LN2f)),
                vmulq_n_f32 (vaddq_f32 (f,
                                        vdivq_f32 (f,
                                                   vaddq_f32 (vdupq_n_f32 (1.f),
                                                              f))), 0.5f),
                vsubq_f32 (h, vdivq_f32 (vdupq_n_f32 (0.25f), h))), x);
}

/**
 * Function to calculate the function cosh(x).
 *
 * \return function value (float32x4_t).
 */
static inline float32x4_t
jbm_4xf32_cosh (const float32x4_t x)    ///< float32x4_t number.
{
  const float32x4_t h
    = jbm_4xf32_exp (vsubq_f32 (jbm_4xf32_abs (x), vdupq_n_f32 (M_LN2f)));
  return vaddq_f32 (h, vdivq_f32 (vdupq_n_f32 (0.25f), h));
}

/**
 * Function to calculate the function tanh(x).
 *
 * \return function value (float32x4_t).
 */
static inline float32x4_t
jbm_4xf32_tanh (const float32x4_t x)    ///< float32x4_t number.
{
  const float32x4_t x2 = jbm_4xf32_dbl (x);
  float32x4_t f = jbm_4xf32_expm1 (x2);
  f = vdivq_f32 (f, vaddq_f32 (f, vdupq_n_f32 (2.f)));
  f = vbslq_f32 (vcgtq_f32 (x2, vdupq_n_f32 (JBM_FLT_MAX_E_EXP)),
                 vdupq_n_f32 (1.f), f);
  return vbslq_f32 (vcltq_f32 (x2, vdupq_n_f32 (-JBM_FLT_MAX_E_EXP)),
                    vdupq_n_f32 (-1.f), f);
}

/**
 * Function to calculate the function asinh(x) (float32x4_t).
 *
 * \return function value (float32x4_t).
 */
static inline float32x4_t
jbm_4xf32_asinh (const float32x4_t x)   ///< float32x4_t vector.
{
  const float32x4_t ax = jbm_4xf32_abs (x);
  const float32x4_t v1 = vdupq_n_f32 (1.f);
  const float32x4_t ax2 = jbm_4xf32_sqr (ax);
  const float32x4_t d = vaddq_f32 (vsqrtq_f32 (vaddq_f32 (ax2, v1)), v1);
  const float32x4_t num = vaddq_f32 (ax, vdivq_f32 (ax2, d));
  const uint32x4_t big = vcgtq_f32 (ax, vdupq_n_f32 (0x1p16f));
  const float32x4_t y_norm = jbm_4xf32_log1p (num);
  const float32x4_t y_big
    = vaddq_f32 (jbm_4xf32_log (ax), vdupq_n_f32 (M_LN2f));
  const float32x4_t y = vbslq_f32 (big, y_big, y_norm);
  return jbm_4xf32_copysign (y, x);
}

/**
 * Function to calculate the function acosh(x) (float32x4_t).
 *
 * \return function value (float32x4_t).
 */
static inline float32x4_t
jbm_4xf32_acosh (const float32x4_t x)   ///< float32x4_t vector.
{
  const float32x4_t v1 = vdupq_n_f32 (1.f);
  const float32x4_t x1 = vsubq_f32 (x, v1);
  const float32x4_t rad = vmaxq_f32 (vfmaq_f32 (x1, x1, x), vdupq_n_f32 (0.f));
  const float32x4_t num = vaddq_f32 (x1, vsqrtq_f32 (rad));
  const uint32x4_t big = vcgtq_f32 (x, vdupq_n_f32 (0x1p16f));
  const uint32x4_t lt1 = vcltq_f32 (x, v1);
  float32x4_t y = jbm_4xf32_log1p (num);
  const float32x4_t y_big = vaddq_f32 (jbm_4xf32_log (x), vdupq_n_f32 (M_LN2f));
  y = vbslq_f32 (big, y_big, y);
  return vreinterpretq_f32_u32 (vorrq_u32 (vreinterpretq_u32_f32 (y), lt1));
}

/**
 * Function to calculate the function atanh(x) using jbm_4xf32_log1p and
 * jbm_4xf32_copysign (float32x4_t).
 *
 * \return function value (float32x4_t).
 */
static inline float32x4_t
jbm_4xf32_atanh (const float32x4_t x)   ///< float32x4_t vector.
{
  const float32x4_t ax = jbm_4xf32_abs (x);
  const float32x4_t v1 = vdupq_n_f32 (1.f);
  const float32x4_t y
    = vmulq_n_f32 (jbm_4xf32_log1p (vdivq_f32 (vaddq_f32 (ax, ax),
                                               vsubq_f32 (v1, ax))), 0.5f);
  return vbslq_f32 (vcgtq_f32 (ax, v1), vdupq_n_f32 (NAN),
                    jbm_4xf32_copysign (y, x));
}

/**
 * Function to calculate the well-conditioned function erf(x) for x in
 * [-1,1] (float32x4_t).
 *
 * \return function value (float32x4_t).
 */
static inline float32x4_t
jbm_4xf32_erfwc (const float32x4_t x)
                 ///< float32x4_t vector \f$\in\left[-1,1\right]\f$.
{
  return vmulq_f32 (x, jbm_4xf32_polynomial_5 (jbm_4xf32_sqr (x), K_ERFWC_F32));
}

/**
 * Function to calculate the well-conditioned function erfc(x) for
 * \f$x\in[1,\infty]\f$ (float32x4_t).
 *
 * \return function value (float32x4_t).
 */
static inline float32x4_t
jbm_4xf32_erfcwc (const float32x4_t x)
                  ///< float32x4_t vector \f$\in\left[1,\infty\right]\f$.
{
  float32x4_t f, x2;
  x2 = jbm_4xf32_sqr (x);
  f = vmulq_f32 (jbm_4xf32_rational_7_4 (jbm_4xf32_reciprocal (x),
                                         K_ERFCWC_F32),
                 vdivq_f32 (x, jbm_4xf32_exp (x2)));
  return vbslq_f32 (vcgtq_f32 (x, vdupq_n_f32 (K_ERFC_MAX_F32)),
                    vdupq_n_f32 (0.f), f);

}

/**
 * Function to calculate the function erf(x) using jbm_4xf32_erfwc and
 * jbm_4xf32_erfcwc (float32x4_t).
 *
 * \return function value (float32x4_t).
 */
static inline float32x4_t
jbm_4xf32_erf (const float32x4_t x)     ///< float32x4_t vector.
{
  const float32x4_t u = vdupq_n_f32 (1.f);
  float32x4_t ax, f;
  ax = jbm_4xf32_abs (x);
  f = jbm_4xf32_copysign (vsubq_f32 (u, jbm_4xf32_erfcwc (ax)), x);
  return vbslq_f32 (vcltq_f32 (ax, u), jbm_4xf32_erfwc (x), f);

}

/**
 * Function to calculate the function erfc(x) using jbm_4xf32_erfwc and
 * jbm_4xf32_erfcwc (float32x4_t).
 *
 * \return function value (float32x4_t).
 */
static inline float32x4_t
jbm_4xf32_erfc (const float32x4_t x)    ///< float32x4_t vector.
{
  const float32x4_t ax = jbm_4xf32_abs (x);
  const float32x4_t u = vdupq_n_f32 (1.f);
  const float32x4_t yc = jbm_4xf32_erfcwc (ax);
  return vbslq_f32 (vcgtq_f32 (ax, u),
                    vbslq_f32 (vcltq_f32 (x, vdupq_n_f32 (0.f)),
                               vsubq_f32 (vdupq_n_f32 (2.f), yc), yc),
                    vsubq_f32 (u, jbm_4xf32_erfwc (x)));
}

/**
 * Function to check small float32x4_t vectors.
 *
 * \return 1 on small number, 0 otherwise.
 */
static inline uint32x4_t
jbm_4xf32_small (const float32x4_t x)   ///< float32x4_t vector.
{
  return vcltq_f32 (jbm_4xf32_abs (x), vdupq_n_f32 (FLT_EPSILON));
}

/**
 * Function to calculate the float32x4_t vector with the components with lower
 * module in the [a, b] interval.
 * \f$\mathrm{modmin}(a, b)=\left\{\begin{array}{lc}
 * 0, & a\cdot b\le 0;\\
 * a, & a,b\ne 0,\;|a|<|b|;\\
 * b, & a,b\ne 0,\;|a|\ge|b|;
 * \end{array}\right.\f$.
 *
 * \return modmin float32x4_t vector.
 */
static inline float32x4_t
jbm_4xf32_modmin (const float32x4_t a,  ///< 1st float64x2_t vector.
                  const float32x4_t b)  ///< 2nd float64x2_t vector.
{
  float32x4_t aa, ab, y, z;
  z = vdupq_n_f32 (0.f);
  ab = vmulq_f32 (a, b);
  y = vbslq_f32 (vclezq_f32 (ab), z, a);
  aa = jbm_4xf32_abs (y);
  ab = jbm_4xf32_abs (b);
  return vbslq_f32 (vcgtq_f32 (aa, ab), b, y);
}

/**
 * Function to interchange 2 float32x4_t vectors.
 */
static inline void
jbm_4xf32_change (float32x4_t *restrict a,
///< 1st float32x4_t vector pointer.
                  float32x4_t *restrict b)
///< 2nd float32x4_t vector pointer.
{
  float32x4_t c;
  JB_CHANGE (*a, *b, c);
}

/**
 * Function to perform an extrapolation between 2 float32x4_t vectors of 2D points.
 *
 * \return float32x4_t vector of y-coordinates of the extrapolated points.
 */
static inline float32x4_t
jbm_4xf32_extrapolate (const float32x4_t x,
///< float32x4_t vector of x-coordinates of the extrapolated points.
                       const float32x4_t x1,
///< float32x4_t vector of x-coordinates of the 1st points.
                       const float32x4_t x2,
///< float32x4_t vector of x-coordinates of the 2nd points.
                       const float32x4_t y1,
///< float32x4_t vector of y-coordinates of the 1st points.
                       const float32x4_t y2)
///< float32x4_t vector of y-coordinates of the 2nd points.
{
  return vmlaq_f32 (y1, vsubq_f32 (x, x1), vdivq_f32 (vsubq_f32 (y2, y1),
                                                      vsubq_f32 (x2, x1)));
}

/**
 * Function to perform an interpolation between 2 float32x4_t vectors of 2D
 * points.
 *
 * \return float32x4_t vector of y-coordinates of the interpolated points.
 */
static inline float32x4_t
jbm_4xf32_interpolate (const float32x4_t x,
///< float32x4_t vector of x-coordinates of the interpolated points.
                       const float32x4_t x1,
///< float32x4_t vector of x-coordinates of the 1st points.
                       const float32x4_t x2,
///< float32x4_t vector of x-coordinates of the 2nd points.
                       const float32x4_t y1,
///< float32x4_t vector of y-coordinates of the 1st points.
                       const float32x4_t y2)
///< float32x4_t vector of y-coordinates of the 2nd points.
{
  float32x4_t k;
  k = jbm_4xf32_extrapolate (x, x1, x2, y1, y2);
  k = vbslq_f32 (vcgtq_f32 (x, x1), k, y1);
  return vbslq_f32 (vcltq_f32 (x, x2), k, y2);
}

/**
 * Function to calculate the length of a float32x4_t vector of 2D segments.
 *
 * \return float32x4_t vector of segment lengths.
 */
static inline float32x4_t
jbm_4xf32_v2_length (const float32x4_t x1,
///< float32x4_t vector of x-coordinates of the 1st points defining the segment.
                     const float32x4_t y1,
///< float32x4_t vector of y-coordinates of the 1st points defining the segment.
                     const float32x4_t x2,
///< float32x4_t vector of x-coordinates of the 2nd points defining the segment.
                     const float32x4_t y2)
///< float32x4_t vector of y-coordinates of the 2nd points defining the segment.
{
  return jbm_4xf32_hypot (vsubq_f32 (x2, x1), vsubq_f32 (y2, y1));
}

/**
 * Function to calculate the length of a float32x4_t vector of 3D segments.
 *
 * \return float32x4_t vector of segment lengths.
 */
static inline float32x4_t
jbm_4xf32_v3_length (const float32x4_t x1,
///< float32x4_t vector of x-coordinates of the 1st points defining the
///< segments.
                     const float32x4_t y1,
///< float32x4_t vector of y-coordinates of the 1st points defining the
///< segments.
                     const float32x4_t z1,
///< float32x4_t vector of z-coordinates of the 1st points defining the
///< segments.
                     const float32x4_t x2,
///< float32x4_t vector of x-coordinates of the 2nd points defining the
///< segments.
                     const float32x4_t y2,
///< float32x4_t vector of y-coordinates of the 2nd points defining the
///< segments.
                     const float32x4_t z2)
///< float32x4_t vector of z-coordinates of the 2nd points defining the
///< segments.
{
  float32x4_t dx, dy, dz;
  dx = jbm_4xf32_sqr (vsubq_f32 (x2, x1));
  dy = vsubq_f32 (y2, y1);
  dy = vmlaq_f32 (dx, dy, dy);
  dz = vsubq_f32 (z2, z1);
  return vsqrtq_f32 (vmlaq_f32 (dy, dz, dz));
}

/**
 * Function to calculate the solution of a float32x4_t vector of reduced quadratic
 * equations in an interval \f$\left[x_1,x_2\right]\f$ in the form
 * \f$x^2+a\,x+b=0\f$.
 *
 * \return float32x4_t vector of solution values.
 */
static inline float32x4_t
jbm_solve_quadratic_reduced_4xf32 (float32x4_t a,
///< float32x4_t vector of 1st order coefficient of the equations.
                                   float32x4_t b,
///< float32x4_t vector of 0th order coefficient of the equations.
                                   const float32x4_t x1,
///< float32x4_t vector of left limits of the solution intervals.
                                   const float32x4_t x2)
///< float32x4_t vector of right limits of the solution intervals.
{
  float32x4_t k1, k2;
  k1 = vdupq_n_f32 (-0.5f);
  a = vmulq_f32 (a, k1);
  b = vsqrtq_f32 (vsubq_f32 (jbm_4xf32_sqr (a), b));
  k1 = vaddq_f32 (a, b);
  k2 = vsubq_f32 (a, b);
  k1 = vbslq_f32 (vcltq_f32 (k1, x1), k2, k1);
  return vbslq_f32 (vcgtq_f32 (k1, x2), k2, k1);
}

/**
 * Function to calculate the solution of a float32x4_t vector of quadratic equations
 * in an interval \f$\left[x_1,x_2\right]\f$ in the form \f$a\,x^2+b\,x+c=0\f$.
 *
 * \return float32x4_t vector of solution values.
 */
static inline float32x4_t
jbm_4xf32_solve_quadratic (const float32x4_t a,
///< float32x4_t vector of 2nd order coefficient of the equations.
                           const float32x4_t b,
///< float32x4_t vector of 1st order coefficient of the equations.
                           const float32x4_t c,
///< float32x4_t vector of 0th order coefficient of the equations.
                           const float32x4_t x1,
///< float32x4_t vector of left limits of the solution intervals.
                           const float32x4_t x2)
///< float32x4_t vector of right limits of the solution intervals.
{
  float32x4_t k1, k2;
  k1 = jbm_solve_quadratic_reduced_4xf32 (vdivq_f32 (b, a), vdivq_f32 (c, a),
                                          x1, x2);
  k2 = vdivq_f32 (jbm_4xf32_opposite (c), b);
  return vbslq_f32 (jbm_4xf32_small (a), k2, k1);
}

/**
 * Function to calculate the solution of a float32x4_t vector of reduced cubic
 * equations in an interval \f$\left[x_1,x_2\right]\f$ in the form
 * \f$x^3+a\,x^2+b\,x+c=0\f$.
 *
 * \return float32x4_t vector of solution values.
 */
static inline float32x4_t
jbm_4xf32_solve_cubic_reduced (const float32x4_t a,
///< float32x4_t vector of 2nd order coefficient of the equations.
                               const float32x4_t b,
///< float32x4_t vector of 1st order coefficient of the equations.
                               const float32x4_t c,
///< float32x4_t vector of 0th order coefficient of the equations.
                               const float32x4_t x1,
///< float32x4_t vector of left limits of the solution intervals.
                               const float32x4_t x2)
///< float32x4_t vector of right limits of the solution intervals.
{
  const float32x4_t v0 = vdupq_n_f32 (0.f);
  const float32x4_t v1 = vdupq_n_f32 (1.f);
  const float32x4_t vm1 = vdupq_n_f32 (-1.f);
  const float32x4_t v2pi3 = vdupq_n_f32 (2.f * M_PIf / 3.f);
  const float32x4_t a3 = vmulq_n_f32 (a, 1.f / 3.f);
  const float32x4_t a3_2 = jbm_4xf32_sqr (a3);
  const float32x4_t k1 = vsubq_f32 (vmulq_n_f32 (b, 1.f / 3.f), a3_2);
  const float32x4_t k0
    = vsubq_f32 (vmulq_n_f32 (vfmaq_f32 (vnegq_f32 (c), b, a3), 0.5f),
                 vmulq_f32 (a3, a3_2));
  const float32x4_t k2 = vfmaq_f32 (vmulq_f32 (k0, k0), k1, jbm_4xf32_sqr (k1));
  const uint32x4_t m_trig = vcltq_f32 (k2, v0);
  float32x4_t l1 = vsqrtq_f32 (vmaxq_f32 (jbm_4xf32_opposite (k1), v0));
  float32x4_t ratio = vdivq_f32 (k0, vmulq_f32 (l1, jbm_4xf32_sqr (l1)));
  ratio = vmaxq_f32 (vminq_f32 (ratio, v1), vm1);
  const float32x4_t l0 = vmulq_n_f32 (jbm_4xf32_acos (ratio), 1.f / 3.f);
  l1 = jbm_4xf32_dbl (l1);
  const float32x4_t r0 = vsubq_f32 (vmulq_f32 (l1, jbm_4xf32_cos (l0)), a3);
  const float32x4_t r1
    = vsubq_f32 (vmulq_f32 (l1, jbm_4xf32_cos (vaddq_f32 (l0, v2pi3))), a3);
  float32x4_t l4
    = vbslq_f32 (vorrq_u32 (vcltq_f32 (r0, x1), vcgtq_f32 (r0, x2)), r1, r0);
  const float32x4_t r2
    = vsubq_f32 (vmulq_f32 (l1, jbm_4xf32_cos (vsubq_f32 (l0, v2pi3))), a3);
  l4 = vbslq_f32 (vorrq_u32 (vcltq_f32 (l4, x1), vcgtq_f32 (l4, x2)), r2, l4);
  const float32x4_t s = vsqrtq_f32 (vmaxq_f32 (k2, v0));
  float32x4_t u = jbm_4xf32_cbrt (vaddq_f32 (jbm_4xf32_abs (k0), s));
  u = jbm_4xf32_copysign (u, k0);
  const uint32x4_t u_eq0 = vceqq_f32 (u, v0);
  const float32x4_t v = vbslq_f32 (u_eq0, v0, vdivq_f32 (k1, u));
  const float32x4_t l5 = vsubq_f32 (vsubq_f32 (u, v), a3);
  return vbslq_f32 (m_trig, l4, l5);
}

/**
 * Function to calculate the solution of a float32x4_t vector of cubic equations in
 * an interval \f$\left[x_1,x_2\right]\f$ in the form
 * \f$a\,x^3+b\,x^2+c\,x+d=0\f$.
 *
 * \return float32x4_t vector of solution values.
 */
static inline float32x4_t
jbm_4xf32_solve_cubic (float32x4_t a,
///< float32x4_t vector of 3rd order coefficient of the equations.
                       float32x4_t b,
///< float32x4_t vector of 2nd order coefficient of the equations.
                       float32x4_t c,
///< float32x4_t vector of 1st order coefficient of the equations.
                       float32x4_t d,
///< float32x4_t vector of 0th order coefficient of the equations.
                       float32x4_t x1,
///< float32x4_t vector of left limits of the solution intervals.
                       float32x4_t x2)
///< float32x4_t vector of right limits of the solution intervals.
{
  return
    vbslq_f32 (jbm_4xf32_small (a),
               jbm_4xf32_solve_quadratic (b, c, d, x1, x2),
               jbm_4xf32_solve_cubic_reduced (vdivq_f32 (b, a),
                                              vdivq_f32 (c, a),
                                              vdivq_f32 (d, a), x1, x2));

}

/**
 * Function to calculate the total (1st order upwind) flux limiter:
 * \f$\psi\left(d_1,\,d_2\right)=0\f$ (float32x4_t).
 *
 * \return flux limiter function value.
 */
static inline float32x4_t
jbm_4xf32_flux_limiter_total (const float32x4_t d1 __attribute__((unused)),
                              ///< 1st flux limiter function parameter.
                              const float32x4_t d2 __attribute__((unused)))
  ///< 2nd flux limiter function parameter.
{
  return vdupq_n_f32 (0.f);
}

/**
 * Function to calculate the null (2nd order upwind) flux limiter:
 * \f$\psi\left(d_1,\,d_2\right)=1\f$ (float32x4_t).
 *
 * \return flux limiter function value.
 */
static inline float32x4_t
jbm_4xf32_flux_limiter_null (const float32x4_t d1 __attribute__((unused)),
                             ///< 1st flux limiter function parameter.
                             const float32x4_t d2 __attribute__((unused)))
  ///< 2nd flux limiter function parameter.
{
  return vdupq_n_f32 (1.f);
}

/**
 * Function to calculate the centred (2nd order centred) flux limiter:
 * \f$\psi\left(d_1,\,d_2\right)=\frac{d_1}{d_2}\f$ (float32x4_t).
 *
 * \return flux limiter function value.
 */
static inline float32x4_t
jbm_4xf32_flux_limiter_centred (const float32x4_t d1,
                                ///< 1st flux limiter function parameter.
                                const float32x4_t d2)
                              ///< 2nd flux limiter function parameter.
{
  return vbslq_f32 (jbm_4xf32_small (d2),
                    vdupq_n_f32 (0.f), vdivq_f32 (d1, d2));

}

/**
 * Function to calculate the superbee flux limiter:
 * \f$\psi\left(d_1,\,d_2\right)=\max\left[0,\,
 * \min\left(1,\,\frac{2\,d_1}{d_2}\right),\,
 * \min\left(2,\,\frac{d_1}{d_2}\right)\right]\f$ (float32x4_t).
 *
 * \return flux limiter function value.
 */
static inline float32x4_t
jbm_4xf32_flux_limiter_superbee (const float32x4_t d1,
                                 ///< 1st flux limiter function parameter.
                                 const float32x4_t d2)
                               ///< 2nd flux limiter function parameter.
{
  float32x4_t r;
  r = vdivq_f32 (d1, d2);
  r = vmaxq_f32 (vminq_f32 (jbm_4xf32_dbl (r), vdupq_n_f32 (1.f)),
                 vminq_f32 (r, vdupq_n_f32 (2.f)));
  return vbslq_f32 (vcgtq_f32 (vmulq_f32 (d1, d2), vdupq_n_f32 (FLT_EPSILON)),
                    r, vdupq_n_f32 (0.f));
}

/**
 * Function to calculate the minmod flux limiter:
 * \f$\psi\left(d_1,\,d_2\right)=\max\left[0,\,
 * \min\left(1,\,\frac{d_1}{d_2}\right)\right]\f$ (float32x4_t).
 *
 * \return flux limiter function value.
 */
static inline float32x4_t
jbm_4xf32_flux_limiter_minmod (const float32x4_t d1,
                               ///< 1st flux limiter function parameter.
                               const float32x4_t d2)
                             ///< 2nd flux limiter function parameter.
{
  float32x4_t r;
  r = vminq_f32 (vdivq_f32 (d1, d2), vdupq_n_f32 (1.f));
  return vbslq_f32 (vcgtq_f32 (vmulq_f32 (d1, d2), vdupq_n_f32 (FLT_EPSILON)),
                    r, vdupq_n_f32 (0.f));
}

/**
 * Function to calculate the van Leer flux limiter:
 * \f$\psi\left(d_1,\,d_2\right)=
 * \frac{\frac{d_1}{d_2}+\left|\frac{d_1}{d_2}\right|}
 * {1+\left|\frac{d_1}{d_2}\right|}\f$ (float32x4_t).
 *
 * \return flux limiter function value.
 */
static inline float32x4_t
jbm_4xf32_flux_limiter_VanLeer (const float32x4_t d1,
                                ///< 1st flux limiter function parameter.
                                const float32x4_t d2)
                              ///< 2nd flux limiter function parameter.
{
  float32x4_t r, k;
  r = vdivq_f32 (d1, d2);
  k = jbm_4xf32_abs (r);
  r = vdivq_f32 (vaddq_f32 (r, k), vaddq_f32 (vdupq_n_f32 (1.f), k));
  return vbslq_f32 (vcgtq_f32 (vmulq_f32 (d1, d2), vdupq_n_f32 (FLT_EPSILON)),
                    r, vdupq_n_f32 (0.f));
}

/**
 * Function to calculate the van Albada flux limiter:
 * \f$\psi\left(d_1,\,d_2\right)=\frac{\frac{d_1}{d_2}+\frac{d_1^2}{d_2^2}}
 * {1+\frac{d_1^2}{d_2^2}}\f$ (float32x4_t).
 *
 * \return flux limiter function value.
 */
static inline float32x4_t
jbm_4xf32_flux_limiter_VanAlbada (const float32x4_t d1,
                                  ///< 1st flux limiter function parameter.
                                  const float32x4_t d2)
                                ///< 2nd flux limiter function parameter.
{
  float32x4_t r, k;
  r = vdivq_f32 (d1, d2);
  k = jbm_4xf32_sqr (r);
  r = vdivq_f32 (vaddq_f32 (r, k), vaddq_f32 (vdupq_n_f32 (1.f), k));
  return vbslq_f32 (vcgtq_f32 (vmulq_f32 (d1, d2), vdupq_n_f32 (FLT_EPSILON)),
                    r, vdupq_n_f32 (0.f));
}

/**
 * Function to calculate the minsuper flux limiter:
 * \f$\psi\left(d_1,\,d_2\right)=\max\left[0,\,
 * \min\left(2,\,\frac{d_1}{d_2}\right)\right]\f$ (float32x4_t).
 *
 * \return flux limiter function value.
 */
static inline float32x4_t
jbm_4xf32_flux_limiter_minsuper (const float32x4_t d1,
                                 ///< 1st flux limiter function parameter.
                                 const float32x4_t d2)
                               ///< 2nd flux limiter function parameter.
{
  float32x4_t r;
  r = vminq_f32 (vdivq_f32 (d1, d2), vdupq_n_f32 (2.f));
  return vbslq_f32 (vcgtq_f32 (vmulq_f32 (d1, d2), vdupq_n_f32 (FLT_EPSILON)),
                    r, vdupq_n_f32 (0.f));
}

/**
 * Function to calculate the supermin flux limiter:
 * \f$\psi\left(d_1,\,d_2\right)=\max\left[0,\,
 * \min\left(1,\,\frac{2\,d_1}{d_2}\right)\right]\f$ (float32x4_t).
 *
 * \return flux limiter function value.
 */
static inline float32x4_t
jbm_4xf32_flux_limiter_supermin (const float32x4_t d1,
                                 ///< 1st flux limiter function parameter.
                                 const float32x4_t d2)
                                 ///< 2nd flux limiter function parameter.
{
  float32x4_t r;
  r = vdivq_f32 (d1, d2);
  r = vminq_f32 (jbm_4xf32_dbl (r), vdupq_n_f32 (1.f));
  return vbslq_f32 (vcgtq_f32 (vmulq_f32 (d1, d2), vdupq_n_f32 (FLT_EPSILON)),
                    r, vdupq_n_f32 (0.f));
}

/**
 * Function to calculate the monotonized central flux limiter:
 * \f$\psi\left(d_1,\,d_2\right)=\max\left[0,\,
 * \min\left(2,\,\frac{1+\frac{d_1}{d_2}}{2},\,\frac{2\,d_1}{d_2}\right)
 * \right]\f$ (float32x4_t).
 *
 * \return flux limiter function value.
 */
static inline float32x4_t
jbm_4xf32_flux_limiter_monotonized_central (const float32x4_t d1,
///< 1st flux limiter function parameter.
                                            const float32x4_t d2)
///< 2nd flux limiter function parameter.
{
  const float32x4_t r = vdivq_f32 (d1, d2);
  float32x4_t rm
    = vmulq_f32 (vdupq_n_f32 (0.5f), vaddq_f32 (r, vdupq_n_f32 (1.f)));
  rm = vbslq_f32 (vcltq_f32 (r, vdupq_n_f32 (3.f)), rm, vdupq_n_f32 (2.f));
  rm = vbslq_f32 (vcltq_f32 (r, vdupq_n_f32 (1.f / 3.f)),
                  jbm_4xf32_dbl (r), rm);
  return vbslq_f32 (vcgtq_f32 (vmulq_f32 (d1, d2), vdupq_n_f32 (FLT_EPSILON)),
                    rm, vdupq_n_f32 (0.f));
}

/**
 * Function to calculate the mean flux limiter:
 * \f$\psi\left(d_1,\,d_2\right)=\frac{1+\frac{d_1}{d_2}}{2}\f$ (float32x4_t).
 *
 * \return flux limiter function value (float32x4_t).
 */
static inline float32x4_t
jbm_4xf32_flux_limiter_mean (const float32x4_t d1,
                             ///< 1st flux limiter function parameter.
                             const float32x4_t d2)
                             ///< 2nd flux limiter function parameter.
{
  const float32x4_t r
    = vmulq_n_f32 (vaddq_f32 (vdivq_f32 (d1, d2), vdupq_n_f32 (1.f)), 0.5f);
  return vbslq_f32 (jbm_4xf32_small (d2), vdupq_n_f32 (0.f), r);
}

/**
 * Function to do a flux limiter function (float32x4_t).
 *
 * \return flux limiter function value.
 */
static inline float32x4_t
jbm_4xf32_flux_limiter (const float32x4_t d1,
                        ///< 1st flux limiter function parameter.
                        const float32x4_t d2,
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
 * defined in an interval (float32x4_t).
 *
 * \return float32x4_t vector of integral values.
 */
static inline float32x4_t
jbm_4xf32_integral (float32x4_t (*f) (float32x4_t),
                    ///< pointer to the function to integrate.
                    const float32x4_t x1,       ///< left limit of the interval.
                    const float32x4_t x2)       ///< right limit of the interval.
{
  const float32x4_t h = vdupq_n_f32 (0.5f);
  const float32x4_t dx = vmulq_f32 (h, vsubq_f32 (x2, x1));
  const float32x4_t x = vmulq_f32 (h, vaddq_f32 (x2, x1));
  float32x4_t k = vmulq_f32 (vdupq_n_f32 (JBM_INTEGRAL_GAUSS_A_F32[0]), f (x));
#if JBM_INTEGRAL_GAUSS_N > 1
  float32x4_t k2, f1, f2;
  unsigned int i;
  for (i = JBM_INTEGRAL_GAUSS_N; --i > 0;)
    {
      k2 = vmulq_f32 (vdupq_n_f32 (JBM_INTEGRAL_GAUSS_B_F32[i]), dx);
      f1 = f (vsubq_f32 (x, k2));
      f2 = f (vaddq_f32 (x, k2));
      k = vmlaq_f32 (k, vdupq_n_f32 (JBM_INTEGRAL_GAUSS_A_F32[i]),
                     vaddq_f32 (f1, f2));
    }
#endif
  return vmulq_f32 (k, dx);
}

#define jbm_2xf64_reduce_add vaddvq_f64
#define jbm_2xf64_reduce_max vmaxvq_f64
#define jbm_2xf64_reduce_min vminvq_f64

/**
 * Function to calculate the maximum and minimum reduction value of a
 * float64x2_t vector.
 */
static inline void
jbm_2xf64_reduce_maxmin (const float64x2_t x,   ///< float64x2_t vector.
                         float *max,
                         ///< pointer to the maximum value (float).
                         float *min)
                         ///< pointer to the minimum value (float).
{
  *max = vmaxvq_f64 (x);
  *min = vminvq_f64 (x);
}

/**
 * Function to calculate the additive inverse value of a float64x2_t vector.
 *
 * \return negative value vector (float64x2_t).
 */
static inline float64x2_t
jbm_2xf64_opposite (const float64x2_t x)        ///< float64x2_t vector.
{
  return vnegq_f64 (x);
}

/**
 * Function to calculate the multiplicative inverse value of a float64x2_t vector.
 *
 * \return reciprocal value vector (float64x2_t).
 */
static inline float64x2_t
jbm_2xf64_reciprocal (const float64x2_t x)      ///< float64x2_t vector.
{
  return vdivq_f64 (vdupq_n_f64 (1.), x);
}

/**
 * Function to calculate the double of a float64x2_t vector.
 *
 * \return float64x2_t double.
 */
static inline float64x2_t
jbm_2xf64_dbl (const float64x2_t x)     ///< float64x2_t vector.
{
  return vaddq_f64 (x, x);
}

/**
 * Function to calculate the square of the components of a float64x2_t vector.
 *
 * \return float64x2_t vector square.
 */
static inline float64x2_t
jbm_2xf64_sqr (const float64x2_t x)     ///< float64x2_t vector.
{
  return vmulq_f64 (x, x);
}

/**
 * Function to calculate the sign of a float64x2_t vector.
 *
 * \return sign vector (float64x2_t).
 */
static inline float64x2_t
jbm_2xf64_sign (const float64x2_t x)    ///< float64x2_t vector.
{
  JBM2xF64 y;
  y.x = x;
  y.i = vandq_u64 (y.i, JBM_2xF64_BITS_SIGN);
  y.i = vorrq_u64 (y.i, JBM_2xF64_BITS_1);
  return y.x;
}

/**
 * Function to calculate the absolute value of a float64x2_t vector.
 *
 * \return absolute value vector.
 */
static inline float64x2_t
jbm_2xf64_abs (const float64x2_t x)     ///< float64x2_t vector.
{
  return vabsq_f64 (x);
}

/**
 * Function to copy the sign of a float64x2_t vector to another float64x2_t
 * vector.
 *
 * \return float64x2_t vector with magnitud of 1st vector and sign of 2nd
 * vector.
 */
static inline float64x2_t
jbm_2xf64_copysign (const float64x2_t x,
                    ///< float64x2_t vector to preserve magnitude.
                    const float64x2_t y)
                    ///< float64x2_t vector to preserve sign.
{
  JBM2xF64 mx, my;
  my.x = y;
  my.i = vandq_u64 (my.i, JBM_2xF64_BITS_SIGN);
  mx.x = jbm_2xf64_abs (x);
  mx.i = vorrq_u64 (mx.i, my.i);
  return mx.x;
}

/**
 * Function to do the fmsub function (float64x2_t).
 *
 * \return \f$-x+(y*z)\f$ (float64x2_t).
 */
static inline float64x2_t
jbm_2xf64_fmsub (float64x2_t x, ///< substrahend (float64x2_t).
                 float64x2_t y, ///< 1st multiplier (float64x2_t).
                 float64x2_t z) ///< 2nd multiplier (float64x2_t).
{
  return vfmaq_f64 (jbm_2xf64_opposite (x), y, z);
}

/**
 * Function to do the fnmsub function (float64x2_t).
 *
 * \return \f$-x-(y*z)\f$ (float64x2_t).
 */
static inline float64x2_t
jbm_2xf64_fnmsub (float64x2_t x,        ///< substrahend (float64x2_t).
                  float64x2_t y,        ///< 1st multiplier (float64x2_t).
                  float64x2_t z)        ///< 2nd multiplier (float64x2_t).
{
  return vfmsq_f64 (jbm_2xf64_opposite (x), y, z);
}

/**
 * Function to calculate the hypot function (float64x2_t).
 *
 * \return function value vector (float64x2_t).
 */
static inline float64x2_t
jbm_2xf64_hypot (const float64x2_t x,   ///< 1st float64x2_t vector.
                 const float64x2_t y)   ///< 2nd float64x2_t vector.
{
  const float64x2_t vinf = vdupq_n_f64 (INFINITY);
  const float64x2_t ax = jbm_2xf64_abs (x);
  const float64x2_t ay = jbm_2xf64_abs (y);
  const float64x2_t vnan = vaddq_f64 (ax, ay);
  const float64x2_t a = vmaxq_f64 (ax, ay);
  const float64x2_t b = vminq_f64 (ax, ay);
  const float64x2_t t
    = vreinterpretq_f64_u64 (vbicq_u64 (vreinterpretq_u64_f64 (vdivq_f64 (b,
                                                                          a)),
                                        vceqq_f64 (a, vdupq_n_f64 (0.))));

  return
    vbslq_f64
    (vorrq_u64 (vceqq_f64 (ax, vinf), vceqq_f64 (ay, vinf)), vinf,
     vbslq_f64 (vceqq_f64 (ay, ay),
                vbslq_f64 (vceqq_f64 (ax, ax),
                           vmulq_f64 (a,
                                      vsqrtq_f64 (vfmaq_f64 (vdupq_n_f64 (1.),
                                                             t, t))), vnan),
                vnan));
}

/**
 * Function to calculate the rest of a division (float64x2_t).
 *
 * \return rest value (in [0,|divisor|) interval) (float64x2_t).
 */
static inline float64x2_t
jbm_2xf64_mod (const float64x2_t x,     ///< dividend (float64x2_t).
               const float64x2_t d)     ///< divisor (float64x2_t).
{
  const float64x2_t r = vrndmq_f64 (vdivq_f64 (x, d));
  float64x2_t rem = vfmsq_f64 (x, d, r);
  rem = vaddq_f64
    (rem,
     vreinterpretq_f64_u64 (vandq_u64 (vreinterpretq_u64_f64 (d),
                                       vcltq_f64 (rem, vdupq_n_f64 (0.)))));
  rem = vreinterpretq_f64_u64 (vbicq_u64 (vreinterpretq_u64_f64 (rem),
                                          vceqq_f64 (rem, d)));
  return vbslq_f64 (vcgtq_f64 (jbm_2xf64_abs (r), vdupq_n_f64 (0x1p52)),
                    vmulq_n_f64 (d, 0.5), rem);
}

/**
 * Function to implement the standard frexp function (float64x2_t).
 *
 * \return normalized fraction value in [1/2,1) (float64x2_t).
 */
static inline float64x2_t
jbm_2xf64_frexp (const float64x2_t x,   ///< float64x2_t vector.
                 int64x2_t *e)  ///< pointer to the extracted exponents vector.
{
  const uint64x2_t zi = vdupq_n_u64 (0ull);
  const uint64x2_t vbias = vdupq_n_u64 ((uint64_t) JBM_F64_BIAS << 52ull);
  JBM2xF64 y, z;
  uint64x2_t exp, is_sub, is_finite;
  // y=abs(x)
  y.x = jbm_2xf64_abs (x);
  // mask
  is_finite = vcltq_u64 (vsubq_u64 (y.i, vdupq_n_u64 (1ull)),
                         vdupq_n_u64 (JBM_F64_BITS_EXPONENT - 1ull));
  // extract exponent
  exp = vshrq_n_u64 (y.i, 52);
  // subnormals
  is_sub = vandq_u64 (is_finite, vceqq_u64 (exp, zi));
  y.x = vbslq_f64 (is_sub, vmulq_n_f64 (y.x, 0x1p52), y.x);
  exp = vbslq_u64 (is_sub, vsubq_u64 (vshrq_n_u64 (y.i, 52),
                                      vdupq_n_u64 (52ull)), exp);
  // exponent
  *e = vreinterpretq_s64_u64 (vandq_u64 (is_finite,
                                         vsubq_u64 (exp, JBM_2xF64_BIAS)));
  // build mantissa in [0.5,1)
  z.x = x;
  y.i = vbslq_u64 (JBM_2xF64_BITS_MANTISSA, y.i, vbias);
  y.i = vbslq_u64 (JBM_2xF64_BITS_SIGN, z.i, y.i);
  return vbslq_f64 (is_finite, y.x, x);
}

/**
 * Function to implement the standard ldexp function (float64x2_t).
 *
 * \return function value (float64x2_t).
 */
static inline float64x2_t
jbm_2xf64_ldexp (const float64x2_t x,   ///< float64x2_t vector.
                 int64x2_t e)   ///< exponent vector (int64x2_t).
{
  const int64x2_t bias = vdupq_n_s64 (1023);
  const int64x2_t e1 = vshrq_n_s64 (e, 1);
  const int64x2_t e2 = vsubq_s64 (e, e1);
  const float64x2_t s1
    = vreinterpretq_f64_s64 (vshlq_n_s64 (vaddq_s64 (e1, bias), 52));
  const float64x2_t s2
    = vreinterpretq_f64_s64 (vshlq_n_s64 (vaddq_s64 (e2, bias), 52));
  return vmulq_f64 (vmulq_f64 (x, s1), s2);
}

/**
 * Function to calculate a 1st order polynomial (float64x2_t).
 *
 * \return float64x2_t vector of polynomial values.
 */
static inline float64x2_t
jbm_2xf64_polynomial_1 (const float64x2_t x,    ///< float64x2_t vector.
                        const double *p)        ///< array of coefficients.
{
  return vmlaq_f64 (vdupq_n_f64 (p[0]), x, vdupq_n_f64 (p[1]));
}

/**
 * Function to calculate a 2nd order polynomial (float64x2_t).
 *
 * \return float64x2_t vector of polynomial values.
 */
static inline float64x2_t
jbm_2xf64_polynomial_2 (const float64x2_t x,    ///< float64x2_t vector.
                        const double *p)        ///< array of coefficients.
{
  return vmlaq_f64 (vdupq_n_f64 (p[0]), x, jbm_2xf64_polynomial_1 (x, p + 1));
}

/**
 * Function to calculate a 3rd order polynomial (float64x2_t).
 *
 * \return float64x2_t vector of polynomial values.
 */
static inline float64x2_t
jbm_2xf64_polynomial_3 (const float64x2_t x,    ///< float64x2_t vector.
                        const double *p)        ///< array of coefficients.
{
  return vmlaq_f64 (vdupq_n_f64 (p[0]), x, jbm_2xf64_polynomial_2 (x, p + 1));
}

/**
 * Function to calculate a 4th order polynomial (float64x2_t).
 *
 * \return float64x2_t vector of polynomial values.
 */
static inline float64x2_t
jbm_2xf64_polynomial_4 (const float64x2_t x,    ///< float64x2_t vector.
                        const double *p)        ///< array of coefficients.
{
  return vmlaq_f64 (vdupq_n_f64 (p[0]), x, jbm_2xf64_polynomial_3 (x, p + 1));
}

/**
 * Function to calculate a 5th order polynomial (float64x2_t).
 *
 * \return float64x2_t vector of polynomial values.
 */
static inline float64x2_t
jbm_2xf64_polynomial_5 (const float64x2_t x,    ///< float64x2_t vector.
                        const double *p)        ///< array of coefficients.
{
  return vmlaq_f64 (vdupq_n_f64 (p[0]), x, jbm_2xf64_polynomial_4 (x, p + 1));
}

/**
 * Function to calculate a 6th order polynomial (float64x2_t).
 *
 * \return float64x2_t vector of polynomial values.
 */
static inline float64x2_t
jbm_2xf64_polynomial_6 (const float64x2_t x,    ///< float64x2_t vector.
                        const double *p)        ///< array of coefficients.
{
  return vmlaq_f64 (vdupq_n_f64 (p[0]), x, jbm_2xf64_polynomial_5 (x, p + 1));
}

/**
 * Function to calculate a 7th order polynomial (float64x2_t).
 *
 * \return float64x2_t vector of polynomial values.
 */
static inline float64x2_t
jbm_2xf64_polynomial_7 (const float64x2_t x,    ///< float64x2_t vector.
                        const double *p)        ///< array of coefficients.
{
  return vmlaq_f64 (vdupq_n_f64 (p[0]), x, jbm_2xf64_polynomial_6 (x, p + 1));
}

/**
 * Function to calculate a 8th order polynomial (float64x2_t).
 *
 * \return float64x2_t vector of polynomial values.
 */
static inline float64x2_t
jbm_2xf64_polynomial_8 (const float64x2_t x,    ///< float64x2_t vector.
                        const double *p)        ///< array of coefficients.
{
  return vmlaq_f64 (vdupq_n_f64 (p[0]), x, jbm_2xf64_polynomial_7 (x, p + 1));
}

/**
 * Function to calculate a 9th order polynomial (float64x2_t).
 *
 * \return float64x2_t vector of polynomial values.
 */
static inline float64x2_t
jbm_2xf64_polynomial_9 (const float64x2_t x,    ///< float64x2_t vector.
                        const double *p)        ///< array of coefficients.
{
  return vmlaq_f64 (vdupq_n_f64 (p[0]), x, jbm_2xf64_polynomial_8 (x, p + 1));
}

/**
 * Function to calculate a 10th order polynomial (float64x2_t).
 *
 * \return float64x2_t vector of polynomial values.
 */
static inline float64x2_t
jbm_2xf64_polynomial_10 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vmlaq_f64 (vdupq_n_f64 (p[0]), x, jbm_2xf64_polynomial_9 (x, p + 1));
}

/**
 * Function to calculate a 11th order polynomial (float64x2_t).
 *
 * \return float64x2_t vector of polynomial values.
 */
static inline float64x2_t
jbm_2xf64_polynomial_11 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vmlaq_f64 (vdupq_n_f64 (p[0]), x, jbm_2xf64_polynomial_10 (x, p + 1));
}

/**
 * Function to calculate a 12th order polynomial (float64x2_t).
 *
 * \return float64x2_t vector of polynomial values.
 */
static inline float64x2_t
jbm_2xf64_polynomial_12 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vmlaq_f64 (vdupq_n_f64 (p[0]), x, jbm_2xf64_polynomial_11 (x, p + 1));
}

/**
 * Function to calculate a 13th order polynomial (float64x2_t).
 *
 * \return float64x2_t vector of polynomial values.
 */
static inline float64x2_t
jbm_2xf64_polynomial_13 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vmlaq_f64 (vdupq_n_f64 (p[0]), x, jbm_2xf64_polynomial_12 (x, p + 1));
}

/**
 * Function to calculate a 14th order polynomial (float64x2_t).
 *
 * \return float64x2_t vector of polynomial values.
 */
static inline float64x2_t
jbm_2xf64_polynomial_14 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vmlaq_f64 (vdupq_n_f64 (p[0]), x, jbm_2xf64_polynomial_13 (x, p + 1));
}

/**
 * Function to calculate a 15th order polynomial (float64x2_t).
 *
 * \return float64x2_t vector of polynomial values.
 */
static inline float64x2_t
jbm_2xf64_polynomial_15 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vmlaq_f64 (vdupq_n_f64 (p[0]), x, jbm_2xf64_polynomial_14 (x, p + 1));
}

/**
 * Function to calculate a 16th order polynomial (float64x2_t).
 *
 * \return float64x2_t vector of polynomial values.
 */
static inline float64x2_t
jbm_2xf64_polynomial_16 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vmlaq_f64 (vdupq_n_f64 (p[0]), x, jbm_2xf64_polynomial_15 (x, p + 1));
}

/**
 * Function to calculate a 17th order polynomial (float64x2_t).
 *
 * \return float64x2_t vector of polynomial values.
 */
static inline float64x2_t
jbm_2xf64_polynomial_17 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vmlaq_f64 (vdupq_n_f64 (p[0]), x, jbm_2xf64_polynomial_16 (x, p + 1));
}

/**
 * Function to calculate a 18th order polynomial (float64x2_t).
 *
 * \return float64x2_t vector of polynomial values.
 */
static inline float64x2_t
jbm_2xf64_polynomial_18 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vmlaq_f64 (vdupq_n_f64 (p[0]), x, jbm_2xf64_polynomial_17 (x, p + 1));
}

/**
 * Function to calculate a 19th order polynomial (float64x2_t).
 *
 * \return float64x2_t vector of polynomial values.
 */
static inline float64x2_t
jbm_2xf64_polynomial_19 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vmlaq_f64 (vdupq_n_f64 (p[0]), x, jbm_2xf64_polynomial_18 (x, p + 1));
}

/**
 * Function to calculate a 20th order polynomial (float64x2_t).
 *
 * \return float64x2_t vector of polynomial values.
 */
static inline float64x2_t
jbm_2xf64_polynomial_20 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vmlaq_f64 (vdupq_n_f64 (p[0]), x, jbm_2xf64_polynomial_19 (x, p + 1));
}

/**
 * Function to calculate a 21th order polynomial (float64x2_t).
 *
 * \return float64x2_t vector of polynomial values.
 */
static inline float64x2_t
jbm_2xf64_polynomial_21 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vmlaq_f64 (vdupq_n_f64 (p[0]), x, jbm_2xf64_polynomial_20 (x, p + 1));
}

/**
 * Function to calculate a 22th order polynomial (float64x2_t).
 *
 * \return float64x2_t vector of polynomial values.
 */
static inline float64x2_t
jbm_2xf64_polynomial_22 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vmlaq_f64 (vdupq_n_f64 (p[0]), x, jbm_2xf64_polynomial_21 (x, p + 1));
}

/**
 * Function to calculate a 23th order polynomial (float64x2_t).
 *
 * \return float64x2_t vector of polynomial values.
 */
static inline float64x2_t
jbm_2xf64_polynomial_23 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vmlaq_f64 (vdupq_n_f64 (p[0]), x, jbm_2xf64_polynomial_22 (x, p + 1));
}

/**
 * Function to calculate a 24th order polynomial (float64x2_t).
 *
 * \return float64x2_t vector of polynomial values.
 */
static inline float64x2_t
jbm_2xf64_polynomial_24 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vmlaq_f64 (vdupq_n_f64 (p[0]), x, jbm_2xf64_polynomial_23 (x, p + 1));
}

/**
 * Function to calculate a 25th order polynomial (float64x2_t).
 *
 * \return float64x2_t vector of polynomial values.
 */
static inline float64x2_t
jbm_2xf64_polynomial_25 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vmlaq_f64 (vdupq_n_f64 (p[0]), x, jbm_2xf64_polynomial_24 (x, p + 1));
}

/**
 * Function to calculate a 26th order polynomial (float64x2_t).
 *
 * \return float64x2_t vector of polynomial values.
 */
static inline float64x2_t
jbm_2xf64_polynomial_26 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vmlaq_f64 (vdupq_n_f64 (p[0]), x, jbm_2xf64_polynomial_25 (x, p + 1));
}

/**
 * Function to calculate a 27th order polynomial (float64x2_t).
 *
 * \return float64x2_t vector of polynomial values.
 */
static inline float64x2_t
jbm_2xf64_polynomial_27 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vmlaq_f64 (vdupq_n_f64 (p[0]), x, jbm_2xf64_polynomial_26 (x, p + 1));
}

/**
 * Function to calculate a 28th order polynomial (float64x2_t).
 *
 * \return float64x2_t vector of polynomial values.
 */
static inline float64x2_t
jbm_2xf64_polynomial_28 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vmlaq_f64 (vdupq_n_f64 (p[0]), x, jbm_2xf64_polynomial_27 (x, p + 1));
}

/**
 * Function to calculate a 29th order polynomial (float64x2_t).
 *
 * \return float64x2_t vector of polynomial values.
 */
static inline float64x2_t
jbm_2xf64_polynomial_29 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vmlaq_f64 (vdupq_n_f64 (p[0]), x, jbm_2xf64_polynomial_28 (x, p + 1));
}

/**
 * Function to calculate a 0th+1st order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_1_0 (const float64x2_t x,    ///< float64x2_t vector.
                        const double *p)        ///< array of coefficients.
{
  return vdivq_f64 (vdupq_n_f64 (p[0]),
                    vmlaq_f64 (vdupq_n_f64 (1.), x, vdupq_n_f64 (p[1])));
}

/**
 * Function to calculate a 0th+2nd order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_2_0 (const float64x2_t x,    ///< float64x2_t vector.
                        const double *p)        ///< array of coefficients.
{
  return vdivq_f64 (vdupq_n_f64 (p[0]),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_1 (x, p + 1)));
}

/**
 * Function to calculate a 1st+1st order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_2_1 (const float64x2_t x,    ///< float64x2_t vector.
                        const double *p)        ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_1 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x, vdupq_n_f64 (p[2])));
}

/**
 * Function to calculate a 0th+3rd order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_3_0 (const float64x2_t x,    ///< float64x2_t vector.
                        const double *p)        ///< array of coefficients.
{
  return vdivq_f64 (vdupq_n_f64 (p[0]),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_2 (x, p + 1)));
}

/**
 * Function to calculate a 1st+2nd order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_3_1 (const float64x2_t x,    ///< float64x2_t vector.
                        const double *p)        ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_1 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_1 (x, p + 2)));
}

/**
 * Function to calculate a 1st+2nd order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_3_2 (const float64x2_t x,    ///< float64x2_t vector.
                        const double *p)        ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_2 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x, vdupq_n_f64 (p[3])));
}

/**
 * Function to calculate a 0th+4th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_4_0 (const float64x2_t x,    ///< float64x2_t vector.
                        const double *p)        ///< array of coefficients.
{
  return vdivq_f64 (vdupq_n_f64 (p[0]),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_3 (x, p + 1)));
}

/**
 * Function to calculate a 1st+3rd order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_4_1 (const float64x2_t x,    ///< float64x2_t vector.
                        const double *p)        ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_1 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_2 (x, p + 2)));
}

/**
 * Function to calculate a 2nd+2nd order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_4_2 (const float64x2_t x,    ///< float64x2_t vector.
                        const double *p)        ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_2 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_1 (x, p + 3)));
}

/**
 * Function to calculate a 1st+3rd order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_4_3 (const float64x2_t x,    ///< float64x2_t vector.
                        const double *p)        ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_3 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x, vdupq_n_f64 (p[4])));
}

/**
 * Function to calculate a 0th+5th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_5_0 (const float64x2_t x,    ///< float64x2_t vector.
                        const double *p)        ///< array of coefficients.
{
  return vdivq_f64 (vdupq_n_f64 (p[0]),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_4 (x, p + 1)));
}

/**
 * Function to calculate a 1st+4th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_5_1 (const float64x2_t x,    ///< float64x2_t vector.
                        const double *p)        ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_1 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_3 (x, p + 2)));
}

/**
 * Function to calculate a 2nd+3rd order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_5_2 (const float64x2_t x,    ///< float64x2_t vector.
                        const double *p)        ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_2 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_2 (x, p + 3)));
}

/**
 * Function to calculate a 3rd+2nd order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_5_3 (const float64x2_t x,    ///< float64x2_t vector.
                        const double *p)        ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_3 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_1 (x, p + 4)));
}

/**
 * Function to calculate a 1st+4th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_5_4 (const float64x2_t x,    ///< float64x2_t vector.
                        const double *p)        ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_4 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x, vdupq_n_f64 (p[5])));
}

/**
 * Function to calculate a 0th+6th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_6_0 (const float64x2_t x,    ///< float64x2_t vector.
                        const double *p)        ///< array of coefficients.
{
  return vdivq_f64 (vdupq_n_f64 (p[0]),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_5 (x, p + 1)));
}

/**
 * Function to calculate a 1st+5th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_6_1 (const float64x2_t x,    ///< float64x2_t vector.
                        const double *p)        ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_1 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_4 (x, p + 2)));
}

/**
 * Function to calculate a 2nd+4th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_6_2 (const float64x2_t x,    ///< float64x2_t vector.
                        const double *p)        ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_2 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_3 (x, p + 3)));
}

/**
 * Function to calculate a 3rd+3rd order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_6_3 (const float64x2_t x,    ///< float64x2_t vector.
                        const double *p)        ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_3 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_2 (x, p + 4)));
}

/**
 * Function to calculate a 4th+2nd order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_6_4 (const float64x2_t x,    ///< float64x2_t vector.
                        const double *p)        ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_4 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_1 (x, p + 5)));
}

/**
 * Function to calculate a 1st+5th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_6_5 (const float64x2_t x,    ///< float64x2_t vector.
                        const double *p)        ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_5 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x, vdupq_n_f64 (p[6])));
}

/**
 * Function to calculate a 0th+7th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_7_0 (const float64x2_t x,    ///< float64x2_t vector.
                        const double *p)        ///< array of coefficients.
{
  return vdivq_f64 (vdupq_n_f64 (p[0]),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_6 (x, p + 1)));
}

/**
 * Function to calculate a 1st+6th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_7_1 (const float64x2_t x,    ///< float64x2_t vector.
                        const double *p)        ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_1 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_5 (x, p + 2)));
}

/**
 * Function to calculate a 2nd+5th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_7_2 (const float64x2_t x,    ///< float64x2_t vector.
                        const double *p)        ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_2 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_4 (x, p + 3)));
}

/**
 * Function to calculate a 3rd+4th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_7_3 (const float64x2_t x,    ///< float64x2_t vector.
                        const double *p)        ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_3 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_3 (x, p + 4)));
}

/**
 * Function to calculate a 4th+3rd order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_7_4 (const float64x2_t x,    ///< float64x2_t vector.
                        const double *p)        ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_4 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_2 (x, p + 5)));
}

/**
 * Function to calculate a 5th+2nd order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_7_5 (const float64x2_t x,    ///< float64x2_t vector.
                        const double *p)        ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_5 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_1 (x, p + 6)));
}

/**
 * Function to calculate a 1st+6th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_7_6 (const float64x2_t x,    ///< float64x2_t vector.
                        const double *p)        ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_6 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x, vdupq_n_f64 (p[7])));
}

/**
 * Function to calculate a 0th+8th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_8_0 (const float64x2_t x,    ///< float64x2_t vector.
                        const double *p)        ///< array of coefficients.
{
  return vdivq_f64 (vdupq_n_f64 (p[0]),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_7 (x, p + 1)));
}

/**
 * Function to calculate a 1st+7th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_8_1 (const float64x2_t x,    ///< float64x2_t vector.
                        const double *p)        ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_1 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_6 (x, p + 2)));
}

/**
 * Function to calculate a 2nd+6th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_8_2 (const float64x2_t x,    ///< float64x2_t vector.
                        const double *p)        ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_2 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_5 (x, p + 3)));
}

/**
 * Function to calculate a 3rd+5th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_8_3 (const float64x2_t x,    ///< float64x2_t vector.
                        const double *p)        ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_3 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_4 (x, p + 4)));
}

/**
 * Function to calculate a 4th+4th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_8_4 (const float64x2_t x,    ///< float64x2_t vector.
                        const double *p)        ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_4 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_3 (x, p + 5)));
}

/**
 * Function to calculate a 5th+3rd order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_8_5 (const float64x2_t x,    ///< float64x2_t vector.
                        const double *p)        ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_5 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_2 (x, p + 6)));
}

/**
 * Function to calculate a 6th+2nd order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_8_6 (const float64x2_t x,    ///< float64x2_t vector.
                        const double *p)        ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_6 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_1 (x, p + 7)));
}

/**
 * Function to calculate a 1st+7th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_8_7 (const float64x2_t x,    ///< float64x2_t vector.
                        const double *p)        ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_7 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x, vdupq_n_f64 (p[8])));
}

/**
 * Function to calculate a 0th+9th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_9_0 (const float64x2_t x,    ///< float64x2_t vector.
                        const double *p)        ///< array of coefficients.
{
  return vdivq_f64 (vdupq_n_f64 (p[0]),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_8 (x, p + 1)));
}

/**
 * Function to calculate a 1st+8th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_9_1 (const float64x2_t x,    ///< float64x2_t vector.
                        const double *p)        ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_1 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_7 (x, p + 2)));
}

/**
 * Function to calculate a 2nd+7th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_9_2 (const float64x2_t x,    ///< float64x2_t vector.
                        const double *p)        ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_2 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_6 (x, p + 3)));
}

/**
 * Function to calculate a 3rd+6th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_9_3 (const float64x2_t x,    ///< float64x2_t vector.
                        const double *p)        ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_3 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_5 (x, p + 4)));
}

/**
 * Function to calculate a 4th+5th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_9_4 (const float64x2_t x,    ///< float64x2_t vector.
                        const double *p)        ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_4 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_4 (x, p + 5)));
}

/**
 * Function to calculate a 5th+4th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_9_5 (const float64x2_t x,    ///< float64x2_t vector.
                        const double *p)        ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_5 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_3 (x, p + 6)));
}

/**
 * Function to calculate a 6th+3rd order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_9_6 (const float64x2_t x,    ///< float64x2_t vector.
                        const double *p)        ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_6 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_2 (x, p + 7)));
}

/**
 * Function to calculate a 7th+2nd order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_9_7 (const float64x2_t x,    ///< float64x2_t vector.
                        const double *p)        ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_7 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_1 (x, p + 8)));
}

/**
 * Function to calculate a 1st+8th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_9_8 (const float64x2_t x,    ///< float64x2_t vector.
                        const double *p)        ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_8 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x, vdupq_n_f64 (p[9])));
}

/**
 * Function to calculate a 0th+10th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_10_0 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (vdupq_n_f64 (p[0]),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_9 (x, p + 1)));
}

/**
 * Function to calculate a 1st+9th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_10_1 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_1 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_8 (x, p + 2)));
}

/**
 * Function to calculate a 2nd+8th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_10_2 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_2 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_7 (x, p + 3)));
}

/**
 * Function to calculate a 3rd+7th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_10_3 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_3 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_6 (x, p + 4)));
}

/**
 * Function to calculate a 4th+6th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_10_4 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_4 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_5 (x, p + 5)));
}

/**
 * Function to calculate a 5th+5th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_10_5 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_5 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_4 (x, p + 6)));
}

/**
 * Function to calculate a 6th+4th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_10_6 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_6 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_3 (x, p + 7)));
}

/**
 * Function to calculate a 7th+3rd order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_10_7 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_7 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_2 (x, p + 8)));
}

/**
 * Function to calculate a 8th+2nd order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_10_8 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_8 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_1 (x, p + 9)));
}

/**
 * Function to calculate a 1st+9th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_10_9 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_9 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x, vdupq_n_f64 (p[10])));
}

/**
 * Function to calculate a 0th+11th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_11_0 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (vdupq_n_f64 (p[0]),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_10 (x, p + 1)));
}

/**
 * Function to calculate a 1st+10th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_11_1 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_1 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_9 (x, p + 2)));
}

/**
 * Function to calculate a 2nd+9th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_11_2 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_2 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_8 (x, p + 3)));
}

/**
 * Function to calculate a 3rd+8th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_11_3 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_3 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_7 (x, p + 4)));
}

/**
 * Function to calculate a 4th+7th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_11_4 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_4 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_6 (x, p + 5)));
}

/**
 * Function to calculate a 5th+6th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_11_5 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_5 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_5 (x, p + 6)));
}

/**
 * Function to calculate a 6th+5th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_11_6 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_6 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_4 (x, p + 7)));
}

/**
 * Function to calculate a 7th+4th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_11_7 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_7 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_3 (x, p + 8)));
}

/**
 * Function to calculate a 8th+3rd order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_11_8 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_8 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_2 (x, p + 9)));
}

/**
 * Function to calculate a 9th+2nd order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_11_9 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_9 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_1 (x, p + 10)));
}

/**
 * Function to calculate a 1st+10th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_11_10 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_10 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x, vdupq_n_f64 (p[11])));
}

/**
 * Function to calculate a 0th+12th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_12_0 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (vdupq_n_f64 (p[0]),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_11 (x, p + 1)));
}

/**
 * Function to calculate a 1st+11th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_12_1 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_1 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_10 (x, p + 2)));
}

/**
 * Function to calculate a 2nd+10th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_12_2 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_2 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_9 (x, p + 3)));
}

/**
 * Function to calculate a 3rd+9th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_12_3 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_3 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_8 (x, p + 4)));
}

/**
 * Function to calculate a 4th+8th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_12_4 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_4 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_7 (x, p + 5)));
}

/**
 * Function to calculate a 5th+7th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_12_5 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_5 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_6 (x, p + 6)));
}

/**
 * Function to calculate a 6th+6th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_12_6 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_6 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_5 (x, p + 7)));
}

/**
 * Function to calculate a 7th+5th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_12_7 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_7 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_4 (x, p + 8)));
}

/**
 * Function to calculate a 8th+4th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_12_8 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_8 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_3 (x, p + 9)));
}

/**
 * Function to calculate a 9th+3rd order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_12_9 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_9 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_2 (x, p + 10)));
}

/**
 * Function to calculate a 10th+2nd order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_12_10 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_10 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_1 (x, p + 11)));
}

/**
 * Function to calculate a 1st+11th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_12_11 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_11 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x, vdupq_n_f64 (p[12])));
}

/**
 * Function to calculate a 0th+13th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_13_0 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (vdupq_n_f64 (p[0]),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_12 (x, p + 1)));
}

/**
 * Function to calculate a 1st+12th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_13_1 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_1 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_11 (x, p + 2)));
}

/**
 * Function to calculate a 2nd+11th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_13_2 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_2 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_10 (x, p + 3)));
}

/**
 * Function to calculate a 3rd+10th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_13_3 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_3 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_9 (x, p + 4)));
}

/**
 * Function to calculate a 4th+9th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_13_4 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_4 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_8 (x, p + 5)));
}

/**
 * Function to calculate a 5th+8th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_13_5 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_5 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_7 (x, p + 6)));
}

/**
 * Function to calculate a 6th+7th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_13_6 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_6 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_6 (x, p + 7)));
}

/**
 * Function to calculate a 7th+6th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_13_7 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_7 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_5 (x, p + 8)));
}

/**
 * Function to calculate a 8th+5th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_13_8 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_8 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_4 (x, p + 9)));
}

/**
 * Function to calculate a 9th+4th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_13_9 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_9 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_3 (x, p + 10)));
}

/**
 * Function to calculate a 10th+3rd order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_13_10 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_10 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_2 (x, p + 11)));
}

/**
 * Function to calculate a 11th+2nd order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_13_11 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_11 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_1 (x, p + 12)));
}

/**
 * Function to calculate a 1st+12th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_13_12 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_12 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x, vdupq_n_f64 (p[13])));
}

/**
 * Function to calculate a 0th+14th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_14_0 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (vdupq_n_f64 (p[0]),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_13 (x, p + 1)));
}

/**
 * Function to calculate a 1st+13th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_14_1 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_1 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_12 (x, p + 2)));
}

/**
 * Function to calculate a 2nd+12th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_14_2 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_2 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_11 (x, p + 3)));
}

/**
 * Function to calculate a 3rd+11th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_14_3 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_3 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_10 (x, p + 4)));
}

/**
 * Function to calculate a 4th+10th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_14_4 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_4 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_9 (x, p + 5)));
}

/**
 * Function to calculate a 5th+9th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_14_5 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_5 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_8 (x, p + 6)));
}

/**
 * Function to calculate a 6th+8th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_14_6 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_6 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_7 (x, p + 7)));
}

/**
 * Function to calculate a 7th+7th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_14_7 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_7 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_6 (x, p + 8)));
}

/**
 * Function to calculate a 8th+6th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_14_8 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_8 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_5 (x, p + 9)));
}

/**
 * Function to calculate a 9th+5th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_14_9 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_9 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_4 (x, p + 10)));
}

/**
 * Function to calculate a 10th+4th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_14_10 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_10 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_3 (x, p + 11)));
}

/**
 * Function to calculate a 11th+3rd order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_14_11 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_11 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_2 (x, p + 12)));
}

/**
 * Function to calculate a 12th+2nd order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_14_12 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_12 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_1 (x, p + 13)));
}

/**
 * Function to calculate a 1st+13th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_14_13 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_13 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x, vdupq_n_f64 (p[14])));
}

/**
 * Function to calculate a 0th+15th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_15_0 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (vdupq_n_f64 (p[0]),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_14 (x, p + 1)));
}

/**
 * Function to calculate a 1st+14th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_15_1 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_1 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_13 (x, p + 2)));
}

/**
 * Function to calculate a 2nd+13th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_15_2 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_2 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_12 (x, p + 3)));
}

/**
 * Function to calculate a 3rd+12th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_15_3 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_3 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_11 (x, p + 4)));
}

/**
 * Function to calculate a 4th+11th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_15_4 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_4 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_10 (x, p + 5)));
}

/**
 * Function to calculate a 5th+10th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_15_5 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_5 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_9 (x, p + 6)));
}

/**
 * Function to calculate a 6th+9th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_15_6 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_6 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_8 (x, p + 7)));
}

/**
 * Function to calculate a 7th+8th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_15_7 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_7 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_7 (x, p + 8)));
}

/**
 * Function to calculate a 8th+7th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_15_8 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_8 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_6 (x, p + 9)));
}

/**
 * Function to calculate a 9th+6th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_15_9 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_9 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_5 (x, p + 10)));
}

/**
 * Function to calculate a 10th+5th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_15_10 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_10 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_4 (x, p + 11)));
}

/**
 * Function to calculate a 11th+4th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_15_11 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_11 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_3 (x, p + 12)));
}

/**
 * Function to calculate a 12th+3rd order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_15_12 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_12 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_2 (x, p + 13)));
}

/**
 * Function to calculate a 13th+2nd order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_15_13 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_13 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_1 (x, p + 14)));
}

/**
 * Function to calculate a 1st+14th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_15_14 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_14 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x, vdupq_n_f64 (p[15])));
}

/**
 * Function to calculate a 0th+16th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_16_0 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (vdupq_n_f64 (p[0]),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_15 (x, p + 1)));
}

/**
 * Function to calculate a 1st+15th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_16_1 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_1 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_14 (x, p + 2)));
}

/**
 * Function to calculate a 2nd+14th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_16_2 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_2 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_13 (x, p + 3)));
}

/**
 * Function to calculate a 3rd+13th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_16_3 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_3 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_12 (x, p + 4)));
}

/**
 * Function to calculate a 4th+12th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_16_4 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_4 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_11 (x, p + 5)));
}

/**
 * Function to calculate a 5th+11th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_16_5 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_5 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_10 (x, p + 6)));
}

/**
 * Function to calculate a 6th+10th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_16_6 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_6 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_9 (x, p + 7)));
}

/**
 * Function to calculate a 7th+9th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_16_7 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_7 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_8 (x, p + 8)));
}

/**
 * Function to calculate a 8th+8th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_16_8 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_8 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_7 (x, p + 9)));
}

/**
 * Function to calculate a 9th+7th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_16_9 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_9 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_6 (x, p + 10)));
}

/**
 * Function to calculate a 10th+6th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_16_10 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_10 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_5 (x, p + 11)));
}

/**
 * Function to calculate a 11th+5th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_16_11 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_11 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_4 (x, p + 12)));
}

/**
 * Function to calculate a 12th+4th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_16_12 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_12 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_3 (x, p + 13)));
}

/**
 * Function to calculate a 13th+3rd order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_16_13 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_13 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_2 (x, p + 14)));
}

/**
 * Function to calculate a 14th+2nd order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_16_14 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_14 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_1 (x, p + 15)));
}

/**
 * Function to calculate a 1st+15th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_16_15 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_15 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x, vdupq_n_f64 (p[16])));
}

/**
 * Function to calculate a 0th+17th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_17_0 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (vdupq_n_f64 (p[0]),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_16 (x, p + 1)));
}

/**
 * Function to calculate a 1st+16th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_17_1 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_1 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_15 (x, p + 2)));
}

/**
 * Function to calculate a 2nd+15th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_17_2 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_2 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_14 (x, p + 3)));
}

/**
 * Function to calculate a 3rd+14th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_17_3 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_3 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_13 (x, p + 4)));
}

/**
 * Function to calculate a 4th+13th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_17_4 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_4 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_12 (x, p + 5)));
}

/**
 * Function to calculate a 5th+12th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_17_5 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_5 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_11 (x, p + 6)));
}

/**
 * Function to calculate a 6th+11th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_17_6 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_6 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_10 (x, p + 7)));
}

/**
 * Function to calculate a 7th+10th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_17_7 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_7 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_9 (x, p + 8)));
}

/**
 * Function to calculate a 8th+9th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_17_8 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_8 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_8 (x, p + 9)));
}

/**
 * Function to calculate a 9th+8th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_17_9 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_9 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_7 (x, p + 10)));
}

/**
 * Function to calculate a 10th+7th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_17_10 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_10 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_6 (x, p + 11)));
}

/**
 * Function to calculate a 11th+6th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_17_11 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_11 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_5 (x, p + 12)));
}

/**
 * Function to calculate a 12th+5th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_17_12 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_12 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_4 (x, p + 13)));
}

/**
 * Function to calculate a 13th+4th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_17_13 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_13 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_3 (x, p + 14)));
}

/**
 * Function to calculate a 14th+3rd order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_17_14 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_14 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_2 (x, p + 15)));
}

/**
 * Function to calculate a 15th+2nd order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_17_15 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_15 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_1 (x, p + 16)));
}

/**
 * Function to calculate a 1st+16th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_17_16 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_16 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x, vdupq_n_f64 (p[17])));
}

/**
 * Function to calculate a 0th+18th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_18_0 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (vdupq_n_f64 (p[0]),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_17 (x, p + 1)));
}

/**
 * Function to calculate a 1st+17th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_18_1 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_1 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_16 (x, p + 2)));
}

/**
 * Function to calculate a 2nd+16th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_18_2 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_2 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_15 (x, p + 3)));
}

/**
 * Function to calculate a 3rd+15th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_18_3 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_3 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_14 (x, p + 4)));
}

/**
 * Function to calculate a 4th+14th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_18_4 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_4 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_13 (x, p + 5)));
}

/**
 * Function to calculate a 5th+13th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_18_5 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_5 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_12 (x, p + 6)));
}

/**
 * Function to calculate a 6th+12th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_18_6 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_6 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_11 (x, p + 7)));
}

/**
 * Function to calculate a 7th+11th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_18_7 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_7 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_10 (x, p + 8)));
}

/**
 * Function to calculate a 8th+10th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_18_8 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_8 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_9 (x, p + 9)));
}

/**
 * Function to calculate a 9th+9th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_18_9 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_9 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_8 (x, p + 10)));
}

/**
 * Function to calculate a 10th+8th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_18_10 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_10 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_7 (x, p + 11)));
}

/**
 * Function to calculate a 11th+7th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_18_11 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_11 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_6 (x, p + 12)));
}

/**
 * Function to calculate a 12th+6th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_18_12 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_12 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_5 (x, p + 13)));
}

/**
 * Function to calculate a 13th+5th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_18_13 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_13 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_4 (x, p + 14)));
}

/**
 * Function to calculate a 14th+4th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_18_14 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_14 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_3 (x, p + 15)));
}

/**
 * Function to calculate a 15th+3rd order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_18_15 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_15 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_2 (x, p + 16)));
}

/**
 * Function to calculate a 16th+2nd order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_18_16 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_16 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_1 (x, p + 17)));
}

/**
 * Function to calculate a 1st+17th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_18_17 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_17 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x, vdupq_n_f64 (p[18])));
}

/**
 * Function to calculate a 0th+19th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_19_0 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (vdupq_n_f64 (p[0]),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_18 (x, p + 1)));
}

/**
 * Function to calculate a 1st+18th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_19_1 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_1 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_17 (x, p + 2)));
}

/**
 * Function to calculate a 2nd+17th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_19_2 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_2 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_16 (x, p + 3)));
}

/**
 * Function to calculate a 3rd+16th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_19_3 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_3 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_15 (x, p + 4)));
}

/**
 * Function to calculate a 4th+15th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_19_4 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_4 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_14 (x, p + 5)));
}

/**
 * Function to calculate a 5th+14th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_19_5 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_5 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_13 (x, p + 6)));
}

/**
 * Function to calculate a 6th+13th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_19_6 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_6 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_12 (x, p + 7)));
}

/**
 * Function to calculate a 7th+12th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_19_7 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_7 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_11 (x, p + 8)));
}

/**
 * Function to calculate a 8th+11th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_19_8 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_8 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_10 (x, p + 9)));
}

/**
 * Function to calculate a 9th+10th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_19_9 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_9 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_9 (x, p + 10)));
}

/**
 * Function to calculate a 10th+9th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_19_10 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_10 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_8 (x, p + 11)));
}

/**
 * Function to calculate a 11th+8th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_19_11 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_11 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_7 (x, p + 12)));
}

/**
 * Function to calculate a 12th+7th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_19_12 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_12 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_6 (x, p + 13)));
}

/**
 * Function to calculate a 13th+6th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_19_13 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_13 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_5 (x, p + 14)));
}

/**
 * Function to calculate a 14th+5th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_19_14 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_14 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_4 (x, p + 15)));
}

/**
 * Function to calculate a 15th+4th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_19_15 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_15 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_3 (x, p + 16)));
}

/**
 * Function to calculate a 16th+3rd order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_19_16 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_16 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_2 (x, p + 17)));
}

/**
 * Function to calculate a 17th+2nd order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_19_17 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_17 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_1 (x, p + 18)));
}

/**
 * Function to calculate a 1st+18th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_19_18 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_18 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x, vdupq_n_f64 (p[19])));
}

/**
 * Function to calculate a 0th+20th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_20_0 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (vdupq_n_f64 (p[0]),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_19 (x, p + 1)));
}

/**
 * Function to calculate a 1st+19th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_20_1 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_1 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_18 (x, p + 2)));
}

/**
 * Function to calculate a 2nd+18th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_20_2 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_2 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_17 (x, p + 3)));
}

/**
 * Function to calculate a 3rd+17th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_20_3 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_3 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_16 (x, p + 4)));
}

/**
 * Function to calculate a 4th+16th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_20_4 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_4 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_15 (x, p + 5)));
}

/**
 * Function to calculate a 5th+15th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_20_5 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_5 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_14 (x, p + 6)));
}

/**
 * Function to calculate a 6th+14th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_20_6 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_6 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_13 (x, p + 7)));
}

/**
 * Function to calculate a 7th+13th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_20_7 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_7 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_12 (x, p + 8)));
}

/**
 * Function to calculate a 8th+12th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_20_8 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_8 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_11 (x, p + 9)));
}

/**
 * Function to calculate a 9th+11th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_20_9 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_9 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_10 (x, p + 10)));
}

/**
 * Function to calculate a 10th+10th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_20_10 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_10 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_9 (x, p + 11)));
}

/**
 * Function to calculate a 11th+9th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_20_11 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_11 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_8 (x, p + 12)));
}

/**
 * Function to calculate a 12th+8th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_20_12 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_12 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_7 (x, p + 13)));
}

/**
 * Function to calculate a 13th+7th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_20_13 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_13 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_6 (x, p + 14)));
}

/**
 * Function to calculate a 14th+6th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_20_14 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_14 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_5 (x, p + 15)));
}

/**
 * Function to calculate a 15th+5th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_20_15 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_15 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_4 (x, p + 16)));
}

/**
 * Function to calculate a 16th+4th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_20_16 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_16 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_3 (x, p + 17)));
}

/**
 * Function to calculate a 17th+3rd order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_20_17 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_17 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_2 (x, p + 18)));
}

/**
 * Function to calculate a 18th+2nd order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_20_18 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_18 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_1 (x, p + 19)));
}

/**
 * Function to calculate a 1st+19th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_20_19 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_19 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x, vdupq_n_f64 (p[20])));
}

/**
 * Function to calculate a 0th+21th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_21_0 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (vdupq_n_f64 (p[0]),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_20 (x, p + 1)));
}

/**
 * Function to calculate a 1st+20th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_21_1 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_1 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_19 (x, p + 2)));
}

/**
 * Function to calculate a 2nd+19th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_21_2 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_2 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_18 (x, p + 3)));
}

/**
 * Function to calculate a 3rd+18th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_21_3 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_3 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_17 (x, p + 4)));
}

/**
 * Function to calculate a 4th+17th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_21_4 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_4 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_16 (x, p + 5)));
}

/**
 * Function to calculate a 5th+16th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_21_5 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_5 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_15 (x, p + 6)));
}

/**
 * Function to calculate a 6th+15th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_21_6 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_6 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_14 (x, p + 7)));
}

/**
 * Function to calculate a 7th+14th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_21_7 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_7 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_13 (x, p + 8)));
}

/**
 * Function to calculate a 8th+13th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_21_8 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_8 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_12 (x, p + 9)));
}

/**
 * Function to calculate a 9th+12th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_21_9 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_9 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_11 (x, p + 10)));
}

/**
 * Function to calculate a 10th+11th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_21_10 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_10 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_10 (x, p + 11)));
}

/**
 * Function to calculate a 11th+10th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_21_11 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_11 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_9 (x, p + 12)));
}

/**
 * Function to calculate a 12th+9th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_21_12 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_12 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_8 (x, p + 13)));
}

/**
 * Function to calculate a 13th+8th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_21_13 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_13 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_7 (x, p + 14)));
}

/**
 * Function to calculate a 14th+7th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_21_14 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_14 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_6 (x, p + 15)));
}

/**
 * Function to calculate a 15th+6th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_21_15 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_15 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_5 (x, p + 16)));
}

/**
 * Function to calculate a 16th+5th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_21_16 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_16 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_4 (x, p + 17)));
}

/**
 * Function to calculate a 17th+4th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_21_17 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_17 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_3 (x, p + 18)));
}

/**
 * Function to calculate a 18th+3rd order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_21_18 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_18 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_2 (x, p + 19)));
}

/**
 * Function to calculate a 19th+2nd order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_21_19 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_19 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_1 (x, p + 20)));
}

/**
 * Function to calculate a 1st+20th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_21_20 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_20 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x, vdupq_n_f64 (p[21])));
}

/**
 * Function to calculate a 0th+22th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_22_0 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (vdupq_n_f64 (p[0]),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_21 (x, p + 1)));
}

/**
 * Function to calculate a 1st+21th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_22_1 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_1 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_20 (x, p + 2)));
}

/**
 * Function to calculate a 2nd+20th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_22_2 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_2 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_19 (x, p + 3)));
}

/**
 * Function to calculate a 3rd+19th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_22_3 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_3 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_18 (x, p + 4)));
}

/**
 * Function to calculate a 4th+18th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_22_4 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_4 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_17 (x, p + 5)));
}

/**
 * Function to calculate a 5th+17th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_22_5 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_5 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_16 (x, p + 6)));
}

/**
 * Function to calculate a 6th+16th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_22_6 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_6 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_15 (x, p + 7)));
}

/**
 * Function to calculate a 7th+15th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_22_7 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_7 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_14 (x, p + 8)));
}

/**
 * Function to calculate a 8th+14th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_22_8 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_8 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_13 (x, p + 9)));
}

/**
 * Function to calculate a 9th+13th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_22_9 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_9 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_12 (x, p + 10)));
}

/**
 * Function to calculate a 10th+12th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_22_10 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_10 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_11 (x, p + 11)));
}

/**
 * Function to calculate a 11th+11th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_22_11 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_11 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_10 (x, p + 12)));
}

/**
 * Function to calculate a 12th+10th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_22_12 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_12 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_9 (x, p + 13)));
}

/**
 * Function to calculate a 13th+9th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_22_13 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_13 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_8 (x, p + 14)));
}

/**
 * Function to calculate a 14th+8th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_22_14 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_14 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_7 (x, p + 15)));
}

/**
 * Function to calculate a 15th+7th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_22_15 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_15 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_6 (x, p + 16)));
}

/**
 * Function to calculate a 16th+6th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_22_16 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_16 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_5 (x, p + 17)));
}

/**
 * Function to calculate a 17th+5th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_22_17 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_17 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_4 (x, p + 18)));
}

/**
 * Function to calculate a 18th+4th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_22_18 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_18 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_3 (x, p + 19)));
}

/**
 * Function to calculate a 19th+3rd order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_22_19 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_19 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_2 (x, p + 20)));
}

/**
 * Function to calculate a 20th+2nd order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_22_20 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_20 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_1 (x, p + 21)));
}

/**
 * Function to calculate a 1st+21th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_22_21 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_21 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x, vdupq_n_f64 (p[22])));
}

/**
 * Function to calculate a 0th+23th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_23_0 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (vdupq_n_f64 (p[0]),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_22 (x, p + 1)));
}

/**
 * Function to calculate a 1st+22th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_23_1 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_1 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_21 (x, p + 2)));
}

/**
 * Function to calculate a 2nd+21th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_23_2 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_2 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_20 (x, p + 3)));
}

/**
 * Function to calculate a 3rd+20th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_23_3 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_3 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_19 (x, p + 4)));
}

/**
 * Function to calculate a 4th+19th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_23_4 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_4 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_18 (x, p + 5)));
}

/**
 * Function to calculate a 5th+18th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_23_5 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_5 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_17 (x, p + 6)));
}

/**
 * Function to calculate a 6th+17th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_23_6 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_6 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_16 (x, p + 7)));
}

/**
 * Function to calculate a 7th+16th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_23_7 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_7 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_15 (x, p + 8)));
}

/**
 * Function to calculate a 8th+15th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_23_8 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_8 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_14 (x, p + 9)));
}

/**
 * Function to calculate a 9th+14th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_23_9 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_9 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_13 (x, p + 10)));
}

/**
 * Function to calculate a 10th+13th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_23_10 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_10 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_12 (x, p + 11)));
}

/**
 * Function to calculate a 11th+12th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_23_11 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_11 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_11 (x, p + 12)));
}

/**
 * Function to calculate a 12th+11th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_23_12 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_12 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_10 (x, p + 13)));
}

/**
 * Function to calculate a 13th+10th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_23_13 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_13 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_9 (x, p + 14)));
}

/**
 * Function to calculate a 14th+9th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_23_14 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_14 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_8 (x, p + 15)));
}

/**
 * Function to calculate a 15th+8th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_23_15 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_15 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_7 (x, p + 16)));
}

/**
 * Function to calculate a 16th+7th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_23_16 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_16 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_6 (x, p + 17)));
}

/**
 * Function to calculate a 17th+6th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_23_17 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_17 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_5 (x, p + 18)));
}

/**
 * Function to calculate a 18th+5th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_23_18 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_18 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_4 (x, p + 19)));
}

/**
 * Function to calculate a 19th+4th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_23_19 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_19 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_3 (x, p + 20)));
}

/**
 * Function to calculate a 20th+3rd order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_23_20 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_20 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_2 (x, p + 21)));
}

/**
 * Function to calculate a 21th+2nd order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_23_21 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_21 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_1 (x, p + 22)));
}

/**
 * Function to calculate a 1st+22th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_23_22 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_22 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x, vdupq_n_f64 (p[23])));
}

/**
 * Function to calculate a 0th+24th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_24_0 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (vdupq_n_f64 (p[0]),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_23 (x, p + 1)));
}

/**
 * Function to calculate a 1st+23th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_24_1 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_1 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_22 (x, p + 2)));
}

/**
 * Function to calculate a 2nd+22th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_24_2 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_2 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_21 (x, p + 3)));
}

/**
 * Function to calculate a 3rd+21th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_24_3 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_3 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_20 (x, p + 4)));
}

/**
 * Function to calculate a 4th+20th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_24_4 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_4 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_19 (x, p + 5)));
}

/**
 * Function to calculate a 5th+19th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_24_5 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_5 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_18 (x, p + 6)));
}

/**
 * Function to calculate a 6th+18th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_24_6 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_6 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_17 (x, p + 7)));
}

/**
 * Function to calculate a 7th+17th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_24_7 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_7 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_16 (x, p + 8)));
}

/**
 * Function to calculate a 8th+16th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_24_8 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_8 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_15 (x, p + 9)));
}

/**
 * Function to calculate a 9th+15th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_24_9 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_9 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_14 (x, p + 10)));
}

/**
 * Function to calculate a 10th+14th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_24_10 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_10 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_13 (x, p + 11)));
}

/**
 * Function to calculate a 11th+13th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_24_11 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_11 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_12 (x, p + 12)));
}

/**
 * Function to calculate a 12th+12th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_24_12 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_12 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_11 (x, p + 13)));
}

/**
 * Function to calculate a 13th+11th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_24_13 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_13 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_10 (x, p + 14)));
}

/**
 * Function to calculate a 14th+10th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_24_14 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_14 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_9 (x, p + 15)));
}

/**
 * Function to calculate a 15th+9th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_24_15 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_15 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_8 (x, p + 16)));
}

/**
 * Function to calculate a 16th+8th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_24_16 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_16 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_7 (x, p + 17)));
}

/**
 * Function to calculate a 17th+7th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_24_17 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_17 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_6 (x, p + 18)));
}

/**
 * Function to calculate a 18th+6th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_24_18 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_18 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_5 (x, p + 19)));
}

/**
 * Function to calculate a 19th+5th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_24_19 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_19 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_4 (x, p + 20)));
}

/**
 * Function to calculate a 20th+4th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_24_20 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_20 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_3 (x, p + 21)));
}

/**
 * Function to calculate a 21th+3rd order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_24_21 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_21 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_2 (x, p + 22)));
}

/**
 * Function to calculate a 22th+2nd order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_24_22 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_22 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_1 (x, p + 23)));
}

/**
 * Function to calculate a 1st+23th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_24_23 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_23 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x, vdupq_n_f64 (p[24])));
}

/**
 * Function to calculate a 0th+25th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_25_0 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (vdupq_n_f64 (p[0]),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_24 (x, p + 1)));
}

/**
 * Function to calculate a 1st+24th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_25_1 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_1 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_23 (x, p + 2)));
}

/**
 * Function to calculate a 2nd+23th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_25_2 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_2 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_22 (x, p + 3)));
}

/**
 * Function to calculate a 3rd+22th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_25_3 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_3 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_21 (x, p + 4)));
}

/**
 * Function to calculate a 4th+21th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_25_4 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_4 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_20 (x, p + 5)));
}

/**
 * Function to calculate a 5th+20th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_25_5 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_5 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_19 (x, p + 6)));
}

/**
 * Function to calculate a 6th+19th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_25_6 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_6 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_18 (x, p + 7)));
}

/**
 * Function to calculate a 7th+18th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_25_7 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_7 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_17 (x, p + 8)));
}

/**
 * Function to calculate a 8th+17th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_25_8 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_8 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_16 (x, p + 9)));
}

/**
 * Function to calculate a 9th+16th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_25_9 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_9 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_15 (x, p + 10)));
}

/**
 * Function to calculate a 10th+15th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_25_10 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_10 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_14 (x, p + 11)));
}

/**
 * Function to calculate a 11th+14th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_25_11 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_11 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_13 (x, p + 12)));
}

/**
 * Function to calculate a 12th+13th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_25_12 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_12 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_12 (x, p + 13)));
}

/**
 * Function to calculate a 13th+12th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_25_13 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_13 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_11 (x, p + 14)));
}

/**
 * Function to calculate a 14th+11th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_25_14 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_14 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_10 (x, p + 15)));
}

/**
 * Function to calculate a 15th+10th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_25_15 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_15 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_9 (x, p + 16)));
}

/**
 * Function to calculate a 16th+9th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_25_16 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_16 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_8 (x, p + 17)));
}

/**
 * Function to calculate a 17th+8th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_25_17 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_17 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_7 (x, p + 18)));
}

/**
 * Function to calculate a 18th+7th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_25_18 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_18 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_6 (x, p + 19)));
}

/**
 * Function to calculate a 19th+6th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_25_19 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_19 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_5 (x, p + 20)));
}

/**
 * Function to calculate a 20th+5th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_25_20 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_20 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_4 (x, p + 21)));
}

/**
 * Function to calculate a 21th+4th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_25_21 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_21 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_3 (x, p + 22)));
}

/**
 * Function to calculate a 22th+3rd order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_25_22 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_22 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_2 (x, p + 23)));
}

/**
 * Function to calculate a 23th+2nd order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_25_23 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_23 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_1 (x, p + 24)));
}

/**
 * Function to calculate a 1st+24th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_25_24 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_24 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x, vdupq_n_f64 (p[25])));
}

/**
 * Function to calculate a 0th+26th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_26_0 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (vdupq_n_f64 (p[0]),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_25 (x, p + 1)));
}

/**
 * Function to calculate a 1st+25th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_26_1 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_1 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_24 (x, p + 2)));
}

/**
 * Function to calculate a 2nd+24th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_26_2 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_2 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_23 (x, p + 3)));
}

/**
 * Function to calculate a 3rd+23th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_26_3 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_3 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_22 (x, p + 4)));
}

/**
 * Function to calculate a 4th+22th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_26_4 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_4 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_21 (x, p + 5)));
}

/**
 * Function to calculate a 5th+21th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_26_5 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_5 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_20 (x, p + 6)));
}

/**
 * Function to calculate a 6th+20th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_26_6 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_6 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_19 (x, p + 7)));
}

/**
 * Function to calculate a 7th+19th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_26_7 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_7 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_18 (x, p + 8)));
}

/**
 * Function to calculate a 8th+18th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_26_8 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_8 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_17 (x, p + 9)));
}

/**
 * Function to calculate a 9th+17th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_26_9 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_9 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_16 (x, p + 10)));
}

/**
 * Function to calculate a 10th+16th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_26_10 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_10 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_15 (x, p + 11)));
}

/**
 * Function to calculate a 11th+15th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_26_11 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_11 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_14 (x, p + 12)));
}

/**
 * Function to calculate a 12th+14th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_26_12 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_12 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_13 (x, p + 13)));
}

/**
 * Function to calculate a 13th+13th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_26_13 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_13 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_12 (x, p + 14)));
}

/**
 * Function to calculate a 14th+12th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_26_14 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_14 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_11 (x, p + 15)));
}

/**
 * Function to calculate a 15th+11th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_26_15 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_15 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_10 (x, p + 16)));
}

/**
 * Function to calculate a 16th+10th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_26_16 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_16 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_9 (x, p + 17)));
}

/**
 * Function to calculate a 17th+9th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_26_17 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_17 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_8 (x, p + 18)));
}

/**
 * Function to calculate a 18th+8th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_26_18 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_18 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_7 (x, p + 19)));
}

/**
 * Function to calculate a 19th+7th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_26_19 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_19 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_6 (x, p + 20)));
}

/**
 * Function to calculate a 20th+6th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_26_20 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_20 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_5 (x, p + 21)));
}

/**
 * Function to calculate a 21th+5th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_26_21 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_21 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_4 (x, p + 22)));
}

/**
 * Function to calculate a 22th+4th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_26_22 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_22 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_3 (x, p + 23)));
}

/**
 * Function to calculate a 23th+3rd order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_26_23 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_23 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_2 (x, p + 24)));
}

/**
 * Function to calculate a 24th+2nd order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_26_24 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_24 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_1 (x, p + 25)));
}

/**
 * Function to calculate a 1st+25th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_26_25 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_25 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x, vdupq_n_f64 (p[26])));
}

/**
 * Function to calculate a 0th+27th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_27_0 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (vdupq_n_f64 (p[0]),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_26 (x, p + 1)));
}

/**
 * Function to calculate a 1st+26th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_27_1 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_1 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_25 (x, p + 2)));
}

/**
 * Function to calculate a 2nd+25th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_27_2 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_2 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_24 (x, p + 3)));
}

/**
 * Function to calculate a 3rd+24th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_27_3 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_3 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_23 (x, p + 4)));
}

/**
 * Function to calculate a 4th+23th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_27_4 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_4 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_22 (x, p + 5)));
}

/**
 * Function to calculate a 5th+22th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_27_5 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_5 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_21 (x, p + 6)));
}

/**
 * Function to calculate a 6th+21th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_27_6 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_6 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_20 (x, p + 7)));
}

/**
 * Function to calculate a 7th+20th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_27_7 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_7 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_19 (x, p + 8)));
}

/**
 * Function to calculate a 8th+19th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_27_8 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_8 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_18 (x, p + 9)));
}

/**
 * Function to calculate a 9th+18th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_27_9 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_9 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_17 (x, p + 10)));
}

/**
 * Function to calculate a 10th+17th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_27_10 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_10 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_16 (x, p + 11)));
}

/**
 * Function to calculate a 11th+16th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_27_11 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_11 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_15 (x, p + 12)));
}

/**
 * Function to calculate a 12th+15th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_27_12 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_12 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_14 (x, p + 13)));
}

/**
 * Function to calculate a 13th+14th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_27_13 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_13 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_13 (x, p + 14)));
}

/**
 * Function to calculate a 14th+13th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_27_14 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_14 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_12 (x, p + 15)));
}

/**
 * Function to calculate a 15th+12th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_27_15 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_15 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_11 (x, p + 16)));
}

/**
 * Function to calculate a 16th+11th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_27_16 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_16 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_10 (x, p + 17)));
}

/**
 * Function to calculate a 17th+10th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_27_17 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_17 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_9 (x, p + 18)));
}

/**
 * Function to calculate a 18th+9th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_27_18 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_18 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_8 (x, p + 19)));
}

/**
 * Function to calculate a 19th+8th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_27_19 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_19 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_7 (x, p + 20)));
}

/**
 * Function to calculate a 20th+7th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_27_20 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_20 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_6 (x, p + 21)));
}

/**
 * Function to calculate a 21th+6th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_27_21 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_21 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_5 (x, p + 22)));
}

/**
 * Function to calculate a 22th+5th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_27_22 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_22 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_4 (x, p + 23)));
}

/**
 * Function to calculate a 23th+4th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_27_23 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_23 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_3 (x, p + 24)));
}

/**
 * Function to calculate a 24th+3rd order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_27_24 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_24 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_2 (x, p + 25)));
}

/**
 * Function to calculate a 25th+2nd order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_27_25 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_25 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_1 (x, p + 26)));
}

/**
 * Function to calculate a 1st+26th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_27_26 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_26 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x, vdupq_n_f64 (p[27])));
}

/**
 * Function to calculate a 0th+28th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_28_0 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (vdupq_n_f64 (p[0]),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_27 (x, p + 1)));
}

/**
 * Function to calculate a 1st+27th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_28_1 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_1 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_26 (x, p + 2)));
}

/**
 * Function to calculate a 2nd+26th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_28_2 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_2 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_25 (x, p + 3)));
}

/**
 * Function to calculate a 3rd+25th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_28_3 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_3 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_24 (x, p + 4)));
}

/**
 * Function to calculate a 4th+24th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_28_4 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_4 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_23 (x, p + 5)));
}

/**
 * Function to calculate a 5th+23th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_28_5 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_5 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_22 (x, p + 6)));
}

/**
 * Function to calculate a 6th+22th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_28_6 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_6 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_21 (x, p + 7)));
}

/**
 * Function to calculate a 7th+21th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_28_7 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_7 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_20 (x, p + 8)));
}

/**
 * Function to calculate a 8th+20th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_28_8 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_8 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_19 (x, p + 9)));
}

/**
 * Function to calculate a 9th+19th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_28_9 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_9 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_18 (x, p + 10)));
}

/**
 * Function to calculate a 10th+18th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_28_10 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_10 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_17 (x, p + 11)));
}

/**
 * Function to calculate a 11th+17th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_28_11 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_11 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_16 (x, p + 12)));
}

/**
 * Function to calculate a 12th+16th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_28_12 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_12 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_15 (x, p + 13)));
}

/**
 * Function to calculate a 13th+15th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_28_13 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_13 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_14 (x, p + 14)));
}

/**
 * Function to calculate a 14th+14th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_28_14 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_14 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_13 (x, p + 15)));
}

/**
 * Function to calculate a 15th+13th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_28_15 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_15 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_12 (x, p + 16)));
}

/**
 * Function to calculate a 16th+12th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_28_16 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_16 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_11 (x, p + 17)));
}

/**
 * Function to calculate a 17th+11th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_28_17 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_17 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_10 (x, p + 18)));
}

/**
 * Function to calculate a 18th+10th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_28_18 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_18 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_9 (x, p + 19)));
}

/**
 * Function to calculate a 19th+9th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_28_19 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_19 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_8 (x, p + 20)));
}

/**
 * Function to calculate a 20th+8th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_28_20 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_20 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_7 (x, p + 21)));
}

/**
 * Function to calculate a 21th+7th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_28_21 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_21 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_6 (x, p + 22)));
}

/**
 * Function to calculate a 22th+6th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_28_22 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_22 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_5 (x, p + 23)));
}

/**
 * Function to calculate a 23th+5th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_28_23 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_23 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_4 (x, p + 24)));
}

/**
 * Function to calculate a 24th+4th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_28_24 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_24 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_3 (x, p + 25)));
}

/**
 * Function to calculate a 25th+3rd order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_28_25 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_25 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_2 (x, p + 26)));
}

/**
 * Function to calculate a 26th+2nd order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_28_26 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_26 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_1 (x, p + 27)));
}

/**
 * Function to calculate a 1st+27th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_28_27 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_27 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x, vdupq_n_f64 (p[28])));
}

/**
 * Function to calculate a 0th+29th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_29_0 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (vdupq_n_f64 (p[0]),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_28 (x, p + 1)));
}

/**
 * Function to calculate a 1st+28th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_29_1 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_1 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_27 (x, p + 2)));
}

/**
 * Function to calculate a 2nd+27th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_29_2 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_2 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_26 (x, p + 3)));
}

/**
 * Function to calculate a 3rd+26th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_29_3 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_3 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_25 (x, p + 4)));
}

/**
 * Function to calculate a 4th+25th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_29_4 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_4 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_24 (x, p + 5)));
}

/**
 * Function to calculate a 5th+24th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_29_5 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_5 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_23 (x, p + 6)));
}

/**
 * Function to calculate a 6th+23th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_29_6 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_6 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_22 (x, p + 7)));
}

/**
 * Function to calculate a 7th+22th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_29_7 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_7 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_21 (x, p + 8)));
}

/**
 * Function to calculate a 8th+21th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_29_8 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_8 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_20 (x, p + 9)));
}

/**
 * Function to calculate a 9th+20th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_29_9 (const float64x2_t x,   ///< float64x2_t vector.
                         const double *p)       ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_9 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_19 (x, p + 10)));
}

/**
 * Function to calculate a 10th+19th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_29_10 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_10 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_18 (x, p + 11)));
}

/**
 * Function to calculate a 11th+18th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_29_11 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_11 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_17 (x, p + 12)));
}

/**
 * Function to calculate a 12th+17th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_29_12 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_12 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_16 (x, p + 13)));
}

/**
 * Function to calculate a 13th+16th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_29_13 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_13 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_15 (x, p + 14)));
}

/**
 * Function to calculate a 14th+15th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_29_14 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_14 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_14 (x, p + 15)));
}

/**
 * Function to calculate a 15th+14th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_29_15 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_15 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_13 (x, p + 16)));
}

/**
 * Function to calculate a 16th+13th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_29_16 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_16 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_12 (x, p + 17)));
}

/**
 * Function to calculate a 17th+12th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_29_17 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_17 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_11 (x, p + 18)));
}

/**
 * Function to calculate a 18th+11th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_29_18 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_18 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_10 (x, p + 19)));
}

/**
 * Function to calculate a 19th+10th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_29_19 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_19 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_9 (x, p + 20)));
}

/**
 * Function to calculate a 20th+9th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_29_20 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_20 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_8 (x, p + 21)));
}

/**
 * Function to calculate a 21th+8th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_29_21 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_21 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_7 (x, p + 22)));
}

/**
 * Function to calculate a 22th+7th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_29_22 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_22 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_6 (x, p + 23)));
}

/**
 * Function to calculate a 23th+6th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_29_23 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_23 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_5 (x, p + 24)));
}

/**
 * Function to calculate a 24th+5th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_29_24 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_24 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_4 (x, p + 25)));
}

/**
 * Function to calculate a 25th+4th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_29_25 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_25 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_3 (x, p + 26)));
}

/**
 * Function to calculate a 26th+3rd order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_29_26 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_26 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_2 (x, p + 27)));
}

/**
 * Function to calculate a 27th+2nd order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_29_27 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_27 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x,
                               jbm_2xf64_polynomial_1 (x, p + 28)));
}

/**
 * Function to calculate a 1st+28th order rational (float64x2_t).
 *
 * \return float64x2_t vector of rational values.
 */
static inline float64x2_t
jbm_2xf64_rational_29_28 (const float64x2_t x,  ///< float64x2_t vector.
                          const double *p)      ///< array of coefficients.
{
  return vdivq_f64 (jbm_2xf64_polynomial_28 (x, p),
                    vmlaq_f64 (vdupq_n_f64 (1.), x, vdupq_n_f64 (p[29])));
}

/**
 * Function to calculate the well-conditioned function cbrt(x) for x
 * \f$\in\left[\frac12\;,1\right]\f$ (float64x2_t).
 *
 * \return function value (float64x2_t).
 */
static inline float64x2_t
jbm_2xf64_cbrtwc (const float64x2_t x)
                  ///< float64x2_t vector \f$\in\left[\frac12,\;1\right]\f$.
{
  return jbm_2xf64_rational_11_6 (x, K_CBRTWC_F64);
}

/**
 * Function to calculate the function cbrt(x) using the jbm_2xf64_cbrtwc
 * function (float64x2_t).
 *
 * \return function value (float64x2_t).
 */
static inline float64x2_t
jbm_2xf64_cbrt (const float64x2_t x)    ///< float64x2_t vector.
{
  float64x2_t xa, f, s;
  int64x2_t e, q, r;
  xa = jbm_2xf64_abs (x);
  f = jbm_2xf64_frexp (xa, &e);
  // q = floor (e / 3)
  q = vcvtmq_s64_f64 (vmulq_f64 (vcvtq_f64_s64 (e), vdupq_n_f64 (1. / 3.)));
  // r = e - 3 * q
  r = vsubq_s64 (e, vaddq_s64 (q, vaddq_s64 (q, q)));
  s = vdupq_n_f64 (1.);
  s = vbslq_f64 (vceqq_s64 (r, vdupq_n_s64 (1)), JBM_2xF64_CBRT2, s);
  s = vbslq_f64 (vceqq_s64 (r, vdupq_n_s64 (2)), JBM_2xF64_CBRT4, s);
  f = vmulq_f64 (jbm_2xf64_cbrtwc (f), s);
  f = jbm_2xf64_ldexp (f, q);
  f = jbm_2xf64_copysign (f, x);
  return
    vbslq_f64 (vorrq_u64 (vceqq_f64 (xa, vdupq_n_f64 (0.)),
                          vorrq_u64 (vceqq_f64 (xa, vdupq_n_f64 (INFINITY)),
                                     vmvnq_u64 (vceqq_f64 (xa, xa)))), x, f);
}

/**
 * Function to calculate the well-conditioned function expm1(x) for x in
 * [-log(2)/2,log(2)/2] (float64x2_t).
 *
 * \return function value (float64x2_t).
 */
static inline float64x2_t
jbm_2xf64_expm1wc (const float64x2_t x)
///< float64x2_t vector \f$\in\left[-\log(2)/2,\log(2)/2\right]\f$.
{
  return vmulq_f64 (x, jbm_2xf64_rational_8_2 (x, K_EXPM1WC_F64));
}

/**
 * Function to calculate the well-conditioned function exp2(x) for x in
 * \f$\in\left[\frac12\;,1\right]\f$ (float64x2_t).
 *
 * \return function value.
 */
static inline float64x2_t
jbm_2xf64_exp2wc (const float64x2_t x)
  ///< float64x2_t vector \f$\in[\frac12,1]\f$.
{
  return jbm_2xf64_rational_9_4 (x, K_EXP2WC_F64);
}

/**
 * Function to calculate the function exp2(x) using the jbm_2xf64_expwc and
 * jbm_2xf64_ldexp functions.
 *
 * \return function value (float64x2_t).
 */
static inline float64x2_t
jbm_2xf64_exp2 (const float64x2_t x)    ///< float64x2_t vector.
{
  const float64x2_t y = vrndmq_f64 (x);
  const float64x2_t yc
    = vmaxq_f64 (vminq_f64 (y, vdupq_n_f64 (1024.)), vdupq_n_f64 (-1075.));
  const uint64x2_t huge = vcgtq_f64 (jbm_2xf64_abs (x), vdupq_n_f64 (1075.));
  const float64x2_t r
    = vreinterpretq_f64_u64
    (vbicq_u64 (vreinterpretq_u64_f64 (vsubq_f64 (x, y)), huge));
  return jbm_2xf64_ldexp (jbm_2xf64_exp2wc (r), vcvtq_s64_f64 (yc));
}

/**
 * Function to calculate the function exp(x) using the jbm_2xf64_exp2 function.
 *
 * \return function value (float64x2_t).
 */
static inline float64x2_t
jbm_2xf64_exp (const float64x2_t x)     ///< float64x2_t vector.
{
  return jbm_2xf64_exp2 (vmulq_f64 (x, vdupq_n_f64 (M_LOG2E)));
}

/**
 * Function to calculate the function exp10(x) using the jbm_2xf64_exp2
 * function (float64x2_t).
 *
 * \return function value (float64x2_t).
 */
static inline float64x2_t
jbm_2xf64_exp10 (const float64x2_t x)   ///< float64x2_t vector.
{
  return jbm_2xf64_exp2 (vmulq_f64 (x, vdupq_n_f64 (JBM_LOG2_10)));
}

/**
 * Function to calculate the function expm1(x) using the jbm_2xf64_expm1wc and
 * jbm_2xf64_exp functions (float64x2_t).
 *
 * \return function value (float64x2_t).
 */
static inline float64x2_t
jbm_2xf64_expm1 (const float64x2_t x)   ///< float64x2_t vector.
{
  return vbslq_f64 (vcltq_f64 (jbm_2xf64_abs (x),
                               vdupq_n_f64 (M_LN2 / 2.)),
                    jbm_2xf64_expm1wc (x),
                    vsubq_f64 (jbm_2xf64_exp (x), vdupq_n_f64 (1.)));
}

/**
 * Function to calculate the well-conditioned function log2(1+x) for x in
 * \f$[\sqrt{0.5}-1,\sqrt{2}-1]\f$ (float64x2_t).
 *
 * \return function value (float64x2_t).
 */
static inline float64x2_t
jbm_2xf64_log2wc (const float64x2_t x)
///< float64x2_t vector \f$[\sqrt{0.5}-1,\sqrt{2}-1]\f$.
{
  return vmulq_f64 (x, jbm_2xf64_rational_11_5 (x, K_LOG2WC_F64));
}

/**
 * Function to calculate the function log2(x) using jbm_logwc_2xf64 and
 * jbm_2xf64_frexp
 *
 * \return function value (float64x2_t).
 */
static inline float64x2_t
jbm_2xf64_log2 (const float64x2_t x)    ///< float64x2_t vector.
{
  const float64x2_t z = vdupq_n_f64 (0.f);
  float64x2_t y;
  int64x2_t e;
  uint64x2_t m;
  y = jbm_2xf64_frexp (x, &e);
  m = vcltq_f64 (y, vdupq_n_f64 (M_SQRT1_2));
  y = vbslq_f64 (m, vaddq_f64 (y, y), y);
  e = vbslq_s64 (m, vsubq_s64 (e, vdupq_n_s64 (1)), e);
  y = vaddq_f64 (jbm_2xf64_log2wc (vsubq_f64 (y, vdupq_n_f64 (1.))),
                 vcvtq_f64_s64 (e));
  y = vbslq_f64 (vceqq_f64 (x, z), vdupq_n_f64 (-INFINITY), y);
  y = vbslq_f64 (vceqq_f64 (x, vdupq_n_f64 (INFINITY)), x, y);
  y = vbslq_f64 (vcltq_f64 (x, z), vdupq_n_f64 (NAN), y);
  return vbslq_f64 (vceqq_f64 (x, x), y, x);
}

/**
 * Function to calculate the function log(x) using jbm_2xf64_log2 (float64x2_t).
 *
 * \return function value (float64x2_t).
 */
static inline float64x2_t
jbm_2xf64_log (const float64x2_t x)     ///< float64x2_t vector.
{
  return vmulq_f64 (jbm_2xf64_log2 (x), vdupq_n_f64 (M_LN2));
}

/**
 * Function to calculate the function log10(x) using jbm_2xf64_log2 (float64x2_t).
 *
 * \return function value (float64x2_t).
 */
static inline float64x2_t
jbm_2xf64_log10 (const float64x2_t x)   ///< float64x2_t vector.
{
  return vmulq_f64 (jbm_2xf64_log2 (x), vdupq_n_f64 (JBM_LOG10_2));
}

/**
 * Function to calculate the function log2(1+x) from jbm_2xf64_log2wc and
 * jbm_2xf64_frexp (float64x2_t).
 *
 * \return function value (float64x2_t).
 */
static inline float64x2_t
jbm_2xf64_log2p1 (const float64x2_t x)  ///< float64x2_t vector.
{
  const float64x2_t v0 = vdupq_n_f64 (0.);
  const float64x2_t v1 = vdupq_n_f64 (1.);
  const uint64x2_t m_wc
    = vandq_u64 (vcgeq_f64 (x, vdupq_n_f64 (M_SQRT1_2 - 1.)),
                 vcleq_f64 (x, vdupq_n_f64 (M_SQRT2 - 1.)));
  const uint64x2_t m_ltm1 = vcltq_f64 (x, vdupq_n_f64 (-1.));
  const uint64x2_t m_eqm1 = vceqq_f64 (x, vdupq_n_f64 (-1.));
  const uint64x2_t m_inf = vceqq_f64 (x, vdupq_n_f64 (INFINITY));
  const uint64x2_t m_big = vcgtq_f64 (x, vdupq_n_f64 (0x1p53));
  const float64x2_t u = vbslq_f64 (m_big, x, vaddq_f64 (v1, x));
  int64x2_t e;
  float64x2_t y = jbm_2xf64_frexp (u, &e);
  const uint64x2_t m_adj = vcltq_f64 (y, vdupq_n_f64 (M_SQRT1_2));
  y = vbslq_f64 (m_adj, vaddq_f64 (y, y), y);
  e = vbslq_s64 (m_adj, vsubq_s64 (e, vdupq_n_s64 (1)), e);
  const float64x2_t arg = vbslq_f64 (m_wc, x, vsubq_f64 (y, v1));
  const float64x2_t ef = vbslq_f64 (m_wc, v0, vcvtq_f64_s64 (e));
  float64x2_t res = vaddq_f64 (jbm_2xf64_log2wc (arg), ef);
  res = vbslq_f64 (m_inf, vdupq_n_f64 (INFINITY), res);
  res = vbslq_f64 (m_eqm1, vdupq_n_f64 (-INFINITY), res);
  return
    vreinterpretq_f64_u64 (vorrq_u64 (vreinterpretq_u64_f64 (res), m_ltm1));
}

/**
 * Function to calculate the function log(1+x) from jbm_2xf64_log2p1
 * (float64x2_t).
 *
 * \return function value (float64x2_t).
 */
static inline float64x2_t
jbm_2xf64_log1p (const float64x2_t x)   ///< float64x2_t vector.
{
  return vmulq_n_f64 (jbm_2xf64_log2p1 (x), M_LN2);
}

/**
 * Function to calculate the function log10(1+x) from jbm_2xf64_log2p1
 * (float64x2_t).
 *
 * \return function value (float64x2_t).
 */
static inline float64x2_t
jbm_2xf64_log10p1 (const float64x2_t x) ///< float64x2_t vector.
{
  return vmulq_n_f64 (jbm_2xf64_log2p1 (x), JBM_LOG10_2);
}

/**
 * Function to calculate the function x^e with e an integer number
 * (float64x2_t).
 *
 * \return function value (float64x2_t).
 */
static inline float64x2_t
jbm_2xf64_pown (const float64x2_t x,    ///< float64x2_t vector.
                const int e)    ///< exponent (int).
{
  float64x2_t f, xn;
  unsigned int i;
  f = vdupq_n_f64 (1.);
  if (e < 0)
    {
      xn = vdivq_f64 (f, x);
      i = -(unsigned int) e;
    }
  else
    {
      xn = x;
      i = (unsigned int) e;
    }
  for (;;)
    {
      if (i & 1)
        f = vmulq_f64 (f, xn);
      i >>= 1;
      if (!i)
        break;
      xn = jbm_2xf64_sqr (xn);
    }
  return f;
}

/**
 * Function to calculate the function f64 using the jbm_2xf64_exp2 and
 * jbm_2xf64_log2 functions.
 *
 * \return function value (float64x2_t).
 */
static inline float64x2_t
jbm_2xf64_pow (const float64x2_t x,     ///< float64x2_t vector.
               const float64x2_t e)     ///< exponent (float64x2_t).
{
  return jbm_2xf64_exp2 (vmulq_f64 (e, jbm_2xf64_log2 (x)));
}

/**
 * Function to calculate the well-conditioned function tan(x) for x in
 * [-pi/4,pi/4] (float64x2_t)
 *
 * \return function value (float64x2_t).
 */
static inline float64x2_t
jbm_2xf64_tanwc (const float64x2_t x)
  ///< float64x2_t vector \f$\in\left[-\pi/4,\pi/4\right]\f$.
{
  return vmulq_f64 (x, jbm_2xf64_rational_6_3 (jbm_2xf64_sqr (x), K_TANWC_F64));
}

/**
 * Function to calculate the well-conditioned functions sin(x) and cos(x) for
 * x in [-pi/4,pi/4] (float64x2_t).
 */
static inline void
jbm_2xf64_sincoswc (const float64x2_t x,
                    ///< float64x2_t vector \f$\in\left[-\pi/4,\pi/4\right]\f$.
                    float64x2_t *s,
                    ///< pointer to the f64 function value (float64x2_t).
                    float64x2_t *c)
  ///< pointer to the f64 function value (float64x2_t).
{
  const float64x2_t x2 = jbm_2xf64_sqr (x);
  *s = vmulq_f64 (x, jbm_2xf64_polynomial_6 (x2, K_SINWC_F64));
  *c = jbm_2xf64_polynomial_6 (x2, K_COSWC_F64);
}

/**
 * Function to calculate reduction to \f$2\,\pi\f$ in trigonometric functions
 * (float64x2_t).
 *
 * \return reduced vector (float64x2_t).
 */
static inline float64x2_t
jbm_2xf64_trig (const float64x2_t x,    ///< float64x2_t vector.
                int64x2_t *q)   ///< quadrant (int64x2_t).
{
  const float64x2_t rf = vrndnq_f64 (vmulq_n_f64 (x, M_2_PI));
  const uint64x2_t big = vcgtq_f64 (jbm_2xf64_abs (rf), vdupq_n_f64 (0x1p51));
  const float64x2_t r = vbslq_f64 (big, vdupq_n_f64 (0.), rf);
  *q = vcvtq_s64_f64 (r);
  const float64x2_t y = vfmsq_n_f64 (x, r, JBM_F64_PI_2_HI);
  return vfmsq_n_f64 (y, r, JBM_F64_PI_2_LO);
}

/**
 * Function to calculate the function sin(x) from jbm_2xf64_sincoswc
 * approximations (float64x2_t).
 *
 * \return function value (float64x2_t).
 */
static inline float64x2_t
jbm_2xf64_sin (const float64x2_t x)     ///< float64x2_t vector.
{
  float64x2_t s, c;
  int64x2_t q;
  uint64x2_t qu;
  jbm_2xf64_sincoswc (jbm_2xf64_trig (x, &q), &s, &c);
  qu = vreinterpretq_u64_s64 (q);
  return
    vbslq_f64
    (vceqq_f64 (jbm_2xf64_abs (x), vdupq_n_f64 (INFINITY)), vsubq_f64 (x, x),
     vreinterpretq_f64_u64
     (veorq_u64
      (vreinterpretq_u64_f64 (vbslq_f64 (vtstq_u64 (qu, vdupq_n_u64 (1ull)),
                                         c, s)),
       vandq_u64 (vtstq_u64 (qu, vdupq_n_u64 (2ull)),
                  vdupq_n_u64 (0x8000000000000000ull)))));
}

/**
 * Function to calculate the function cos(x) from jbm_2xf64_sincoswc
 * approximations (float64x2_t).
 *
 * \return function value (float64x2_t).
 */
static inline float64x2_t
jbm_2xf64_cos (const float64x2_t x)     ///< float64x2_t vector.
{
  const uint64x2_t v1 = vdupq_n_u64 (1ull);
  float64x2_t s, c;
  int64x2_t q;
  uint64x2_t qu;
  jbm_2xf64_sincoswc (jbm_2xf64_trig (x, &q), &s, &c);
  qu = vreinterpretq_u64_s64 (q);
  return
    vbslq_f64
    (vceqq_f64 (jbm_2xf64_abs (x), vdupq_n_f64 (INFINITY)), vsubq_f64 (x, x),
     vreinterpretq_f64_u64
     (veorq_u64 (vreinterpretq_u64_f64 (vbslq_f64 (vtstq_u64 (qu, v1), s, c)),
                 vandq_u64 (vtstq_u64 (vaddq_u64 (qu, v1), vdupq_n_u64 (2ull)),
                            vdupq_n_u64 (0x8000000000000000ull)))));
}

/**
 * Function to calculate the functions sin(x) and cos(x) from jbm_2xf64_sincoswc
 * approximations (float64x2_t).
 */
static inline void
jbm_2xf64_sincos (const float64x2_t x,
                  ///< float64x2_t vector \f$\in\left[-\pi/4,\pi/4\right]\f$.
                  float64x2_t *s,
                  ///< pointer to the f64 function value (float64x2_t).
                  float64x2_t *c)
  ///< pointer to the f64 function value (float64x2_t).
{
  const uint64x2_t v1 = vdupq_n_u64 (1ull);
  const uint64x2_t v2 = vdupq_n_u64 (2ull);
  const uint64x2_t vs = vdupq_n_u64 (0x8000000000000000ull);
  const float64x2_t vnan = vsubq_f64 (x, x);
  const uint64x2_t is_inf
    = vceqq_f64 (jbm_2xf64_abs (x), vdupq_n_f64 (INFINITY));
  float64x2_t sr, cr;
  int64x2_t q;
  uint64x2_t qu, mo;
  jbm_2xf64_sincoswc (jbm_2xf64_trig (x, &q), &sr, &cr);
  qu = vreinterpretq_u64_s64 (q);
  mo = vtstq_u64 (qu, v1);
  *s = vbslq_f64
    (is_inf, vnan,
     vreinterpretq_f64_u64 (veorq_u64 (vreinterpretq_u64_f64 (vbslq_f64 (mo, cr,
                                                                         sr)),
                                       vandq_u64 (vtstq_u64 (qu, v2), vs))));
  *c = vbslq_f64
    (is_inf, vnan,
     vreinterpretq_f64_u64
     (veorq_u64 (vreinterpretq_u64_f64 (vbslq_f64 (mo, sr, cr)),
                 vandq_u64 (vtstq_u64 (vaddq_u64 (qu, v1), v2), vs))));
}

/**
 * Function to calculate the function tan(x) from jbm_2xf64_tanwc function
 * (float64x2_t).
 *
 * \return function value (float64x2_t).
 */
static inline float64x2_t
jbm_2xf64_tan (const float64x2_t x)     ///< float64x2_t vector.
{
  const int64x2_t v1 = vdupq_n_s64 (1);
  float64x2_t y;
  int64x2_t q;
  y = jbm_2xf64_tanwc (jbm_2xf64_trig (x, &q));
  y = vbslq_f64 (vceqq_s64 (vandq_s64 (q, v1), v1),
                 vdivq_f64 (vdupq_n_f64 (-1.), y), y);
  return vbslq_f64 (vceqq_f64 (jbm_2xf64_abs (x), vdupq_n_f64 (INFINITY)),
                    vsubq_f64 (x, x), y);
}

/**
 * Function to calculate the well-conditioned function atan(x) for x in [-1,1]
 * (float64x2_t).
 *
 * \return function value (float64x2_t).
 */
static inline float64x2_t
jbm_2xf64_atanwc (const float64x2_t x)
  ///< float64x2_t vector \f$\in\left[-1,1\right]\f$.
{
  return
    vmulq_f64 (x, jbm_2xf64_rational_11_5 (jbm_2xf64_sqr (x), K_ATANWC_F64));
}

/**
 * Function to calculate the function atan(x) using the jbm_2xf64_atanwc
 * function (float64x2_t).
 *
 * \return function value (float64x2_t in [-pi/2,pi/2]).
 */
static inline float64x2_t
jbm_2xf64_atan (const float64x2_t x)    ///< double number.
{
  float64x2_t f, ax;
  uint64x2_t m;
  ax = jbm_2xf64_abs (x);
  m = vcgtq_f64 (ax, vdupq_n_f64 (1.));
  ax = vbslq_f64 (m, jbm_2xf64_reciprocal (ax), ax);
  f = jbm_2xf64_atanwc (ax);
  f = vbslq_f64 (m, vsubq_f64 (vdupq_n_f64 (M_PI_2), f), f);
  return vbslq_f64 (vcltzq_f64 (x), jbm_2xf64_opposite (f), f);
}

/**
 * Function to calculate the function atan2(y,x) using the jbm_2xf64_atan
 * function (float64x2_t).
 *
 * \return function value (in [-pi,pi]) (float64x2_t).
 */
static inline float64x2_t
jbm_2xf64_atan2 (const float64x2_t y,   ///< float64x2_t y component.
                 const float64x2_t x)   ///< float64x2_t x component.
{
  const uint64x2_t sx
    = vreinterpretq_u64_s64 (vshrq_n_s64 (vreinterpretq_s64_f64 (x), 63));
  const float64x2_t f = jbm_2xf64_atan (vdivq_f64 (y, x));
  const float64x2_t g
    = vaddq_f64 (f, jbm_2xf64_copysign (vdupq_n_f64 (M_PI), y));
  return vbslq_f64 (sx, g, f);
}

/**
 * Function to calculate the function asin(x) using the jbm_2xf64_atan function
 * (float64x2_t).
 *
 * \return function value (float64x2_t in [-pi/2,pi/2]).
 */
static inline float64x2_t
jbm_2xf64_asin (const float64x2_t x)    ///< float64x2_t number.
{
  return
    jbm_2xf64_atan (vdivq_f64 (x, vsqrtq_f64 (vfmsq_f64 (vdupq_n_f64 (1.),
                                                         x, x))));
}

/**
 * Function to calculate the function acos(x) using the jbm_2xf64_atan function
 * (float64x2_t).
 *
 * \return function value (float64x2_t in [0,pi]).
 */
static inline float64x2_t
jbm_2xf64_acos (const float64x2_t x)    ///< float64x2_t number.
{
  const float64x2_t k1 = vdupq_n_f64 (1.);
  return
    jbm_2xf64_dbl
    (jbm_2xf64_atan (vsqrtq_f64 (vdivq_f64 (vsubq_f64 (k1, x),
                                            vaddq_f64 (k1, x)))));

}

/**
 * Function to calculate the function sinh(x) of a float64x2_t vector.
 *
 * \return function value (float64x2_t).
 */
static inline float64x2_t
jbm_2xf64_sinh (const float64x2_t x)    ///< float64x2_t number.
{
  const float64x2_t ax = jbm_2xf64_abs (x);
  const float64x2_t f = jbm_2xf64_expm1wc (ax);
  const float64x2_t h = jbm_2xf64_exp (vsubq_f64 (ax, vdupq_n_f64 (M_LN2)));
  return
    jbm_2xf64_copysign
    (vbslq_f64 (vcltq_f64 (ax, vdupq_n_f64 (0.5 * M_LN2)),
                vmulq_n_f64 (vaddq_f64 (f,
                                        vdivq_f64 (f,
                                                   vaddq_f64 (vdupq_n_f64 (1.),
                                                              f))), 0.5),
                vsubq_f64 (h, vdivq_f64 (vdupq_n_f64 (0.25), h))), x);
}

/**
 * Function to calculate the function cosh(x).
 *
 * \return function value (float64x2_t).
 */
static inline float64x2_t
jbm_2xf64_cosh (const float64x2_t x)    ///< float64x2_t number.
{
  const float64x2_t h
    = jbm_2xf64_exp (vsubq_f64 (jbm_2xf64_abs (x), vdupq_n_f64 (M_LN2)));
  return vaddq_f64 (h, vdivq_f64 (vdupq_n_f64 (0.25), h));
}

/**
 * Function to calculate the function tanh(x).
 *
 * \return function value (float64x2_t).
 */
static inline float64x2_t
jbm_2xf64_tanh (const float64x2_t x)    ///< float64x2_t number.
{
  const float64x2_t x2 = jbm_2xf64_dbl (x);
  float64x2_t f = jbm_2xf64_expm1 (x2);
  f = vdivq_f64 (f, vaddq_f64 (f, vdupq_n_f64 (2.)));
  f = vbslq_f64 (vcgtq_f64 (x2, vdupq_n_f64 (JBM_DBL_MAX_E_EXP)),
                 vdupq_n_f64 (1.), f);
  return vbslq_f64 (vcltq_f64 (x2, vdupq_n_f64 (-JBM_DBL_MAX_E_EXP)),
                    vdupq_n_f64 (-1.), f);

}

/**
 * Function to calculate the function asinh(x) (float64x2_t).
 *
 * \return function value (float64x2_t).
 */
static inline float64x2_t
jbm_2xf64_asinh (const float64x2_t x)   ///< float64x2_t vector.
{
  const float64x2_t ax = jbm_2xf64_abs (x);
  const float64x2_t v1 = vdupq_n_f64 (1.);
  const float64x2_t ax2 = jbm_2xf64_sqr (ax);
  const float64x2_t d = vaddq_f64 (vsqrtq_f64 (vaddq_f64 (ax2, v1)), v1);
  const float64x2_t num = vaddq_f64 (ax, vdivq_f64 (ax2, d));
  const uint64x2_t big = vcgtq_f64 (ax, vdupq_n_f64 (0x1p32));
  const float64x2_t y_norm = jbm_2xf64_log1p (num);
  const float64x2_t y_big = vaddq_f64 (jbm_2xf64_log (ax), vdupq_n_f64 (M_LN2));
  const float64x2_t y = vbslq_f64 (big, y_big, y_norm);
  return jbm_2xf64_copysign (y, x);
}

/**
 * Function to calculate the function acosh(x) (float64x2_t).
 *
 * \return function value (float64x2_t).
 */
static inline float64x2_t
jbm_2xf64_acosh (const float64x2_t x)   ///< float64x2_t vector.
{
  const float64x2_t v1 = vdupq_n_f64 (1.);
  const float64x2_t x1 = vsubq_f64 (x, v1);
  const float64x2_t rad = vmaxq_f64 (vfmaq_f64 (x1, x1, x), vdupq_n_f64 (0.));
  const float64x2_t num = vaddq_f64 (x1, vsqrtq_f64 (rad));
  const uint64x2_t big = vcgtq_f64 (x, vdupq_n_f64 (0x1p32));
  const uint64x2_t lt1 = vcltq_f64 (x, v1);
  float64x2_t y = jbm_2xf64_log1p (num);
  const float64x2_t y_big = vaddq_f64 (jbm_2xf64_log (x), vdupq_n_f64 (M_LN2));
  y = vbslq_f64 (big, y_big, y);
  return vreinterpretq_f64_u64 (vorrq_u64 (vreinterpretq_u64_f64 (y), lt1));
}

/**
 * Function to calculate the function atanh(x) using jbm_2xf64_log1p and
 * jbm_2xf64_copysign (float64x2_t).
 *
 * \return function value (float64x2_t).
 */
static inline float64x2_t
jbm_2xf64_atanh (const float64x2_t x)   ///< float64x2_t vector.
{
  const float64x2_t ax = jbm_2xf64_abs (x);
  const float64x2_t v1 = vdupq_n_f64 (1.);
  const float64x2_t y
    = vmulq_n_f64 (jbm_2xf64_log1p (vdivq_f64 (vaddq_f64 (ax, ax),
                                               vsubq_f64 (v1, ax))), 0.5);
  return vbslq_f64 (vcgtq_f64 (ax, v1), vdupq_n_f64 (NAN),
                    jbm_2xf64_copysign (y, x));
}

/**
 * Function to calculate the well-conditioned function erf(x) for x in
 * [-1,1] (float64x2_t).
 *
 * \return function value (float64x2_t).
 */
static inline float64x2_t
jbm_2xf64_erfwc (const float64x2_t x)
  ///< float64x2_t vector \f$\in\left[-1,1\right]\f$.
{
  return vmulq_f64 (x, jbm_2xf64_rational_9_4 (jbm_2xf64_sqr (x), K_ERFWC_F64));
}

/**
 * Function to calculate the well-conditioned function erfc(x) for
 * \f$x\in[1,\infty]\f$ (float64x2_t).
 *
 * \return function value (float64x2_t).
 */
static inline float64x2_t
jbm_2xf64_erfcwc (const float64x2_t x)
  ///< float64x2_t vector \f$\in\left[1,\infty\right]\f$.
{
  float64x2_t f, x2;
  x2 = jbm_2xf64_sqr (x);
  f = vmulq_f64 (jbm_2xf64_rational_16_8 (jbm_2xf64_reciprocal (x),
                                          K_ERFCWC_F64),
                 vdivq_f64 (x, jbm_2xf64_exp (x2)));
  return vbslq_f64 (vcgtq_f64 (x, vdupq_n_f64 (K_ERFC_MAX_F64)),
                    vdupq_n_f64 (0.), f);

}

/**
 * Function to calculate the function erf(x) using jbm_2xf64_erfwc and
 * jbm_2xf64_erfcwc (float64x2_t).
 *
 * \return function value (float64x2_t).
 */
static inline float64x2_t
jbm_2xf64_erf (const float64x2_t x)     ///< float64x2_t vector.
{
  const float64x2_t u = vdupq_n_f64 (1.);
  float64x2_t ax, f;
  ax = jbm_2xf64_abs (x);
  f = jbm_2xf64_copysign (vsubq_f64 (u, jbm_2xf64_erfcwc (ax)), x);
  return vbslq_f64 (vcltq_f64 (ax, u), jbm_2xf64_erfwc (x), f);

}

/**
 * Function to calculate the function erfc(x) using jbm_2xf64_erfwc and
 * jbm_2xf64_erfcwc (float64x2_t).
 *
 * \return function value (float64x2_t).
 */
static inline float64x2_t
jbm_2xf64_erfc (const float64x2_t x)    ///< float64x2_t vector.
{
  const float64x2_t ax = jbm_2xf64_abs (x);
  const float64x2_t u = vdupq_n_f64 (1.);
  const float64x2_t yc = jbm_2xf64_erfcwc (ax);
  return vbslq_f64 (vcgtq_f64 (ax, u),
                    vbslq_f64 (vcltq_f64 (x, vdupq_n_f64 (0.)),
                               vsubq_f64 (vdupq_n_f64 (2.), yc), yc),
                    vsubq_f64 (u, jbm_2xf64_erfwc (x)));
}

/**
 * Function to check small float64x2_t vectors.
 *
 * \return 1 on small number, 0 otherwise.
 */
static inline uint64x2_t
jbm_2xf64_small (const float64x2_t x)   ///< float64x2_t vector.
{
  return vcltq_f64 (jbm_2xf64_abs (x), vdupq_n_f64 (DBL_EPSILON));
}

/**
 * Function to calculate the float64x2_t vector with the components with lower
 * module in the [a, b] interval.
 * \f$\mathrm{modmin}(a, b)=\left\{\begin{array}{lc}
 * 0, & a\cdot b\le 0;\\
 * a, & a,b\ne 0,\;|a|<|b|;\\
 * b, & a,b\ne 0,\;|a|\ge|b|;
 * \end{array}\right.\f$.
 *
 * \return modmin float64x2_t vector.
 */
static inline float64x2_t
jbm_2xf64_modmin (const float64x2_t a,  ///< 1st float64x2_t vector.
                  const float64x2_t b)  ///< 2nd float64x2_t vector.
{
  float64x2_t aa, ab, y, z;
  z = vdupq_n_f64 (0.);
  ab = vmulq_f64 (a, b);
  y = vbslq_f64 (vcleq_f64 (ab, z), z, a);
  aa = jbm_2xf64_abs (y);
  ab = jbm_2xf64_abs (b);
  return vbslq_f64 (vcgtq_f64 (aa, ab), b, y);
}

/**
 * Function to interchange 2 float64x2_t numbers.
 */
static inline void
jbm_2xf64_change (float64x2_t *restrict a,
                  ///< 1st float64x2_t vector pointer.
                  float64x2_t *restrict b)
                  ///< 2nd float64x2_t vector pointer.
{
  float64x2_t c;
  JB_CHANGE (*a, *b, c);
}

/**
 * Function to perform an extrapolation between 2 float64x2_t vectors of 2D points.
 *
 * \return float64x2_t vector of y-coordinates of the extrapolated points.
 */
static inline float64x2_t
jbm_2xf64_extrapolate (const float64x2_t x,
///< float64x2_t vector of x-coordinates of the extrapolated points.
                       const float64x2_t x1,
///< float64x2_t vector of x-coordinates of the 1st points.
                       const float64x2_t x2,
///< float64x2_t vector of x-coordinates of the 2nd points.
                       const float64x2_t y1,
///< float64x2_t vector of y-coordinates of the 1st points.
                       const float64x2_t y2)
///< float64x2_t vector of y-coordinates of the 2nd points.
{
  float64x2_t d;
  d = vsubq_f64 (x, x1);
  return vmlaq_f64 (y1, d, vdivq_f64 (vsubq_f64 (y2, y1), vsubq_f64 (x2, x1)));
}

/**
 * Function to perform an interpolation between 2 float64x2_t vectors of 2D points.
 *
 * \return float64x2_t vector of y-coordinates of the interpolated points.
 */
static inline float64x2_t
jbm_2xf64_interpolate (const float64x2_t x,
///< float64x2_t vector of x-coordinates of the interpolated points.
                       const float64x2_t x1,
///< float64x2_t vector of x-coordinates of the 1st points.
                       const float64x2_t x2,
///< float64x2_t vector of x-coordinates of the 2nd points.
                       const float64x2_t y1,
///< float64x2_t vector of y-coordinates of the 1st points.
                       const float64x2_t y2)
///< float64x2_t vector of y-coordinates of the 2nd points.
{
  float64x2_t k;
  k = jbm_2xf64_extrapolate (x, x1, x2, y1, y2);
  k = vbslq_f64 (vcgtq_f64 (x, x1), k, y1);
  return vbslq_f64 (vcltq_f64 (x, x2), k, y2);
}

/**
 * Function to calculate the length of a float64x2_t vector of 2D segments.
 *
 * \return float64x2_t vector of segment lengths.
 */
static inline float64x2_t
jbm_2xf64_v2_length (const float64x2_t x1,
///< float64x2_t vector of x-coordinates of the 1st points defining the segment.
                     const float64x2_t y1,
///< float64x2_t vector of y-coordinates of the 1st points defining the segment.
                     const float64x2_t x2,
///< float64x2_t vector of x-coordinates of the 2nd points defining the segment.
                     const float64x2_t y2)
///< float64x2_t vector of y-coordinates of the 2nd points defining the segment.
{
  return jbm_2xf64_hypot (vsubq_f64 (x2, x1), vsubq_f64 (y2, y1));
}

/**
 * Function to calculate the length of a float64x2_t vector of 3D segments.
 *
 * \return float64x2_t vector of segment lengths.
 */
static inline float64x2_t
jbm_2xf64_v3_length (const float64x2_t x1,
///< float64x2_t vector of x-coordinates of the 1st points defining the
///< segments.
                     const float64x2_t y1,
///< float64x2_t vector of y-coordinates of the 1st points defining the
///< segments.
                     const float64x2_t z1,
///< float64x2_t vector of z-coordinates of the 1st points defining the
///< segments.
                     const float64x2_t x2,
///< float64x2_t vector of x-coordinates of the 2nd points defining the
///< segments.
                     const float64x2_t y2,
///< float64x2_t vector of y-coordinates of the 2nd points defining the
///< segments.
                     const float64x2_t z2)
///< float64x2_t vector of z-coordinates of the 2nd points defining the
///< segments.
{
  float64x2_t dx, dy, dz;
  dx = jbm_2xf64_sqr (vsubq_f64 (x2, x1));
  dy = vsubq_f64 (y2, y1);
  dy = vmlaq_f64 (dx, dy, dy);
  dz = vsubq_f64 (z2, z1);
  return vsqrtq_f64 (vmlaq_f64 (dy, dz, dz));
}

/**
 * Function to calculate the solution of a float64x2_t vector of reduced quadratic
 * equations in an interval \f$\left[x_1,x_2\right]\f$ in the form
 * \f$x^2+a\,x+b=0\f$.
 *
 * \return float64x2_t vector of solution values.
 */
static inline float64x2_t
jbm_solve_quadratic_reduced_2xf64 (float64x2_t a,
///< float64x2_t vector of 1st order coefficient of the equations.
                                   float64x2_t b,
///< float64x2_t vector of 0th order coefficient of the equations.
                                   const float64x2_t x1,
///< float64x2_t vector of left limits of the solution intervals.
                                   const float64x2_t x2)
///< float64x2_t vector of right limits of the solution intervals.
{
  float64x2_t k1, k2;
  k1 = vdupq_n_f64 (-0.5);
  a = vmulq_f64 (a, k1);
  b = vsqrtq_f64 (vsubq_f64 (jbm_2xf64_sqr (a), b));
  k1 = vaddq_f64 (a, b);
  k2 = vsubq_f64 (a, b);
  k1 = vbslq_f64 (vcltq_f64 (k1, x1), k2, k1);
  return vbslq_f64 (vcgtq_f64 (k1, x2), k2, k1);
}

/**
 * Function to calculate the solution of a float64x2_t vector of quadratic equations
 * in an interval \f$\left[x_1,x_2\right]\f$ in the form \f$a\,x^2+b\,x+c=0\f$.
 *
 * \return float64x2_t vector of solution values.
 */
static inline float64x2_t
jbm_2xf64_solve_quadratic (const float64x2_t a,
///< float64x2_t vector of 2nd order coefficient of the equations.
                           const float64x2_t b,
///< float64x2_t vector of 1st order coefficient of the equations.
                           const float64x2_t c,
///< float64x2_t vector of 0th order coefficient of the equations.
                           const float64x2_t x1,
///< float64x2_t vector of left limits of the solution intervals.
                           const float64x2_t x2)
///< float64x2_t vector of right limits of the solution intervals.
{
  float64x2_t k1, k2;
  k1 = jbm_solve_quadratic_reduced_2xf64 (vdivq_f64 (b, a), vdivq_f64 (c, a),
                                          x1, x2);
  k2 = vdivq_f64 (jbm_2xf64_opposite (c), b);
  return vbslq_f64 (jbm_2xf64_small (a), k2, k1);
}

/**
 * Function to calculate the solution of a float64x2_t vector of reduced cubic
 * equations in an interval \f$\left[x_1,x_2\right]\f$ in the form
 * \f$x^3+a\,x^2+b\,x+c=0\f$.
 *
 * \return float64x2_t vector of solution values.
 */
static inline float64x2_t
jbm_2xf64_solve_cubic_reduced (const float64x2_t a,
///< float64x2_t vector of 2nd order coefficient of the equations.
                               const float64x2_t b,
///< float64x2_t vector of 1st order coefficient of the equations.
                               const float64x2_t c,
///< float64x2_t vector of 0th order coefficient of the equations.
                               const float64x2_t x1,
///< float64x2_t vector of left limits of the solution intervals.
                               const float64x2_t x2)
///< float64x2_t vector of right limits of the solution intervals.
{
  const float64x2_t v0 = vdupq_n_f64 (0.);
  const float64x2_t v1 = vdupq_n_f64 (1.);
  const float64x2_t vm1 = vdupq_n_f64 (-1.);
  const float64x2_t v2pi3 = vdupq_n_f64 (2. * M_PI / 3.);
  const float64x2_t a3 = vmulq_n_f64 (a, 1. / 3.);
  const float64x2_t a3_2 = jbm_2xf64_sqr (a3);
  const float64x2_t k1 = vsubq_f64 (vmulq_n_f64 (b, 1. / 3.), a3_2);
  const float64x2_t k0
    = vsubq_f64 (vmulq_n_f64 (vfmaq_f64 (vnegq_f64 (c), b, a3), 0.5),
                 vmulq_f64 (a3, a3_2));
  const float64x2_t k2 = vfmaq_f64 (vmulq_f64 (k0, k0), k1, jbm_2xf64_sqr (k1));
  const uint64x2_t m_trig = vcltq_f64 (k2, v0);
  float64x2_t l1 = vsqrtq_f64 (vmaxq_f64 (jbm_2xf64_opposite (k1), v0));
  float64x2_t ratio = vdivq_f64 (k0, vmulq_f64 (l1, jbm_2xf64_sqr (l1)));
  ratio = vmaxq_f64 (vminq_f64 (ratio, v1), vm1);
  const float64x2_t l0 = vmulq_n_f64 (jbm_2xf64_acos (ratio), 1. / 3.);
  l1 = jbm_2xf64_dbl (l1);
  const float64x2_t r0 = vsubq_f64 (vmulq_f64 (l1, jbm_2xf64_cos (l0)), a3);
  const float64x2_t r1
    = vsubq_f64 (vmulq_f64 (l1, jbm_2xf64_cos (vaddq_f64 (l0, v2pi3))), a3);
  float64x2_t l4
    = vbslq_f64 (vorrq_u64 (vcltq_f64 (r0, x1), vcgtq_f64 (r0, x2)), r1, r0);
  const float64x2_t r2
    = vsubq_f64 (vmulq_f64 (l1, jbm_2xf64_cos (vsubq_f64 (l0, v2pi3))), a3);
  l4 = vbslq_f64 (vorrq_u64 (vcltq_f64 (l4, x1), vcgtq_f64 (l4, x2)), r2, l4);
  const float64x2_t s = vsqrtq_f64 (vmaxq_f64 (k2, v0));
  float64x2_t u = jbm_2xf64_cbrt (vaddq_f64 (jbm_2xf64_abs (k0), s));
  u = jbm_2xf64_copysign (u, k0);
  const uint64x2_t u_eq0 = vceqq_f64 (u, v0);
  const float64x2_t v = vbslq_f64 (u_eq0, v0, vdivq_f64 (k1, u));
  const float64x2_t l5 = vsubq_f64 (vsubq_f64 (u, v), a3);
  return vbslq_f64 (m_trig, l4, l5);
}

/**
 * Function to calculate the solution of a float64x2_t vector of cubic equations in
 * an interval \f$\left[x_1,x_2\right]\f$ in the form
 * \f$a\,x^3+b\,x^2+c\,x+d=0\f$.
 *
 * \return float64x2_t vector of solution values.
 */
static inline float64x2_t
jbm_2xf64_solve_cubic (float64x2_t a,
///< float64x2_t vector of 3rd order coefficient of the equations.
                       float64x2_t b,
///< float64x2_t vector of 2nd order coefficient of the equations.
                       float64x2_t c,
///< float64x2_t vector of 1st order coefficient of the equations.
                       float64x2_t d,
///< float64x2_t vector of 0th order coefficient of the equations.
                       float64x2_t x1,
///< float64x2_t vector of left limits of the solution intervals.
                       float64x2_t x2)
///< float64x2_t vector of right limits of the solution intervals.
{
  return
    vbslq_f64 (jbm_2xf64_small (a),
               jbm_2xf64_solve_quadratic (b, c, d, x1, x2),
               jbm_2xf64_solve_cubic_reduced (vdivq_f64 (b, a),
                                              vdivq_f64 (c, a),
                                              vdivq_f64 (d, a), x1, x2));

}

/**
 * Function to calculate the total (1st order upwind) flux limiter:
 * \f$\psi\left(d_1,\,d_2\right)=0\f$ (float64x2_t).
 *
 * \return flux limiter function value.
 */
static inline float64x2_t
jbm_2xf64_flux_limiter_total (const float64x2_t d1 __attribute__((unused)),
                              ///< 1st flux limiter function parameter.
                              const float64x2_t d2 __attribute__((unused)))
  ///< 2nd flux limiter function parameter.
{
  return vdupq_n_f64 (0.);
}

/**
 * Function to calculate the null (2nd order upwind) flux limiter:
 * \f$\psi\left(d_1,\,d_2\right)=1\f$ (float64x2_t).
 *
 * \return flux limiter function value.
 */
static inline float64x2_t
jbm_2xf64_flux_limiter_null (const float64x2_t d1 __attribute__((unused)),
                             ///< 1st flux limiter function parameter.
                             const float64x2_t d2 __attribute__((unused)))
  ///< 2nd flux limiter function parameter.
{
  return vdupq_n_f64 (1.);
}

/**
 * Function to calculate the centred (2nd order centred) flux limiter:
 * \f$\psi\left(d_1,\,d_2\right)=\frac{d_1}{d_2}\f$ (float64x2_t).
 *
 * \return flux limiter function value.
 */
static inline float64x2_t
jbm_2xf64_flux_limiter_centred (const float64x2_t d1,
                                ///< 1st flux limiter function parameter.
                                const float64x2_t d2)
  ///< 2nd flux limiter function parameter.
{
  return vbslq_f64 (jbm_2xf64_small (d2), vdupq_n_f64 (0.), vdivq_f64 (d1, d2));

}

/**
 * Function to calculate the superbee flux limiter:
 * \f$\psi\left(d_1,\,d_2\right)=\max\left[0,\,
 * \min\left(1,\,\frac{2\,d_1}{d_2}\right),\,
 * \min\left(2,\,\frac{d_1}{d_2}\right)\right]\f$ (float64x2_t).
 *
 * \return flux limiter function value.
 */
static inline float64x2_t
jbm_2xf64_flux_limiter_superbee (const float64x2_t d1,
                                 ///< 1st flux limiter function parameter.
                                 const float64x2_t d2)
  ///< 2nd flux limiter function parameter.
{
  float64x2_t r;
  r = vdivq_f64 (d1, d2);
  r = vmaxq_f64 (vminq_f64 (jbm_2xf64_dbl (r), vdupq_n_f64 (1.)),
                 vminq_f64 (r, vdupq_n_f64 (2.)));
  return vbslq_f64 (vcgtq_f64 (vmulq_f64 (d1, d2), vdupq_n_f64 (DBL_EPSILON)),
                    r, vdupq_n_f64 (0.));
}

/**
 * Function to calculate the minmod flux limiter:
 * \f$\psi\left(d_1,\,d_2\right)=\max\left[0,\,
 * \min\left(1,\,\frac{d_1}{d_2}\right)\right]\f$ (float64x2_t).
 *
 * \return flux limiter function value.
 */
static inline float64x2_t
jbm_2xf64_flux_limiter_minmod (const float64x2_t d1,
                               ///< 1st flux limiter function parameter.
                               const float64x2_t d2)
  ///< 2nd flux limiter function parameter.
{
  float64x2_t r;
  r = vminq_f64 (vdivq_f64 (d1, d2), vdupq_n_f64 (1.));
  return vbslq_f64 (vcgtq_f64 (vmulq_f64 (d1, d2), vdupq_n_f64 (DBL_EPSILON)),
                    r, vdupq_n_f64 (0.));
}

/**
 * Function to calculate the van Leer flux limiter:
 * \f$\psi\left(d_1,\,d_2\right)=
 * \frac{\frac{d_1}{d_2}+\left|\frac{d_1}{d_2}\right|}
 * {1+\left|\frac{d_1}{d_2}\right|}\f$ (float64x2_t).
 *
 * \return flux limiter function value.
 */
static inline float64x2_t
jbm_2xf64_flux_limiter_VanLeer (const float64x2_t d1,
                                ///< 1st flux limiter function parameter.
                                const float64x2_t d2)
  ///< 2nd flux limiter function parameter.
{
  float64x2_t r, k;
  r = vdivq_f64 (d1, d2);
  k = jbm_2xf64_abs (r);
  r = vdivq_f64 (vaddq_f64 (r, k), vaddq_f64 (vdupq_n_f64 (1.), k));
  return vbslq_f64 (vcgtq_f64 (vmulq_f64 (d1, d2), vdupq_n_f64 (DBL_EPSILON)),
                    r, vdupq_n_f64 (0.));
}

/**
 * Function to calculate the van Albada flux limiter:
 * \f$\psi\left(d_1,\,d_2\right)=\frac{\frac{d_1}{d_2}+\frac{d_1^2}{d_2^2}}
 * {1+\frac{d_1^2}{d_2^2}}\f$ (float64x2_t).
 *
 * \return flux limiter function value.
 */
static inline float64x2_t
jbm_2xf64_flux_limiter_VanAlbada (const float64x2_t d1,
                                  ///< 1st flux limiter function parameter.
                                  const float64x2_t d2)
  ///< 2nd flux limiter function parameter.
{
  float64x2_t r, k;
  r = vdivq_f64 (d1, d2);
  k = jbm_2xf64_sqr (r);
  r = vdivq_f64 (vaddq_f64 (r, k), vaddq_f64 (vdupq_n_f64 (1.), k));
  return vbslq_f64 (vcgtq_f64 (vmulq_f64 (d1, d2), vdupq_n_f64 (DBL_EPSILON)),
                    r, vdupq_n_f64 (0.));
}

/**
 * Function to calculate the minsuper flux limiter:
 * \f$\psi\left(d_1,\,d_2\right)=\max\left[0,\,
 * \min\left(2,\,\frac{d_1}{d_2}\right)\right]\f$ (float64x2_t).
 *
 * \return flux limiter function value.
 */
static inline float64x2_t
jbm_2xf64_flux_limiter_minsuper (const float64x2_t d1,
                                 ///< 1st flux limiter function parameter.
                                 const float64x2_t d2)
  ///< 2nd flux limiter function parameter.
{
  float64x2_t r;
  r = vminq_f64 (vdivq_f64 (d1, d2), vdupq_n_f64 (2.));
  return vbslq_f64 (vcgtq_f64 (vmulq_f64 (d1, d2), vdupq_n_f64 (DBL_EPSILON)),
                    r, vdupq_n_f64 (0.));
}

/**
 * Function to calculate the supermin flux limiter:
 * \f$\psi\left(d_1,\,d_2\right)=\max\left[0,\,
 * \min\left(1,\,\frac{2\,d_1}{d_2}\right)\right]\f$ (float64x2_t).
 *
 * \return flux limiter function value.
 */
static inline float64x2_t
jbm_2xf64_flux_limiter_supermin (const float64x2_t d1,
                                 ///< 1st flux limiter function parameter.
                                 const float64x2_t d2)
  ///< 2nd flux limiter function parameter.
{
  float64x2_t r;
  r = vdivq_f64 (d1, d2);
  r = vminq_f64 (jbm_2xf64_dbl (r), vdupq_n_f64 (1.));
  return vbslq_f64 (vcgtq_f64 (vmulq_f64 (d1, d2), vdupq_n_f64 (DBL_EPSILON)),
                    r, vdupq_n_f64 (0.));
}

/**
 * Function to calculate the monotonized central flux limiter:
 * \f$\psi\left(d_1,\,d_2\right)=\max\left[0,\,
 * \min\left(2,\,\frac{1+\frac{d_1}{d_2}}{2},\,\frac{2\,d_1}{d_2}\right)
 * \right]\f$ (float64x2_t).
 *
 * \return flux limiter function value.
 */
static inline float64x2_t
jbm_2xf64_flux_limiter_monotonized_central (const float64x2_t d1,
///< 1st flux limiter function parameter.
                                            const float64x2_t d2)
///< 2nd flux limiter function parameter.
{
  const float64x2_t r = vdivq_f64 (d1, d2);
  float64x2_t rm
    = vmulq_f64 (vdupq_n_f64 (0.5), vaddq_f64 (r, vdupq_n_f64 (1.)));
  rm = vbslq_f64 (vcltq_f64 (r, vdupq_n_f64 (3.)), rm, vdupq_n_f64 (2.));
  rm = vbslq_f64 (vcltq_f64 (r, vdupq_n_f64 (1. / 3.)),
                  jbm_2xf64_dbl (r), rm);
  return vbslq_f64 (vcgtq_f64 (vmulq_f64 (d1, d2), vdupq_n_f64 (DBL_EPSILON)),
                    rm, vdupq_n_f64 (0.));
}

/**
 * Function to calculate the mean flux limiter:
 * \f$\psi\left(d_1,\,d_2\right)=\frac{1+\frac{d_1}{d_2}}{2}\f$ (float64x2_t).
 *
 * \return flux limiter function value (float64x2_t).
 */
static inline float64x2_t
jbm_2xf64_flux_limiter_mean (const float64x2_t d1,
                             ///< 1st flux limiter function parameter.
                             const float64x2_t d2)
                             ///< 2nd flux limiter function parameter.
{
  const float64x2_t r
    = vmulq_n_f64 (vaddq_f64 (vdivq_f64 (d1, d2), vdupq_n_f64 (1.)), 0.5);
  return vbslq_f64 (jbm_2xf64_small (d2), vdupq_n_f64 (0.), r);
}

/**
 * Function to do a flux limiter function (float64x2_t).
 *
 * \return flux limiter function value.
 */
static inline float64x2_t
jbm_2xf64_flux_limiter (const float64x2_t d1,
                        ///< 1st flux limiter function parameter.
                        const float64x2_t d2,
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
 * defined in an interval (float64x2_t).
 *
 * \return float64x2_t vector of integral values.
 */
static inline float64x2_t
jbm_2xf64_integral (float64x2_t (*f) (float64x2_t),
                    ///< pointer to the function to integrate.
                    const float64x2_t x1,       ///< left limit of the interval.
                    const float64x2_t x2)       ///< right limit of the interval.
{
  const float64x2_t h = vdupq_n_f64 (0.5);
  const float64x2_t dx = vmulq_f64 (h, vsubq_f64 (x2, x1));
  const float64x2_t x = vmulq_f64 (h, vaddq_f64 (x2, x1));
  float64x2_t k = vmulq_f64 (vdupq_n_f64 (JBM_INTEGRAL_GAUSS_A_F64[0]), f (x));
#if JBM_INTEGRAL_GAUSS_N > 1
  float64x2_t k2, f1, f2;
  unsigned int i;
  for (i = JBM_INTEGRAL_GAUSS_N; --i > 0;)
    {
      k2 = vmulq_f64 (vdupq_n_f64 (JBM_INTEGRAL_GAUSS_B_F64[i]), dx);
      f1 = f (vsubq_f64 (x, k2));
      f2 = f (vaddq_f64 (x, k2));
      k = vmlaq_f64 (k, vdupq_n_f64 (JBM_INTEGRAL_GAUSS_A_F64[i]),
                     vaddq_f64 (f1, f2));
    }
#endif
  return vmulq_f64 (k, dx);
}

/**
 * Function to set a float array with another float array.
 */
static inline void
jbm_array_f32_set (float *xr,   ///< result float array.
                   const float *xd,     ///< data float array.
                   const unsigned int n)        ///< number of array elements.
{
  JBM_ARRAY_SET (xr, xd, n, float, vld1q_f32, vst1q_f32);
}

/**
 * Function to calculate the root square of a float array.
 */
static inline void
jbm_array_f32_sqrt (float *xr,  ///< result float array.
                    const float *xd,    ///< data float array.
                    const unsigned int n)       ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, float, vld1q_f32, vst1q_f32, vsqrtq_f32, sqrtf);
}

/**
 * Function to calculate the square of a float array.
 */
static inline void
jbm_array_f32_opposite (float *xr,      ///< result float array.
                        const float *xd,        ///< data float array.
                        const unsigned int n)   ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, float, vld1q_f32, vst1q_f32, jbm_4xf32_opposite,
                jbm_f32_opposite);
}

/**
 * Function to calculate the square of a float array.
 */
static inline void
jbm_array_f32_reciprocal (float *xr,    ///< result float array.
                          const float *xd,      ///< data float array.
                          const unsigned int n) ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, float, vld1q_f32, vst1q_f32, jbm_4xf32_reciprocal,
                jbm_f32_reciprocal);
}

/**
 * Function to calculate the double of a float array.
 */
static inline void
jbm_array_f32_dbl (float *xr,   ///< result float array.
                   const float *xd,     ///< data float array.
                   const unsigned int n)        ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, float, vld1q_f32, vst1q_f32, jbm_4xf32_dbl,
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
  JBM_ARRAY_OP (xr, xd, n, float, vld1q_f32, vst1q_f32, jbm_4xf32_sqr,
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
  JBM_ARRAY_OP (xr, xd, n, float, vld1q_f32, vst1q_f32, jbm_4xf32_abs,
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
  JBM_ARRAY_OP (xr, xd, n, float, vld1q_f32, vst1q_f32, jbm_4xf32_cbrt,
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
  JBM_ARRAY_OP (xr, xd, n, float, vld1q_f32, vst1q_f32, jbm_4xf32_exp2,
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
  JBM_ARRAY_OP (xr, xd, n, float, vld1q_f32, vst1q_f32, jbm_4xf32_exp,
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
  JBM_ARRAY_OP (xr, xd, n, float, vld1q_f32, vst1q_f32, jbm_4xf32_exp10,
                jbm_f32_exp10);
}

/**
 * Function to calculate the expm1 function a float array.
 */
static inline void
jbm_array_f32_expm1 (float *xr, ///< result float array.
                     const float *xd,   ///< data float array.
                     const unsigned int n)      ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, float, vld1q_f32, vst1q_f32, jbm_4xf32_expm1,
                jbm_f32_expm1);
}

/**
 * Function to calculate the log2 function a float array.
 */
static inline void
jbm_array_f32_log2 (float *xr,  ///< result float array.
                    const float *xd,    ///< data float array.
                    const unsigned int n)       ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, float, vld1q_f32, vst1q_f32, jbm_4xf32_log2,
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
  JBM_ARRAY_OP (xr, xd, n, float, vld1q_f32, vst1q_f32, jbm_4xf32_log,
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
  JBM_ARRAY_OP (xr, xd, n, float, vld1q_f32, vst1q_f32, jbm_4xf32_log10,
                jbm_f32_log10);
}

/**
 * Function to calculate the sin function a float array.
 */
static inline void
jbm_array_f32_sin (float *xr,   ///< result float array.
                   const float *xd,     ///< data float array.
                   const unsigned int n)        ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, float, vld1q_f32, vst1q_f32, jbm_4xf32_sin,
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
  JBM_ARRAY_OP (xr, xd, n, float, vld1q_f32, vst1q_f32, jbm_4xf32_cos,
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
  JBM_ARRAY_OP (xr, xd, n, float, vld1q_f32, vst1q_f32, jbm_4xf32_tan,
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
  JBM_ARRAY_OP (xr, xd, n, float, vld1q_f32, vst1q_f32, jbm_4xf32_asin,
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
  JBM_ARRAY_OP (xr, xd, n, float, vld1q_f32, vst1q_f32, jbm_4xf32_acos,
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
  JBM_ARRAY_OP (xr, xd, n, float, vld1q_f32, vst1q_f32, jbm_4xf32_atan,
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
  JBM_ARRAY_OP (xr, xd, n, float, vld1q_f32, vst1q_f32, jbm_4xf32_sinh,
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
  JBM_ARRAY_OP (xr, xd, n, float, vld1q_f32, vst1q_f32, jbm_4xf32_cosh,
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
  JBM_ARRAY_OP (xr, xd, n, float, vld1q_f32, vst1q_f32, jbm_4xf32_tanh,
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
  JBM_ARRAY_OP (xr, xd, n, float, vld1q_f32, vst1q_f32, jbm_4xf32_asinh,
                jbm_f32_asinh);
}

/**
 * Function to calculate the acosh function a float array.
 */
static inline void
jbm_array_f32_acosh (float *xr, ///< result float array.
                     const float *xd,   ///< data float array.
                     const unsigned int n)      ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, float, vld1q_f32, vst1q_f32, jbm_4xf32_acosh,
                jbm_f32_acosh);
}

/**
 * Function to calculate the atanh function a float array.
 */
static inline void
jbm_array_f32_atanh (float *xr, ///< result float array.
                     const float *xd,   ///< data float array.
                     const unsigned int n)      ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, float, vld1q_f32, vst1q_f32, jbm_4xf32_atanh,
                jbm_f32_atanh);
}

/**
 * Function to calculate the erf function a float array.
 */
static inline void
jbm_array_f32_erf (float *xr,   ///< result float array.
                   const float *xd,     ///< data float array.
                   const unsigned int n)        ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, float, vld1q_f32, vst1q_f32, jbm_4xf32_erf,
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
  JBM_ARRAY_OP (xr, xd, n, float, vld1q_f32, vst1q_f32, jbm_4xf32_erfc,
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
  JBM_ARRAY_REDUCE_OP (x, n, float32x4_t, float, vld1q_f32, vaddq_f32,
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
  JBM_ARRAY_REDUCE_OP (x, n, float32x4_t, float, vld1q_f32, vmaxq_f32, fmaxf,
                       jbm_4xf32_reduce_max, -INFINITY);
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
  JBM_ARRAY_REDUCE_OP (x, n, float32x4_t, float, vld1q_f32, vminq_f32, fminf,
                       jbm_4xf32_reduce_min, INFINITY);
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
  JBM_ARRAY_MAXMIN (x, n, float32x4_t, float, vld1q_f32, vmaxq_f32, fmaxf,
                    vminq_f32, fmin, jbm_4xf32_reduce_max,
                    jbm_4xf32_reduce_min, mx, mn);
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
  JBM_ARRAY_SET1 (xr, xd, n, float, vdupq_n_f32, vst1q_f32);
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
  JBM_ARRAY_OP1 (xr, x1, x2, n, float32x4_t, float, vld1q_f32, vst1q_f32,
                 vdupq_n_f32, vaddq_f32, JBM_ADD);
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
  JBM_ARRAY_OP1 (xr, x1, x2, n, float32x4_t, float, vld1q_f32, vst1q_f32,
                 vdupq_n_f32, vsubq_f32, JBM_SUB);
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
  JBM_ARRAY_OP1 (xr, x1, x2, n, float32x4_t, float, vld1q_f32, vst1q_f32,
                 vdupq_n_f32, vmulq_f32, JBM_MUL);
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
  JBM_ARRAY_OP1 (xr, x1, x2, n, float32x4_t, float, vld1q_f32, vst1q_f32,
                 vdupq_n_f32, vdivq_f32, JBM_DIV);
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
  JBM_ARRAY_OP1 (xr, x1, x2, n, float32x4_t, float, vld1q_f32, vst1q_f32,
                 vdupq_n_f32, vmaxq_f32, fmaxf);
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
  JBM_ARRAY_OP1 (xr, x1, x2, n, float32x4_t, float, vld1q_f32, vst1q_f32,
                 vdupq_n_f32, vminq_f32, fminf);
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
  JBM_ARRAY_OP1 (xr, x1, x2, n, float32x4_t, float, vld1q_f32, vst1q_f32,
                 vdupq_n_f32, jbm_4xf32_mod, jbm_f32_mod);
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
  JBM_ARRAY_OP1 (xr, x1, x2, n, float32x4_t, float, vld1q_f32, vst1q_f32,
                 vdupq_n_f32, jbm_4xf32_pow, jbm_f32_pow);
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
  JBM_ARRAY_OP2 (xr, x1, x2, n, float, vld1q_f32, vst1q_f32, vaddq_f32,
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
  JBM_ARRAY_OP2 (xr, x1, x2, n, float, vld1q_f32, vst1q_f32, vsubq_f32,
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
  JBM_ARRAY_OP2 (xr, x1, x2, n, float, vld1q_f32, vst1q_f32, vmulq_f32,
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
  JBM_ARRAY_OP2 (xr, x1, x2, n, float, vld1q_f32, vst1q_f32, vdivq_f32,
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
  JBM_ARRAY_OP2 (xr, x1, x2, n, float, vld1q_f32, vst1q_f32, vmaxq_f32, fmax);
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
  JBM_ARRAY_OP2 (xr, x1, x2, n, float, vld1q_f32, vst1q_f32, vminq_f32, fmin);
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
  JBM_ARRAY_OP2 (xr, x1, x2, n, float, vld1q_f32, vst1q_f32, jbm_4xf32_mod,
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
  JBM_ARRAY_OP2 (xr, x1, x2, n, float, vld1q_f32, vst1q_f32, jbm_4xf32_pow,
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
  JBM_ARRAY_DOT (x1, x2, n, float32x4_t, float, vld1q_f32, vmulq_f32,
                 vaddq_f32, vmlaq_f32, jbm_4xf32_reduce_add);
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
  JBM_ARRAY_OP21 (xr, x1, x2, x3, n, float32x4_t, float, vld1q_f32, vst1q_f32,
                  vdupq_n_f32, vfmaq_f32, fmaf);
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
  JBM_ARRAY_OP21 (xr, x1, x2, x3, n, float32x4_t, float, vld1q_f32, vst1q_f32,
                  vdupq_n_f32, vfmsq_f32, jbm_f32_fnmadd);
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
  JBM_ARRAY_OP21 (xr, x1, x2, x3, n, float32x4_t, float, vld1q_f32, vst1q_f32,
                  vdupq_n_f32, jbm_4xf32_fmsub, jbm_f32_fmsub);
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
  JBM_ARRAY_OP21 (xr, x1, x2, x3, n, float32x4_t, float, vld1q_f32, vst1q_f32,
                  vdupq_n_f32, jbm_4xf32_fnmsub, jbm_f32_fnmsub);
}

/**
 * Function to calculate the fmadd function of three float arrays:
 * \f$xr_i=\left(x1_i\cdot x2_i\right)+x3_i\f$.
 */
static inline void
jbm_array_f32_fmadd (float *xr, ///< result float array.
                     const float *x1,   ///< 1st multiplicand float array.
                     const float *x2,   ///< 2nd multiplicand float array.
                     const float *x3,   ///< addend float array.
                     const unsigned int n)      ///< number of array elements.
{
  JBM_ARRAY_OP3 (xr, x1, x2, x3, n, float, vld1q_f32, vst1q_f32, vfmaq_f32,
                 fmaf);
}

/**
 * Function to calculate the fnmadd function of three float arrays:
 * \f$xr_i=-\left(x1_i\cdot x2_i\right)+x3_i\f$.
 */
static inline void
jbm_array_f32_fnmadd (float *xr,        ///< result float array.
                      const float *x1,  ///< 1st multiplicand float array.
                      const float *x2,  ///< 2nd multiplicand float array.
                      const float *x3,  ///< addend float array.
                      const unsigned int n)     ///< number of array elements.
{
  JBM_ARRAY_OP3 (xr, x1, x2, x3, n, float, vld1q_f32, vst1q_f32, vfmsq_f32,
                 jbm_f32_fnmadd);
}

/**
 * Function to calculate the fmsub function of three float arrays:
 * \f$xr_i=\left(x1_i\cdot x2_i\right)-x3_i\f$.
 */
static inline void
jbm_array_f32_fmsub (float *xr, ///< result float array.
                     const float *x1,   ///< 1st multiplicand float array.
                     const float *x2,   ///< 2nd multiplicand float array.
                     const float *x3,   ///< subtrahend float array.
                     const unsigned int n)      ///< number of array elements.
{
  JBM_ARRAY_OP3 (xr, x1, x2, x3, n, float, vld1q_f32, vst1q_f32,
                 jbm_4xf32_fmsub, jbm_f32_fmsub);
}

/**
 * Function to calculate the fnmsub function of three float arrays:
 * \f$xr_i=-\left(x1_i\cdot x2_i\right)-x3_i\f$.
 */
static inline void
jbm_array_f32_fnmsub (float *xr,        ///< result float array.
                      const float *x1,  ///< 1st multiplicand float array.
                      const float *x2,  ///< 2nd multiplicand float array.
                      const float *x3,  ///< subtrahend float array.
                      const unsigned int n)     ///< number of array elements.
{
  JBM_ARRAY_OP3 (xr, x1, x2, x3, n, float, vld1q_f32, vst1q_f32,
                 jbm_4xf32_fnmsub, jbm_f32_fnmsub);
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
  float32x4_t x2, y2, mx2, my2, sx2, sy2, sx2b, sy2b, sx2c, sy2c, sx2d, sy2d;
  float mx, my, sx, sy, dx, dy;
  unsigned int i, nn;
  mx = jbm_array_f32_sum (x, n) / (float) n;
  my = jbm_array_f32_sum (y, n) / (float) n;
  mx2 = vdupq_n_f32 (mx);
  my2 = vdupq_n_f32 (my);
  sx2 = sy2 = sx2b = sy2b = sx2c = sy2c = sx2d = sy2d = vdupq_n_f32 (0.f);
  i = 0;
  nn = n >> 4;
  if (nn)
    {
      for (; nn > 0; --nn, i += 4)
        {
          x2 = vsubq_f32 (vld1q_f32 (x + i), mx2);
          y2 = vsubq_f32 (vld1q_f32 (y + i), my2);
          sx2 = vfmaq_f32 (sx2, x2, x2);
          sy2 = vfmaq_f32 (sy2, x2, y2);
          i += 4;
          x2 = vsubq_f32 (vld1q_f32 (x + i), mx2);
          y2 = vsubq_f32 (vld1q_f32 (y + i), my2);
          sx2b = vfmaq_f32 (sx2b, x2, x2);
          sy2b = vfmaq_f32 (sy2b, x2, y2);
          i += 4;
          x2 = vsubq_f32 (vld1q_f32 (x + i), mx2);
          y2 = vsubq_f32 (vld1q_f32 (y + i), my2);
          sx2c = vfmaq_f32 (sx2c, x2, x2);
          sy2c = vfmaq_f32 (sy2c, x2, y2);
          i += 4;
          x2 = vsubq_f32 (vld1q_f32 (x + i), mx2);
          y2 = vsubq_f32 (vld1q_f32 (y + i), my2);
          sx2d = vfmaq_f32 (sx2d, x2, x2);
          sy2d = vfmaq_f32 (sy2d, x2, y2);
        }
      sx2 = vaddq_f32 (sx2, sx2b);
      sy2 = vaddq_f32 (sy2, sy2b);
      sx2c = vaddq_f32 (sx2c, sx2d);
      sy2c = vaddq_f32 (sy2c, sy2d);
      sx2 = vaddq_f32 (sx2, sx2c);
      sy2 = vaddq_f32 (sy2, sy2c);
    }
  nn = (n - i) >> 3;
  if (nn)
    {
      x2 = vsubq_f32 (vld1q_f32 (x + i), mx2);
      y2 = vsubq_f32 (vld1q_f32 (y + i), my2);
      sx2 = vfmaq_f32 (sx2, x2, x2);
      sy2 = vfmaq_f32 (sy2, x2, y2);
      i += 4;
      x2 = vsubq_f32 (vld1q_f32 (x + i), mx2);
      y2 = vsubq_f32 (vld1q_f32 (y + i), my2);
      sx2 = vfmaq_f32 (sx2, x2, x2);
      sy2 = vfmaq_f32 (sy2, x2, y2);
      i += 4;
    }
  nn = (n - i) >> 2;
  if (nn)
    {
      x2 = vsubq_f32 (vld1q_f32 (x + i), mx2);
      y2 = vsubq_f32 (vld1q_f32 (y + i), my2);
      sx2 = vfmaq_f32 (sx2, x2, x2);
      sy2 = vfmaq_f32 (sy2, x2, y2);
      i += 4;
    }
  sx = vaddvq_f32 (sx2);
  sy = vaddvq_f32 (sy2);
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
  JBM_ARRAY_SET (xr, xd, n, double, vld1q_f64, vst1q_f64);
}

/**
 * Function to calculate the root square of a double array.
 */
static inline void
jbm_array_f64_sqrt (double *xr, ///< result double array.
                    const double *xd,   ///< data double array.
                    const unsigned int n)       ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, double, vld1q_f64, vst1q_f64, vsqrtq_f64, sqrt);
}

/**
 * Function to calculate the opposite of a double array.
 */
static inline void
jbm_array_f64_opposite (double *xr,     ///< result double array.
                        const double *xd,       ///< data double array.
                        const unsigned int n)   ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, double, vld1q_f64, vst1q_f64, jbm_2xf64_opposite,
                jbm_f64_opposite);
}

/**
 * Function to calculate the reciprocal of a double array.
 */
static inline void
jbm_array_f64_reciprocal (double *xr,   ///< result double array.
                          const double *xd,     ///< data double array.
                          const unsigned int n) ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, double, vld1q_f64, vst1q_f64, jbm_2xf64_reciprocal,
                jbm_f64_reciprocal);
}

/**
 * Function to calculate the double of a double array.
 */
static inline void
jbm_array_f64_dbl (double *xr,  ///< result double array.
                   const double *xd,    ///< data double array.
                   const unsigned int n)        ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, double, vld1q_f64, vst1q_f64, jbm_2xf64_dbl,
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
  JBM_ARRAY_OP (xr, xd, n, double, vld1q_f64, vst1q_f64, jbm_2xf64_sqr,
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
  JBM_ARRAY_OP (xr, xd, n, double, vld1q_f64, vst1q_f64, jbm_2xf64_abs,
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
  JBM_ARRAY_OP (xr, xd, n, double, vld1q_f64, vst1q_f64, jbm_2xf64_cbrt,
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
  JBM_ARRAY_OP (xr, xd, n, double, vld1q_f64, vst1q_f64, jbm_2xf64_exp2,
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
  JBM_ARRAY_OP (xr, xd, n, double, vld1q_f64, vst1q_f64, jbm_2xf64_exp,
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
  JBM_ARRAY_OP (xr, xd, n, double, vld1q_f64, vst1q_f64, jbm_2xf64_exp10,
                jbm_f64_exp10);
}

/**
 * Function to calculate the expm1 function a double array.
 */
static inline void
jbm_array_f64_expm1 (double *xr,        ///< result double array.
                     const double *xd,  ///< data double array.
                     const unsigned int n)      ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, double, vld1q_f64, vst1q_f64, jbm_2xf64_expm1,
                jbm_f64_expm1);
}

/**
 * Function to calculate the log2 function a double array.
 */
static inline void
jbm_array_f64_log2 (double *xr, ///< result double array.
                    const double *xd,   ///< data double array.
                    const unsigned int n)       ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, double, vld1q_f64, vst1q_f64, jbm_2xf64_log2,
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
  JBM_ARRAY_OP (xr, xd, n, double, vld1q_f64, vst1q_f64, jbm_2xf64_log,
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
  JBM_ARRAY_OP (xr, xd, n, double, vld1q_f64, vst1q_f64, jbm_2xf64_log10,
                jbm_f64_log10);
}

/**
 * Function to calculate the sin function a double array.
 */
static inline void
jbm_array_f64_sin (double *xr,  ///< result double array.
                   const double *xd,    ///< data double array.
                   const unsigned int n)        ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, double, vld1q_f64, vst1q_f64, jbm_2xf64_sin,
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
  JBM_ARRAY_OP (xr, xd, n, double, vld1q_f64, vst1q_f64, jbm_2xf64_cos,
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
  JBM_ARRAY_OP (xr, xd, n, double, vld1q_f64, vst1q_f64, jbm_2xf64_tan,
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
  JBM_ARRAY_OP (xr, xd, n, double, vld1q_f64, vst1q_f64, jbm_2xf64_asin,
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
  JBM_ARRAY_OP (xr, xd, n, double, vld1q_f64, vst1q_f64, jbm_2xf64_acos,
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
  JBM_ARRAY_OP (xr, xd, n, double, vld1q_f64, vst1q_f64, jbm_2xf64_atan,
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
  JBM_ARRAY_OP (xr, xd, n, double, vld1q_f64, vst1q_f64, jbm_2xf64_sinh,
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
  JBM_ARRAY_OP (xr, xd, n, double, vld1q_f64, vst1q_f64, jbm_2xf64_cosh,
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
  JBM_ARRAY_OP (xr, xd, n, double, vld1q_f64, vst1q_f64, jbm_2xf64_tanh,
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
  JBM_ARRAY_OP (xr, xd, n, double, vld1q_f64, vst1q_f64, jbm_2xf64_asinh,
                jbm_f64_asinh);
}

/**
 * Function to calculate the acosh function a double array.
 */
static inline void
jbm_array_f64_acosh (double *xr,        ///< result double array.
                     const double *xd,  ///< data double array.
                     const unsigned int n)      ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, double, vld1q_f64, vst1q_f64, jbm_2xf64_acosh,
                jbm_f64_acosh);
}

/**
 * Function to calculate the atanh function a double array.
 */
static inline void
jbm_array_f64_atanh (double *xr,        ///< result double array.
                     const double *xd,  ///< data double array.
                     const unsigned int n)      ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, double, vld1q_f64, vst1q_f64, jbm_2xf64_atanh,
                jbm_f64_atanh);
}

/**
 * Function to calculate the erf function a double array.
 */
static inline void
jbm_array_f64_erf (double *xr,  ///< result double array.
                   const double *xd,    ///< data double array.
                   const unsigned int n)        ///< number of array elements.
{
  JBM_ARRAY_OP (xr, xd, n, double, vld1q_f64, vst1q_f64, jbm_2xf64_erf,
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
  JBM_ARRAY_OP (xr, xd, n, double, vld1q_f64, vst1q_f64, jbm_2xf64_erfc,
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
  JBM_ARRAY_REDUCE_OP (x, n, float64x2_t, double, vld1q_f64, vaddq_f64,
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
  JBM_ARRAY_REDUCE_OP (x, n, float64x2_t, double, vld1q_f64, vmaxq_f64, fmaxf,
                       jbm_2xf64_reduce_max, -INFINITY);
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
  JBM_ARRAY_REDUCE_OP (x, n, float64x2_t, double, vld1q_f64, vminq_f64, fminf,
                       jbm_2xf64_reduce_min, INFINITY);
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
  JBM_ARRAY_MAXMIN (x, n, float64x2_t, double, vld1q_f64, vmaxq_f64, fmaxf,
                    vminq_f64, fmin, jbm_2xf64_reduce_max,
                    jbm_2xf64_reduce_min, mx, mn);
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
  JBM_ARRAY_SET1 (xr, xd, n, double, vdupq_n_f64, vst1q_f64);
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
  JBM_ARRAY_OP1 (xr, x1, x2, n, float64x2_t, double, vld1q_f64, vst1q_f64,
                 vdupq_n_f64, vaddq_f64, JBM_ADD);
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
  JBM_ARRAY_OP1 (xr, x1, x2, n, float64x2_t, double, vld1q_f64, vst1q_f64,
                 vdupq_n_f64, vsubq_f64, JBM_SUB);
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
  JBM_ARRAY_OP1 (xr, x1, x2, n, float64x2_t, double, vld1q_f64, vst1q_f64,
                 vdupq_n_f64, vmulq_f64, JBM_MUL);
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
  JBM_ARRAY_OP1 (xr, x1, x2, n, float64x2_t, double, vld1q_f64, vst1q_f64,
                 vdupq_n_f64, vdivq_f64, JBM_DIV);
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
  JBM_ARRAY_OP1 (xr, x1, x2, n, float64x2_t, double, vld1q_f64, vst1q_f64,
                 vdupq_n_f64, vmaxq_f64, fmax);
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
  JBM_ARRAY_OP1 (xr, x1, x2, n, float64x2_t, double, vld1q_f64, vst1q_f64,
                 vdupq_n_f64, vminq_f64, fmin);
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
  JBM_ARRAY_OP1 (xr, x1, x2, n, float64x2_t, double, vld1q_f64, vst1q_f64,
                 vdupq_n_f64, jbm_2xf64_mod, jbm_f64_mod);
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
  JBM_ARRAY_OP1 (xr, x1, x2, n, float64x2_t, double, vld1q_f64, vst1q_f64,
                 vdupq_n_f64, jbm_2xf64_pow, jbm_f64_pow);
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
  JBM_ARRAY_OP2 (xr, x1, x2, n, double, vld1q_f64, vst1q_f64, vaddq_f64,
                 JBM_ADD);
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
  JBM_ARRAY_OP2 (xr, x1, x2, n, double, vld1q_f64, vst1q_f64, vsubq_f64,
                 JBM_SUB);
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
  JBM_ARRAY_OP2 (xr, x1, x2, n, double, vld1q_f64, vst1q_f64, vmulq_f64,
                 JBM_MUL);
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
  JBM_ARRAY_OP2 (xr, x1, x2, n, double, vld1q_f64, vst1q_f64, vdivq_f64,
                 JBM_DIV);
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
  JBM_ARRAY_OP2 (xr, x1, x2, n, double, vld1q_f64, vst1q_f64, vmaxq_f64, fmax);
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
  JBM_ARRAY_OP2 (xr, x1, x2, n, double, vld1q_f64, vst1q_f64, vminq_f64, fmin);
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
  JBM_ARRAY_OP2 (xr, x1, x2, n, double, vld1q_f64, vst1q_f64, jbm_2xf64_mod,
                 jbm_f64_mod);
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
  JBM_ARRAY_OP2 (xr, x1, x2, n, double, vld1q_f64, vst1q_f64, jbm_2xf64_pow,
                 jbm_f64_pow);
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
  JBM_ARRAY_DOT (x1, x2, n, float64x2_t, double, vld1q_f64, vmulq_f64,
                 vaddq_f64, vmlaq_f64, jbm_2xf64_reduce_add);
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
  JBM_ARRAY_OP21 (xr, x1, x2, x3, n, float64x2_t, double, vld1q_f64, vst1q_f64,
                  vdupq_n_f64, vfmaq_f64, fma);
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
  JBM_ARRAY_OP21 (xr, x1, x2, x3, n, float64x2_t, double, vld1q_f64, vst1q_f64,
                  vdupq_n_f64, vfmsq_f64, jbm_f64_fnmadd);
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
  JBM_ARRAY_OP21 (xr, x1, x2, x3, n, float64x2_t, double, vld1q_f64, vst1q_f64,
                  vdupq_n_f64, jbm_2xf64_fmsub, jbm_f64_fmsub);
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
  JBM_ARRAY_OP21 (xr, x1, x2, x3, n, float64x2_t, double, vld1q_f64, vst1q_f64,
                  vdupq_n_f64, jbm_2xf64_fnmsub, jbm_f64_fnmsub);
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
  JBM_ARRAY_OP3 (xr, x1, x2, x3, n, double, vld1q_f64, vst1q_f64, vfmaq_f64,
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
  JBM_ARRAY_OP3 (xr, x1, x2, x3, n, double, vld1q_f64, vst1q_f64, vfmsq_f64,
                 jbm_f64_fnmadd);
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
  JBM_ARRAY_OP3 (xr, x1, x2, x3, n, double, vld1q_f64, vst1q_f64,
                 jbm_2xf64_fmsub, jbm_f64_fmsub);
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
  JBM_ARRAY_OP3 (xr, x1, x2, x3, n, double, vld1q_f64, vst1q_f64,
                 jbm_2xf64_fnmsub, jbm_f64_fnmsub);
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
  float64x2_t x2, y2, mx2, my2, sx2, sy2, sx2b, sy2b, sx2c, sy2c, sx2d, sy2d;
  double mx, my, sx, sy, dx, dy;
  unsigned int i, nn;
  mx = jbm_array_f64_sum (x, n) / (double) n;
  my = jbm_array_f64_sum (y, n) / (double) n;
  mx2 = vdupq_n_f64 (mx);
  my2 = vdupq_n_f64 (my);
  sx2 = sy2 = sx2b = sy2b = sx2c = sy2c = sx2d = sy2d = vdupq_n_f64 (0.);
  i = 0;
  nn = n >> 3;
  if (nn)
    {
      for (; nn > 0; --nn, i += 2)
        {
          x2 = vsubq_f64 (vld1q_f64 (x + i), mx2);
          y2 = vsubq_f64 (vld1q_f64 (y + i), my2);
          sx2 = vfmaq_f64 (sx2, x2, x2);
          sy2 = vfmaq_f64 (sy2, x2, y2);
          i += 2;
          x2 = vsubq_f64 (vld1q_f64 (x + i), mx2);
          y2 = vsubq_f64 (vld1q_f64 (y + i), my2);
          sx2b = vfmaq_f64 (sx2b, x2, x2);
          sy2b = vfmaq_f64 (sy2b, x2, y2);
          i += 2;
          x2 = vsubq_f64 (vld1q_f64 (x + i), mx2);
          y2 = vsubq_f64 (vld1q_f64 (y + i), my2);
          sx2c = vfmaq_f64 (sx2c, x2, x2);
          sy2c = vfmaq_f64 (sy2c, x2, y2);
          i += 2;
          x2 = vsubq_f64 (vld1q_f64 (x + i), mx2);
          y2 = vsubq_f64 (vld1q_f64 (y + i), my2);
          sx2d = vfmaq_f64 (sx2d, x2, x2);
          sy2d = vfmaq_f64 (sy2d, x2, y2);
        }
      sx2 = vaddq_f64 (sx2, sx2b);
      sy2 = vaddq_f64 (sy2, sy2b);
      sx2c = vaddq_f64 (sx2c, sx2d);
      sy2c = vaddq_f64 (sy2c, sy2d);
      sx2 = vaddq_f64 (sx2, sx2c);
      sy2 = vaddq_f64 (sy2, sy2c);
    }
  nn = (n - i) >> 2;
  if (nn)
    {
      x2 = vsubq_f64 (vld1q_f64 (x + i), mx2);
      y2 = vsubq_f64 (vld1q_f64 (y + i), my2);
      sx2 = vfmaq_f64 (sx2, x2, x2);
      sy2 = vfmaq_f64 (sy2, x2, y2);
      i += 2;
      x2 = vsubq_f64 (vld1q_f64 (x + i), mx2);
      y2 = vsubq_f64 (vld1q_f64 (y + i), my2);
      sx2 = vfmaq_f64 (sx2, x2, x2);
      sy2 = vfmaq_f64 (sy2, x2, y2);
      i += 2;
    }
  nn = (n - i) >> 1;
  if (nn)
    {
      x2 = vsubq_f64 (vld1q_f64 (x + i), mx2);
      y2 = vsubq_f64 (vld1q_f64 (y + i), my2);
      sx2 = vfmaq_f64 (sx2, x2, x2);
      sy2 = vfmaq_f64 (sy2, x2, y2);
      i += 2;
    }
  sx = vaddvq_f64 (sx2);
  sy = vaddvq_f64 (sy2);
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
