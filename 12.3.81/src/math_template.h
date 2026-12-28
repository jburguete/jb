/**
 * \file math_template.h
 * \brief Template header file with generic real mathematical functions.
 * \author Javier Burguete Tolosa.
 * \copyright Copyright 2005-2026, Javier Burguete Tolosa.
 */

/**
 * Function to check small real numbers.
 *
 * \return 1 on small number, 0 otherwise.
 */
static inline int JBM_T_FN (small) (const JBM_T_TYPE x) ///< real number.
{
  if (JBM_T_FABS (x) < JBM_T_EPSILON)
    return 1;
  return 0;
}

/**
 * Function to calculate the number with the lower module in the [a, b]
 * interval.
 * \f$\mathrm{modmin}(a, b)=\left\{\begin{array}{lc}
 * 0, & a\cdot b\le 0;\\
 * a, & a,b\ne 0,\;|a|<|b|;\\
 * b, & a,b\ne 0,\;|a|\ge|b|;
 * \end{array}\right.\f$.
 *
 * \return modmin real number.
 */
static inline JBM_T_TYPE JBM_T_FN (fmodmin) (const JBM_T_TYPE a,
///< 1st real number.
                                             const JBM_T_TYPE b)
///< 2nd real number.
{
  if (a * b <= (JBM_T_TYPE) JBM_F128 (0.))
    return (JBM_T_TYPE) JBM_F128 (0.);
  return (JBM_T_FABS (a) < JBM_T_FABS (b)) ? a : b;
}

/**
 * Function to calculate the double of a real number.
 *
 * \return real double.
 */
static inline JBM_T_TYPE JBM_T_FN (fdbl) (const JBM_T_TYPE x)
///< real number.
{
  return JBM_DBL (x);
}

/**
 * Function to calculate the square of a real number.
 *
 * \return real square.
 */
static inline JBM_T_TYPE JBM_T_FN (fsqr) (const JBM_T_TYPE x)
///< real number.
{
  return JBM_SQR (x);
}

/**
 * Function to interchange 2 real numbers.
 */
static inline void JBM_T_FN (fchange) (JBM_T_TYPE * restrict a,
///< 1st real number pointer.
                                       JBM_T_TYPE * restrict b)
///< 2nd real number pointer.
{
  JBM_T_TYPE c;
  JB_CHANGE (*a, *b, c);
}

/**
 * Function to perform an extrapolation between 2 2D points.
 *
 * \return y-coordinate of the extrapolated point.
 */
static inline JBM_T_TYPE JBM_T_FN (extrapolate) (const JBM_T_TYPE x,
///< x-coordinate of the extrapolated point.
                                                 const JBM_T_TYPE x1,
///< x-coordinate of the 1st point.
                                                 const JBM_T_TYPE x2,
///< x-coordinate of the 2nd point.
                                                 const JBM_T_TYPE y1,
///< y-coordinate of the 1st point.
                                                 const JBM_T_TYPE y2)
///< y-coordinate of the 2nd point.
{
  return JBM_EXTRAPOLATE (x, x1, x2, y1, y2);
}

/**
 * Function to perform an interpolation (the result is bounded) between 2 2D
 * points.
 *
 * \return y-coordinate of the interpolated point.
 */
static inline JBM_T_TYPE JBM_T_FN (interpolate) (const JBM_T_TYPE x,
///< x-coordinate of the interpolated point.
                                                 const JBM_T_TYPE x1,
///< x-coordinate of the 1st point.
                                                 const JBM_T_TYPE x2,
///< x-coordinate of the 2nd point.
                                                 const JBM_T_TYPE y1,
///< y-coordinate of the 1st point.
                                                 const JBM_T_TYPE y2)
///< y-coordinate of the 2nd point.
{
  if (x <= x1)
    return y1;
  if (x >= x2)
    return y2;
  return JBM_T_FN (extrapolate) (x, x1, x2, y1, y2);
}

/**
 * Function to calculate the length of a 2D segment.
 *
 * \return segment length.
 */
static inline JBM_T_TYPE JBM_T_FN (v2_length) (const JBM_T_TYPE x1,
///< x-coordinate of the 1st point defining the segment.
                                               const JBM_T_TYPE y1,
///< y-coordinate of the 1st point defining the segment.
                                               const JBM_T_TYPE x2,
///< x-coordinate of the 2nd point defining the segment.
                                               const JBM_T_TYPE y2)
