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
 * \file math_f32.h
 * \brief Header file with useful mathematical functions for float.
 * \author Javier Burguete Tolosa.
 * \copyright Copyright 2005-2026, Javier Burguete Tolosa.
 */
#ifndef JB_MATH_F32__H
#define JB_MATH_F32__H 1

#define JBM_F32_BIAS 126u       ///< bias for floats.
#define JBM_F32_BITS_1 0x3f800000u      ///< 1 bits for floats.
#define JBM_F32_BITS_ABS 0x7fffffffu    ///< absolute value bits for floats.
#define JBM_F32_BITS_EXPONENT 0x7f800000u       ///< exponent bits for floats.
#define JBM_F32_BITS_MANTISSA 0x007fffffu       ///< mantissa bits for floats.
#define JBM_F32_BITS_SIGN 0x80000000u   ///< sign bits for floats.
#define JBM_F32_CBRT2 1.2599210498948731647672106072782284f
///< cbrt(2) for floats.
#define JBM_F32_CBRT4 1.5874010519681994747517056392723083f
///< cbrt(4) for floats.
#define JBM_F32_PI_2_HI 0x1.921fb6p+0f
///< high part of \f$\pi/2\f$ for Cody-Waite range reduction (float).
#define JBM_F32_PI_2_LO -0x1.777a5cp-25f
///< low part of \f$\pi/2\f$ for Cody-Waite range reduction (float).
#define JBM_LOG10_2f 3.0102999566398119521373889472449303e-1f
///< \f$\log_{10}(2)\f$ for floats.
#define JBM_LOG2_10f 3.3219280948873623478703194294893902f
///< \f$\log_2(10)\f$ for floats.
#define JBM_SQRT_FLT_MIN 1.0842021724855044340074528008699417e-19
///< root square of standard FLT_MIN.
#define JBM_SQRT_FLT_EPSILON 3.4526698300124390839884978618400830e-04f
///< root square of standard FLT_EPSILON.
#define K_ERFC_MAX_F32 9.1945494491346722541126284791161797e+00f
///< maximum value for the erfc function for floats.

/**
 * union to work with bits in float numbers.
 */
typedef union
{
  float x;                      ///< floating point.
  uint32_t i;                   ///< bits.
} JBMF32;

/**
 * struct to generate pseudo-random numbers.
 */
typedef struct
{
  uint64_t state;               ///< current state.
  uint64_t stream;              ///< stream.
} JBMRandom;

///> constants to approximate the cbrt function for floats.
static const float K_CBRTWC_F32[6] JB_ALIGNED = {
  2.8161682735545150103123149112801870e-01f,
  4.2177555825677256686056577661107689e+00f,
  4.7513737599056927748717867424267637e+00f,
  2.7522639784879759608409561827672440e-01f,
  5.6811029731502418980950973715327693e+00f,
  2.8448695945274256424976742464095058e+00f
};

///> constants to approximate the exp2 function for floats.
static const float K_EXP2WC_F32[6] JB_ALIGNED = {
  1.0000000000000000000000000000000000e+00f,
  6.9315173882998826643407937907770919e-01f,
  2.4015927146338278980085004236690347e-01f,
  5.5818675964655106403593087638801433e-02f,
  8.9909950919886886681983925206704175e-03f,
  1.8793186499851486932790983959155567e-03f
};

///> constants to approximate the expm1 function for floats.
static const float K_EXPM1WC_F32[4] JB_ALIGNED = {
  9.9999999207421606717913482453758280e-01f,
  -4.9999999428977310694962941770187204e-01f,
  8.3332847103276099896972390679450291e-02f,
  -1.3814355363728248005537576815708276e-03f
};

///> constants to approximate the log2 function for floats.
static const float K_LOG2WC_F32[6] JB_ALIGNED = {
  1.4426951529555164969605209744468021e+00f,
  1.4426951529555164969605209743644314e+00f,
  2.6312807435912334781338175103472592e-01f,
  1.4999999999999999999999999999429020e+00f,
  5.9905808071036012299119764734054704e-01f,
  4.9529040355180061495598823689372438e-02f
};

///> constants to approximate the sin function for floats.
static const float K_SINWC_F32[4] JB_ALIGNED = {
  9.9999996965723526744097770291936967e-01f,
  -1.6666620015384683518213796696918514e-01f,
  8.3311026871235773338090114171471276e-03f,
  -1.9420289480683700292660589067195280e-04f
};

///> constants to approximate the cos function for floats.
static const float K_COSWC_F32[4] JB_ALIGNED = {
  1.0000000000000000000000000000000000e+00f,
  -4.9999881282902269170048324169403646e-01f,
  4.1655426842414539692022145438909779e-02f,
  -1.3585930685125295856906885364365325e-03f
};

///> constants to approximate the tan function for floats.
static const float K_TANWC_F32[4] JB_ALIGNED = {
  9.9999985933511606311402284687984801e-01f,
  -9.5938128322319518556143392564356824e-02f,
  -4.2927341418055735527664144883477659e-01f,
  9.7660842469747178034168931310690206e-03f
};

///> constants to approximate the atan function for floats.
static const float K_ATANWC_F32[5] JB_ALIGNED = {
  9.9999344141922174695617361891716596e-01f,
  6.4385756541743753577375369722421555e-01f,
  3.8510709957453959724953159191991714e-02f,
  9.7706766891101603756449801731535272e-01f,
  1.6498179745978740793920160451925031e-01f
};

///> constants to approximate the erf function for floats.
static const float K_ERFWC_F32[6] JB_ALIGNED = {
  1.1283784919510739327628580200615436e+00f,
  -3.7611318100522544117602567901875638e-01f,
  1.1275154994006366753249155585410039e-01f,
  -2.6604377545274638479638916888391479e-02f,
  4.8156337717701657220587137152241101e-03f,
  -5.2732416269281702052305864111100410e-04f
};

///> constants to approximate the erfc function for floats.
static const float K_ERFCWC_F32[8] JB_ALIGNED = {
  7.7690584241365709132585914534206076e-06f,
  -2.5632969841208072919442336440351380e-04f,
  5.6775139264722068298456180902877633e-01f,
  1.7169762668275923940430913021669125e+00f,
  2.2828798090490570652996329155227896e+00f,
  3.0922244695518132415406880925535143e+00f,
  4.3103157478118860726883750838543111e+00f,
  2.2792519808931957401789064037092762e+00f
};

///> 1st constant to calculate integrals by the Gauss method (float).
static const float JBM_INTEGRAL_GAUSS_A_F32[JBM_INTEGRAL_GAUSS_N]
  = { JBM_INTEGRAL_GAUSS_A (float) };

///> 2nd constant to calculate integrals by the Gauss method (float).
static const float JBM_INTEGRAL_GAUSS_B_F32[JBM_INTEGRAL_GAUSS_N]
  = { JBM_INTEGRAL_GAUSS_B (float) };

/**
 * Function to calculate the opposite of a float number.
 *
 * \return float opposite.
 */
static inline float
jbm_f32_opposite (const float x)        ///< float number.
{
  return -x;
}

/**
 * Function to calculate the reciprocal of a float number.
 *
 * \return float reciprocal.
 */
static inline float
jbm_f32_reciprocal (const float x)      ///< float number.
{
  return 1.f / x;
}

/**
 * Function to calculate the double of a float number.
 *
 * \return float double.
 */
static inline float
jbm_f32_dbl (const float x)     ///< float number.
{
  return JBM_DBL (x);
}

/**
 * Function to calculate the square of a float number.
 *
 * \return float square.
 */
static inline float
jbm_f32_sqr (const float x)     ///< float number.
{
  return JBM_SQR (x);
}

/**
 * Function to calculate the sign of a float number.
 *
 * \return float sign.
 */
static inline float
jbm_f32_sign (const float x)    ///< float number.
{
  JBMF32 y;
  y.x = x;
  y.i &= JBM_F32_BITS_SIGN;
  y.i |= JBM_F32_BITS_1;
  return y.x;
}

/**
 * Function to calculate the abs function (float).
 *
 * \return function value (float).
 */
static inline float
jbm_f32_abs (const float x)     ///< float number.
{
  JBMF32 y;
  y.x = x;
  y.i &= JBM_F32_BITS_ABS;
  return y.x;
}

/**
 * Function to copy the sign of a float number to another float number.
 *
 * \return float number with magnitud of 1st number and sign of 2nd number.
 */
static inline float
jbm_f32_copysign (const float x,        ///< float number to preserve magnitude.
                  const float y)        ///< float number to preserve sign.
{
  JBMF32 ax, sy;
  ax.x = jbm_f32_abs (x);
  sy.x = y;
  ax.i |= sy.i & JBM_F32_BITS_SIGN;
  return ax.x;
}

/**
 * Function to calculate the fnmadd function (float).
 *
 * \return \f$-(x*y)+z\f$ (float).
 */
static inline float
jbm_f32_fnmadd (const float x,  ///< 1st multiplier (float).
                const float y,  ///< 2nd multiplier (float).
                const float z)  ///< addend (float).
{
  return fmaf (-x, y, z);
}

/**
 * Function to calculate the fmsub function (float).
 *
 * \return \f$(x*y)-z\f$ (float).
 */
static inline float
jbm_f32_fmsub (const float x,   ///< 1st multiplier (float).
               const float y,   ///< 2nd multiplier (float).
               const float z)   ///< subtrahend (float).
{
  return fmaf (x, y, -z);
}

/**
 * Function to calculate the fnmsub function (float).
 *
 * \return \f$-(x*y)-z\f$ (float).
 */
static inline float
jbm_f32_fnmsub (const float x,  ///< 1st multiplier (float).
                const float y,  ///< 2nd multiplier (float).
                const float z)  ///< subtrahend (float).
{
  return -fmaf (x, y, z);
}

/**
 * Function to calculate the hypot function (float).
 *
 * \return function value (float).
 */
static inline float
jbm_f32_hypot (const float x,   ///< 1st float number.
               const float y)   ///< 2nd float number.
{
  const float ax = jbm_f32_abs (x);
  const float ay = jbm_f32_abs (y);
  const float a = (ax > ay) ? ax : ay;
  const float b = (ax > ay) ? ay : ax;
  float t;
  if (__builtin_expect (a == 0.f || !isfinite (ax) || !isfinite (ay), 0))
    {
      if (isinf (ax) || isinf (ay))
        return INFINITY;
      if (a == 0.f)
        return 0.f;
      return ax + ay;
    }
  t = b / a;
  return a * sqrtf (1.f + t * t);
}

/**
 * Function to calculate the rest of a division (float).
 *
 * \return rest value (in [0,|divisor|) interval) (float).
 */
static inline float
jbm_f32_mod (const float x,     ///< dividend (float).
             const float d)     ///< divisor (float).
{
  const float r = floorf (x / d);
  float rem = __builtin_fmaf (-d, r, x);
  if (__builtin_expect (rem < 0.f, 0))
    {
      rem += d;
      if (rem == d)
        rem = 0.f;
    }
  return (jbm_f32_abs (r) > 0x1p23f) ? 0.5f * d : rem;
}

/**
 * Function to implement the standard frexp function (float).
 *
 * \return normalize fraction value in [1/2,1) (float).
 */
static inline float
jbm_f32_frexp (const float x,   ///< float number.
               int *e)          ///< pointer to the extracted exponent.
{
  JBMF32 y;
  uint32_t exp;
  y.x = x;
  exp = y.i & JBM_F32_BITS_ABS;
  // check NaN or 0
  if (exp >= JBM_F32_BITS_EXPONENT || !exp)
    {
      *e = 0;
      return x;
    }
  // extract exponent
  exp >>= 23u;
  // subnormal
  if (!exp)
    {
      y.x *= 0x1p23f;
      exp = ((y.i & JBM_F32_BITS_ABS) >> 23u) - 23u;
    }
  // exponent
  *e = (int) (exp - JBM_F32_BIAS);
  // mantissa in [0.5,1)
  y.i = (JBM_F32_BIAS << 23u) | (y.i & 0x807fffffu);
  return y.x;
}

/**
 * Function to implement the standard ldexp function (float).
 *
 * \return function value (float).
 */
static inline float
jbm_f32_ldexp (float x,         ///< float number.
               int e)           ///< exponent number (int).
{
  JBMF32 s;
  if (__builtin_expect ((unsigned int) e + 126u > 253u, 0))
    {
      const int e1 = e >> 1;
      s.i = (uint32_t) (127 + e1) << 23u;
      x *= s.x;
      e -= e1;
    }
  s.i = (uint32_t) (127 + e) << 23u;
  return x * s.x;
}

/**
 * Function to calculate a 1st order polynomial (float).
 *
 * \return polynomial value (float).
 */
static inline float
jbm_f32_polynomial_1 (const float x,    ///< float value.
                      const float *p)   ///< array of coefficients (float).
{
  return p[0] + x * p[1];
}

/**
 * Function to calculate a 2nd order polynomial (float).
 *
 * \return polynomial value (float).
 */
static inline float
jbm_f32_polynomial_2 (const float x,    ///< float value.
                      const float *p)   ///< array of coefficients (float).
{
  return p[0] + x * jbm_f32_polynomial_1 (x, p + 1);
}

/**
 * Function to calculate a 3rd order polynomial (float).
 *
 * \return polynomial value (float).
 */
static inline float
jbm_f32_polynomial_3 (const float x,    ///< float value.
                      const float *p)   ///< array of coefficients (float).
{
  return p[0] + x * jbm_f32_polynomial_2 (x, p + 1);
}

/**
 * Function to calculate a 4th order polynomial (float).
 *
 * \return polynomial value (float).
 */
static inline float
jbm_f32_polynomial_4 (const float x,    ///< float value.
                      const float *p)   ///< array of coefficients (float).
{
  return p[0] + x * jbm_f32_polynomial_3 (x, p + 1);
}

/**
 * Function to calculate a 5th order polynomial (float).
 *
 * \return polynomial value (float).
 */
static inline float
jbm_f32_polynomial_5 (const float x,    ///< float value.
                      const float *p)   ///< array of coefficients (float).
{
  return p[0] + x * jbm_f32_polynomial_4 (x, p + 1);
}

/**
 * Function to calculate a 6th order polynomial (float).
 *
 * \return polynomial value (float).
 */
static inline float
jbm_f32_polynomial_6 (const float x,    ///< float value.
                      const float *p)   ///< array of coefficients (float).
{
  return p[0] + x * jbm_f32_polynomial_5 (x, p + 1);
}

/**
 * Function to calculate a 7th order polynomial (float).
 *
 * \return polynomial value (float).
 */
static inline float
jbm_f32_polynomial_7 (const float x,    ///< float value.
                      const float *p)   ///< array of coefficients (float).
{
  return p[0] + x * jbm_f32_polynomial_6 (x, p + 1);
}

/**
 * Function to calculate a 8th order polynomial (float).
 *
 * \return polynomial value (float).
 */
static inline float
jbm_f32_polynomial_8 (const float x,    ///< float value.
                      const float *p)   ///< array of coefficients (float).
{
  return p[0] + x * jbm_f32_polynomial_7 (x, p + 1);
}

/**
 * Function to calculate a 9th order polynomial (float).
 *
 * \return polynomial value (float).
 */
static inline float
jbm_f32_polynomial_9 (const float x,    ///< float value.
                      const float *p)   ///< array of coefficients (float).
{
  return p[0] + x * jbm_f32_polynomial_8 (x, p + 1);
}

/**
 * Function to calculate a 10th order polynomial (float).
 *
 * \return polynomial value (float).
 */
static inline float
jbm_f32_polynomial_10 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return p[0] + x * jbm_f32_polynomial_9 (x, p + 1);
}

/**
 * Function to calculate a 11th order polynomial (float).
 *
 * \return polynomial value (float).
 */
static inline float
jbm_f32_polynomial_11 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return p[0] + x * jbm_f32_polynomial_10 (x, p + 1);
}

/**
 * Function to calculate a 12th order polynomial (float).
 *
 * \return polynomial value (float).
 */
static inline float
jbm_f32_polynomial_12 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return p[0] + x * jbm_f32_polynomial_11 (x, p + 1);
}

/**
 * Function to calculate a 13th order polynomial (float).
 *
 * \return polynomial value (float).
 */
static inline float
jbm_f32_polynomial_13 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return p[0] + x * jbm_f32_polynomial_12 (x, p + 1);
}

/**
 * Function to calculate a 14th order polynomial (float).
 *
 * \return polynomial value (float).
 */
static inline float
jbm_f32_polynomial_14 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return p[0] + x * jbm_f32_polynomial_13 (x, p + 1);
}

/**
 * Function to calculate a 15th order polynomial (float).
 *
 * \return polynomial value (float).
 */
static inline float
jbm_f32_polynomial_15 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return p[0] + x * jbm_f32_polynomial_14 (x, p + 1);
}

/**
 * Function to calculate a 16th order polynomial (float).
 *
 * \return polynomial value (float).
 */
static inline float
jbm_f32_polynomial_16 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return p[0] + x * jbm_f32_polynomial_15 (x, p + 1);
}

/**
 * Function to calculate a 17th order polynomial (float).
 *
 * \return polynomial value (float).
 */
static inline float
jbm_f32_polynomial_17 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return p[0] + x * jbm_f32_polynomial_16 (x, p + 1);
}

/**
 * Function to calculate a 18th order polynomial (float).
 *
 * \return polynomial value (float).
 */
static inline float
jbm_f32_polynomial_18 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return p[0] + x * jbm_f32_polynomial_17 (x, p + 1);
}

/**
 * Function to calculate a 19th order polynomial (float).
 *
 * \return polynomial value (float).
 */
static inline float
jbm_f32_polynomial_19 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return p[0] + x * jbm_f32_polynomial_18 (x, p + 1);
}

/**
 * Function to calculate a 20th order polynomial (float).
 *
 * \return polynomial value (float).
 */
static inline float
jbm_f32_polynomial_20 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return p[0] + x * jbm_f32_polynomial_19 (x, p + 1);
}

/**
 * Function to calculate a 21th order polynomial (float).
 *
 * \return polynomial value (float).
 */
static inline float
jbm_f32_polynomial_21 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return p[0] + x * jbm_f32_polynomial_20 (x, p + 1);
}

/**
 * Function to calculate a 22th order polynomial (float).
 *
 * \return polynomial value (float).
 */
static inline float
jbm_f32_polynomial_22 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return p[0] + x * jbm_f32_polynomial_21 (x, p + 1);
}

/**
 * Function to calculate a 23th order polynomial (float).
 *
 * \return polynomial value (float).
 */
static inline float
jbm_f32_polynomial_23 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return p[0] + x * jbm_f32_polynomial_22 (x, p + 1);
}

/**
 * Function to calculate a 24th order polynomial (float).
 *
 * \return polynomial value.
 */
static inline float
jbm_f32_polynomial_24 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return p[0] + x * jbm_f32_polynomial_23 (x, p + 1);
}

/**
 * Function to calculate a 25th order polynomial (float).
 *
 * \return polynomial value.
 */
static inline float
jbm_f32_polynomial_25 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return p[0] + x * jbm_f32_polynomial_24 (x, p + 1);
}

/**
 * Function to calculate a 26th order polynomial (float).
 *
 * \return polynomial value.
 */
static inline float
jbm_f32_polynomial_26 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return p[0] + x * jbm_f32_polynomial_25 (x, p + 1);
}

/**
 * Function to calculate a 27th order polynomial (float).
 *
 * \return polynomial value.
 */
static inline float
jbm_f32_polynomial_27 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return p[0] + x * jbm_f32_polynomial_26 (x, p + 1);
}

/**
 * Function to calculate a 28th order polynomial (float).
 *
 * \return polynomial value.
 */
static inline float
jbm_f32_polynomial_28 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return p[0] + x * jbm_f32_polynomial_27 (x, p + 1);
}

/**
 * Function to calculate a 29th order polynomial (float).
 *
 * \return polynomial value.
 */
static inline float
jbm_f32_polynomial_29 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return p[0] + x * jbm_f32_polynomial_28 (x, p + 1);
}