///< y-coordinate of the 2nd point defining the segment.
{
  return JBM_T_HYPOT (x2 - x1, y2 - y1);
}

/**
 * Function to calculate the length of a 3D segment.
 *
 * \return segment length.
 */
static inline JBM_T_TYPE JBM_T_FN (v3_length) (const JBM_T_TYPE x1,
///< x-coordinate of the 1st point defining the segment.
                                               const JBM_T_TYPE y1,
///< y-coordinate of the 1st point defining the segment.
                                               const JBM_T_TYPE z1,
///< z-coordinate of the 1st point defining the segment.
                                               const JBM_T_TYPE x2,
///< x-coordinate of the 2nd point defining the segment.
                                               const JBM_T_TYPE y2,
///< y-coordinate of the 2nd point defining the segment.
                                               const JBM_T_TYPE z2)
///< z-coordinate of the 2nd point defining the segment.
{
  return JBM_T_HYPOT (JBM_T_HYPOT (x2 - x1, y2 - y1), z2 - z1);
}

/**
 * Function to calculate a 1st order polynomial.
 *
 * \return polynomial value.
 */
static inline JBM_T_TYPE JBM_T_FN (polynomial_1) (const JBM_T_TYPE x,
///< variable.
                                                  const JBM_T_TYPE * p)
///< array of coefficients.
{
  return p[0] + x * p[1];
}

/**
 * Function to calculate a 2nd order polynomial.
 *
 * \return polynomial value.
 */
static inline JBM_T_TYPE JBM_T_FN (polynomial_2) (const JBM_T_TYPE x,
///< variable.
                                                  const JBM_T_TYPE * p)
///< array of coefficients.
{
  return p[0] + x * JBM_T_FN (polynomial_1) (x, p + 1);
}

/**
 * Function to calculate a 3rd order polynomial.
 *
 * \return polynomial value.
 */
static inline JBM_T_TYPE JBM_T_FN (polynomial_3) (const JBM_T_TYPE x,
///< variable.
                                                  const JBM_T_TYPE * p)
///< array of coefficients.
{
  return p[0] + x * JBM_T_FN (polynomial_2) (x, p + 1);
}

/**
 * Function to calculate a 4th order polynomial.
 *
 * \return polynomial value.
 */
static inline JBM_T_TYPE JBM_T_FN (polynomial_4) (const JBM_T_TYPE x,
///< variable.
                                                  const JBM_T_TYPE * p)
///< array of coefficients.
{
  return p[0] + x * JBM_T_FN (polynomial_3) (x, p + 1);
}

/**
 * Function to calculate a 5th order polynomial.
 *
 * \return polynomial value.
 */
static inline JBM_T_TYPE JBM_T_FN (polynomial_5) (const JBM_T_TYPE x,
///< variable.
                                                  const JBM_T_TYPE * p)
///< array of coefficients.
{
  return p[0] + x * JBM_T_FN (polynomial_4) (x, p + 1);
}

/**
 * Function to calculate a 6th order polynomial.
 *
 * \return polynomial value.
 */
static inline JBM_T_TYPE JBM_T_FN (polynomial_6) (const JBM_T_TYPE x,
///< variable.
                                                  const JBM_T_TYPE * p)
///< array of coefficients.
{
  return p[0] + x * JBM_T_FN (polynomial_5) (x, p + 1);
}

/**
 * Function to calculate a 7th order polynomial.
 *
 * \return polynomial value.
 */
static inline JBM_T_TYPE JBM_T_FN (polynomial_7) (const JBM_T_TYPE x,
///< variable.
                                                  const JBM_T_TYPE * p)
///< array of coefficients.
{
  return p[0] + x * JBM_T_FN (polynomial_6) (x, p + 1);
}

/**
 * Function to calculate a 8th order polynomial.
 *
 * \return polynomial value.
 */
static inline JBM_T_TYPE JBM_T_FN (polynomial_8) (const JBM_T_TYPE x,
///< variable.
                                                  const JBM_T_TYPE * p)
///< array of coefficients.
{
  return p[0] + x * JBM_T_FN (polynomial_7) (x, p + 1);
}

/**
 * Function to calculate a 9th order polynomial.
 *
 * \return polynomial value.
 */
static inline JBM_T_TYPE JBM_T_FN (polynomial_9) (const JBM_T_TYPE x,
///< variable.
                                                  const JBM_T_TYPE * p)
///< array of coefficients.
{
  return p[0] + x * JBM_T_FN (polynomial_8) (x, p + 1);
}

/**
 * Function to calculate a 10th order polynomial.
 *
 * \return polynomial value.
 */
static inline JBM_T_TYPE JBM_T_FN (polynomial_10) (const JBM_T_TYPE x,
///< variable.
                                                   const JBM_T_TYPE * p)        ///< array of coefficients.
{
  return p[0] + x * JBM_T_FN (polynomial_9) (x, p + 1);
}

/**
 * Function to calculate a 11th order polynomial.
 *
 * \return polynomial value.
 */
static inline JBM_T_TYPE JBM_T_FN (polynomial_11) (const JBM_T_TYPE x,
///< variable.
                                                   const JBM_T_TYPE * p)        ///< array of coefficients.
{
  return p[0] + x * JBM_T_FN (polynomial_10) (x, p + 1);
}

/**
 * Function to calculate the solution of a reduced quadratic equation in
 * an interval \f$\left[x_1,x_2\right]\f$ in the form \f$x^2+a\,x+b=0\f$.
 *
 * \return solution value.
 */
static inline JBM_T_TYPE JBM_T_FN (solve_quadratic_reduced) (JBM_T_TYPE a,
///< 1st order coefficient of the equation.
                                                             JBM_T_TYPE b,
///< 0th order coefficient of the equation.
                                                             const JBM_T_TYPE
                                                             x1,
///< left limit of the solution interval.
                                                             const JBM_T_TYPE
                                                             x2)
///< right limit of the solution interval.
{
  JBM_T_TYPE k;
  a *= (JBM_T_TYPE) JBM_F128 (-0.5);
  b = JBM_T_SQRT (a * a - b);
  k = a + b;
  if (k < x1 || k > x2)
    k = a - b;
  return k;
}

/**
 * Function to calculate the solution of a quadratic equation in an interval
 * \f$\left[x_1,x_2\right]\f$ in the form \f$a\,x^2+b\,x+c=0\f$.
 *
 * \return solution value.
 */
static inline JBM_T_TYPE JBM_T_FN (solve_quadratic) (const JBM_T_TYPE a,
///< 2nd order coefficient of the equation.
                                                     const JBM_T_TYPE b,
///< 1st order coefficient of the equation.
                                                     const JBM_T_TYPE c,
///< 0th order coefficient of the equation.
                                                     const JBM_T_TYPE x1,
///< left limit of the solution interval.
                                                     const JBM_T_TYPE x2)
///< right limit of the solution interval.
{
  if (JBM_T_FN (small) (a))
    return -c / b;
  return JBM_T_FN (solve_quadratic_reduced) (b / a, c / a, x1, x2);
}

/**
 * Function to calculate the solution of a reduced cubic equation in an interval
 * \f$\left[x_1,x_2\right]\f$ in the form \f$x^3+a\,x^2+b\,x+c=0\f$.
 *
 * \return solution value.
 */
static inline JBM_T_TYPE JBM_T_FN (solve_cubic_reduced) (JBM_T_TYPE a,
///< 2nd order coefficient of the equation.
                                                         const JBM_T_TYPE b,
///< 1st order coefficient of the equation.
                                                         const JBM_T_TYPE c,
///< 0th order coefficient of the equation.
                                                         const JBM_T_TYPE x1,
///< left limit of the solution interval.
                                                         const JBM_T_TYPE x2)