/**
 * Function to calculate a 1st order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_1_0 (const float x,    ///< float value.
                      const float *p)   ///< array of coefficients (float).
{
  return p[0] / (1.f + x * p[1]);
}

/**
 * Function to calculate a 2nd order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_2_0 (const float x,    ///< float value.
                      const float *p)   ///< array of coefficients (float).
{
  return p[0] / (1.f + x * jbm_f32_polynomial_1 (x, p + 1));
}

/**
 * Function to calculate a 2nd order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_2_1 (const float x,    ///< float value.
                      const float *p)   ///< array of coefficients (float).
{
  return jbm_f32_polynomial_1 (x, p) / (1.f + x * p[2]);
}

/**
 * Function to calculate a 3rd order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_3_0 (const float x,    ///< float value.
                      const float *p)   ///< array of coefficients (float).
{
  return p[0] / (1.f + x * jbm_f32_polynomial_2 (x, p + 1));
}

/**
 * Function to calculate a 3rd order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_3_1 (const float x,    ///< float value.
                      const float *p)   ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_1 (x, p) / (1.f + x * jbm_f32_polynomial_1 (x, p + 2));
}

/**
 * Function to calculate a 3rd order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_3_2 (const float x,    ///< float value.
                      const float *p)   ///< array of coefficients (float).
{
  return jbm_f32_polynomial_2 (x, p) / (1.f + x * p[3]);
}

/**
 * Function to calculate a 4th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_4_0 (const float x,    ///< float value.
                      const float *p)   ///< array of coefficients (float).
{
  return p[0] / (1.f + x * jbm_f32_polynomial_3 (x, p + 1));
}

/**
 * Function to calculate a 4th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_4_1 (const float x,    ///< float value.
                      const float *p)   ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_1 (x, p) / (1.f + x * jbm_f32_polynomial_2 (x, p + 2));
}

/**
 * Function to calculate a 4th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_4_2 (const float x,    ///< float value.
                      const float *p)   ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_2 (x, p) / (1.f + x * jbm_f32_polynomial_1 (x, p + 3));
}

/**
 * Function to calculate a 4th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_4_3 (const float x,    ///< float value.
                      const float *p)   ///< array of coefficients (float).
{
  return jbm_f32_polynomial_3 (x, p) / (1.f + x * p[4]);
}

/**
 * Function to calculate a 5th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_5_0 (const float x,    ///< float value.
                      const float *p)   ///< array of coefficients (float).
{
  return p[0] / (1.f + x * jbm_f32_polynomial_4 (x, p + 1));
}

/**
 * Function to calculate a 5th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_5_1 (const float x,    ///< float value.
                      const float *p)   ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_1 (x, p) / (1.f + x * jbm_f32_polynomial_3 (x, p + 2));
}

/**
 * Function to calculate a 5th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_5_2 (const float x,    ///< float value.
                      const float *p)   ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_2 (x, p) / (1.f + x * jbm_f32_polynomial_2 (x, p + 3));
}

/**
 * Function to calculate a 5th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_5_3 (const float x,    ///< float value.
                      const float *p)   ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_3 (x, p) / (1.f + x * jbm_f32_polynomial_1 (x, p + 4));
}

/**
 * Function to calculate a 5th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_5_4 (const float x,    ///< float value.
                      const float *p)   ///< array of coefficients (float).
{
  return jbm_f32_polynomial_4 (x, p) / (1.f + x * p[5]);
}

/**
 * Function to calculate a 6th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_6_0 (const float x,    ///< float value.
                      const float *p)   ///< array of coefficients (float).
{
  return p[0] / (1.f + x * jbm_f32_polynomial_5 (x, p + 1));
}

/**
 * Function to calculate a 6th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_6_1 (const float x,    ///< float value.
                      const float *p)   ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_1 (x, p) / (1.f + x * jbm_f32_polynomial_4 (x, p + 2));
}

/**
 * Function to calculate a 6th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_6_2 (const float x,    ///< float value.
                      const float *p)   ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_2 (x, p) / (1.f + x * jbm_f32_polynomial_3 (x, p + 3));
}

/**
 * Function to calculate a 6th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_6_3 (const float x,    ///< float value.
                      const float *p)   ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_3 (x, p) / (1.f + x * jbm_f32_polynomial_2 (x, p + 4));
}

/**
 * Function to calculate a 6th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_6_4 (const float x,    ///< float value.
                      const float *p)   ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_4 (x, p) / (1.f + x * jbm_f32_polynomial_1 (x, p + 5));
}

/**
 * Function to calculate a 6th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_6_5 (const float x,    ///< float value.
                      const float *p)   ///< array of coefficients (float).
{
  return jbm_f32_polynomial_5 (x, p) / (1.f + x * p[6]);
}

/**
 * Function to calculate a 7th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_7_0 (const float x,    ///< float value.
                      const float *p)   ///< array of coefficients (float).
{
  return p[0] / (1.f + x * jbm_f32_polynomial_6 (x, p + 1));
}

/**
 * Function to calculate a 7th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_7_1 (const float x,    ///< float value.
                      const float *p)   ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_1 (x, p) / (1.f + x * jbm_f32_polynomial_5 (x, p + 2));
}

/**
 * Function to calculate a 7th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_7_2 (const float x,    ///< float value.
                      const float *p)   ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_2 (x, p) / (1.f + x * jbm_f32_polynomial_4 (x, p + 3));
}

/**
 * Function to calculate a 7th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_7_3 (const float x,    ///< float value.
                      const float *p)   ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_3 (x, p) / (1.f + x * jbm_f32_polynomial_3 (x, p + 4));
}

/**
 * Function to calculate a 7th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_7_4 (const float x,    ///< float value.
                      const float *p)   ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_4 (x, p) / (1.f + x * jbm_f32_polynomial_2 (x, p + 5));
}

/**
 * Function to calculate a 7th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_7_5 (const float x,    ///< float value.
                      const float *p)   ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_5 (x, p) / (1.f + x * jbm_f32_polynomial_1 (x, p + 6));
}

/**
 * Function to calculate a 7th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_7_6 (const float x,    ///< float value.
                      const float *p)   ///< array of coefficients (float).
{
  return jbm_f32_polynomial_6 (x, p) / (1.f + x * p[7]);
}

/**
 * Function to calculate a 8th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_8_0 (const float x,    ///< float value.
                      const float *p)   ///< array of coefficients (float).
{
  return p[0] / (1.f + x * jbm_f32_polynomial_7 (x, p + 1));
}

/**
 * Function to calculate a 8th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_8_1 (const float x,    ///< float value.
                      const float *p)   ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_1 (x, p) / (1.f + x * jbm_f32_polynomial_6 (x, p + 2));
}

/**
 * Function to calculate a 8th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_8_2 (const float x,    ///< float value.
                      const float *p)   ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_2 (x, p) / (1.f + x * jbm_f32_polynomial_5 (x, p + 3));
}

/**
 * Function to calculate a 8th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_8_3 (const float x,    ///< float value.
                      const float *p)   ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_3 (x, p) / (1.f + x * jbm_f32_polynomial_4 (x, p + 4));
}

/**
 * Function to calculate a 8th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_8_4 (const float x,    ///< float value.
                      const float *p)   ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_4 (x, p) / (1.f + x * jbm_f32_polynomial_3 (x, p + 5));
}

/**
 * Function to calculate a 8th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_8_5 (const float x,    ///< float value.
                      const float *p)   ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_5 (x, p) / (1.f + x * jbm_f32_polynomial_2 (x, p + 6));
}

/**
 * Function to calculate a 8th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_8_6 (const float x,    ///< float value.
                      const float *p)   ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_6 (x, p) / (1.f + x * jbm_f32_polynomial_1 (x, p + 7));
}

/**
 * Function to calculate a 8th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_8_7 (const float x,    ///< float value.
                      const float *p)   ///< array of coefficients (float).
{
  return jbm_f32_polynomial_7 (x, p) / (1.f + x * p[8]);
}

/**
 * Function to calculate a 9th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_9_0 (const float x,    ///< float value.
                      const float *p)   ///< array of coefficients (float).
{
  return p[0] / (1.f + x * jbm_f32_polynomial_8 (x, p + 1));
}

/**
 * Function to calculate a 9th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_9_1 (const float x,    ///< float value.
                      const float *p)   ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_1 (x, p) / (1.f + x * jbm_f32_polynomial_7 (x, p + 2));
}

/**
 * Function to calculate a 9th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_9_2 (const float x,    ///< float value.
                      const float *p)   ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_2 (x, p) / (1.f + x * jbm_f32_polynomial_6 (x, p + 3));
}

/**
 * Function to calculate a 9th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_9_3 (const float x,    ///< float value.
                      const float *p)   ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_3 (x, p) / (1.f + x * jbm_f32_polynomial_5 (x, p + 4));
}

/**
 * Function to calculate a 9th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_9_4 (const float x,    ///< float value.
                      const float *p)   ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_4 (x, p) / (1.f + x * jbm_f32_polynomial_4 (x, p + 5));
}

/**
 * Function to calculate a 9th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_9_5 (const float x,    ///< float value.
                      const float *p)   ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_5 (x, p) / (1.f + x * jbm_f32_polynomial_3 (x, p + 6));
}

/**
 * Function to calculate a 9th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_9_6 (const float x,    ///< float value.
                      const float *p)   ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_6 (x, p) / (1.f + x * jbm_f32_polynomial_2 (x, p + 7));
}

/**
 * Function to calculate a 9th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_9_7 (const float x,    ///< float value.
                      const float *p)   ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_7 (x, p) / (1.f + x * jbm_f32_polynomial_1 (x, p + 8));
}

/**
 * Function to calculate a 9th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_9_8 (const float x,    ///< float value.
                      const float *p)   ///< array of coefficients (float).
{
  return jbm_f32_polynomial_8 (x, p) / (1.f + x * p[9]);
}

/**
 * Function to calculate a 10th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_10_0 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return p[0] / (1.f + x * jbm_f32_polynomial_9 (x, p + 1));
}

/**
 * Function to calculate a 10th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_10_1 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_1 (x, p) / (1.f + x * jbm_f32_polynomial_8 (x, p + 2));
}

/**
 * Function to calculate a 10th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_10_2 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_2 (x, p) / (1.f + x * jbm_f32_polynomial_7 (x, p + 3));
}

/**
 * Function to calculate a 10th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_10_3 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_3 (x, p) / (1.f + x * jbm_f32_polynomial_6 (x, p + 4));
}

/**
 * Function to calculate a 10th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_10_4 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_4 (x, p) / (1.f + x * jbm_f32_polynomial_5 (x, p + 5));
}

/**
 * Function to calculate a 10th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_10_5 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_5 (x, p) / (1.f + x * jbm_f32_polynomial_4 (x, p + 6));
}

/**
 * Function to calculate a 10th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_10_6 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_6 (x, p) / (1.f + x * jbm_f32_polynomial_3 (x, p + 7));
}

/**
 * Function to calculate a 10th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_10_7 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_7 (x, p) / (1.f + x * jbm_f32_polynomial_2 (x, p + 8));
}

/**
 * Function to calculate a 10th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_10_8 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_8 (x, p) / (1.f + x * jbm_f32_polynomial_1 (x, p + 9));
}

/**
 * Function to calculate a 10th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_10_9 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return jbm_f32_polynomial_9 (x, p) / (1.f + x * p[10]);
}

/**
 * Function to calculate a 11th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_11_0 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return p[0] / (1.f + x * jbm_f32_polynomial_10 (x, p + 1));
}

/**
 * Function to calculate a 11th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_11_1 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_1 (x, p) / (1.f + x * jbm_f32_polynomial_9 (x, p + 2));
}

/**
 * Function to calculate a 11th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_11_2 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_2 (x, p) / (1.f + x * jbm_f32_polynomial_8 (x, p + 3));
}

/**
 * Function to calculate a 11th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_11_3 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_3 (x, p) / (1.f + x * jbm_f32_polynomial_7 (x, p + 4));
}

/**
 * Function to calculate a 11th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_11_4 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_4 (x, p) / (1.f + x * jbm_f32_polynomial_6 (x, p + 5));
}

/**
 * Function to calculate a 11th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_11_5 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_5 (x, p) / (1.f + x * jbm_f32_polynomial_5 (x, p + 6));
}

/**
 * Function to calculate a 11th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_11_6 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_6 (x, p) / (1.f + x * jbm_f32_polynomial_4 (x, p + 7));
}

/**
 * Function to calculate a 11th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_11_7 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_7 (x, p) / (1.f + x * jbm_f32_polynomial_3 (x, p + 8));
}

/**
 * Function to calculate a 11th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_11_8 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_8 (x, p) / (1.f + x * jbm_f32_polynomial_2 (x, p + 9));
}

/**
 * Function to calculate a 11th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_11_9 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_9 (x, p) / (1.f + x * jbm_f32_polynomial_1 (x, p + 10));
}

/**
 * Function to calculate a 11th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_11_10 (const float x,  ///< float value.
                        const float *p) ///< array of coefficients (float).
{
  return jbm_f32_polynomial_10 (x, p) / (1.f + x * p[11]);
}

/**
 * Function to calculate a 12th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_12_0 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return p[0] / (1.f + x * jbm_f32_polynomial_11 (x, p + 1));
}

/**
 * Function to calculate a 12th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_12_1 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_1 (x, p) / (1.f + x * jbm_f32_polynomial_10 (x, p + 2));
}

/**
 * Function to calculate a 12th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_12_2 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_2 (x, p) / (1.f + x * jbm_f32_polynomial_9 (x, p + 3));
}

/**
 * Function to calculate a 12th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_12_3 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_3 (x, p) / (1.f + x * jbm_f32_polynomial_8 (x, p + 4));
}

/**
 * Function to calculate a 12th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_12_4 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_4 (x, p) / (1.f + x * jbm_f32_polynomial_7 (x, p + 5));
}

/**
 * Function to calculate a 12th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_12_5 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_5 (x, p) / (1.f + x * jbm_f32_polynomial_6 (x, p + 6));
}

/**
 * Function to calculate a 12th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_12_6 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_6 (x, p) / (1.f + x * jbm_f32_polynomial_5 (x, p + 7));
}

/**
 * Function to calculate a 12th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_12_7 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_7 (x, p) / (1.f + x * jbm_f32_polynomial_4 (x, p + 8));
}

/**
 * Function to calculate a 12th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_12_8 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_8 (x, p) / (1.f + x * jbm_f32_polynomial_3 (x, p + 9));
}

/**
 * Function to calculate a 12th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_12_9 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_9 (x, p) / (1.f + x * jbm_f32_polynomial_2 (x, p + 10));
}

/**
 * Function to calculate a 12th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_12_10 (const float x,  ///< float value.
                        const float *p) ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_10 (x, p) / (1.f + x * jbm_f32_polynomial_1 (x, p + 11));
}

/**
 * Function to calculate a 12th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_12_11 (const float x,  ///< float value.
                        const float *p) ///< array of coefficients (float).
{
  return jbm_f32_polynomial_11 (x, p) / (1.f + x * p[12]);
}

/**
 * Function to calculate a 13th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_13_0 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return p[0] / (1.f + x * jbm_f32_polynomial_12 (x, p + 1));
}

/**
 * Function to calculate a 13th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_13_1 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_1 (x, p) / (1.f + x * jbm_f32_polynomial_11 (x, p + 2));
}

/**
 * Function to calculate a 13th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_13_2 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_2 (x, p) / (1.f + x * jbm_f32_polynomial_10 (x, p + 3));
}

/**
 * Function to calculate a 13th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_13_3 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_3 (x, p) / (1.f + x * jbm_f32_polynomial_9 (x, p + 4));
}

/**
 * Function to calculate a 13th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_13_4 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_4 (x, p) / (1.f + x * jbm_f32_polynomial_8 (x, p + 5));
}

/**
 * Function to calculate a 13th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_13_5 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_5 (x, p) / (1.f + x * jbm_f32_polynomial_7 (x, p + 6));
}

/**
 * Function to calculate a 13th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_13_6 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_6 (x, p) / (1.f + x * jbm_f32_polynomial_6 (x, p + 7));
}

/**
 * Function to calculate a 13th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_13_7 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_7 (x, p) / (1.f + x * jbm_f32_polynomial_5 (x, p + 8));
}

/**
 * Function to calculate a 13th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_13_8 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_8 (x, p) / (1.f + x * jbm_f32_polynomial_4 (x, p + 9));
}

/**
 * Function to calculate a 13th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_13_9 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_9 (x, p) / (1.f + x * jbm_f32_polynomial_3 (x, p + 10));
}

/**
 * Function to calculate a 13th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_13_10 (const float x,  ///< float value.
                        const float *p) ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_10 (x, p) / (1.f + x * jbm_f32_polynomial_2 (x, p + 11));
}

/**
 * Function to calculate a 13th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_13_11 (const float x,  ///< float value.
                        const float *p) ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_11 (x, p) / (1.f + x * jbm_f32_polynomial_1 (x, p + 12));
}

/**
 * Function to calculate a 13th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_13_12 (const float x,  ///< float value.
                        const float *p) ///< array of coefficients (float).
{
  return jbm_f32_polynomial_12 (x, p) / (1.f + x * p[13]);
}

/**
 * Function to calculate a 14th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_14_0 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return p[0] / (1.f + x * jbm_f32_polynomial_13 (x, p + 1));
}

/**
 * Function to calculate a 14th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_14_1 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_1 (x, p) / (1.f + x * jbm_f32_polynomial_12 (x, p + 2));
}

/**
 * Function to calculate a 14th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_14_2 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_2 (x, p) / (1.f + x * jbm_f32_polynomial_11 (x, p + 3));
}

/**
 * Function to calculate a 14th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_14_3 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_3 (x, p) / (1.f + x * jbm_f32_polynomial_10 (x, p + 4));
}

/**
 * Function to calculate a 14th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_14_4 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_4 (x, p) / (1.f + x * jbm_f32_polynomial_9 (x, p + 5));
}

/**
 * Function to calculate a 14th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_14_5 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_5 (x, p) / (1.f + x * jbm_f32_polynomial_8 (x, p + 6));
}

/**
 * Function to calculate a 14th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_14_6 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_6 (x, p) / (1.f + x * jbm_f32_polynomial_7 (x, p + 7));
}

/**
 * Function to calculate a 14th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_14_7 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_7 (x, p) / (1.f + x * jbm_f32_polynomial_6 (x, p + 8));
}

/**
 * Function to calculate a 14th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_14_8 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_8 (x, p) / (1.f + x * jbm_f32_polynomial_5 (x, p + 9));
}

/**
 * Function to calculate a 14th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_14_9 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_9 (x, p) / (1.f + x * jbm_f32_polynomial_4 (x, p + 10));
}

/**
 * Function to calculate a 14th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_14_10 (const float x,  ///< float value.
                        const float *p) ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_10 (x, p) / (1.f + x * jbm_f32_polynomial_3 (x, p + 11));
}

/**
 * Function to calculate a 14th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_14_11 (const float x,  ///< float value.
                        const float *p) ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_11 (x, p) / (1.f + x * jbm_f32_polynomial_2 (x, p + 12));
}

/**
 * Function to calculate a 14th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_14_12 (const float x,  ///< float value.
                        const float *p) ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_12 (x, p) / (1.f + x * jbm_f32_polynomial_1 (x, p + 13));
}

/**
 * Function to calculate a 14th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_14_13 (const float x,  ///< float value.
                        const float *p) ///< array of coefficients (float).
{
  return jbm_f32_polynomial_13 (x, p) / (1.f + x * p[14]);
}

/**
 * Function to calculate a 15th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_15_0 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return p[0] / (1.f + x * jbm_f32_polynomial_14 (x, p + 1));
}

/**
 * Function to calculate a 15th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_15_1 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_1 (x, p) / (1.f + x * jbm_f32_polynomial_13 (x, p + 2));
}

/**
 * Function to calculate a 15th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_15_2 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_2 (x, p) / (1.f + x * jbm_f32_polynomial_12 (x, p + 3));
}

/**
 * Function to calculate a 15th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_15_3 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_3 (x, p) / (1.f + x * jbm_f32_polynomial_11 (x, p + 4));
}

/**
 * Function to calculate a 15th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_15_4 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_4 (x, p) / (1.f + x * jbm_f32_polynomial_10 (x, p + 5));
}

/**
 * Function to calculate a 15th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_15_5 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_5 (x, p) / (1.f + x * jbm_f32_polynomial_9 (x, p + 6));
}

/**
 * Function to calculate a 15th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_15_6 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_6 (x, p) / (1.f + x * jbm_f32_polynomial_8 (x, p + 7));
}

/**
 * Function to calculate a 15th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_15_7 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_7 (x, p) / (1.f + x * jbm_f32_polynomial_7 (x, p + 8));
}

/**
 * Function to calculate a 15th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_15_8 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_8 (x, p) / (1.f + x * jbm_f32_polynomial_6 (x, p + 9));
}

/**
 * Function to calculate a 15th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_15_9 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_9 (x, p) / (1.f + x * jbm_f32_polynomial_5 (x, p + 10));
}

/**
 * Function to calculate a 15th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_15_10 (const float x,  ///< float value.
                        const float *p) ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_10 (x, p) / (1.f + x * jbm_f32_polynomial_4 (x, p + 11));
}

/**
 * Function to calculate a 15th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_15_11 (const float x,  ///< float value.
                        const float *p) ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_11 (x, p) / (1.f + x * jbm_f32_polynomial_3 (x, p + 12));
}

/**
 * Function to calculate a 15th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_15_12 (const float x,  ///< float value.
                        const float *p) ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_12 (x, p) / (1.f + x * jbm_f32_polynomial_2 (x, p + 13));
}

/**
 * Function to calculate a 15th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_15_13 (const float x,  ///< float value.
                        const float *p) ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_13 (x, p) / (1.f + x * jbm_f32_polynomial_1 (x, p + 14));
}

/**
 * Function to calculate a 15th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_15_14 (const float x,  ///< float value.
                        const float *p) ///< array of coefficients (float).
{
  return jbm_f32_polynomial_14 (x, p) / (1.f + x * p[15]);
}

/**
 * Function to calculate a 16th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_16_0 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return p[0] / (1.f + x * jbm_f32_polynomial_15 (x, p + 1));
}

/**
 * Function to calculate a 16th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_16_1 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_1 (x, p) / (1.f + x * jbm_f32_polynomial_14 (x, p + 2));
}

/**
 * Function to calculate a 16th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_16_2 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_2 (x, p) / (1.f + x * jbm_f32_polynomial_13 (x, p + 3));
}

/**
 * Function to calculate a 16th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_16_3 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_3 (x, p) / (1.f + x * jbm_f32_polynomial_12 (x, p + 4));
}

/**
 * Function to calculate a 16th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_16_4 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_4 (x, p) / (1.f + x * jbm_f32_polynomial_11 (x, p + 5));
}

/**
 * Function to calculate a 16th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_16_5 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_5 (x, p) / (1.f + x * jbm_f32_polynomial_10 (x, p + 6));
}

/**
 * Function to calculate a 16th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_16_6 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_6 (x, p) / (1.f + x * jbm_f32_polynomial_9 (x, p + 7));
}

/**
 * Function to calculate a 16th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_16_7 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_7 (x, p) / (1.f + x * jbm_f32_polynomial_8 (x, p + 8));
}

/**
 * Function to calculate a 16th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_16_8 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_8 (x, p) / (1.f + x * jbm_f32_polynomial_7 (x, p + 9));
}

/**
 * Function to calculate a 16th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_16_9 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_9 (x, p) / (1.f + x * jbm_f32_polynomial_6 (x, p + 10));
}

/**
 * Function to calculate a 16th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_16_10 (const float x,  ///< float value.
                        const float *p) ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_10 (x, p) / (1.f + x * jbm_f32_polynomial_5 (x, p + 11));
}

/**
 * Function to calculate a 16th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_16_11 (const float x,  ///< float value.
                        const float *p) ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_11 (x, p) / (1.f + x * jbm_f32_polynomial_4 (x, p + 12));
}

/**
 * Function to calculate a 16th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_16_12 (const float x,  ///< float value.
                        const float *p) ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_12 (x, p) / (1.f + x * jbm_f32_polynomial_3 (x, p + 13));
}

/**
 * Function to calculate a 16th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_16_13 (const float x,  ///< float value.
                        const float *p) ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_13 (x, p) / (1.f + x * jbm_f32_polynomial_2 (x, p + 14));
}

/**
 * Function to calculate a 16th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_16_14 (const float x,  ///< float value.
                        const float *p) ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_14 (x, p) / (1.f + x * jbm_f32_polynomial_1 (x, p + 15));
}

/**
 * Function to calculate a 16th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_16_15 (const float x,  ///< float value.
                        const float *p) ///< array of coefficients (float).
{
  return jbm_f32_polynomial_15 (x, p) / (1.f + x * p[16]);
}

/**
 * Function to calculate a 17th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_17_0 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return p[0] / (1.f + x * jbm_f32_polynomial_16 (x, p + 1));
}

/**
 * Function to calculate a 17th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_17_1 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_1 (x, p) / (1.f + x * jbm_f32_polynomial_15 (x, p + 2));
}

/**
 * Function to calculate a 17th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_17_2 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_2 (x, p) / (1.f + x * jbm_f32_polynomial_14 (x, p + 3));
}

/**
 * Function to calculate a 17th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_17_3 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_3 (x, p) / (1.f + x * jbm_f32_polynomial_13 (x, p + 4));
}

/**
 * Function to calculate a 17th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_17_4 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_4 (x, p) / (1.f + x * jbm_f32_polynomial_12 (x, p + 5));
}

/**
 * Function to calculate a 17th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_17_5 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_5 (x, p) / (1.f + x * jbm_f32_polynomial_11 (x, p + 6));
}

/**
 * Function to calculate a 17th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_17_6 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_6 (x, p) / (1.f + x * jbm_f32_polynomial_10 (x, p + 7));
}

/**
 * Function to calculate a 17th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_17_7 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_7 (x, p) / (1.f + x * jbm_f32_polynomial_9 (x, p + 8));
}

/**
 * Function to calculate a 17th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_17_8 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_8 (x, p) / (1.f + x * jbm_f32_polynomial_8 (x, p + 9));
}

/**
 * Function to calculate a 17th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_17_9 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_9 (x, p) / (1.f + x * jbm_f32_polynomial_7 (x, p + 10));
}

/**
 * Function to calculate a 17th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_17_10 (const float x,  ///< float value.
                        const float *p) ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_10 (x, p) / (1.f + x * jbm_f32_polynomial_6 (x, p + 11));
}

/**
 * Function to calculate a 17th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_17_11 (const float x,  ///< float value.
                        const float *p) ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_11 (x, p) / (1.f + x * jbm_f32_polynomial_5 (x, p + 12));
}

/**
 * Function to calculate a 17th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_17_12 (const float x,  ///< float value.
                        const float *p) ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_12 (x, p) / (1.f + x * jbm_f32_polynomial_4 (x, p + 13));
}

/**
 * Function to calculate a 17th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_17_13 (const float x,  ///< float value.
                        const float *p) ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_13 (x, p) / (1.f + x * jbm_f32_polynomial_3 (x, p + 14));
}

/**
 * Function to calculate a 17th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_17_14 (const float x,  ///< float value.
                        const float *p) ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_14 (x, p) / (1.f + x * jbm_f32_polynomial_2 (x, p + 15));
}

/**
 * Function to calculate a 17th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_17_15 (const float x,  ///< float value.
                        const float *p) ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_15 (x, p) / (1.f + x * jbm_f32_polynomial_1 (x, p + 16));
}

/**
 * Function to calculate a 17th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_17_16 (const float x,  ///< float value.
                        const float *p) ///< array of coefficients (float).
{
  return jbm_f32_polynomial_16 (x, p) / (1.f + x * p[17]);
}

/**
 * Function to calculate a 18th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_18_0 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return p[0] / (1.f + x * jbm_f32_polynomial_17 (x, p + 1));
}

/**
 * Function to calculate a 18th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_18_1 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_1 (x, p) / (1.f + x * jbm_f32_polynomial_16 (x, p + 2));
}

/**
 * Function to calculate a 18th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_18_2 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_2 (x, p) / (1.f + x * jbm_f32_polynomial_15 (x, p + 3));
}

/**
 * Function to calculate a 18th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_18_3 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_3 (x, p) / (1.f + x * jbm_f32_polynomial_14 (x, p + 4));
}

/**
 * Function to calculate a 18th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_18_4 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_4 (x, p) / (1.f + x * jbm_f32_polynomial_13 (x, p + 5));
}

/**
 * Function to calculate a 18th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_18_5 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_5 (x, p) / (1.f + x * jbm_f32_polynomial_12 (x, p + 6));
}

/**
 * Function to calculate a 18th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_18_6 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_6 (x, p) / (1.f + x * jbm_f32_polynomial_11 (x, p + 7));
}

/**
 * Function to calculate a 18th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_18_7 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_7 (x, p) / (1.f + x * jbm_f32_polynomial_10 (x, p + 8));
}

/**
 * Function to calculate a 18th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_18_8 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_8 (x, p) / (1.f + x * jbm_f32_polynomial_9 (x, p + 9));
}

/**
 * Function to calculate a 18th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_18_9 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_9 (x, p) / (1.f + x * jbm_f32_polynomial_8 (x, p + 10));
}

/**
 * Function to calculate a 18th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_18_10 (const float x,  ///< float value.
                        const float *p) ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_10 (x, p) / (1.f + x * jbm_f32_polynomial_7 (x, p + 11));
}

/**
 * Function to calculate a 18th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_18_11 (const float x,  ///< float value.
                        const float *p) ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_11 (x, p) / (1.f + x * jbm_f32_polynomial_6 (x, p + 12));
}

/**
 * Function to calculate a 18th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_18_12 (const float x,  ///< float value.
                        const float *p) ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_12 (x, p) / (1.f + x * jbm_f32_polynomial_5 (x, p + 13));
}

/**
 * Function to calculate a 18th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_18_13 (const float x,  ///< float value.
                        const float *p) ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_13 (x, p) / (1.f + x * jbm_f32_polynomial_4 (x, p + 14));
}

/**
 * Function to calculate a 18th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_18_14 (const float x,  ///< float value.
                        const float *p) ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_14 (x, p) / (1.f + x * jbm_f32_polynomial_3 (x, p + 15));
}

/**
 * Function to calculate a 18th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_18_15 (const float x,  ///< float value.
                        const float *p) ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_15 (x, p) / (1.f + x * jbm_f32_polynomial_2 (x, p + 16));
}

/**
 * Function to calculate a 18th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_18_16 (const float x,  ///< float value.
                        const float *p) ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_16 (x, p) / (1.f + x * jbm_f32_polynomial_1 (x, p + 17));
}

/**
 * Function to calculate a 18th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_18_17 (const float x,  ///< float value.
                        const float *p) ///< array of coefficients (float).
{
  return jbm_f32_polynomial_17 (x, p) / (1.f + x * p[18]);
}

/**
 * Function to calculate a 19th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_19_0 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return p[0] / (1.f + x * jbm_f32_polynomial_18 (x, p + 1));
}

/**
 * Function to calculate a 19th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_19_1 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_1 (x, p) / (1.f + x * jbm_f32_polynomial_17 (x, p + 2));
}

/**
 * Function to calculate a 19th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_19_2 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_2 (x, p) / (1.f + x * jbm_f32_polynomial_16 (x, p + 3));
}

/**
 * Function to calculate a 19th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_19_3 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_3 (x, p) / (1.f + x * jbm_f32_polynomial_15 (x, p + 4));
}

/**
 * Function to calculate a 19th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_19_4 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_4 (x, p) / (1.f + x * jbm_f32_polynomial_14 (x, p + 5));
}

/**
 * Function to calculate a 19th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_19_5 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_5 (x, p) / (1.f + x * jbm_f32_polynomial_13 (x, p + 6));
}

/**
 * Function to calculate a 19th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_19_6 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_6 (x, p) / (1.f + x * jbm_f32_polynomial_12 (x, p + 7));
}

/**
 * Function to calculate a 19th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_19_7 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_7 (x, p) / (1.f + x * jbm_f32_polynomial_11 (x, p + 8));
}

/**
 * Function to calculate a 19th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_19_8 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_8 (x, p) / (1.f + x * jbm_f32_polynomial_10 (x, p + 9));
}

/**
 * Function to calculate a 19th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_19_9 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_9 (x, p) / (1.f + x * jbm_f32_polynomial_9 (x, p + 10));
}

/**
 * Function to calculate a 19th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_19_10 (const float x,  ///< float value.
                        const float *p) ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_10 (x, p) / (1.f + x * jbm_f32_polynomial_8 (x, p + 11));
}

/**
 * Function to calculate a 19th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_19_11 (const float x,  ///< float value.
                        const float *p) ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_11 (x, p) / (1.f + x * jbm_f32_polynomial_7 (x, p + 12));
}

/**
 * Function to calculate a 19th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_19_12 (const float x,  ///< float value.
                        const float *p) ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_12 (x, p) / (1.f + x * jbm_f32_polynomial_6 (x, p + 13));
}

/**
 * Function to calculate a 19th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_19_13 (const float x,  ///< float value.
                        const float *p) ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_13 (x, p) / (1.f + x * jbm_f32_polynomial_5 (x, p + 14));
}

/**
 * Function to calculate a 19th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_19_14 (const float x,  ///< float value.
                        const float *p) ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_14 (x, p) / (1.f + x * jbm_f32_polynomial_4 (x, p + 15));
}

/**
 * Function to calculate a 19th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_19_15 (const float x,  ///< float value.
                        const float *p) ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_15 (x, p) / (1.f + x * jbm_f32_polynomial_3 (x, p + 16));
}

/**
 * Function to calculate a 19th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_19_16 (const float x,  ///< float value.
                        const float *p) ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_16 (x, p) / (1.f + x * jbm_f32_polynomial_2 (x, p + 17));
}

/**
 * Function to calculate a 19th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_19_17 (const float x,  ///< float value.
                        const float *p) ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_17 (x, p) / (1.f + x * jbm_f32_polynomial_1 (x, p + 18));
}

/**
 * Function to calculate a 19th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_19_18 (const float x,  ///< float value.
                        const float *p) ///< array of coefficients (float).
{
  return jbm_f32_polynomial_18 (x, p) / (1.f + x * p[19]);
}

/**
 * Function to calculate a 20th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_20_0 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return p[0] / (1.f + x * jbm_f32_polynomial_19 (x, p + 1));
}

/**
 * Function to calculate a 20th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_20_1 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_1 (x, p) / (1.f + x * jbm_f32_polynomial_18 (x, p + 2));
}

/**
 * Function to calculate a 20th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_20_2 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_2 (x, p) / (1.f + x * jbm_f32_polynomial_17 (x, p + 3));
}

/**
 * Function to calculate a 20th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_20_3 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_3 (x, p) / (1.f + x * jbm_f32_polynomial_16 (x, p + 4));
}

/**
 * Function to calculate a 20th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_20_4 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_4 (x, p) / (1.f + x * jbm_f32_polynomial_15 (x, p + 5));
}

/**
 * Function to calculate a 20th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_20_5 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_5 (x, p) / (1.f + x * jbm_f32_polynomial_14 (x, p + 6));
}

/**
 * Function to calculate a 20th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_20_6 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_6 (x, p) / (1.f + x * jbm_f32_polynomial_13 (x, p + 7));
}

/**
 * Function to calculate a 20th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_20_7 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_7 (x, p) / (1.f + x * jbm_f32_polynomial_12 (x, p + 8));
}

/**
 * Function to calculate a 20th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_20_8 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_8 (x, p) / (1.f + x * jbm_f32_polynomial_11 (x, p + 9));
}

/**
 * Function to calculate a 20th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_20_9 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_9 (x, p) / (1.f + x * jbm_f32_polynomial_10 (x, p + 10));
}

/**
 * Function to calculate a 20th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_20_10 (const float x,  ///< float value.
                        const float *p) ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_10 (x, p) / (1.f + x * jbm_f32_polynomial_9 (x, p + 11));
}

/**
 * Function to calculate a 20th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_20_11 (const float x,  ///< float value.
                        const float *p) ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_11 (x, p) / (1.f + x * jbm_f32_polynomial_8 (x, p + 12));
}

/**
 * Function to calculate a 20th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_20_12 (const float x,  ///< float value.
                        const float *p) ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_12 (x, p) / (1.f + x * jbm_f32_polynomial_7 (x, p + 13));
}

/**
 * Function to calculate a 20th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_20_13 (const float x,  ///< float value.
                        const float *p) ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_13 (x, p) / (1.f + x * jbm_f32_polynomial_6 (x, p + 14));
}

/**
 * Function to calculate a 20th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_20_14 (const float x,  ///< float value.
                        const float *p) ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_14 (x, p) / (1.f + x * jbm_f32_polynomial_5 (x, p + 15));
}

/**
 * Function to calculate a 20th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_20_15 (const float x,  ///< float value.
                        const float *p) ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_15 (x, p) / (1.f + x * jbm_f32_polynomial_4 (x, p + 16));
}

/**
 * Function to calculate a 20th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_20_16 (const float x,  ///< float value.
                        const float *p) ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_16 (x, p) / (1.f + x * jbm_f32_polynomial_3 (x, p + 17));
}

/**
 * Function to calculate a 20th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_20_17 (const float x,  ///< float value.
                        const float *p) ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_17 (x, p) / (1.f + x * jbm_f32_polynomial_2 (x, p + 18));
}

/**
 * Function to calculate a 20th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_20_18 (const float x,  ///< float value.
                        const float *p) ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_18 (x, p) / (1.f + x * jbm_f32_polynomial_1 (x, p + 19));
}

/**
 * Function to calculate a 20th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_20_19 (const float x,  ///< float value.
                        const float *p) ///< array of coefficients (float).
{
  return jbm_f32_polynomial_19 (x, p) / (1.f + x * p[20]);
}

/**
 * Function to calculate a 21th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_21_0 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return p[0] / (1.f + x * jbm_f32_polynomial_20 (x, p + 1));
}

/**
 * Function to calculate a 21th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_21_1 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_1 (x, p) / (1.f + x * jbm_f32_polynomial_19 (x, p + 2));
}

/**
 * Function to calculate a 21th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_21_2 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_2 (x, p) / (1.f + x * jbm_f32_polynomial_18 (x, p + 3));
}

/**
 * Function to calculate a 21th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_21_3 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_3 (x, p) / (1.f + x * jbm_f32_polynomial_17 (x, p + 4));
}

/**
 * Function to calculate a 21th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_21_4 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_4 (x, p) / (1.f + x * jbm_f32_polynomial_16 (x, p + 5));
}

/**
 * Function to calculate a 21th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_21_5 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_5 (x, p) / (1.f + x * jbm_f32_polynomial_15 (x, p + 6));
}

/**
 * Function to calculate a 21th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_21_6 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_6 (x, p) / (1.f + x * jbm_f32_polynomial_14 (x, p + 7));
}

/**
 * Function to calculate a 21th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_21_7 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_7 (x, p) / (1.f + x * jbm_f32_polynomial_13 (x, p + 8));
}

/**
 * Function to calculate a 21th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_21_8 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_8 (x, p) / (1.f + x * jbm_f32_polynomial_12 (x, p + 9));
}

/**
 * Function to calculate a 21th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_21_9 (const float x,   ///< float value.
                       const float *p)  ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_9 (x, p) / (1.f + x * jbm_f32_polynomial_11 (x, p + 10));
}

/**
 * Function to calculate a 21th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_21_10 (const float x,  ///< float value.
                        const float *p) ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_10 (x,
                           p) / (1.f + x * jbm_f32_polynomial_10 (x, p + 11));
}

/**
 * Function to calculate a 21th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_21_11 (const float x,  ///< float value.
                        const float *p) ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_11 (x, p) / (1.f + x * jbm_f32_polynomial_9 (x, p + 12));
}

/**
 * Function to calculate a 21th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_21_12 (const float x,  ///< float value.
                        const float *p) ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_12 (x, p) / (1.f + x * jbm_f32_polynomial_8 (x, p + 13));
}

/**
 * Function to calculate a 21th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_21_13 (const float x,  ///< float value.
                        const float *p) ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_13 (x, p) / (1.f + x * jbm_f32_polynomial_7 (x, p + 14));
}

/**
 * Function to calculate a 21th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_21_14 (const float x,  ///< float value.
                        const float *p) ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_14 (x, p) / (1.f + x * jbm_f32_polynomial_6 (x, p + 15));
}

/**
 * Function to calculate a 21th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_21_15 (const float x,  ///< float value.
                        const float *p) ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_15 (x, p) / (1.f + x * jbm_f32_polynomial_5 (x, p + 16));
}

/**
 * Function to calculate a 21th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_21_16 (const float x,  ///< float value.
                        const float *p) ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_16 (x, p) / (1.f + x * jbm_f32_polynomial_4 (x, p + 17));
}

/**
 * Function to calculate a 21th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_21_17 (const float x,  ///< float value.
                        const float *p) ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_17 (x, p) / (1.f + x * jbm_f32_polynomial_3 (x, p + 18));
}

/**
 * Function to calculate a 21th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_21_18 (const float x,  ///< float value.
                        const float *p) ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_18 (x, p) / (1.f + x * jbm_f32_polynomial_2 (x, p + 19));
}

/**
 * Function to calculate a 21th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_21_19 (const float x,  ///< float value.
                        const float *p) ///< array of coefficients (float).
{
  return
    jbm_f32_polynomial_19 (x, p) / (1.f + x * jbm_f32_polynomial_1 (x, p + 20));
}

/**
 * Function to calculate a 21th order rational (float).
 *
 * \return rational value (float).
 */