///< right limit of the solution interval.
{
  JBM_T_TYPE k0, k1, k2;
  a /= (JBM_T_TYPE) JBM_F128 (3.);
  k0 = a * a;
  k1 = b / (JBM_T_TYPE) JBM_F128 (3.) - k0;
  k0 = (b * a - c) / (JBM_T_TYPE) JBM_F128 (2.) - a * k0;
  k2 = k1 * k1 * k1 + k0 * k0;
  if (k2 < (JBM_T_TYPE) JBM_F128 (0.))
    {
      k1 = JBM_T_SQRT (-k1);
      k2 = JBM_T_FMAX ((JBM_T_TYPE) JBM_F128 (-1.),
                       JBM_T_FMIN ((JBM_T_TYPE) JBM_F128 (1.),
                                   k0 / (k1 * k1 * k1)));
      k0 = JBM_T_ACOS (k2) / (JBM_T_TYPE) JBM_F128 (3.);
      k1 *= (JBM_T_TYPE) JBM_F128 (2.);
      k2 = k1 * JBM_T_COS (k0) - a;
      if (k2 < x1 || k2 > x2)
        {
          k2 = k1 * JBM_T_COS (k0 + (JBM_T_TYPE) JBM_F128 (2.) * JBM_T_PI
                               / (JBM_T_TYPE) JBM_F128 (3.)) - a;
          if (k2 < x1 || k2 > x2)
            k2 = k1 * JBM_T_COS (k0 - (JBM_T_TYPE) JBM_F128 (2.) * JBM_T_PI
                                 / (JBM_T_TYPE) JBM_F128 (3.)) - a;
        }
    }
  else
    {
      k2 = JBM_T_SQRT (k2);
      if (k0 >= (JBM_T_TYPE) JBM_F128 (0.))
        k0 = JBM_T_CBRT (k0 + k2);
      else
        k0 = -JBM_T_CBRT (k2 - k0);
      k2 = (k0 != (JBM_T_TYPE) JBM_F128 (0.)) ? (k0 - k1 / k0 - a) : (-a);
    }
  return k2;
}

/**
 * Function to calculate the solution of a cubic equation in an interval
 * \f$\left[x_1,x_2\right]\f$ in the form \f$a\,x^3+b\,x^2+c\,x+d=0\f$.
 *
 * \return solution value.
 */
static inline JBM_T_TYPE JBM_T_FN (solve_cubic) (const JBM_T_TYPE a,
///< 3rd order coefficient of the equation.
                                                 const JBM_T_TYPE b,
///< 2nd order coefficient of the equation.
                                                 const JBM_T_TYPE c,
///< 1st order coefficient of the equation.
                                                 const JBM_T_TYPE d,
///< 0th order coefficient of the equation.
                                                 const JBM_T_TYPE x1,
///< left limit of the solution interval.
                                                 const JBM_T_TYPE x2)
///< right limit of the solution interval.
{
  if (JBM_T_FN (small) (a))
    return JBM_T_FN (solve_quadratic) (b, c, d, x1, x2);
  return JBM_T_FN (solve_cubic_reduced) (b / a, c / a, d / a, x1, x2);
}

/**
 * Function to calculate the total (1st order upwind) flux limiter:
 * \f$\psi\left(d_1,\,d_2\right)=0\f$.
 *
 * \return flux limiter function value.
 */
static inline JBM_T_TYPE
JBM_T_FN (flux_limiter_total) (const JBM_T_TYPE d1 __attribute__((unused)),
///< 1st flux limiter function parameter.
                               const JBM_T_TYPE d2 __attribute__((unused)))
///< 2nd flux limiter function parameter.
{
  return (JBM_T_TYPE) JBM_F128 (0.);
}

/**
 * Function to calculate the null (2nd order upwind) flux limiter:
 * \f$\psi\left(d_1,\,d_2\right)=1\f$.
 *
 * \return flux limiter function value.
 */
static inline JBM_T_TYPE
JBM_T_FN (flux_limiter_null) (const JBM_T_TYPE d1 __attribute__((unused)),
///< 1st flux limiter function parameter.
                              const JBM_T_TYPE d2 __attribute__((unused)))
///< 2nd flux limiter function parameter.
{
  return (JBM_T_TYPE) JBM_F128 (1.);
}

/**
 * Function to calculate the centred (2nd order centred) flux limiter:
 * \f$\psi\left(d_1,\,d_2\right)=\frac{d_1}{d_2}\f$.
 *
 * \return flux limiter function value.
 */
static inline JBM_T_TYPE JBM_T_FN (flux_limiter_centred) (const JBM_T_TYPE d1,
///< 1st flux limiter function parameter.
                                                          const JBM_T_TYPE d2)
///< 2nd flux limiter function parameter.
{
  if (JBM_T_FN (small) (d2))
    return (JBM_T_TYPE) JBM_F128 (0.);
  return d1 / d2;
}

/**
 * Function to calculate the superbee flux limiter:
 * \f$\psi\left(d_1,\,d_2\right)=\max\left[0,\,
 * \min\left(1,\,\frac{2\,d_1}{d_2}\right),\,
 * \min\left(2,\,\frac{d_1}{d_2}\right)\right]\f$.
 *
 * \return flux limiter function value.
 */
static inline JBM_T_TYPE JBM_T_FN (flux_limiter_superbee) (const JBM_T_TYPE d1,
///< 1st flux limiter function parameter.
                                                           const JBM_T_TYPE d2)
///< 2nd flux limiter function parameter.
{
  JBM_T_TYPE r;
  if (d1 * d2 <= JBM_T_EPSILON)
    return (JBM_T_TYPE) JBM_F128 (0.);
  r = d1 / d2;
  return JBM_T_FMAX (JBM_T_FMIN (r + r, (JBM_T_TYPE) JBM_F128 (1.)),
                     JBM_T_FMIN (r, (JBM_T_TYPE) JBM_F128 (2.)));
}

/**
 * Function to calculate the minmod flux limiter:
 * \f$\psi\left(d_1,\,d_2\right)=\max\left[0,\,
 * \min\left(1,\,\frac{d_1}{d_2}\right)\right]\f$.
 *
 * \return flux limiter function value.
 */
static inline JBM_T_TYPE JBM_T_FN (flux_limiter_minmod) (const JBM_T_TYPE d1,
///< 1st flux limiter function parameter.
                                                         const JBM_T_TYPE d2)
///< 2nd flux limiter function parameter.
{
  if (d1 * d2 <= JBM_T_EPSILON)
    return (JBM_T_TYPE) JBM_F128 (0.);
  return JBM_T_FMIN (d1 / d2, (JBM_T_TYPE) JBM_F128 (1.));
}

/**
 * Function to calculate the van Leer flux limiter:
 * \f$\psi\left(d_1,\,d_2\right)=
 * \frac{\frac{d_1}{d_2}+\left|\frac{d_1}{d_2}\right|}
 * {1+\left|\frac{d_1}{d_2}\right|}\f$.
 *
 * \return flux limiter function value.
 */
static inline JBM_T_TYPE JBM_T_FN (flux_limiter_VanLeer) (const JBM_T_TYPE d1,
///< 1st flux limiter function parameter.
                                                          const JBM_T_TYPE d2)
///< 2nd flux limiter function parameter.
{
  JBM_T_TYPE r, k;
  if (d1 * d2 <= JBM_T_EPSILON)
    return (JBM_T_TYPE) JBM_F128 (0.);
  r = d1 / d2;
  k = JBM_T_FABS (r);
  return (r + k) / ((JBM_T_TYPE) JBM_F128 (1.) + k);
}

/**
 * Function to calculate the van Albada flux limiter:
 * \f$\psi\left(d_1,\,d_2\right)=\frac{\frac{d_1}{d_2}+\frac{d_1^2}{d_2^2}}
 * {1+\frac{d_1^2}{d_2^2}}\f$.
 *
 * \return flux limiter function value.
 */
static inline JBM_T_TYPE JBM_T_FN (flux_limiter_VanAlbada) (const JBM_T_TYPE d1,
///< 1st flux limiter function parameter.
                                                            const JBM_T_TYPE d2)
///< 2nd flux limiter function parameter.
{
  JBM_T_TYPE r, k;
  if (d1 * d2 <= JBM_T_EPSILON)
    return (JBM_T_TYPE) JBM_F128 (0.);
  r = d1 / d2;
  k = r * r;
  return (r + k) / ((JBM_T_TYPE) JBM_F128 (1.) + k);
}

/**
 * Function to calculate the minsuper flux limiter:
 * \f$\psi\left(d_1,\,d_2\right)=\max\left[0,\,
 * \min\left(2,\,\frac{d_1}{d_2}\right)\right]\f$.
 *
 * \return flux limiter function value.
 */
static inline JBM_T_TYPE JBM_T_FN (flux_limiter_minsuper) (const JBM_T_TYPE d1,
///< 1st flux limiter function parameter.
                                                           const JBM_T_TYPE d2)
///< 2nd flux limiter function parameter.
{
  if (d1 * d2 <= JBM_T_EPSILON)
    return (JBM_T_TYPE) JBM_F128 (0.);
  return JBM_T_FMIN (d1 / d2, (JBM_T_TYPE) JBM_F128 (2.));
}

/**
 * Function to calculate the supermin flux limiter:
 * \f$\psi\left(d_1,\,d_2\right)=\max\left[0,\,
 * \min\left(1,\,\frac{2\,d_1}{d_2}\right)\right]\f$.
 *
 * \return flux limiter function value.
 */