static inline float
jbm_f32_rational_21_20 (const float x,  ///< float value.
                        const float *p) ///< array of coefficients (float).
{
  return jbm_f32_polynomial_20 (x, p) / (1.f + x * p[21]);
}

/**
 * Function to calculate the well-conditioned function cbrt(x) for x
 * \f$\in\left[\frac12\;,1\right]\f$ (float).
 *
 * \return function value (float).
 */
static inline float
jbm_f32_cbrtwc (const float x)
                ///< float number \f$\in\left[\frac12,\;1\right]\f$.
{
  return jbm_f32_rational_5_3 (x, K_CBRTWC_F32);
}

/**
 * Function to calculate the function cbrt(x) using the jbm_f32_cbrtwc and
 * jbm_f32_ldexp functions (float).
 *
 * \return function value (float).
 */
static inline float
jbm_f32_cbrt (const float x)    ///< float number.
{
  float m;
  int e, e3, r;
  if (__builtin_expect (x == 0.f || !isfinite (x), 0))
    return x;
  m = jbm_f32_frexp (jbm_f32_abs (x), &e);
  e3 = e / 3;
  r = e - 3 * e3;
  e = r >> 31;
  r += e & 3;
  e3 -= e & 1;
  m = jbm_f32_ldexp (jbm_f32_cbrtwc (m), e3);
  if (r & 1)
    m *= JBM_F32_CBRT2;
  if (r & 2)
    m *= JBM_F32_CBRT4;
  return jbm_f32_copysign (m, x);
}