static inline JBM_T_TYPE JBM_T_FN (flux_limiter_supermin) (const JBM_T_TYPE d1,
///< 1st flux limiter function parameter.
                                                           const JBM_T_TYPE d2)
///< 2nd flux limiter function parameter.
{
  if (d1 * d2 <= JBM_T_EPSILON)
    return (JBM_T_TYPE) JBM_F128 (0.);
  return JBM_T_FMIN (JBM_T_FN (fdbl) (d1 / d2), (JBM_T_TYPE) JBM_F128 (1.));
}

/**
 * Function to calculate the monotonized central flux limiter:
 * \f$\psi\left(d_1,\,d_2\right)=\max\left[0,\,
 * \min\left(2,\,\frac{1+\frac{d_1}{d_2}}{2},\,\frac{2\,d_1}{d_2}\right)
 * \right]\f$.
 *
 * \return flux limiter function value.
 */
static inline JBM_T_TYPE
JBM_T_FN (flux_limiter_monotonized_central) (const JBM_T_TYPE d1,
///< 1st flux limiter function parameter.
                                             const JBM_T_TYPE d2)
///< 2nd flux limiter function parameter.
{
  JBM_T_TYPE k;
  if (d1 * d2 <= JBM_T_EPSILON)
    return (JBM_T_TYPE) JBM_F128 (0.);
  k = d1 / d2;
  if (k >= (JBM_T_TYPE) JBM_F128 (3.))
    return (JBM_T_TYPE) JBM_F128 (2.);
  if (k <= (JBM_T_TYPE) JBM_F128 (1.) / (JBM_T_TYPE) JBM_F128 (3.))
    return k + k;
  return (JBM_T_TYPE) JBM_F128 (0.5) * (k + (JBM_T_TYPE) JBM_F128 (1.));
}

/**
 * Function to calculate the mean flux limiter:
 * \f$\psi\left(d_1,\,d_2\right)=\frac{1+\frac{d_1}{d_2}}{2}\f$.
 *
 * \return flux limiter function value.
 */
static inline JBM_T_TYPE JBM_T_FN (flux_limiter_mean) (const JBM_T_TYPE d1,
///< 1st flux limiter function parameter.
                                                       const JBM_T_TYPE d2)
///< 2nd flux limiter function parameter.
{
  if (JBM_T_FN (small) (d2))
    return (JBM_T_TYPE) JBM_F128 (0.);
  return (JBM_T_TYPE) JBM_F128 (0.5) * (d1 / d2 + (JBM_T_TYPE) JBM_F128 (1.));
}

/**
 * Function to do a flux limiter function.
 *
 * \return flux limiter function value.
 */
static inline JBM_T_TYPE JBM_T_FN (flux_limiter) (const JBM_T_TYPE d1,
///< 1st flux limiter function parameter.
                                                  const JBM_T_TYPE d2,
///< 2nd flux limiter function parameter.
                                                  unsigned int type)
///< type of flux limiter function.
{
  switch (type)
    {
    case JBM_FLUX_LIMITER_TYPE_TOTAL:
      return JBM_T_FN (flux_limiter_total) (d1, d2);
    case JBM_FLUX_LIMITER_TYPE_NULL:
      return JBM_T_FN (flux_limiter_null) (d1, d2);
    case JBM_FLUX_LIMITER_TYPE_CENTRED:
      return JBM_T_FN (flux_limiter_centred) (d1, d2);
    case JBM_FLUX_LIMITER_TYPE_SUPERBEE:
      return JBM_T_FN (flux_limiter_superbee) (d1, d2);
    case JBM_FLUX_LIMITER_TYPE_MINMOD:
      return JBM_T_FN (flux_limiter_minmod) (d1, d2);
    case JBM_FLUX_LIMITER_TYPE_VAN_LEER:
      return JBM_T_FN (flux_limiter_VanLeer) (d1, d2);
    case JBM_FLUX_LIMITER_TYPE_VAN_ALBADA:
      return JBM_T_FN (flux_limiter_VanAlbada) (d1, d2);
    case JBM_FLUX_LIMITER_TYPE_MINSUPER:
      return JBM_T_FN (flux_limiter_minsuper) (d1, d2);
    case JBM_FLUX_LIMITER_TYPE_SUPERMIN:
      return JBM_T_FN (flux_limiter_supermin) (d1, d2);
    case JBM_FLUX_LIMITER_TYPE_MONOTONIZED_CENTRAL:
      return JBM_T_FN (flux_limiter_monotonized_central) (d1, d2);
    }
  return JBM_T_FN (flux_limiter_mean) (d1, d2);
}