/**
 * Function to calculate the well-conditioned function exp2(x) for x
 * \f$\in\left[\frac12\;,1\right]\f$ (float).
 *
 * \return function value (float).
 */
static inline float
jbm_f32_exp2wc (const float x)
                ///< float number \f$\in\left[\frac12,\;1\right]\f$.
{
  return jbm_f32_polynomial_5 (x, K_EXP2WC_F32);
}

/**
 * Function to calculate the function exp2(x) using the jbm_f32_expwc and
 * jbm_f32_ldexp functions (float).
 *
 * \return function value (float).
 */
static inline float
jbm_f32_exp2 (const float x)    ///< float number.
{
  if (__builtin_expect (!(x >= -150.f && x < (float) FLT_MAX_EXP), 0))
    {
      if (x >= (float) FLT_MAX_EXP)
        return INFINITY;
      if (x < -150.f)
        return 0.f;
      return x;
    }
  const float y = __builtin_floorf (x);
  return jbm_f32_ldexp (jbm_f32_exp2wc (x - y), (int) y);
}

/**
 * Function to calculate the function exp(x) using the jbm_f32_exp2 function
 * (float).
 *
 * \return function value (float).
 */
static inline float
jbm_f32_exp (const float x)     ///< float number.
{
  return jbm_f32_exp2 (x * M_LOG2Ef);
}