/**
 * Function to approximate an integral of a function with the Gauss method
 * defined in an interval.
 *
 * The coefficients are:\n
 * - 1 point (2nd order):\n
 * \f$a_0=2,\quad b_0=0\f$\n
 * - 3 points (6th order):\n
 * \f$a_0=\frac{8}{9},\quad b_0=0,\f$\n
 * \f$a_1=\frac{5}{9},\quad b_1=\sqrt{\frac{3}{5}},\f$\n
 * - 5 points (10th order):\n
 * \f$a_0=\frac{128}{225},\quad b_0=0,\f$\n
 * \f$a_1=\frac{15\,\sqrt{70}-21}{50\,\sqrt{70}-200},\quad
 * b_1=\sqrt{\frac{35-\sqrt{280}}{63}},\f$\n
 * \f$a_2=\frac{15\,\sqrt{70}+21}{50\,\sqrt{70}+200},\quad
 * b_2=\sqrt{\frac{35+\sqrt{280}}{63}},\f$\n
 * - 7 points (14th order):\n
 * \f$b_0=0,\f$
 * \f$b_1=\sqrt{\frac{7}{13}-\sqrt{\frac{336}{1859}}\,\cos\left[\frac{1}{3}
 *   \,\arccos\left(\sqrt{\frac{539}{83349}}\right)\right]},\f$
 * \f$b_2=\sqrt{\frac{7}{13}+\sqrt{\frac{336}{1859}}\,\cos\left\{\frac{1}{3}
 *   \,\arccos\left[\frac{1}{3}\,\left(\pi+\sqrt{\frac{539}{83349}}\right)\right]
 *   \right\}},\f$
 * \f$b_3=\sqrt{\frac{7}{13}+\sqrt{\frac{336}{1859}}\,\cos\left\{\frac{1}{3}
 *   \,\arccos\left[\frac{1}{3}\,\left(\pi-\sqrt{\frac{539}{83349}}\right)\right]
 *   \right\}},\f$
 * \f$a_3=\frac{1}{b_3^2}\,\frac{\frac{1}{7}-y_1\,\frac{1}{5}
 *   -y_2\,\left(\frac{1}{5}-y_1\,\frac{1}{3}\right)}
 *   {\left(y_3-y_2\right)\,\left(y_3-y_1\right)},\f$
 * \f$a_2=\frac{1}{b_2^2}\,\frac{\frac{1}{5}-y_1\,\frac{1}{3}
 *   -b_3\,\left(y_3-y_1\right)}{y_2-y_1},\f$
 * \f$a_1=\frac{1}{b_1^2}\,\left(\frac{1}{3}-b_2-b_3\right),\f$
 * \f$a_0=0\f$.
 *
 * \return integral value.
 */
static inline JBM_T_TYPE JBM_T_FN (integral) (JBM_T_TYPE (*f) (JBM_T_TYPE),
///< pointer to the function to integrate.
                                              const JBM_T_TYPE x1,
///< left limit of the interval.
                                              const JBM_T_TYPE x2)
///< right limit of the interval.
{
  const JBM_T_TYPE a[JBM_INTEGRAL_GAUSS_N] =
    { JBM_INTEGRAL_GAUSS_A (JBM_T_TYPE) };
  const JBM_T_TYPE b[JBM_INTEGRAL_GAUSS_N] =
    { JBM_INTEGRAL_GAUSS_B (JBM_T_TYPE) };
  JBM_T_TYPE k, x, dx;
#if JBM_INTEGRAL_GAUSS_N > 1
  JBM_T_TYPE k2;
  unsigned int i;
#endif
  dx = (JBM_T_TYPE) JBM_F128 (0.5) * (x2 - x1);
  x = (JBM_T_TYPE) JBM_F128 (0.5) * (x1 + x2);
  k = a[0] * f (x);
#if JBM_INTEGRAL_GAUSS_N > 1
  for (i = JBM_INTEGRAL_GAUSS_N; --i > 0;)
    {
      k2 = b[i] * dx;
      k += a[i] * (f (x - k2) + f (x + k2));
    }
#endif
  return k * dx;
}