/**
 * Function to calculate the function exp10(x) using the jbm_f32_exp2 function
 * (float).
 *
 * \return function value (float).
 */
static inline float
jbm_f32_exp10 (const float x)   ///< float number.
{
  return jbm_f32_exp2 (x * JBM_LOG2_10f);
}

/**
 * Function to calculate the well-conditioned function expm1(x) for x in
 * [-log(2)/2,log(2)/2].
 *
 * \return function value (float).
 */
static inline float
jbm_f32_expm1wc (const float x)
                 ///< float number \f$\in\left[-\log(2)/2,\log(2)/2\right]\f$.
{
  const float a1 = K_EXPM1WC_F32[0];
  const float b1 = K_EXPM1WC_F32[1];
  const float b2 = K_EXPM1WC_F32[2];
  const float b4 = K_EXPM1WC_F32[3];
  return x * a1 / (1.f + x * (b1 + x * (b2 + x * x * b4)));
}

/**
 * Function to calculate the function expm1(x) using the jbm_f32_expm1wc and
 * jbm_f32_exp functions.
 *
 * \return function value (float).
 */
static inline float
jbm_f32_expm1 (const float x)   ///< float number.
{
  if (jbm_f32_abs (x) < M_LN2f / 2.f)
    return jbm_f32_expm1wc (x);
  return jbm_f32_exp (x) - 1.f;
}

/**
 * Function to calculate the well-conditioned function log2(1+x) for x in
 * \f$[\sqrt{0.5}-1,\sqrt{2}-1]\f$ (float).
 *
 * \return function value (float).
 */
static inline float
jbm_f32_log2wc (const float x)  ///< float number.
{
  return x * jbm_f32_rational_5_2 (x, K_LOG2WC_F32);
}

/**
 * Function to calculate the function log2(x) using jbm_log2wc0_f32,
 * jbm_f32_log2wc and jbm_f32_frexp (float).
 *
 * \return function value (float).
 */
static inline float
jbm_f32_log2 (const float x)    ///< float number.
{
  float y;
  int e, m;
  if (__builtin_expect (x < 0.f, 0))
    return NAN;
  if (__builtin_expect (x == 0.f, 0))
    return -INFINITY;
  if (__builtin_expect (!isfinite (x), 0))
    return x;
  y = jbm_f32_frexp (x, &e);
  m = y < M_SQRT1_2f;
  y += (float) m *y;
  e -= m;
  return jbm_f32_log2wc (y - 1.f) + (float) e;
}

/**
 * Function to calculate the function log(x) using jbm_f32_log2 (float).
 *
 * \return function value (float).
 */
static inline float
jbm_f32_log (const float x)     ///< float number.
{
  return jbm_f32_log2 (x) * M_LN2f;
}

/**
 * Function to calculate the function log10(x) using jbm_f32_log2 (float).
 *
 * \return function value (float).
 */
static inline float
jbm_f32_log10 (const float x)   ///< float number.
{
  return jbm_f32_log2 (x) * JBM_LOG10_2f;
}

/**
 * Function to calculate the function log2(1+x) using jbm_f32_log2wc,
 * jbm_f32_log2 and jbm_f32_frexp (float).
 *
 * \return function value (float).
 */
static inline float
jbm_f32_log2p1 (const float x)  ///< float number.
{
  if (__builtin_expect (x >= (M_SQRT1_2f - 1.f) && x <= (M_SQRT2f - 1.f), 1))
    return jbm_f32_log2wc (x);
  if (__builtin_expect (x < -1.f, 0))
    return NAN;
  if (__builtin_expect (x == -1.f, 0))
    return -INFINITY;
  if (__builtin_expect (!isfinite (x), 0))
    return x;
  const float u = (x > 0x1p24f) ? x : 1.f + x;
  int e, m;
  float y = jbm_f32_frexp (u, &e);
  m = y < M_SQRT1_2f;
  y += (float) m *y;
  e -= m;
  return jbm_f32_log2wc (y - 1.f) + (float) e;
}

/**
 * Function to calculate the function log(1+x) from jbm_f32_log2p1 (float).
 *
 * \return function value (float).
 */
static inline float
jbm_f32_log1p (const float x)   ///< float number.
{
  return jbm_f32_log2p1 (x) * M_LN2f;
}

/**
 * Function to calculate the function log10(1+x) from jbm_f32_log2p1 (float).
 *
 * \return function value (float).
 */
static inline float
jbm_f32_log10p1 (const float x) ///< float number.
{
  return jbm_f32_log2p1 (x) * JBM_LOG10_2f;
}

/**
 * Function to calculate the function x^e with e an integer number.
 *
 * \return function value (float).
 */
static inline float
jbm_f32_pown (const float x,    ///< float number.
              const int e)      ///< exponent (int).
{
  float f, xn;
  unsigned int i;
  f = 1.f;
  if (e < 0)
    {
      xn = 1.f / x;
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
        f *= xn;
      i >>= 1;
      if (!i)
        break;
      xn *= xn;
    }
  return f;
}

/**
 * Function to calculate the function pow using the jbm_f32_exp2 and
 * jbm_f32_log2 functions.
 *
 * \return function value (float).
 */
static inline float
jbm_f32_pow (const float x,     ///< float number.
             const float e)     ///< exponent (float).
{
  return jbm_f32_exp2 (e * jbm_f32_log2 (x));
}

/**
 * Function to calculate the well-conditioned function sin(x) for x in
 * [-pi/4,pi/4].
 *
 * \return function value (float).
 */
static inline float
jbm_f32_sinwc (const float x)
               ///< float number \f$\in\left[-\pi/4,\pi/4\right]\f$.
{
  return x * jbm_f32_polynomial_3 (x * x, K_SINWC_F32);
}

/**
 * Function to calculate the well-conditioned function cos(x) for x in
 * [-pi/4,pi/4].
 *
 * \return function value (float).
 */
static inline float
jbm_f32_coswc (const float x)
               ///< float number \f$\in\left[-\pi/4,\pi/4\right]\f$.
{
  return jbm_f32_polynomial_3 (x * x, K_COSWC_F32);
}

/**
 * Function to calculate the well-conditioned function tan(x) for x in
 * [-pi/4,pi/4].
 *
 * \return function value (float).
 */
static inline float
jbm_f32_tanwc (const float x)
               ///< float number \f$\in\left[-\pi/4,\pi/4\right]\f$.
{
  return x * jbm_f32_rational_3_1 (x * x, K_TANWC_F32);
}

/**
 * Function to calculate the well-conditioned functions sin(x) and cos(x) for
 * x in [-pi/4,pi/4] from jbm_f32_sinwc approximation (float).
 */
static inline void
jbm_f32_sincoswc (const float x,
                  ///< float number \f$\in\left[-\pi/4,\pi/4\right]\f$.
                  float *s,     ///< pointer to the sin function value (float).
                  float *c)     ///< pointer to the cos function value (float).
{
  float x2 = x * x;
  *s = x * jbm_f32_polynomial_3 (x2, K_SINWC_F32);
  *c = jbm_f32_polynomial_3 (x2, K_COSWC_F32);
}

/**
 * Function to calculate reduction to \f$2\,\pi\f$ in trigonometric functions
 * (float).
 *
 * \return reduced value (float).
 */
static inline float
jbm_f32_trig (const float x,    ///< float number.
              int32_t *q)       ///< quadrant.
{
  const float r = nearbyintf (x * M_2_PIf);
  if (__builtin_expect (jbm_f32_abs (r) > 0x1p22f, 0))
    {
      *q = 0;
      return 0.f;
    }
  *q = (int32_t) r;
  return __builtin_fmaf (-r, JBM_F32_PI_2_LO,
                         __builtin_fmaf (-r, JBM_F32_PI_2_HI, x));
}

/**
 * Function to calculate the function sin(x) from jbm_f32_sinwc and
 * jbm_f32_coswc approximations (float).
 *
 * \return function value (float).
 */
static inline float
jbm_f32_sin (const float x)     ///< float number.
{
  float y;
  int32_t q;
  if (__builtin_expect (!isfinite (x), 0))
    return x - x;
  y = jbm_f32_trig (x, &q);
  y = (q & 1) ? jbm_f32_coswc (y) : jbm_f32_sinwc (y);
  return (q & 2) ? -y : y;
}

/**
 * Function to calculate the function cos(x) from jbm_f32_sinwc and
 * jbm_f32_coswc approximations (float).
 *
 * \return function value (float).
 */
static inline float
jbm_f32_cos (const float x)     ///< float number.
{
  float y;
  int32_t q;
  if (__builtin_expect (!isfinite (x), 0))
    return x - x;
  y = jbm_f32_trig (x, &q);
  q &= 3;
  y = (q & 1) ? jbm_f32_sinwc (y) : jbm_f32_coswc (y);
  return ((q + 1) & 2) ? -y : y;
}

/**
 * Function to calculate the functions sin(x) and cos(x) from jbm_f32_sincoswc
 * approximation (float).
 */
static inline void
jbm_f32_sincos (const float x,
                ///< float number \f$\in\left[-\pi/4,\pi/4\right]\f$.
                float *s,       ///< pointer to the sin function value (float).
                float *c)       ///< pointer to the cos function value (float).
{
  float y, sr, cr;
  int32_t q;
  if (__builtin_expect (!isfinite (x), 0))
    {
      *s = *c = x - x;
      return;
    }
  y = jbm_f32_trig (x, &q);
  jbm_f32_sincoswc (y, &sr, &cr);
  switch (q & 3)
    {
    case 0:
      *s = sr;
      *c = cr;
      break;
    case 1:
      *s = cr;
      *c = -sr;
      break;
    case 2:
      *s = -sr;
      *c = -cr;
      break;
    default:
      *s = -cr;
      *c = sr;
    }
}

/**
 * Function to calculate the function tan(x) from jbm_f32_sincos function
 * (float).
 *
 * \return function value (float).
 */
static inline float
jbm_f32_tan (const float x)     ///< float number.
{
  float y;
  int32_t q;
  if (__builtin_expect (!isfinite (x), 0))
    return x - x;
  y = jbm_f32_tanwc (jbm_f32_trig (x, &q));
  return (q & 1) ? -1.f / y : y;
}

/**
 * Function to calculate the well-conditioned function atan(x) for x in
 * [-1,1].
 *
 * \return function value (float).
 */
static inline float
jbm_f32_atanwc (const float x)
                ///< float number \f$\in\left[-1,1\right]\f$.
{
  return x * jbm_f32_rational_4_2 (x * x, K_ATANWC_F32);
}

/**
 * Function to calculate the function atan(x) using the jbm_f32_atanwc functions
 * (float).
 *
 * \return function value (in [-pi/2,pi/2]) (float).
 */
static inline float
jbm_f32_atan (const float x)    ///< float number.
{
  float f, ax;
  ax = jbm_f32_abs (x);
  if (ax > 1.f)
    f = M_PI_2f - jbm_f32_atanwc (1.f / ax);
  else
    f = jbm_f32_atanwc (ax);
  return jbm_f32_copysign (f, x);
}

/**
 * Function to calculate the function atan2(y,x) using the jbm_f32_atan
 * function (float).
 *
 * \return function value (in [-pi,pi]) (float).
 */
static inline float
jbm_f32_atan2 (const float y,   ///< float y component.
               const float x)   ///< float x component.
{
  float f;
  f = jbm_f32_atan (y / x);
  if (signbit (x))
    f += jbm_f32_copysign (M_PIf, y);
  return f;
}

/**
 * Function to calculate the function asin(x) using the jbm_f32_atan function
 * (float).
 *
 * \return function value (in [-pi/2,pi/2]) (float).
 */
static inline float
jbm_f32_asin (const float x)    ///< float number.
{
  return jbm_f32_atan (x / sqrtf (1.f - x * x));
}

/**
 * Function to calculate the function acos(x) using the jbm_f32_atan function
 * (float).
 *
 * \return function value (in [0,pi]) (float).
 */
static inline float
jbm_f32_acos (const float x)    ///< float number.
{
  return jbm_f32_dbl (jbm_f32_atan (sqrtf ((1.f - x) / (1.f + x))));
}

/**
 * Function to calculate the function sinh(x).
 *
 * \return function value (float).
 */
static inline float
jbm_f32_sinh (const float x)    ///< float number.
{
  const float ax = jbm_f32_abs (x);
  float r;
  if (ax < M_LN2f / 2.f)
    {
      r = jbm_f32_expm1wc (ax);
      r = 0.5f * (r + r / (1.f + r));
    }
  else
    {
      r = jbm_f32_exp (ax - M_LN2f);
      r = r - 0.25f / r;
    }
  return jbm_f32_copysign (r, x);
}

/**
 * Function to calculate the function cosh(x).
 *
 * \return function value (float).
 */
static inline float
jbm_f32_cosh (const float x)    ///< float number.
{
  const float r = jbm_f32_exp (jbm_f32_abs (x) - M_LN2f);
  return r + 0.25f / r;
}

/**
 * Function to calculate the function tanh(x).
 *
 * \return function value (float).
 */
static inline float
jbm_f32_tanh (const float x)    ///< float number.
{
  const float x2 = jbm_f32_dbl (x);
  const float f = jbm_f32_expm1 (x2);
  if (x2 > JBM_FLT_MAX_E_EXP)
    return 1.f;
  if (x2 < -JBM_FLT_MAX_E_EXP)
    return -1.f;
  return f / (f + 2.f);
}

/**
 * Function to calculate the function asinh(x).
 *
 * \return function value (float).
 */
static inline float
jbm_f32_asinh (const float x)   ///< float number.
{
  const float ax = jbm_f32_abs (x);
  float y;
  if (__builtin_expect (ax > 0x1p64f, 0))
    y = jbm_f32_log (ax) + M_LN2f;
  else
    {
      const float ax2 = ax * ax;
      y = jbm_f32_log1p (ax + ax2 / (sqrtf (ax2 + 1.f) + 1.f));
    }
  return jbm_f32_copysign (y, x);
}

/**
 * Function to calculate the function acosh(x).
 *
 * \return function value (float).
 */
static inline float
jbm_f32_acosh (const float x)   ///< float number.
{
  if (__builtin_expect (x < 1.f, 0))
    return NAN;
  if (__builtin_expect (x > 0x1p64f, 0))
    return jbm_f32_log (x) + M_LN2f;
  const float x1 = x - 1.f;
  return jbm_f32_log1p (x1 + sqrtf (__builtin_fmaf (x1, x, x1)));
}

/**
 * Function to calculate the function atanh(x).
 *
 * \return function value (float).
 */
static inline float
jbm_f32_atanh (const float x)   ///< float number.
{
  const float ax = jbm_f32_abs (x);
  if (__builtin_expect (ax > 1.f, 0))
    return NAN;
  return jbm_f32_copysign (0.5f * jbm_f32_log1p ((2.f * ax) / (1.f - ax)), x);
}

/**
 * Function to calculate the well-conditioned function erf(x) for x in
 * [-1,1].
 *
 * \return function value (float).
 */
static inline float
jbm_f32_erfwc (const float x)
               ///< float number \f$\in\left[-1,1\right]\f$.
{
  return x * jbm_f32_polynomial_5 (x * x, K_ERFWC_F32);
}

/**
 * Function to calculate the well-conditioned function erfc(x) for
 * \f$x\in[1,\infty]\f$.
 *
 * \return function value (float).
 */
static inline float
jbm_f32_erfcwc (const float x)
                ///< float number \f$\in\left[1,\infty\right]\f$.
{
  if (x > K_ERFC_MAX_F32)
    return 0.f;
  return jbm_f32_rational_7_4 (1.f / x, K_ERFCWC_F32) * x / jbm_f32_exp (x * x);
}

/**
 * Function to calculate the function erf(x) using jbm_f32_erfwc and
 * jbm_f32_erfcwc
 *
 * \return function value (float).
 */
static inline float
jbm_f32_erf (const float x)     ///< float number.
{
  float ax;
  ax = jbm_f32_abs (x);
  if (ax > 1.f)
    return jbm_f32_copysign (1.f - jbm_f32_erfcwc (ax), x);
  return jbm_f32_erfwc (x);
}

/**
 * Function to calculate the function erfc(x) using jbm_f32_erfwc and
 * jbm_f32_erfcwc.
 *
 * \return function value (float).
 */
static inline float
jbm_f32_erfc (const float x)    ///< float number.
{
  if (x > 1.f)
    return jbm_f32_erfcwc (x);
  if (x < -1.f)
    return 2.f - jbm_f32_erfcwc (-x);
  return 1.f - jbm_f32_erfwc (x);
}

/**
 * Function to check small float numbers.
 *
 * \return 1 on small number, 0 otherwise.
 */
static inline int
jbm_f32_small (const float x)   ///< float number.
{
  if (jbm_f32_abs (x) < FLT_EPSILON)
    return 1;
  return 0;
}

/**
 * Function to calculate the number with the lower module in the [a, b]
 * interval (float arguments).
 * \f$\mathrm{modmin}(a, b)=\left\{\begin{array}{lc}
 * 0, & a\cdot b\le 0;\\
 * a, & a,b\ne 0,\;|a|<|b|;\\
 * b, & a,b\ne 0,\;|a|\ge|b|;
 * \end{array}\right.\f$.
 *
 * \return modmin float number.
 */
static inline float
jbm_f32_modmin (const float a, ///< 1st float number.
                 const float b) ///< 2nd float number.
{
  if (a * b <= 0.f)
    return 0.f;
  return (jbm_f32_abs (a) < jbm_f32_abs (b)) ? a : b;
}

/**
 * Function to interchange 2 float numbers.
 */
static inline void
jbm_f32_fchange (float *restrict a,     ///< 1st float number pointer.
                 float *restrict b)     ///< 2nd float number pointer.
{
  float c;
  JB_CHANGE (*a, *b, c);
}

/**
 * Function to perform an extrapolation between 2 2D points (float).
 *
 * \return y-coordinate of the extrapolated point.
 */
static inline float
jbm_f32_extrapolate (const float x,
                     ///< x-coordinate of the extrapolated point.
                     const float x1,    ///< x-coordinate of the 1st point.
                     const float x2,    ///< x-coordinate of the 2nd point.
                     const float y1,    ///< y-coordinate of the 1st point.
                     const float y2)    ///< y-coordinate of the 2nd point.
{
  return JBM_EXTRAPOLATE (x, x1, x2, y1, y2);
}

/**
 * Function to perform an interpolation (the result is bounded) between 2 2D
 * points (float).
 *
 * \return y-coordinate of the interpolated point.
 */
static inline float
jbm_f32_interpolate (const float x,
                     ///< x-coordinate of the interpolated point.
                     const float x1,    ///< x-coordinate of the 1st point.
                     const float x2,    ///< x-coordinate of the 2nd point.
                     const float y1,    ///< y-coordinate of the 1st point.
                     const float y2)    ///< y-coordinate of the 2nd point.
{
  if (x <= x1)
    return y1;
  if (x >= x2)
    return y2;
  return jbm_f32_extrapolate (x, x1, x2, y1, y2);
}

/**
 * Function to calculate the length of a 2D segment (float).
 *
 * \return segment length.
 */
static inline float
jbm_f32_v2_length (const float x1,
                   ///< x-coordinate of the 1st point defining the segment.
                   const float y1,
                   ///< y-coordinate of the 1st point defining the segment.
                   const float x2,
                   ///< x-coordinate of the 2nd point defining the segment.
                   const float y2)
                   ///< y-coordinate of the 2nd point defining the segment.
{
  return jbm_f32_hypot (x2 - x1, y2 - y1);
}

/**
 * Function to calculate the length of a 3D segment (float).
 *
 * \return segment length.
 */
static inline float
jbm_f32_v3_length (const float x1,
                   ///< x-coordinate of the 1st point defining the segment.
                   const float y1,
                   ///< y-coordinate of the 1st point defining the segment.
                   const float z1,
                   ///< z-coordinate of the 1st point defining the segment.
                   const float x2,
                   ///< x-coordinate of the 2nd point defining the segment.
                   const float y2,
                   ///< y-coordinate of the 2nd point defining the segment.
                   const float z2)
                   ///< z-coordinate of the 2nd point defining the segment.
{
  return jbm_f32_hypot (jbm_f32_hypot (x2 - x1, y2 - y1), z2 - z1);
}

/**
 * Function to calculate the solution of a reduced quadratic equation in
 * an interval \f$\left[x_1,x_2\right]\f$ in the form \f$x^2+a\,x+b=0\f$
 * (float).
 *
 * \return solution value.
 */
static inline float
jbm_f32_solve_quadratic_reduced (float a,
                                 ///< 1st order coefficient of the equation.
                                 float b,
                                 ///< 0th order coefficient of the equation.
                                 const float x1,
                                 ///< left limit of the solution interval.
                                 const float x2)
                                 ///< right limit of the solution interval.
{
  float k;
  a *= -0.5f;
  b = sqrtf (a * a - b);
  k = a + b;
  if (k < x1 || k > x2)
    k = a - b;
  return k;
}

/**
 * Function to calculate the solution of a quadratic equation in an interval
 * \f$\left[x_1,x_2\right]\f$ in the form \f$a\,x^2+b\,x+c=0\f$
 * (float).
 *
 * \return solution value.
 */
static inline float
jbm_f32_solve_quadratic (const float a,
                         ///< 2nd order coefficient of the equation.
                         const float b,
                         ///< 1st order coefficient of the equation.
                         const float c,
                         ///< 0th order coefficient of the equation.
                         const float x1,
                         ///< left limit of the solution interval.
                         const float x2)
                         ///< right limit of the solution interval.
{
  if (jbm_f32_small (a))
    return -c / b;
  return jbm_f32_solve_quadratic_reduced (b / a, c / a, x1, x2);
}

/**
 * Function to calculate the solution of a reduced cubic equation in an interval
 * \f$\left[x_1,x_2\right]\f$ in the form \f$x^3+a\,x^2+b\,x+c=0\f$
 * (float).
 *
 * \return solution value.
 */
static inline float
jbm_f32_solve_cubic_reduced (float a,
                             ///< 2nd order coefficient of the equation.
                             const float b,
                             ///< 1st order coefficient of the equation.
                             const float c,
                             ///< 0th order coefficient of the equation.
                             const float x1,
                             ///< left limit of the solution interval.
                             const float x2)
                             ///< right limit of the solution interval.
{
  float k0, k1, k2;
  a /= 3.f;
  k0 = a * a;
  k1 = b / 3.f - k0;
  k0 = (b * a - c) / 2.f - a * k0;
  k2 = k1 * k1 * k1 + k0 * k0;
  if (k2 < 0.f)
    {
      k1 = sqrtf (-k1);
      k2 = fmaxf (-1.f, fminf (1.f, k0 / (k1 * k1 * k1)));
      k0 = jbm_f32_acos (k2) / 3.f;
      k1 *= 2.f;
      k2 = k1 * jbm_f32_cos (k0) - a;
      if (k2 < x1 || k2 > x2)
        {
          k2 = k1 * jbm_f32_cos (k0 + 2.f * M_PIf / 3.f) - a;
          if (k2 < x1 || k2 > x2)
            k2 = k1 * jbm_f32_cos (k0 - 2.f * M_PIf / 3.f) - a;
        }
    }
  else
    {
      k2 = sqrtf (k2);
      if (k0 >= 0.f)
        k0 = jbm_f32_cbrt (k0 + k2);
      else
        k0 = -jbm_f32_cbrt (k2 - k0);
      k2 = (k0 != 0.f) ? (k0 - k1 / k0 - a) : (-a);
    }
  return k2;
}

/**
 * Function to calculate the solution of a cubic equation in an interval
 * \f$\left[x_1,x_2\right]\f$ in the form \f$a\,x^3+b\,x^2+c\,x+d=0\f$
 * (float).
 *
 * \return solution value.
 */
static inline float
jbm_f32_solve_cubic (const float a,
                     ///< 3rd order coefficient of the equation.
                     const float b,
                     ///< 2nd order coefficient of the equation.
                     const float c,
                     ///< 1st order coefficient of the equation.
                     const float d,
                     ///< 0th order coefficient of the equation.
                     const float x1,
                     ///< left limit of the solution interval.
                     const float x2)
                     ///< right limit of the solution interval.
{
  if (jbm_f32_small (a))
    return jbm_f32_solve_quadratic (b, c, d, x1, x2);
  return jbm_f32_solve_cubic_reduced (b / a, c / a, d / a, x1, x2);
}

/**
 * Function to calculate the total (1st order upwind) flux limiter:
 * \f$\psi\left(d_1,\,d_2\right)=0\f$ (float).
 *
 * \return flux limiter function value.
 */
static inline float
jbm_f32_flux_limiter_total (const float d1 __attribute__((unused)),
                            ///< 1st flux limiter function parameter.
                            const float d2 __attribute__((unused)))
                            ///< 2nd flux limiter function parameter.
{
  return 0.f;
}

/**
 * Function to calculate the null (2nd order upwind) flux limiter:
 * \f$\psi\left(d_1,\,d_2\right)=1\f$ (float).
 *
 * \return flux limiter function value.
 */
static inline float
jbm_f32_flux_limiter_null (const float d1 __attribute__((unused)),
                           ///< 1st flux limiter function parameter.
                           const float d2 __attribute__((unused)))
                           ///< 2nd flux limiter function parameter.
{
  return 1.f;
}

/**
 * Function to calculate the centred (2nd order centred) flux limiter:
 * \f$\psi\left(d_1,\,d_2\right)=\frac{d_1}{d_2}\f$ (float).
 *
 * \return flux limiter function value.
 */
static inline float
jbm_f32_flux_limiter_centred (const float d1,
                              ///< 1st flux limiter function parameter.
                              const float d2)
                              ///< 2nd flux limiter function parameter.
{
  if (jbm_f32_small (d2))
    return 0.f;
  return d1 / d2;
}

/**
 * Function to calculate the superbee flux limiter:
 * \f$\psi\left(d_1,\,d_2\right)=\max\left[0,\,
 * \min\left(1,\,\frac{2\,d_1}{d_2}\right),\,
 * \min\left(2,\,\frac{d_1}{d_2}\right)\right]\f$ (float).
 *
 * \return flux limiter function value.
 */
static inline float
jbm_f32_flux_limiter_superbee (const float d1,
                               ///< 1st flux limiter function parameter.
                               const float d2)
                               ///< 2nd flux limiter function parameter.
{
  float r;
  if (d1 * d2 <= FLT_EPSILON)
    return 0.f;
  r = d1 / d2;
  return fmaxf (fminf (r + r, 1.f), fminf (r, 2.f));
}

/**
 * Function to calculate the minmod flux limiter:
 * \f$\psi\left(d_1,\,d_2\right)=\max\left[0,\,
 * \min\left(1,\,\frac{d_1}{d_2}\right)\right]\f$ (float).
 *
 * \return flux limiter function value.
 */
static inline float
jbm_f32_flux_limiter_minmod (const float d1,
                             ///< 1st flux limiter function parameter.
                             const float d2)
                             ///< 2nd flux limiter function parameter.
{
  if (d1 * d2 <= FLT_EPSILON)
    return 0.f;
  return fminf (d1 / d2, 1.f);
}

/**
 * Function to calculate the van Leer flux limiter:
 * \f$\psi\left(d_1,\,d_2\right)=
 * \frac{\frac{d_1}{d_2}+\left|\frac{d_1}{d_2}\right|}
 * {1+\left|\frac{d_1}{d_2}\right|}\f$ (float).
 *
 * \return flux limiter function value.
 */
static inline float
jbm_f32_flux_limiter_VanLeer (const float d1,
                              ///< 1st flux limiter function parameter.
                              const float d2)
                              ///< 2nd flux limiter function parameter.
{
  float r, k;
  if (d1 * d2 <= FLT_EPSILON)
    return 0.f;
  r = d1 / d2;
  k = jbm_f32_abs (r);
  return (r + k) / (1.f + k);
}

/**
 * Function to calculate the van Albada flux limiter:
 * \f$\psi\left(d_1,\,d_2\right)=\frac{\frac{d_1}{d_2}+\frac{d_1^2}{d_2^2}}
 * {1+\frac{d_1^2}{d_2^2}}\f$ (float).
 *
 * \return flux limiter function value.
 */
static inline float
jbm_f32_flux_limiter_VanAlbada (const float d1,
                                ///< 1st flux limiter function parameter.
                                const float d2)
                                ///< 2nd flux limiter function parameter.
{
  float r, k;
  if (d1 * d2 <= FLT_EPSILON)
    return 0.f;
  r = d1 / d2;
  k = r * r;
  return (r + k) / (1.f + k);
}

/**
 * Function to calculate the minsuper flux limiter:
 * \f$\psi\left(d_1,\,d_2\right)=\max\left[0,\,
 * \min\left(2,\,\frac{d_1}{d_2}\right)\right]\f$ (float).
 *
 * \return flux limiter function value.
 */
static inline float
jbm_f32_flux_limiter_minsuper (const float d1,
                               ///< 1st flux limiter function parameter.
                               const float d2)
                               ///< 2nd flux limiter function parameter.
{
  if (d1 * d2 <= FLT_EPSILON)
    return 0.f;
  return fminf (d1 / d2, 2.f);
}

/**
 * Function to calculate the supermin flux limiter:
 * \f$\psi\left(d_1,\,d_2\right)=\max\left[0,\,
 * \min\left(1,\,\frac{2\,d_1}{d_2}\right)\right]\f$ (float).
 *
 * \return flux limiter function value.
 */
static inline float
jbm_f32_flux_limiter_supermin (const float d1,
                               ///< 1st flux limiter function parameter.
                               const float d2)
                               ///< 2nd flux limiter function parameter.
{
  if (d1 * d2 <= FLT_EPSILON)
    return 0.f;
  return fminf (jbm_f32_dbl (d1 / d2), 1.f);
}

/**
 * Function to calculate the monotonized central flux limiter:
 * \f$\psi\left(d_1,\,d_2\right)=\max\left[0,\,
 * \min\left(2,\,\frac{1+\frac{d_1}{d_2}}{2},\,\frac{2\,d_1}{d_2}\right)
 * \right]\f$ (float).
 *
 * \return flux limiter function value.
 */
static inline float
jbm_f32_flux_limiter_monotonized_central (const float d1,
                                          ///< 1st flux limiter function parameter.
                                          const float d2)
                                          ///< 2nd flux limiter function parameter.
{
  float k;
  if (d1 * d2 <= FLT_EPSILON)
    return 0.f;
  k = d1 / d2;
  if (k >= 3.f)
    return 2.f;
  if (k <= 1.f / 3.f)
    return k + k;
  return 0.5f * (k + 1.f);
}

/**
 * Function to calculate the mean flux limiter:
 * \f$\psi\left(d_1,\,d_2\right)=\frac{1+\frac{d_1}{d_2}}{2}\f$ (float).
 *
 * \return flux limiter function value.
 */
static inline float
jbm_f32_flux_limiter_mean (const float d1,
                           ///< 1st flux limiter function parameter.
                           const float d2)
                           ///< 2nd flux limiter function parameter.
{
  if (jbm_f32_small (d2))
    return 0.f;
  return 0.5f * (d1 / d2 + 1.f);
}

/**
 * Function to do a flux limiter function (float).
 *
 * \return flux limiter function value.
 */
static inline float
jbm_f32_flux_limiter (const float d1,
                      ///< 1st flux limiter function parameter.
                      const float d2,
                      ///< 2nd flux limiter function parameter.
                      unsigned int type)
                      ///< type of flux limiter function.
{
  switch (type)
    {
    case JBM_FLUX_LIMITER_TYPE_TOTAL:
      return jbm_f32_flux_limiter_total (d1, d2);
    case JBM_FLUX_LIMITER_TYPE_NULL:
      return jbm_f32_flux_limiter_null (d1, d2);
    case JBM_FLUX_LIMITER_TYPE_CENTRED:
      return jbm_f32_flux_limiter_centred (d1, d2);
    case JBM_FLUX_LIMITER_TYPE_SUPERBEE:
      return jbm_f32_flux_limiter_superbee (d1, d2);
    case JBM_FLUX_LIMITER_TYPE_MINMOD:
      return jbm_f32_flux_limiter_minmod (d1, d2);
    case JBM_FLUX_LIMITER_TYPE_VAN_LEER:
      return jbm_f32_flux_limiter_VanLeer (d1, d2);
    case JBM_FLUX_LIMITER_TYPE_VAN_ALBADA:
      return jbm_f32_flux_limiter_VanAlbada (d1, d2);
    case JBM_FLUX_LIMITER_TYPE_MINSUPER:
      return jbm_f32_flux_limiter_minsuper (d1, d2);
    case JBM_FLUX_LIMITER_TYPE_SUPERMIN:
      return jbm_f32_flux_limiter_supermin (d1, d2);
    case JBM_FLUX_LIMITER_TYPE_MONOTONIZED_CENTRAL:
      return jbm_f32_flux_limiter_monotonized_central (d1, d2);
    }
  return jbm_f32_flux_limiter_mean (d1, d2);
}

/**
 * Function to approximate an integral of a function with the Gauss method
 * defined in an interval (float).
 *
 * \return integral value (float).
 */
static inline float
jbm_f32_integral (float (*f) (float),
                  ///< pointer to the function to integrate.
                  const float x1,       ///< left limit of the interval.
                  const float x2)       ///< right limit of the interval.
{
  float k, x, dx;
#if JBM_INTEGRAL_GAUSS_N > 1
  float k2;
  unsigned int i;
#endif
  dx = 0.5f * (x2 - x1);
  x = 0.5f * (x1 + x2);
  k = JBM_INTEGRAL_GAUSS_A_F32[0] * f (x);
#if JBM_INTEGRAL_GAUSS_N > 1
  for (i = JBM_INTEGRAL_GAUSS_N; --i > 0;)
    {
      k2 = JBM_INTEGRAL_GAUSS_B_F32[i] * dx;
      k += JBM_INTEGRAL_GAUSS_A_F32[i] * (f (x - k2) + f (x + k2));
    }
#endif
  return k * dx;
}

#endif
