#include "../src/math.h"

#define ACOSH_MAX_f32 100.f
#define ACOSH_MAX_f64 100.
#define ARC_EDGE_f32 0.99f
#define ARC_EDGE_f64 0.99
#define ATANH_LIM_f32 0.9999f
#define ATANH_LIM_f64 0.9999
#define BITS_f32 32
#define BITS_f64 64
#define ERF_ACT_MIN_f32 (-6.f)
#define ERF_ACT_MIN_f64 (-28.)
#define ERF_ACT_MAX_f32 6.f
#define ERF_ACT_MAX_f64 28.
#define FMT_f FPF
#define FMT_f32 "%.8g"
#define FMT_f64 "%.17lg"
#define FMT_d FPL
#define LANE_1
#define LANE_2 2x
#define LANE_4 4x
#define LANE_8 8x
#define LANE_16 16x
#define LOGP1_MIN_f32 (-0.9999f)
#define LOGP1_MIN_f64 (-0.9999)
#define MAX_ITERATIONS 1024
#define MAX_CHECKS 10000
#define MONE_f32 (-1.f)
#define MONE_f64 (-1.)
#define ONE_f32 1.f
#define ONE_f64 1.
#define PI2_MAX_f32 (2.f * M_PIf)
#define PI2_MAX_f64 (2. * M_PI)
#define PI2_MIN_f32 (-2.f * M_PIf)
#define PI2_MIN_f64 (-2. * M_PI)
#define TRIG_LG_MIN_f32 (-1000.f)
#define TRIG_LG_MIN_f64 (-1000.)
#define TRIG_LG_MAX_f32 1000.f
#define TRIG_LG_MAX_f64 1000.
#define VLEN_ 1
#define VLEN_2x 2
#define VLEN_4x 4
#define VLEN_8x 8
#define VLEN_16x 16
#define VLMAX_f32 vlmax32
#define VLMAX_f64 vlmax64

#if defined (__riscv_vector) || defined (__ARM_FEATURE_SVE2)
#define CHECK_VLMAX(BITS, N) \
  if ((N) > 1 && vlmax##BITS < (size_t) (N)) \
    break
#else
#define CHECK_VLMAX(BITS, N) (void) 0
#endif

#define DEFINE_F(sfx, type, one, mul) \
type \
fn0##sfx (const type x __attribute__((unused))) \
{ \
  return (type) one; \
} \
type \
fn1##sfx (const type x) \
{ \
  return x; \
} \
type \
fn2##sfx (const type x) \
{ \
  return mul (x, fn1##sfx (x)); \
} \
type \
fn3##sfx (const type x) \
{ \
  return mul (x, fn2##sfx (x)); \
} \
type \
fn4##sfx (const type x) \
{ \
  return mul (x, fn3##sfx (x)); \
} \
type \
fn5##sfx (const type x) \
{ \
  return mul (x, fn4##sfx (x)); \
} \
type \
fn6##sfx (const type x) \
{ \
  return mul (x, fn5##sfx (x)); \
} \
type \
fn7##sfx (const type x) \
{ \
  return mul (x, fn6##sfx (x)); \
} \
type \
fn8##sfx (const type x) \
{ \
  return mul (x, fn7##sfx (x)); \
} \
type \
fn9##sfx (const type x) \
{ \
  return mul (x, fn8##sfx (x)); \
} \
type \
fn10##sfx (const type x) \
{ \
  return mul (x, fn9##sfx (x)); \
} \
type \
fn11##sfx (const type x) \
{ \
  return mul (x, fn10##sfx (x)); \
} \
type \
fn12##sfx (const type x) \
{ \
  return mul (x, fn11##sfx (x)); \
} \
type \
fn13##sfx (const type x) \
{ \
  return mul (x, fn12##sfx (x)); \
} \
type \
fn14##sfx (const type x) \
{ \
  return mul (x, fn13##sfx (x)); \
} \
extern void jbm_dummy_##sfx (void)

#define CHECK(sfx, label, x, f0, g0, prec, fmt) \
  if (!check_##sfx ((x), (f0), (g0), (prec))) \
    { \
      printf ("FAIL: %s x=" fmt " f=" fmt " g=" fmt "\n", (label), x, f0, g0); \
      return 1; \
    }

#define DEFINE_CHECK_FUNCS(sfx, type, abs_fn, eps) \
type \
gauss_pol_##sfx (const type x) \
{ \
  return jbm_##sfx##_pown (x, 2 * JBM_INTEGRAL_GAUSS_N - 1); \
} \
\
int \
check_##sfx (const type x, const type f0, const type g0, const type prec) \
{ \
  if (f0 == g0 || (isnan (f0) && isnan (g0))) \
    return 1; \
  if (!(abs_fn (f0 / g0 - (type) 1.) <= prec \
        || abs_fn (f0 - g0) <= prec)) \
    { \
      printf ("f/g-1=" FMT_##sfx " f-g=" FMT_##sfx " p=" FMT_##sfx "\n", \
              f0 / g0 - (type) 1., f0 - g0, prec); \
      printf ("x=" FMT_##sfx " f=" FMT_##sfx " g=" FMT_##sfx "\n", \
              x, f0, g0); \
      return 0; \
    } \
  return 1; \
} \
\
int \
check_uni_##sfx (type (*f) (const type), type (*g) (const type), \
                 const type prec, const type xmin, const type xmax, \
                 const unsigned int n) \
{ \
  type x, xm, dx, f0, g0; \
  int i, n1; \
  n1 = (int) n - 1; \
  xm = (type) 0.5 * (xmin + xmax); \
  dx = (xmax - xm) / (type) n1; \
  for (i = 0; i < (int) n; ++i) \
    { \
      if (i == 0) \
        x = xmin; \
      else if (i == n1) \
        x = xmax; \
      else \
        x = xm + (type) (2 * i - n1) * dx; \
      f0 = f (x); \
      g0 = g (x); \
      if (!check_##sfx (x, f0, g0, prec)) \
        return 0; \
    } \
  return 1; \
} \
\
int \
check_logn_##sfx (type (*f) (const type), type (*g) (const type), \
                  const type prec, const type x0) \
{ \
  type x, f0, g0; \
  for (x = x0; isfinite (x); x *= (type) 2.) \
    { \
      f0 = f (x); \
      g0 = g (x); \
      if (!check_##sfx (x, f0, g0, prec)) \
        return 0; \
      if (!isfinite (f0) && !isfinite (g0)) \
        break; \
    } \
  for (x = x0; abs_fn (x) > (type) 0.; x *= (type) 0.5) \
    { \
      f0 = f (x); \
      g0 = g (x); \
      if (!check_##sfx (x, f0, g0, prec)) \
        return 0; \
      if (!isfinite (f0) && !isfinite (g0)) \
        break; \
    } \
  return 1; \
} \
\
int \
check_##sfx##_log (type (*f) (const type), type (*g) (const type), \
                   const type prec) \
{ \
  if (!check_logn_##sfx (f, g, prec, (type) 1.)) \
    return 0; \
  return check_logn_##sfx (f, g, prec, (type) -1.); \
} \
\
unsigned int \
test_##sfx (type (*f) (const type), const type g, const type x) \
{ \
  unsigned int n; \
  for (n = 1; n < MAX_ITERATIONS; n <<= 1) \
    if (check_##sfx (x, f (x), g, (type) n * eps)) \
      break; \
  return n; \
} \
\
unsigned int \
test_uni_##sfx (type (*f) (const type), type (*g) (const type), \
                const type xmin, const type xmax) \
{ \
  unsigned int n; \
  for (n = 1; n < MAX_ITERATIONS; n <<= 1) \
    if (check_uni_##sfx (f, g, (type) n * eps, xmin, xmax, MAX_CHECKS)) \
      break; \
  return n; \
} \
\
unsigned int \
test_##sfx##_log (type (*f) (const type), type (*g) (const type)) \
{ \
  unsigned int n; \
  for (n = 1; n < MAX_ITERATIONS; n <<= 1) \
    if (check_##sfx##_log (f, g, (type) n * eps)) \
      break; \
  return n; \
} \
\
unsigned int \
test_logn_##sfx (type (*f) (const type), type (*g) (const type), \
                 const type x0) \
{ \
  unsigned int n; \
  for (n = 1; n < MAX_ITERATIONS; n <<= 1) \
    if (check_logn_##sfx (f, g, (type) n * eps, x0)) \
      break; \
  return n; \
} \
\
int \
check_1_##sfx (const char *label, \
               type (*f) (const type), \
               type (*g) (const type), \
               const type *vx, \
               const size_t n, \
               const type prec) \
{ \
  size_t i; \
  for (i = 0; i < n; ++i) \
    { \
      const type x = vx[i]; \
      const type f0 = f (x); \
      const type g0 = g (x); \
      if (!check_##sfx (x, f0, g0, prec)) \
        { \
          printf ("FAIL %s %s: x=" FMT_##sfx " f=" FMT_##sfx " g=" FMT_##sfx \
                  "\n", #sfx, label, x, f0, g0); \
          return 0; \
        } \
    } \
  return 1; \
} \
\
int \
check_2_##sfx (const char *label, \
               type (*f) (const type, const type), \
               type (*g) (const type, const type), \
               const type *vx, \
               const type *vy, \
               const size_t n, \
               const type prec) \
{ \
  size_t i; \
  for (i = 0; i < n; ++i) \
    { \
      const type x = vx[i]; \
      const type y = vy[i]; \
      const type f0 = f (x, y); \
      const type g0 = g (x, y); \
      if (!check_##sfx (x, f0, g0, prec)) \
        { \
          printf ("FAIL %s %s: x=" FMT_##sfx " y=" FMT_##sfx " f=" FMT_##sfx \
                  " g=" FMT_##sfx "\n", #sfx, label, x, y, f0, g0); \
          return 0; \
        } \
    } \
  return 1; \
} \
\
int \
check_5_##sfx (const char *label, \
               type (*f) (const type, const type, const type, \
                          const type, const type), \
               type (*g) (const type, const type, const type, \
                          const type, const type), \
               const type *va, const type *vb, const type *vc, \
               const type *vx1, const type *vx2, \
               const size_t n, const type prec) \
{ \
  size_t i; \
  for (i = 0; i < n; ++i) \
    { \
      const type f0 = f (va[i], vb[i], vc[i], vx1[i], vx2[i]); \
      const type g0 = g (va[i], vb[i], vc[i], vx1[i], vx2[i]); \
      if (!check_##sfx (va[i], f0, g0, prec)) \
        { \
          printf ("FAIL %s %s: a=" FMT_##sfx " b=" FMT_##sfx " c=" FMT_##sfx \
                  " f=" FMT_##sfx " g=" FMT_##sfx "\n", \
                  #sfx, label, va[i], vb[i], vc[i], f0, g0); \
          return 0; \
        } \
    } \
  return 1; \
} \
\
int \
check_6_##sfx (const char *label, \
               type (*f) (const type, const type, const type, \
                          const type, const type, const type), \
               type (*g) (const type, const type, const type, \
                          const type, const type, const type), \
               const type *va, const type *vb, const type *vc, \
               const type *vd, const type *vx1, const type *vx2, \
               const size_t n, const type prec) \
{ \
  size_t i; \
  for (i = 0; i < n; ++i) \
    { \
      const type f0 = f (va[i], vb[i], vc[i], vd[i], vx1[i], vx2[i]); \
      const type g0 = g (va[i], vb[i], vc[i], vd[i], vx1[i], vx2[i]); \
      if (!check_##sfx (va[i], f0, g0, prec)) \
        { \
          printf ("FAIL %s %s: a=" FMT_##sfx " b=" FMT_##sfx " c=" FMT_##sfx \
                  " d=" FMT_##sfx " f=" FMT_##sfx " g=" FMT_##sfx "\n", \
                  #sfx, label, va[i], vb[i], vc[i], vd[i], f0, g0); \
          return 0; \
        } \
    } \
  return 1; \
} \
\
int \
check_pown_##sfx (const char *label, \
                  type (*f) (const type, const int), \
                  type (*g) (const type, const int), \
                  const type *vx, const int *ve, \
                  const size_t n, const type prec) \
{ \
  size_t i; \
  for (i = 0; i < n; ++i) \
    { \
      const type x = vx[i]; \
      const int e = ve[i]; \
      const type f0 = f (x, e); \
      const type g0 = g (x, e); \
      if (!check_##sfx (x, f0, g0, prec)) \
        { \
          printf ("FAIL %s %s: x=" FMT_##sfx " e=%d f=" FMT_##sfx \
                  " g=" FMT_##sfx "\n", \
                  #sfx, label, x, e, f0, g0); \
          return 0; \
        } \
    } \
  return 1; \
} \
\
int \
check_int_##sfx (const char *label, \
                 type (*f) (type (*) (const type), const type, const type), \
                 type (*fn_pol) (const type), \
                 const type *vx1, const type *vx2, \
                 const size_t n, const type prec) \
{ \
  size_t i; \
  const int p1 = 2 * JBM_INTEGRAL_GAUSS_N; \
  for (i = 0; i < n; ++i) \
    { \
      const type x1 = vx1[i]; \
      const type x2 = vx2[i]; \
      const type f0 = f (fn_pol, x1, x2); \
      const type g0 = (jbm_##sfx##_pown (x2, p1) - jbm_##sfx##_pown (x1, p1)) \
                      / (type) p1; \
      if (!check_##sfx (x1, f0, g0, prec)) \
        { \
          printf ("FAIL %s %s: x1=" FMT_##sfx " x2=" FMT_##sfx \
                  " f=" FMT_##sfx " g=" FMT_##sfx "\n", \
                  #sfx, label, x1, x2, f0, g0); \
          return 0; \
        } \
    } \
  return 1; \
}

#if defined (__riscv_vector)
#define INT_FN_PTR(vtype, name) vtype (*name) (const vtype, const size_t)
#define DEFINE_GAUSS_POLY_VEC(lanes, sfx, vtype) \
  static vtype gauss_pol_##lanes##x##sfx (const vtype x, const size_t vl) \
  { return jbm_nx##sfx##_pown (x, 2 * JBM_INTEGRAL_GAUSS_N - 1, vl); }
#elif defined (__ARM_FEATURE_SVE2)
#define INT_FN_PTR(vtype, name) vtype (*name) (const vtype, const svbool_t)
#define DEFINE_GAUSS_POLY_VEC(lanes, sfx, vtype) \
  static vtype gauss_pol_##lanes##x##sfx (const vtype x, const svbool_t pg) \
  { return jbm_nx##sfx##_pown (x, 2 * JBM_INTEGRAL_GAUSS_N - 1, pg); }
#else
#define INT_FN_PTR(vtype, name) vtype (*name) (const vtype)
#define DEFINE_GAUSS_POLY_VEC(lanes, sfx, vtype) \
  static vtype gauss_pol_##lanes##x##sfx (const vtype x) \
  { return jbm_##lanes##x##sfx##_pown (x, 2 * JBM_INTEGRAL_GAUSS_N - 1); }
#endif

#define DEFINE_CHECK_FUNCS_VEC(sfx, vtype, stype, lanes, abs_fn, \
                               eps, load, store) \
DEFINE_GAUSS_POLY_VEC (lanes, sfx, vtype) \
\
int \
check_uni_##lanes##x##sfx (vtype (*f) (const vtype), stype (*g) (const stype), \
                           const stype prec, const stype xmin, \
                           const stype xmax, const unsigned int n) \
{ \
  stype x[lanes], f0[lanes], g0[lanes] JB_ALIGNED; \
  stype xm, dx; \
  int i, j, n1; \
  n1 = (int) n - 1; \
  xm = (stype) 0.5 * (xmin + xmax); \
  dx = (xmax - xm) / (stype) n1; \
  for (i = 0; i < (int) n;) \
    { \
      for (j = 0; j < (lanes); ++j, ++i) \
        { \
          if (i == 0) \
            x[j] = xmin; \
          else if (i == n1) \
            x[j] = xmax; \
          else \
            x[j] = xm + (stype) (2 * i - n1) * dx; \
          g0[j] = g (x[j]); \
        } \
      store (f0, f (load (x))); \
      for (j = 0; j < (lanes); ++j) \
        if (!check_##sfx (x[j], f0[j], g0[j], prec)) \
          return 0; \
    } \
  return 1; \
} \
\
int \
check_logn_##lanes##x##sfx (vtype (*f) (const vtype), \
                            stype (*g) (const stype), \
                            const stype prec, const stype x0) \
{ \
  stype x[lanes], f0[lanes], g0[lanes] JB_ALIGNED; \
  stype xn; \
  unsigned int j; \
  for (xn = x0; isfinite (xn);) \
    { \
      for (j = 0; j < (lanes); ++j, xn *= (stype) 2.) \
        { \
          x[j] = xn; \
          g0[j] = g (xn); \
        } \
      store (f0, f (load (x))); \
      for (j = 0; j < (lanes); ++j) \
        { \
          if (!check_##sfx (x[j], f0[j], g0[j], prec)) \
            return 0; \
          if (!isfinite (f0[j]) && !isfinite (g0[j])) \
            goto break1; \
        } \
    } \
break1: \
  for (xn = x0; abs_fn (xn) > (stype) 0.;) \
    { \
      for (j = 0; j < (lanes); ++j, xn *= (stype) 0.5) \
        { \
          x[j] = xn; \
          g0[j] = g (xn); \
        } \
      store (f0, f (load (x))); \
      for (j = 0; j < (lanes); ++j) \
        { \
          if (!check_##sfx (x[j], f0[j], g0[j], prec)) \
            return 0; \
          if (!isfinite (f0[j]) && !isfinite (g0[j])) \
            return 1; \
        } \
    } \
  return 1; \
} \
\
int \
check_##lanes##x##sfx##_log (vtype (*f) (const vtype), \
                             stype (*g) (const stype), const stype prec) \
{ \
  if (!check_logn_##lanes##x##sfx (f, g, prec, (stype) 1.)) \
    return 0; \
  return check_logn_##lanes##x##sfx (f, g, prec, (stype) -1.); \
} \
\
unsigned int \
test_uni_##lanes##x##sfx (vtype (*f) (const vtype), stype (*g) (const stype), \
                          const stype xmin, const stype xmax) \
{ \
  unsigned int n; \
  for (n = 1; n < MAX_ITERATIONS; n <<= 1) \
    if (check_uni_##lanes##x##sfx (f, g, (stype) n * eps, xmin, xmax, \
                                   MAX_CHECKS)) \
      break; \
  return n; \
} \
\
unsigned int \
test_##lanes##x##sfx##_log (vtype (*f) (const vtype), \
                            stype (*g) (const stype)) \
{ \
  unsigned int n; \
  for (n = 1; n < MAX_ITERATIONS; n <<= 1) \
    if (check_##lanes##x##sfx##_log (f, g, (stype) n * eps)) \
      break; \
  return n; \
} \
\
unsigned int \
test_logn_##lanes##x##sfx (vtype (*f) (const vtype), stype (*g) (const stype), \
                           const stype x0) \
{ \
  unsigned int n; \
  for (n = 1; n < MAX_ITERATIONS; n <<= 1) \
    if (check_logn_##lanes##x##sfx (f, g, (stype) n * eps, x0)) \
      break; \
  return n; \
} \
\
int \
check_1_##lanes##x##sfx (const char *label, vtype (*f) (const vtype), \
                         stype (*g) (const stype), const stype *vx, \
                         const size_t n, const stype prec) \
{ \
  stype x[lanes], f0[lanes] JB_ALIGNED; \
  size_t i, j; \
  for (i = 0; i < n; i += (lanes)) \
    { \
      for (j = 0; j < (lanes); ++j) \
        x[j] = vx[i + j]; \
      store (f0, f (load (x))); \
      for (j = 0; j < (lanes); ++j) \
        { \
          const stype g0 = g (x[j]); \
          if (!check_##sfx (x[j], f0[j], g0, prec)) \
            { \
              printf ("FAIL %ux%s %s: x=" FMT_##sfx " f=" FMT_##sfx " g=" \
                      FMT_##sfx "\n", \
                      (unsigned int) (lanes), #sfx, label, x[j], f0[j], g0); \
              return 0; \
            } \
        } \
    } \
  return 1; \
} \
\
int \
check_2_##lanes##x##sfx (const char *label, \
                         vtype (*f) (const vtype, const vtype), \
                         stype (*g) (const stype, const stype), \
                         const stype *vx, const stype *vy, \
                         const size_t n, const stype prec) \
{ \
  stype x[lanes], y[lanes], f0[lanes] JB_ALIGNED; \
  size_t i, j; \
  for (i = 0; i < n; i += (lanes)) \
    { \
      for (j = 0; j < (lanes); ++j) \
        { \
          x[j] = vx[i + j]; \
          y[j] = vy[i + j]; \
        } \
      store (f0, f (load (x), load (y))); \
      for (j = 0; j < (lanes); ++j) \
        { \
          const stype g0 = g (x[j], y[j]); \
          if (!check_##sfx (x[j], f0[j], g0, prec)) \
            { \
              printf ("FAIL %ux%s %s: x=" FMT_##sfx " y=" FMT_##sfx " f=" \
                      FMT_##sfx " g=" FMT_##sfx "\n", (unsigned int) (lanes), \
                      #sfx, label, x[j], y[j], f0[j], g0); \
              return 0; \
            } \
        } \
    } \
  return 1; \
} \
\
int \
check_5_##lanes##x##sfx (const char *label, \
                         vtype (*f) (const vtype, const vtype, const vtype, \
                                     const vtype, const vtype), \
                         stype (*g) (const stype, const stype, const stype, \
                                     const stype, const stype), \
                         const stype *va, const stype *vb, const stype *vc, \
                         const stype *vx1, const stype *vx2, \
                         const size_t n, const stype prec) \
{ \
  stype a[lanes], b[lanes], c[lanes], x1[lanes], x2[lanes], f0[lanes] \
    JB_ALIGNED; \
  size_t i, j; \
  for (i = 0; i < n; i += (lanes)) \
    { \
      for (j = 0; j < (lanes); ++j) \
        { \
          a[j] = va[i + j]; \
          b[j] = vb[i + j]; \
          c[j] = vc[i + j]; \
          x1[j] = vx1[i + j]; \
          x2[j] = vx2[i + j]; \
        } \
      store (f0, f (load (a), load (b), load (c), load (x1), load (x2))); \
      for (j = 0; j < (lanes); ++j) \
        { \
          const stype g0 = g (a[j], b[j], c[j], x1[j], x2[j]); \
          if (!check_##sfx (a[j], f0[j], g0, prec)) \
            { \
              printf ("FAIL %ux%s %s: a=" FMT_##sfx " b=" FMT_##sfx \
                      " c=" FMT_##sfx " f=" FMT_##sfx " g=" FMT_##sfx "\n", \
                      (unsigned int) (lanes), #sfx, label, \
                      a[j], b[j], c[j], f0[j], g0); \
              return 0; \
            } \
        } \
    } \
  return 1; \
} \
\
int \
check_6_##lanes##x##sfx (const char *label, \
                         vtype (*f) (const vtype, const vtype, const vtype, \
                                     const vtype, const vtype, const vtype), \
                         stype (*g) (const stype, const stype, const stype, \
                                     const stype, const stype, const stype), \
                         const stype *va, const stype *vb, const stype *vc, \
                         const stype *vd, const stype *vx1, const stype *vx2, \
                         const size_t n, const stype prec) \
{ \
  stype a[lanes], b[lanes], c[lanes], d[lanes], x1[lanes], x2[lanes], \
    f0[lanes] JB_ALIGNED; \
  size_t i, j; \
  for (i = 0; i < n; i += (lanes)) \
    { \
      for (j = 0; j < (lanes); ++j) \
        { \
          a[j] = va[i + j]; \
          b[j] = vb[i + j]; \
          c[j] = vc[i + j]; \
          d[j] = vd[i + j]; \
          x1[j] = vx1[i + j]; \
          x2[j] = vx2[i + j]; \
        } \
      store (f0, f (load (a), load (b), load (c), load (d), \
                    load (x1), load (x2))); \
      for (j = 0; j < (lanes); ++j) \
        { \
          const stype g0 = g (a[j], b[j], c[j], d[j], x1[j], x2[j]); \
          if (!check_##sfx (a[j], f0[j], g0, prec)) \
            { \
              printf ("FAIL %ux%s %s: a=" FMT_##sfx " b=" FMT_##sfx \
                      " c=" FMT_##sfx " d=" FMT_##sfx " f=" FMT_##sfx \
                      " g=" FMT_##sfx "\n", \
                      (unsigned int) (lanes), #sfx, label, \
                      a[j], b[j], c[j], d[j], f0[j], g0); \
              return 0; \
            } \
        } \
    } \
  return 1; \
} \
\
int \
check_pown_##lanes##x##sfx (const char *label, \
                            vtype (*f) (const vtype, const int), \
                            stype (*g) (const stype, const int), \
                            const stype *vx, const int *ve, \
                            const size_t n, const stype prec) \
{ \
  stype x[lanes], f0[lanes] JB_ALIGNED; \
  size_t i, j; \
  for (i = 0; i < n; i += (lanes)) \
    { \
      const int e = ve[i]; \
      for (j = 0; j < (lanes); ++j) \
        x[j] = vx[i + j]; \
      store (f0, f (load (x), e)); \
      for (j = 0; j < (lanes); ++j) \
        { \
          const stype g0 = g (x[j], e); \
          if (!check_##sfx (x[j], f0[j], g0, prec)) \
            { \
              printf ("FAIL %ux%s %s: x=" FMT_##sfx " e=%d f=" FMT_##sfx \
                      " g=" FMT_##sfx "\n", \
                      (unsigned int) (lanes), #sfx, label, \
                      x[j], e, f0[j], g0); \
              return 0; \
            } \
        } \
    } \
  return 1; \
} \
\
int \
check_int_##lanes##x##sfx (const char *label, \
                           vtype (*f) (INT_FN_PTR (vtype, ), \
                                       const vtype, const vtype), \
                           INT_FN_PTR (vtype, fn_pol), \
                           const stype *vx1, const stype *vx2, \
                           const size_t n, const stype prec) \
{ \
  stype x1[lanes], x2[lanes], f0[lanes] JB_ALIGNED; \
  size_t i, j; \
  const int p1 = 2 * JBM_INTEGRAL_GAUSS_N; \
  for (i = 0; i < n; i += (lanes)) \
    { \
      for (j = 0; j < (lanes); ++j) \
        { \
          x1[j] = vx1[i + j]; \
          x2[j] = vx2[i + j]; \
        } \
      store (f0, f (fn_pol, load (x1), load (x2))); \
      for (j = 0; j < (lanes); ++j) \
        { \
          const stype g0 = (jbm_##sfx##_pown (x2[j], p1) \
                            - jbm_##sfx##_pown (x1[j], p1)) / (stype) p1; \
          if (!check_##sfx (x1[j], f0[j], g0, prec)) \
            { \
              printf ("FAIL %ux%s %s: x1=" FMT_##sfx " x2=" FMT_##sfx \
                      " f=" FMT_##sfx " g=" FMT_##sfx "\n", \
                      (unsigned int) (lanes), #sfx, label, \
                      x1[j], x2[j], f0[j], g0); \
              return 0; \
            } \
        } \
    } \
  return 1; \
}

#define N_ELEMENTS(a) (sizeof (a) / sizeof ((a)[0]))

#define SUITE_CAT2(a, b, c) a##b##c
#define SUITE_CAT(a, b, c) SUITE_CAT2 (a, b, c)
#define SUITE_JBM(n, type, name) SUITE_CAT (jbm_, LANE_##n, type##_##name)
#define SUITE_CHK(arity, n, type) SUITE_CAT (check_##arity##_, LANE_##n, type)
#define SUITE_TUNI(n, type) SUITE_CAT (test_uni_, LANE_##n, type)
#define SUITE_TLOG(n, type) SUITE_CAT (test_, LANE_##n, type##_log)
#define SUITE_TLOGN(n, type) SUITE_CAT (test_logn_, LANE_##n, type)

#define EDGE_SUITE(TYPE, N, SUF, D) \
  do \
    { \
      if (VLMAX_##TYPE < (size_t) (N)) \
        break; \
      if ((N) == 1) \
        printf ("Checking %d bits functions\n", BITS_##TYPE); \
      else \
        printf ("Checking %dx%d bits functions\n", (N), BITS_##TYPE); \
      if (!SUITE_CHK (1, N, TYPE) ("opposite", SUITE_JBM (N, TYPE, opposite), \
                                   jbm_##TYPE##_opposite, cbrt_##D##v, \
                                   N_ELEMENTS (cbrt_##D##v), \
                                   TOL_BASE_##TYPE)) \
        return 1; \
      if (!SUITE_CHK (1, N, TYPE) ("reciprocal", \
                                   SUITE_JBM (N, TYPE, reciprocal), \
                                   jbm_##TYPE##_reciprocal, cbrt_##D##v, \
                                   N_ELEMENTS (cbrt_##D##v), \
                                   TOL_BASE_##TYPE)) \
        return 1; \
      if (!SUITE_CHK (1, N, TYPE) ("dbl", SUITE_JBM (N, TYPE, dbl), \
                                   jbm_##TYPE##_dbl, cbrt_##D##v, \
                                   N_ELEMENTS (cbrt_##D##v), \
                                   TOL_BASE_##TYPE)) \
        return 1; \
      if (!SUITE_CHK (1, N, TYPE) ("sqr", SUITE_JBM (N, TYPE, sqr), \
                                   jbm_##TYPE##_sqr, cbrt_##D##v, \
                                   N_ELEMENTS (cbrt_##D##v), \
                                   TOL_BASE_##TYPE)) \
        return 1; \
      if (!SUITE_CHK (1, N, TYPE) ("abs", SUITE_JBM (N, TYPE, abs), fabs##SUF, \
                                   cbrt_##D##v, N_ELEMENTS (cbrt_##D##v), \
                                   TOL_BASE_##TYPE)) \
        return 1; \
      if (!SUITE_CHK (1, N, TYPE) ("sign", SUITE_JBM (N, TYPE, sign), \
                                   jbm_##TYPE##_sign, cbrt_##D##v, \
                                   N_ELEMENTS (cbrt_##D##v), \
                                   TOL_BASE_##TYPE)) \
        return 1; \
      if (!SUITE_CHK (2, N, TYPE) ("copysign", SUITE_JBM (N, TYPE, copysign), \
                                   copysign##SUF, copysign_##D##x, \
                                   copysign_##D##y, \
                                   N_ELEMENTS (copysign_##D##x), \
                                   TOL_BASE_##TYPE)) \
        return 1; \
      if (!SUITE_CHK (2, N, TYPE) ("modmin", SUITE_JBM (N, TYPE, modmin), \
                                   jbm_##TYPE##_modmin, modmin_##D##a, \
                                   modmin_##D##b, N_ELEMENTS (modmin_##D##a), \
                                   TOL_BASE_##TYPE)) \
        return 1; \
      if (!SUITE_CHK (2, N, TYPE) ("hypot", SUITE_JBM (N, TYPE, hypot), \
                                   hypot##SUF, hypot_##D##x, hypot_##D##y, \
                                   N_ELEMENTS (hypot_##D##x), \
                                   TOL_BASE_##TYPE)) \
        return 1; \
      if (!SUITE_CHK (2, N, TYPE) ("mod", SUITE_JBM (N, TYPE, mod), fmod##SUF, \
                                   mod_##D##x, mod_##D##y, \
                                   N_ELEMENTS (mod_##D##x), TOL_BASE_##TYPE)) \
        return 1; \
      if (!SUITE_CHK (1, N, TYPE) ("cbrt", SUITE_JBM (N, TYPE, cbrt), \
                                   cbrt##SUF, cbrt_##D##v, \
                                   N_ELEMENTS (cbrt_##D##v), \
                                   TOL_BASE_##TYPE)) \
        return 1; \
      if (!SUITE_CHK (1, N, TYPE) ("exp2", SUITE_JBM (N, TYPE, exp2), \
                                   exp2##SUF, exp2_##D##v, \
                                   N_ELEMENTS (exp2_##D##v), \
                                   TOL_BASE_##TYPE)) \
        return 1; \
      if (!SUITE_CHK (1, N, TYPE) ("exp", SUITE_JBM (N, TYPE, exp), exp##SUF, \
                                   exp_##D##v, N_ELEMENTS (exp_##D##v), \
                                   TOL_EXP_##TYPE)) \
        return 1; \
      if (!SUITE_CHK (1, N, TYPE) ("exp10", SUITE_JBM (N, TYPE, exp10), \
                                   exp10##SUF, exp10_##D##v, \
                                   N_ELEMENTS (exp10_##D##v), \
                                   TOL_EXP10_##TYPE)) \
        return 1; \
      if (!SUITE_CHK (1, N, TYPE) ("expm1", SUITE_JBM (N, TYPE, expm1), \
                                   expm1##SUF, expm1_##D##v, \
                                   N_ELEMENTS (expm1_##D##v), \
                                   TOL_EXP_##TYPE)) \
        return 1; \
      if (!SUITE_CHK (1, N, TYPE) ("log2", SUITE_JBM (N, TYPE, log2), \
                                   log2##SUF, log_##D##v, \
                                   N_ELEMENTS (log_##D##v), TOL_BASE_##TYPE)) \
        return 1; \
      if (!SUITE_CHK (1, N, TYPE) ("log", SUITE_JBM (N, TYPE, log), log##SUF, \
                                   log_##D##v, N_ELEMENTS (log_##D##v), \
                                   TOL_BASE_##TYPE)) \
        return 1; \
      if (!SUITE_CHK (1, N, TYPE) ("log10", SUITE_JBM (N, TYPE, log10), \
                                   log10##SUF, log_##D##v, \
                                   N_ELEMENTS (log_##D##v), TOL_BASE_##TYPE)) \
        return 1; \
      if (!SUITE_CHK (1, N, TYPE) ("log2p1", SUITE_JBM (N, TYPE, log2p1), \
                                   log2p1##SUF, logp1_##D##v, \
                                   N_ELEMENTS (logp1_##D##v), \
                                   TOL_BASE_##TYPE)) \
        return 1; \
      if (!SUITE_CHK (1, N, TYPE) ("log1p", SUITE_JBM (N, TYPE, log1p), \
                                   log1p##SUF, logp1_##D##v, \
                                   N_ELEMENTS (logp1_##D##v), \
                                   TOL_BASE_##TYPE)) \
        return 1; \
      if (!SUITE_CHK (1, N, TYPE) ("log10p1", SUITE_JBM (N, TYPE, log10p1), \
                                   log10p1##SUF, logp1_##D##v, \
                                   N_ELEMENTS (logp1_##D##v), \
                                   TOL_BASE_##TYPE)) \
        return 1; \
      if (!SUITE_CAT (check_pown_, LANE_##N, TYPE) ("pown", \
                                                    SUITE_JBM (N, TYPE, pown), \
                                                    jbm_##TYPE##_pown, \
                                                    pown_##D##x, pown_##D##e, \
                                                    N_ELEMENTS (pown_##D##x), \
                                                    TOL_POW_##TYPE)) \
        return 1; \
      if (!SUITE_CHK (2, N, TYPE) ("pow", SUITE_JBM (N, TYPE, pow), pow##SUF, \
                                   pow_##D##x, pow_##D##y, \
                                   N_ELEMENTS (pow_##D##x), TOL_POW_##TYPE)) \
        return 1; \
      if (!SUITE_CHK (1, N, TYPE) ("sin", SUITE_JBM (N, TYPE, sin), sin##SUF, \
                                   trig_##D##v, N_ELEMENTS (trig_##D##v), \
                                   TOL_BASE_##TYPE)) \
        return 1; \
      if (!SUITE_CHK (1, N, TYPE) ("cos", SUITE_JBM (N, TYPE, cos), cos##SUF, \
                                   trig_##D##v, N_ELEMENTS (trig_##D##v), \
                                   TOL_BASE_##TYPE)) \
        return 1; \
      if (!SUITE_CHK (1, N, TYPE) ("tan", SUITE_JBM (N, TYPE, tan), tan##SUF, \
                                   tan_##D##v, N_ELEMENTS (tan_##D##v), \
                                   TOL_BASE_##TYPE)) \
        return 1; \
      if (!SUITE_CHK (1, N, TYPE) ("sin_sp", SUITE_JBM (N, TYPE, sin), \
                                   sin##SUF, trig_##D##sp, \
                                   N_ELEMENTS (trig_##D##sp), \
                                   TOL_BASE_##TYPE)) \
        return 1; \
      if (!SUITE_CHK (1, N, TYPE) ("cos_sp", SUITE_JBM (N, TYPE, cos), \
                                   cos##SUF, trig_##D##sp, \
                                   N_ELEMENTS (trig_##D##sp), \
                                   TOL_BASE_##TYPE)) \
        return 1; \
      if (!SUITE_CHK (1, N, TYPE) ("tan_sp", SUITE_JBM (N, TYPE, tan), \
                                   tan##SUF, trig_##D##sp, \
                                   N_ELEMENTS (trig_##D##sp), \
                                   TOL_BASE_##TYPE)) \
        return 1; \
      if (!SUITE_CHK (1, N, TYPE) ("atan", SUITE_JBM (N, TYPE, atan), \
                                   atan##SUF, atan_##D##v, \
                                   N_ELEMENTS (atan_##D##v), \
                                   TOL_BASE_##TYPE)) \
        return 1; \
      if (!SUITE_CHK (2, N, TYPE) ("atan2", SUITE_JBM (N, TYPE, atan2), \
                                   atan2##SUF, atan2_##D##y, atan2_##D##x, \
                                   N_ELEMENTS (atan2_##D##y), \
                                   TOL_BASE_##TYPE)) \
        return 1; \
      if (!SUITE_CHK (1, N, TYPE) ("asin", SUITE_JBM (N, TYPE, asin), \
                                   asin##SUF, arc_##D##v, \
                                   N_ELEMENTS (arc_##D##v), TOL_ARC_##TYPE)) \
        return 1; \
      if (!SUITE_CHK (1, N, TYPE) ("acos", SUITE_JBM (N, TYPE, acos), \
                                   acos##SUF, arc_##D##v, \
                                   N_ELEMENTS (arc_##D##v), TOL_ARC_##TYPE)) \
        return 1; \
      if (!SUITE_CHK (1, N, TYPE) ("sinh", SUITE_JBM (N, TYPE, sinh), \
                                   sinh##SUF, hyp_##D##v, \
                                   N_ELEMENTS (hyp_##D##v), TOL_HYP_##TYPE)) \
        return 1; \
      if (!SUITE_CHK (1, N, TYPE) ("cosh", SUITE_JBM (N, TYPE, cosh), \
                                   cosh##SUF, hyp_##D##v, \
                                   N_ELEMENTS (hyp_##D##v), TOL_HYP_##TYPE)) \
        return 1; \
      if (!SUITE_CHK (1, N, TYPE) ("tanh", SUITE_JBM (N, TYPE, tanh), \
                                   tanh##SUF, hyp_##D##v, \
                                   N_ELEMENTS (hyp_##D##v), TOL_BASE_##TYPE)) \
        return 1; \
      if (!SUITE_CHK (1, N, TYPE) ("asinh", SUITE_JBM (N, TYPE, asinh), \
                                   asinh##SUF, asinh_##D##v, \
                                   N_ELEMENTS (asinh_##D##v), \
                                   TOL_BASE_##TYPE)) \
        return 1; \
      if (!SUITE_CHK (1, N, TYPE) ("acosh", SUITE_JBM (N, TYPE, acosh), \
                                   acosh##SUF, acosh_##D##v, \
                                   N_ELEMENTS (acosh_##D##v), \
                                   TOL_BASE_##TYPE)) \
        return 1; \
      if (!SUITE_CHK (1, N, TYPE) ("atanh", SUITE_JBM (N, TYPE, atanh), \
                                   atanh##SUF, atanh_##D##v, \
                                   N_ELEMENTS (atanh_##D##v), \
                                   TOL_BASE_##TYPE)) \
        return 1; \
      if (!SUITE_CHK (1, N, TYPE) ("erf", SUITE_JBM (N, TYPE, erf), erf##SUF, \
                                   erf_##D##v, N_ELEMENTS (erf_##D##v), \
                                   TOL_BASE_##TYPE)) \
        return 1; \
      if (!SUITE_CHK (1, N, TYPE) ("erfc", SUITE_JBM (N, TYPE, erfc), \
                                   erfc##SUF, erf_##D##v, \
                                   N_ELEMENTS (erf_##D##v), TOL_BASE_##TYPE)) \
        return 1; \
      if (!SUITE_CHK (5, N, TYPE) ("solve_quadratic", \
                                   SUITE_JBM (N, TYPE, solve_quadratic), \
                                   jbm_##TYPE##_solve_quadratic, eq_##D##b, \
                                   eq_##D##c, eq_##D##d, eq_##D##x1, \
                                   eq_##D##x2, N_ELEMENTS (eq_##D##b), \
                                   TOL_BASE_##TYPE)) \
        return 1; \
      if (!SUITE_CHK (6, N, TYPE) ("solve_cubic", \
                                   SUITE_JBM (N, TYPE, solve_cubic), \
                                   jbm_##TYPE##_solve_cubic, eq_##D##a, \
                                   eq_##D##b, eq_##D##c, eq_##D##d, \
                                   eq_##D##x1, eq_##D##x2, \
                                   N_ELEMENTS (eq_##D##a), TOL_POW_##TYPE)) \
        return 1; \
      if (!SUITE_CHK (2, N, TYPE) ("flux_limiter_total", \
                                   SUITE_JBM (N, TYPE, flux_limiter_total), \
                                   jbm_##TYPE##_flux_limiter_total, \
                                   flim_##D##d1, flim_##D##d2, \
                                   N_ELEMENTS (flim_##D##d1), \
                                   TOL_BASE_##TYPE)) \
        return 1; \
      if (!SUITE_CHK (2, N, TYPE) ("flux_limiter_null", \
                                   SUITE_JBM (N, TYPE, flux_limiter_null), \
                                   jbm_##TYPE##_flux_limiter_null, \
                                   flim_##D##d1, flim_##D##d2, \
                                   N_ELEMENTS (flim_##D##d1), \
                                   TOL_BASE_##TYPE)) \
        return 1; \
      if (!SUITE_CHK (2, N, TYPE) ("flux_limiter_centred", \
                                   SUITE_JBM (N, TYPE, flux_limiter_centred), \
                                   jbm_##TYPE##_flux_limiter_centred, \
                                   flim_##D##d1, flim_##D##d2, \
                                   N_ELEMENTS (flim_##D##d1), \
                                   TOL_BASE_##TYPE)) \
        return 1; \
      if (!SUITE_CHK (2, N, TYPE) ("flux_limiter_superbee", \
                                   SUITE_JBM (N, TYPE, flux_limiter_superbee), \
                                   jbm_##TYPE##_flux_limiter_superbee, \
                                   flim_##D##d1, flim_##D##d2, \
                                   N_ELEMENTS (flim_##D##d1), \
                                   TOL_BASE_##TYPE)) \
        return 1; \
      if (!SUITE_CHK (2, N, TYPE) ("flux_limiter_minmod", \
                                   SUITE_JBM (N, TYPE, flux_limiter_minmod), \
                                   jbm_##TYPE##_flux_limiter_minmod, \
                                   flim_##D##d1, flim_##D##d2, \
                                   N_ELEMENTS (flim_##D##d1), \
                                   TOL_BASE_##TYPE)) \
        return 1; \
      if (!SUITE_CHK (2, N, TYPE) ("flux_limiter_VanLeer", \
                                   SUITE_JBM (N, TYPE, flux_limiter_VanLeer), \
                                   jbm_##TYPE##_flux_limiter_VanLeer, \
                                   flim_##D##d1, flim_##D##d2, \
                                   N_ELEMENTS (flim_##D##d1), \
                                   TOL_BASE_##TYPE)) \
        return 1; \
      if (!SUITE_CHK (2, N, TYPE) ("flux_limiter_VanAlbada", \
                                   SUITE_JBM (N, TYPE, \
                                              flux_limiter_VanAlbada), \
                                   jbm_##TYPE##_flux_limiter_VanAlbada, \
                                   flim_##D##d1, flim_##D##d2, \
                                   N_ELEMENTS (flim_##D##d1), \
                                   TOL_BASE_##TYPE)) \
        return 1; \
      if (!SUITE_CHK (2, N, TYPE) ("flux_limiter_minsuper", \
                                   SUITE_JBM (N, TYPE, flux_limiter_minsuper), \
                                   jbm_##TYPE##_flux_limiter_minsuper, \
                                   flim_##D##d1, flim_##D##d2, \
                                   N_ELEMENTS (flim_##D##d1), \
                                   TOL_BASE_##TYPE)) \
        return 1; \
      if (!SUITE_CHK (2, N, TYPE) ("flux_limiter_supermin", \
                                   SUITE_JBM (N, TYPE, flux_limiter_supermin), \
                                   jbm_##TYPE##_flux_limiter_supermin, \
                                   flim_##D##d1, flim_##D##d2, \
                                   N_ELEMENTS (flim_##D##d1), \
                                   TOL_BASE_##TYPE)) \
        return 1; \
      if (!SUITE_CHK (2, N, TYPE) ("flux_limiter_monotonized_central", \
                                   SUITE_JBM (N, TYPE, \
                                              flux_limiter_monotonized_central), \
                                   jbm_##TYPE##_flux_limiter_monotonized_central, \
                                   flim_##D##d1, flim_##D##d2, \
                                   N_ELEMENTS (flim_##D##d1), \
                                   TOL_BASE_##TYPE)) \
        return 1; \
      if (!SUITE_CHK (2, N, TYPE) ("flux_limiter_mean", \
                                   SUITE_JBM (N, TYPE, flux_limiter_mean), \
                                   jbm_##TYPE##_flux_limiter_mean, \
                                   flim_##D##d1, flim_##D##d2, \
                                   N_ELEMENTS (flim_##D##d1), \
                                   TOL_BASE_##TYPE)) \
        return 1; \
      if (!SUITE_CAT (check_int_, LANE_##N, TYPE) ("integral", \
                                                   SUITE_JBM (N, TYPE, \
                                                              integral), \
                                                   SUITE_CAT (gauss_pol_, \
                                                              LANE_##N, TYPE), \
                                                   int_##D##x1, int_##D##x2, \
                                                   N_ELEMENTS (int_##D##x1), \
                                                   TOL_POW_##TYPE)) \
        return 1; \
    } \
  while (0)

#define CHECK_UNI_RANGE(TYPE, N, LABEL, FN, REF, A, B) \
  do \
    { \
      n = SUITE_TUNI (N, TYPE) (FN, REF, A, B); \
      if (n == MAX_ITERATIONS) \
        return 1; \
      printf ("check %s: OK(%u)\n", LABEL, n); \
    } \
  while (0)

#define CHECK_LOG_RANGE(TYPE, N, LABEL, FN, REF) \
  do \
    { \
      n = SUITE_TLOG (N, TYPE) (FN, REF); \
      if (n == MAX_ITERATIONS) \
        return 1; \
      printf ("check %s: OK(%u)\n", LABEL, n); \
    } \
  while (0)

#define CHECK_LOGN_RANGE(TYPE, N, LABEL, FN, REF) \
  do \
    { \
      n = SUITE_TLOGN (N, TYPE) (FN, REF, ONE_##TYPE); \
      if (n == MAX_ITERATIONS) \
        return 1; \
      printf ("check %s: OK(%u)\n", LABEL, n); \
    } \
  while (0)

#define RANGE_SUITE(TYPE, N, SUF) \
  do \
    { \
      if (VLMAX_##TYPE < (size_t) (N)) \
        break; \
      if ((N) == 1) \
        printf ("Checking %d bits range functions\n", BITS_##TYPE); \
      else \
        printf ("Checking %dx%d bits range functions\n", (N), BITS_##TYPE); \
      CHECK_LOG_RANGE (TYPE, N, "abs", SUITE_JBM (N, TYPE, abs), fabs##SUF); \
      CHECK_LOG_RANGE (TYPE, N, "cbrt_log", SUITE_JBM (N, TYPE, cbrt), \
                       cbrt##SUF); \
      CHECK_UNI_RANGE (TYPE, N, "cbrt", SUITE_JBM (N, TYPE, cbrt), \
                       cbrt##SUF, MONE_##TYPE, ONE_##TYPE); \
      CHECK_LOG_RANGE (TYPE, N, "exp2", SUITE_JBM (N, TYPE, exp2), \
                       exp2##SUF); \
      CHECK_LOG_RANGE (TYPE, N, "exp", SUITE_JBM (N, TYPE, exp), exp##SUF); \
      CHECK_LOG_RANGE (TYPE, N, "exp10", SUITE_JBM (N, TYPE, exp10), \
                       exp10##SUF); \
      CHECK_LOG_RANGE (TYPE, N, "expm1", SUITE_JBM (N, TYPE, expm1), \
                       expm1##SUF); \
      CHECK_LOGN_RANGE (TYPE, N, "log2", SUITE_JBM (N, TYPE, log2), \
                        log2##SUF); \
      CHECK_LOGN_RANGE (TYPE, N, "log", SUITE_JBM (N, TYPE, log), log##SUF); \
      CHECK_LOGN_RANGE (TYPE, N, "log10", SUITE_JBM (N, TYPE, log10), \
                        log10##SUF); \
      CHECK_LOG_RANGE (TYPE, N, "log2p1_log", SUITE_JBM (N, TYPE, log2p1), \
                       log2p1##SUF); \
      CHECK_UNI_RANGE (TYPE, N, "log2p1", SUITE_JBM (N, TYPE, log2p1), \
                       log2p1##SUF, LOGP1_MIN_##TYPE, ONE_##TYPE); \
      CHECK_LOG_RANGE (TYPE, N, "log1p_log", SUITE_JBM (N, TYPE, log1p), \
                       log1p##SUF); \
      CHECK_UNI_RANGE (TYPE, N, "log1p", SUITE_JBM (N, TYPE, log1p), \
                       log1p##SUF, LOGP1_MIN_##TYPE, ONE_##TYPE); \
      CHECK_LOG_RANGE (TYPE, N, "log10p1_log", SUITE_JBM (N, TYPE, log10p1), \
                       log10p1##SUF); \
      CHECK_UNI_RANGE (TYPE, N, "log10p1", SUITE_JBM (N, TYPE, log10p1), \
                       log10p1##SUF, LOGP1_MIN_##TYPE, ONE_##TYPE); \
      CHECK_UNI_RANGE (TYPE, N, "sin", SUITE_JBM (N, TYPE, sin), sin##SUF, \
                       PI2_MIN_##TYPE, PI2_MAX_##TYPE); \
      CHECK_UNI_RANGE (TYPE, N, "sin_lg", SUITE_JBM (N, TYPE, sin), sin##SUF, \
                       TRIG_LG_MIN_##TYPE, TRIG_LG_MAX_##TYPE); \
      CHECK_UNI_RANGE (TYPE, N, "cos", SUITE_JBM (N, TYPE, cos), cos##SUF, \
                       PI2_MIN_##TYPE, PI2_MAX_##TYPE); \
      CHECK_UNI_RANGE (TYPE, N, "cos_lg", SUITE_JBM (N, TYPE, cos), cos##SUF, \
                       TRIG_LG_MIN_##TYPE, TRIG_LG_MAX_##TYPE); \
      n = SUITE_TUNI (N, TYPE) (SUITE_JBM (N, TYPE, tan), tan##SUF, \
                                PI2_MIN_##TYPE, PI2_MAX_##TYPE); \
      if (n == MAX_ITERATIONS) \
        printf ("check tan: No\n"); \
      else \
        printf ("check tan: OK(%u)\n", n); \
      CHECK_LOG_RANGE (TYPE, N, "atan", SUITE_JBM (N, TYPE, atan), \
                       atan##SUF); \
      CHECK_UNI_RANGE (TYPE, N, "asin", SUITE_JBM (N, TYPE, asin), asin##SUF, \
                       MONE_##TYPE, ONE_##TYPE); \
      CHECK_UNI_RANGE (TYPE, N, "asin_edge", SUITE_JBM (N, TYPE, asin), \
                       asin##SUF, ARC_EDGE_##TYPE, ONE_##TYPE); \
      CHECK_UNI_RANGE (TYPE, N, "acos", SUITE_JBM (N, TYPE, acos), acos##SUF, \
                       MONE_##TYPE, ONE_##TYPE); \
      CHECK_UNI_RANGE (TYPE, N, "acos_edge", SUITE_JBM (N, TYPE, acos), \
                       acos##SUF, ARC_EDGE_##TYPE, ONE_##TYPE); \
      CHECK_LOG_RANGE (TYPE, N, "sinh", SUITE_JBM (N, TYPE, sinh), \
                       sinh##SUF); \
      CHECK_LOG_RANGE (TYPE, N, "cosh", SUITE_JBM (N, TYPE, cosh), \
                       cosh##SUF); \
      CHECK_LOG_RANGE (TYPE, N, "tanh", SUITE_JBM (N, TYPE, tanh), \
                       tanh##SUF); \
      CHECK_LOG_RANGE (TYPE, N, "asinh", SUITE_JBM (N, TYPE, asinh), \
                       asinh##SUF); \
      CHECK_UNI_RANGE (TYPE, N, "acosh", SUITE_JBM (N, TYPE, acosh), \
                       acosh##SUF, ONE_##TYPE, ACOSH_MAX_##TYPE); \
      CHECK_UNI_RANGE (TYPE, N, "atanh", SUITE_JBM (N, TYPE, atanh), \
                       atanh##SUF, -ATANH_LIM_##TYPE, ATANH_LIM_##TYPE); \
      CHECK_UNI_RANGE (TYPE, N, "erf", SUITE_JBM (N, TYPE, erf), erf##SUF, \
                       ERF_ACT_MIN_##TYPE, ERF_ACT_MAX_##TYPE); \
      CHECK_LOG_RANGE (TYPE, N, "erf_log", SUITE_JBM (N, TYPE, erf), \
                       erf##SUF); \
      CHECK_UNI_RANGE (TYPE, N, "erfc", SUITE_JBM (N, TYPE, erfc), erfc##SUF, \
                       ERF_ACT_MIN_##TYPE, ERF_ACT_MAX_##TYPE); \
      CHECK_LOG_RANGE (TYPE, N, "erfc_log", SUITE_JBM (N, TYPE, erfc), \
                       erfc##SUF); \
    } \
  while (0)

typedef struct
{
  JBFLOAT A, B, C, D, E, F, G, H;
} MatrixFloat;

typedef struct
{
  JBDOUBLE A, B, C, D, E, F, G, H;
} MatrixDouble;

#ifdef __riscv_vector

vfloat32m1_t
set_float32x4_t (const float x0, const float x1, const float x2, const float x3)
{
  float x[4] = { x0, x1, x2, x3 };
  return __riscv_vle32_v_f32m1 (x, 4);
}

vfloat64m1_t
set_float64x2_t (const double x0, const double x1)
{
  double x[2] = { x0, x1 };
  return __riscv_vle64_v_f64m1 (x, 2);
}

vfloat32m1_t
set_float32x8_t (const float x0, const float x1, const float x2, const float x3,
                 const float x4, const float x5, const float x6, const float x7)
{
  float x[8] = { x0, x1, x2, x3, x4, x5, x6, x7 };
  return __riscv_vle32_v_f32m1 (x, 8);
}

vfloat64m1_t
set_float64x4_t (const double x0, const double x1, const double x2,
                 const double x3)
{
  double x[4] = { x0, x1, x2, x3 };
  return __riscv_vle64_v_f64m1 (x, 4);
}

#elifdef __ARM_NEON

float32x4_t
set_float32x4_t (const float x3, const float x2, const float x1, const float x0)
{
  return (float32x4_t)
  {
  x0, x1, x2, x3};
}

float64x2_t
set_float64x2_t (const double x1, const double x0)
{
  return (float64x2_t)
  {
  x0, x1};
}

#endif

const JBFLOAT pf[15] = {
  (JBFLOAT) JBM_F128 (1.), (JBFLOAT) JBM_F128 (2.), (JBFLOAT) JBM_F128 (4.),
  (JBFLOAT) JBM_F128 (8.), (JBFLOAT) JBM_F128 (16.), (JBFLOAT) JBM_F128 (32.),
  (JBFLOAT) JBM_F128 (64.), (JBFLOAT) JBM_F128 (128.),
  (JBFLOAT) JBM_F128 (256.), (JBFLOAT) JBM_F128 (512.),
  (JBFLOAT) JBM_F128 (1024.), (JBFLOAT) JBM_F128 (2048.),
  (JBFLOAT) JBM_F128 (4096.), (JBFLOAT) JBM_F128 (8192.),
  (JBFLOAT) JBM_F128 (16384.)
};

JBFLOAT mxf[] = {
  (JBFLOAT) JBM_F128 (1.), (JBFLOAT) JBM_F128 (3.), (JBFLOAT) JBM_F128 (2.),
  (JBFLOAT) JBM_F128 (1.), (JBFLOAT) JBM_F128 (18.), (JBFLOAT) JBM_F128 (2.),
  (JBFLOAT) JBM_F128 (4.), (JBFLOAT) JBM_F128 (8.), (JBFLOAT) JBM_F128 (0.),
  (JBFLOAT) JBM_F128 (18.), (JBFLOAT) JBM_F128 (3.),
  (JBFLOAT) JBM_F128 (-1.), (JBFLOAT) JBM_F128 (4.), (JBFLOAT) JBM_F128 (2.),
  (JBFLOAT) JBM_F128 (4.), (JBFLOAT) JBM_F128 (4.), (JBFLOAT) JBM_F128 (0.),
  (JBFLOAT) JBM_F128 (3.), (JBFLOAT) JBM_F128 (1.), (JBFLOAT) JBM_F128 (11.)
};

const JBFLOAT myf[] = {
  (JBFLOAT) JBM_F128 (3.), (JBFLOAT) JBM_F128 (5.),
  (JBFLOAT) JBM_F128 (-1.), (JBFLOAT) JBM_F128 (2.)
};

JBFLOAT Cf[] = {
  (JBFLOAT) JBM_F128 (1.), (JBFLOAT) JBM_F128 (-1.),
  (JBFLOAT) JBM_F128 (-1.)
};

JBFLOAT Df[] = {
  (JBFLOAT) JBM_F128 (2.), (JBFLOAT) JBM_F128 (2.), (JBFLOAT) JBM_F128 (2.),
  (JBFLOAT) JBM_F128 (1.)
};

JBFLOAT Ef[] = {
  (JBFLOAT) JBM_F128 (1.), (JBFLOAT) JBM_F128 (1.),
  (JBFLOAT) JBM_F128 (-1.)
};

JBFLOAT Hf[] = {
  (JBFLOAT) JBM_F128 (5.), (JBFLOAT) JBM_F128 (9.),
  (JBFLOAT) JBM_F128 (-7.), (JBFLOAT) JBM_F128 (6.)
};

JBFLOAT Czf[] = {
  (JBFLOAT) JBM_F128 (1.), (JBFLOAT) JBM_F128 (-1.),
  (JBFLOAT) JBM_F128 (0.), (JBFLOAT) JBM_F128 (1.)
};

JBFLOAT Dzf[] = {
  (JBFLOAT) JBM_F128 (2.), (JBFLOAT) JBM_F128 (2.), (JBFLOAT) JBM_F128 (0.),
  (JBFLOAT) JBM_F128 (2.), (JBFLOAT) JBM_F128 (1.)
};

JBFLOAT Ezf[] = {
  (JBFLOAT) JBM_F128 (1.), (JBFLOAT) JBM_F128 (0.), (JBFLOAT) JBM_F128 (1.),
  (JBFLOAT) JBM_F128 (-1.)
};

JBFLOAT Hzf[] = {
  (JBFLOAT) JBM_F128 (5.), (JBFLOAT) JBM_F128 (7.),
  (JBFLOAT) JBM_F128 (-1.), (JBFLOAT) JBM_F128 (-4.),
  (JBFLOAT) JBM_F128 (6.)
};

JBFLOAT Cpf[] = {
  (JBFLOAT) JBM_F128 (1.), (JBFLOAT) JBM_F128 (-1.),
  (JBFLOAT) JBM_F128 (-1.)
};

JBFLOAT Dpf[] = {
  (JBFLOAT) JBM_F128 (2.), (JBFLOAT) JBM_F128 (2.), (JBFLOAT) JBM_F128 (2.),
  (JBFLOAT) JBM_F128 (1.)
};

JBFLOAT Epf[] = {
  (JBFLOAT) JBM_F128 (1.), (JBFLOAT) JBM_F128 (1.),
  (JBFLOAT) JBM_F128 (-1.)
};

JBFLOAT Bpf[] = { (JBFLOAT) JBM_F128 (1.), (JBFLOAT) JBM_F128 (-1.) };

JBFLOAT Fpf[] = { (JBFLOAT) JBM_F128 (-1.), (JBFLOAT) JBM_F128 (1.) };

JBFLOAT Hpf[] = {
  (JBFLOAT) JBM_F128 (3.), (JBFLOAT) JBM_F128 (17.),
  (JBFLOAT) JBM_F128 (-6.), (JBFLOAT) JBM_F128 (3.)
};

JBFLOAT Cpzf[] = {
  (JBFLOAT) JBM_F128 (1.), (JBFLOAT) JBM_F128 (-1.),
  (JBFLOAT) JBM_F128 (0.), (JBFLOAT) JBM_F128 (-1.)
};

JBFLOAT Dpzf[] = {
  (JBFLOAT) JBM_F128 (2.), (JBFLOAT) JBM_F128 (2.), (JBFLOAT) JBM_F128 (0.),
  (JBFLOAT) JBM_F128 (2.), (JBFLOAT) JBM_F128 (1.)
};

JBFLOAT Epzf[] = {
  (JBFLOAT) JBM_F128 (1.), (JBFLOAT) JBM_F128 (0.), (JBFLOAT) JBM_F128 (1.),
  (JBFLOAT) JBM_F128 (-1.)
};

JBFLOAT Bpzf[] = {
  (JBFLOAT) JBM_F128 (1.), (JBFLOAT) JBM_F128 (-1.),
  (JBFLOAT) JBM_F128 (0.)
};

JBFLOAT Fpzf[] = {
  (JBFLOAT) JBM_F128 (0.), (JBFLOAT) JBM_F128 (-1.),
  (JBFLOAT) JBM_F128 (1.)
};

JBFLOAT Hpzf[] = {
  (JBFLOAT) JBM_F128 (5.), (JBFLOAT) JBM_F128 (5.), (JBFLOAT) JBM_F128 (8.),
  (JBFLOAT) JBM_F128 (-7.), (JBFLOAT) JBM_F128 (6.)
};

const JBFLOAT rmlfx[] = {
  (JBFLOAT) JBM_F128 (0.), (JBFLOAT) JBM_F128 (0.), (JBFLOAT) JBM_F128 (0.),
  (JBFLOAT) JBM_F128 (0.), (JBFLOAT) JBM_F128 (0.), (JBFLOAT) JBM_F128 (0.),
  (JBFLOAT) JBM_F128 (1.), (JBFLOAT) JBM_F128 (1.), (JBFLOAT) JBM_F128 (1.),
  (JBFLOAT) JBM_F128 (1.), (JBFLOAT) JBM_F128 (1.), (JBFLOAT) JBM_F128 (1.),
  (JBFLOAT) JBM_F128 (2.), (JBFLOAT) JBM_F128 (2.), (JBFLOAT) JBM_F128 (2.),
  (JBFLOAT) JBM_F128 (2.), (JBFLOAT) JBM_F128 (2.), (JBFLOAT) JBM_F128 (2.),
  (JBFLOAT) JBM_F128 (3.), (JBFLOAT) JBM_F128 (3.), (JBFLOAT) JBM_F128 (3.),
  (JBFLOAT) JBM_F128 (3.), (JBFLOAT) JBM_F128 (3.), (JBFLOAT) JBM_F128 (3.),
  (JBFLOAT) JBM_F128 (4.), (JBFLOAT) JBM_F128 (4.), (JBFLOAT) JBM_F128 (4.),
  (JBFLOAT) JBM_F128 (4.), (JBFLOAT) JBM_F128 (4.), (JBFLOAT) JBM_F128 (4.),
  (JBFLOAT) JBM_F128 (5.), (JBFLOAT) JBM_F128 (5.), (JBFLOAT) JBM_F128 (5.),
  (JBFLOAT) JBM_F128 (5.), (JBFLOAT) JBM_F128 (5.), (JBFLOAT) JBM_F128 (5.)
};

const JBFLOAT rmlfy[] = {
  (JBFLOAT) JBM_F128 (0.), (JBFLOAT) JBM_F128 (1.), (JBFLOAT) JBM_F128 (2.),
  (JBFLOAT) JBM_F128 (3.), (JBFLOAT) JBM_F128 (4.), (JBFLOAT) JBM_F128 (5.),
  (JBFLOAT) JBM_F128 (0.), (JBFLOAT) JBM_F128 (1.), (JBFLOAT) JBM_F128 (2.),
  (JBFLOAT) JBM_F128 (3.), (JBFLOAT) JBM_F128 (4.), (JBFLOAT) JBM_F128 (5.),
  (JBFLOAT) JBM_F128 (0.), (JBFLOAT) JBM_F128 (1.), (JBFLOAT) JBM_F128 (2.),
  (JBFLOAT) JBM_F128 (3.), (JBFLOAT) JBM_F128 (4.), (JBFLOAT) JBM_F128 (5.),
  (JBFLOAT) JBM_F128 (0.), (JBFLOAT) JBM_F128 (1.), (JBFLOAT) JBM_F128 (2.),
  (JBFLOAT) JBM_F128 (3.), (JBFLOAT) JBM_F128 (4.), (JBFLOAT) JBM_F128 (5.),
  (JBFLOAT) JBM_F128 (0.), (JBFLOAT) JBM_F128 (1.), (JBFLOAT) JBM_F128 (2.),
  (JBFLOAT) JBM_F128 (3.), (JBFLOAT) JBM_F128 (4.), (JBFLOAT) JBM_F128 (5.),
  (JBFLOAT) JBM_F128 (0.), (JBFLOAT) JBM_F128 (1.), (JBFLOAT) JBM_F128 (2.),
  (JBFLOAT) JBM_F128 (3.), (JBFLOAT) JBM_F128 (4.), (JBFLOAT) JBM_F128 (5.)
};

const JBFLOAT rmlff1[] = {
  (JBFLOAT) JBM_F128 (0.), (JBFLOAT) JBM_F128 (1.), (JBFLOAT) JBM_F128 (2.),
  (JBFLOAT) JBM_F128 (3.), (JBFLOAT) JBM_F128 (4.), (JBFLOAT) JBM_F128 (5.),
  (JBFLOAT) JBM_F128 (1.), (JBFLOAT) JBM_F128 (2.), (JBFLOAT) JBM_F128 (3.),
  (JBFLOAT) JBM_F128 (4.), (JBFLOAT) JBM_F128 (5.), (JBFLOAT) JBM_F128 (6.),
  (JBFLOAT) JBM_F128 (2.), (JBFLOAT) JBM_F128 (3.), (JBFLOAT) JBM_F128 (4.),
  (JBFLOAT) JBM_F128 (5.), (JBFLOAT) JBM_F128 (6.), (JBFLOAT) JBM_F128 (7.),
  (JBFLOAT) JBM_F128 (3.), (JBFLOAT) JBM_F128 (4.), (JBFLOAT) JBM_F128 (5.),
  (JBFLOAT) JBM_F128 (6.), (JBFLOAT) JBM_F128 (7.), (JBFLOAT) JBM_F128 (8.),
  (JBFLOAT) JBM_F128 (4.), (JBFLOAT) JBM_F128 (5.), (JBFLOAT) JBM_F128 (6.),
  (JBFLOAT) JBM_F128 (7.), (JBFLOAT) JBM_F128 (8.), (JBFLOAT) JBM_F128 (9.),
  (JBFLOAT) JBM_F128 (5.), (JBFLOAT) JBM_F128 (6.), (JBFLOAT) JBM_F128 (7.),
  (JBFLOAT) JBM_F128 (8.), (JBFLOAT) JBM_F128 (9.), (JBFLOAT) JBM_F128 (10.)
};

const JBFLOAT rmlff2[] = {
  (JBFLOAT) JBM_F128 (10.), (JBFLOAT) JBM_F128 (12.),
  (JBFLOAT) JBM_F128 (14.), (JBFLOAT) JBM_F128 (16.),
  (JBFLOAT) JBM_F128 (18.), (JBFLOAT) JBM_F128 (20.),
  (JBFLOAT) JBM_F128 (9.), (JBFLOAT) JBM_F128 (11.),
  (JBFLOAT) JBM_F128 (13.), (JBFLOAT) JBM_F128 (15.),
  (JBFLOAT) JBM_F128 (17.), (JBFLOAT) JBM_F128 (19.),
  (JBFLOAT) JBM_F128 (8.), (JBFLOAT) JBM_F128 (10.),
  (JBFLOAT) JBM_F128 (12.), (JBFLOAT) JBM_F128 (14.),
  (JBFLOAT) JBM_F128 (16.), (JBFLOAT) JBM_F128 (18.),
  (JBFLOAT) JBM_F128 (7.), (JBFLOAT) JBM_F128 (9.), (JBFLOAT) JBM_F128 (11.),
  (JBFLOAT) JBM_F128 (13.), (JBFLOAT) JBM_F128 (15.),
  (JBFLOAT) JBM_F128 (17.), (JBFLOAT) JBM_F128 (6.), (JBFLOAT) JBM_F128 (8.),
  (JBFLOAT) JBM_F128 (10.), (JBFLOAT) JBM_F128 (12.),
  (JBFLOAT) JBM_F128 (14.), (JBFLOAT) JBM_F128 (16.),
  (JBFLOAT) JBM_F128 (5.), (JBFLOAT) JBM_F128 (7.), (JBFLOAT) JBM_F128 (9.),
  (JBFLOAT) JBM_F128 (11.), (JBFLOAT) JBM_F128 (13.),
  (JBFLOAT) JBM_F128 (15.)
};

JBFLOAT rmefx[] = {
  (JBFLOAT) JBM_F128 (1.), (JBFLOAT) JBM_F128 (1.), (JBFLOAT) JBM_F128 (1.),
  (JBFLOAT) JBM_F128 (1.), (JBFLOAT) JBM_F128 (1.), (JBFLOAT) JBM_F128 (2.),
  (JBFLOAT) JBM_F128 (2.), (JBFLOAT) JBM_F128 (2.), (JBFLOAT) JBM_F128 (2.),
  (JBFLOAT) JBM_F128 (2.), (JBFLOAT) JBM_F128 (3.), (JBFLOAT) JBM_F128 (3.),
  (JBFLOAT) JBM_F128 (3.), (JBFLOAT) JBM_F128 (3.), (JBFLOAT) JBM_F128 (3.),
  (JBFLOAT) JBM_F128 (4.), (JBFLOAT) JBM_F128 (4.), (JBFLOAT) JBM_F128 (4.),
  (JBFLOAT) JBM_F128 (4.), (JBFLOAT) JBM_F128 (4.), (JBFLOAT) JBM_F128 (5.),
  (JBFLOAT) JBM_F128 (5.), (JBFLOAT) JBM_F128 (5.), (JBFLOAT) JBM_F128 (5.),
  (JBFLOAT) JBM_F128 (5.)
};

JBFLOAT rmefy[] = {
  (JBFLOAT) JBM_F128 (1.), (JBFLOAT) JBM_F128 (2.), (JBFLOAT) JBM_F128 (3.),
  (JBFLOAT) JBM_F128 (4.), (JBFLOAT) JBM_F128 (5.), (JBFLOAT) JBM_F128 (1.),
  (JBFLOAT) JBM_F128 (2.), (JBFLOAT) JBM_F128 (3.), (JBFLOAT) JBM_F128 (4.),
  (JBFLOAT) JBM_F128 (5.), (JBFLOAT) JBM_F128 (1.), (JBFLOAT) JBM_F128 (2.),
  (JBFLOAT) JBM_F128 (3.), (JBFLOAT) JBM_F128 (4.), (JBFLOAT) JBM_F128 (5.),
  (JBFLOAT) JBM_F128 (1.), (JBFLOAT) JBM_F128 (2.), (JBFLOAT) JBM_F128 (3.),
  (JBFLOAT) JBM_F128 (4.), (JBFLOAT) JBM_F128 (5.), (JBFLOAT) JBM_F128 (1.),
  (JBFLOAT) JBM_F128 (2.), (JBFLOAT) JBM_F128 (3.), (JBFLOAT) JBM_F128 (4.),
  (JBFLOAT) JBM_F128 (5.)
};

JBFLOAT rmeff1[] = {
  (JBFLOAT) JBM_F128 (60.), (JBFLOAT) JBM_F128 (30.),
  (JBFLOAT) JBM_F128 (20.), (JBFLOAT) JBM_F128 (15.),
  (JBFLOAT) JBM_F128 (12.), (JBFLOAT) JBM_F128 (120.),
  (JBFLOAT) JBM_F128 (60.), (JBFLOAT) JBM_F128 (40.),
  (JBFLOAT) JBM_F128 (30.), (JBFLOAT) JBM_F128 (24.),
  (JBFLOAT) JBM_F128 (180.), (JBFLOAT) JBM_F128 (90.),
  (JBFLOAT) JBM_F128 (60.), (JBFLOAT) JBM_F128 (45.),
  (JBFLOAT) JBM_F128 (36.), (JBFLOAT) JBM_F128 (240.),
  (JBFLOAT) JBM_F128 (120.), (JBFLOAT) JBM_F128 (80.),
  (JBFLOAT) JBM_F128 (60.), (JBFLOAT) JBM_F128 (48.),
  (JBFLOAT) JBM_F128 (300.), (JBFLOAT) JBM_F128 (150.),
  (JBFLOAT) JBM_F128 (100.), (JBFLOAT) JBM_F128 (75.),
  (JBFLOAT) JBM_F128 (60.)
};

const JBDOUBLE pd[15] = {
  (JBDOUBLE) JBM_F128 (1.), (JBDOUBLE) JBM_F128 (2.),
  (JBDOUBLE) JBM_F128 (4.), (JBDOUBLE) JBM_F128 (8.),
  (JBDOUBLE) JBM_F128 (16.), (JBDOUBLE) JBM_F128 (32.),
  (JBDOUBLE) JBM_F128 (64.), (JBDOUBLE) JBM_F128 (128.),
  (JBDOUBLE) JBM_F128 (256.), (JBDOUBLE) JBM_F128 (512.),
  (JBDOUBLE) JBM_F128 (1024.), (JBDOUBLE) JBM_F128 (2048.),
  (JBDOUBLE) JBM_F128 (4096.), (JBDOUBLE) JBM_F128 (8192.),
  (JBDOUBLE) JBM_F128 (16384.)
};

JBDOUBLE mxd[] = {
  (JBDOUBLE) JBM_F128 (1.), (JBDOUBLE) JBM_F128 (3.),
  (JBDOUBLE) JBM_F128 (2.), (JBDOUBLE) JBM_F128 (1.),
  (JBDOUBLE) JBM_F128 (18.), (JBDOUBLE) JBM_F128 (2.),
  (JBDOUBLE) JBM_F128 (4.), (JBDOUBLE) JBM_F128 (8.),
  (JBDOUBLE) JBM_F128 (0.), (JBDOUBLE) JBM_F128 (18.),
  (JBDOUBLE) JBM_F128 (3.), (JBDOUBLE) JBM_F128 (-1.),
  (JBDOUBLE) JBM_F128 (4.), (JBDOUBLE) JBM_F128 (2.),
  (JBDOUBLE) JBM_F128 (4.), (JBDOUBLE) JBM_F128 (4.),
  (JBDOUBLE) JBM_F128 (0.), (JBDOUBLE) JBM_F128 (3.),
  (JBDOUBLE) JBM_F128 (1.), (JBDOUBLE) JBM_F128 (11.)
};

const JBDOUBLE myd[] = {
  (JBDOUBLE) JBM_F128 (3.), (JBDOUBLE) JBM_F128 (5.),
  (JBDOUBLE) JBM_F128 (-1.), (JBDOUBLE) JBM_F128 (2.)
};

JBDOUBLE Cd[] = {
  (JBDOUBLE) JBM_F128 (1.), (JBDOUBLE) JBM_F128 (-1.),
  (JBDOUBLE) JBM_F128 (-1.)
};

JBDOUBLE Dd[] = {
  (JBDOUBLE) JBM_F128 (2.), (JBDOUBLE) JBM_F128 (2.),
  (JBDOUBLE) JBM_F128 (2.), (JBDOUBLE) JBM_F128 (1.)
};

JBDOUBLE Ed[] = {
  (JBDOUBLE) JBM_F128 (1.), (JBDOUBLE) JBM_F128 (1.),
  (JBDOUBLE) JBM_F128 (-1.)
};

JBDOUBLE Hd[] = {
  (JBDOUBLE) JBM_F128 (5.), (JBDOUBLE) JBM_F128 (9.),
  (JBDOUBLE) JBM_F128 (-7.), (JBDOUBLE) JBM_F128 (6.)
};

JBDOUBLE Czd[] = {
  (JBDOUBLE) JBM_F128 (1.), (JBDOUBLE) JBM_F128 (-1.),
  (JBDOUBLE) JBM_F128 (0.), (JBDOUBLE) JBM_F128 (1.)
};

JBDOUBLE Dzd[] = {
  (JBDOUBLE) JBM_F128 (2.), (JBDOUBLE) JBM_F128 (2.),
  (JBDOUBLE) JBM_F128 (0.), (JBDOUBLE) JBM_F128 (2.),
  (JBDOUBLE) JBM_F128 (1.)
};

JBDOUBLE Ezd[] = {
  (JBDOUBLE) JBM_F128 (1.), (JBDOUBLE) JBM_F128 (0.),
  (JBDOUBLE) JBM_F128 (1.), (JBDOUBLE) JBM_F128 (-1.)
};

JBDOUBLE Hzd[] = {
  (JBDOUBLE) JBM_F128 (5.), (JBDOUBLE) JBM_F128 (7.),
  (JBDOUBLE) JBM_F128 (-1.), (JBDOUBLE) JBM_F128 (-4.),
  (JBDOUBLE) JBM_F128 (6.)
};

JBDOUBLE Cpd[] = {
  (JBDOUBLE) JBM_F128 (1.), (JBDOUBLE) JBM_F128 (-1.),
  (JBDOUBLE) JBM_F128 (-1.)
};

JBDOUBLE Dpd[] = {
  (JBDOUBLE) JBM_F128 (2.), (JBDOUBLE) JBM_F128 (2.),
  (JBDOUBLE) JBM_F128 (2.), (JBDOUBLE) JBM_F128 (1.)
};

JBDOUBLE Epd[] = {
  (JBDOUBLE) JBM_F128 (1.), (JBDOUBLE) JBM_F128 (1.),
  (JBDOUBLE) JBM_F128 (-1.)
};

JBDOUBLE Bpd[] = {
  (JBDOUBLE) JBM_F128 (1.), (JBDOUBLE) JBM_F128 (-1.)
};

JBDOUBLE Fpd[] = {
  (JBDOUBLE) JBM_F128 (-1.), (JBDOUBLE) JBM_F128 (1.)
};

JBDOUBLE Hpd[] = {
  (JBDOUBLE) JBM_F128 (3.), (JBDOUBLE) JBM_F128 (17.),
  (JBDOUBLE) JBM_F128 (-6.), (JBDOUBLE) JBM_F128 (3.)
};

JBDOUBLE Cpzd[] = {
  (JBDOUBLE) JBM_F128 (1.), (JBDOUBLE) JBM_F128 (-1.),
  (JBDOUBLE) JBM_F128 (0.), (JBDOUBLE) JBM_F128 (-1.)
};

JBDOUBLE Dpzd[] = {
  (JBDOUBLE) JBM_F128 (2.), (JBDOUBLE) JBM_F128 (2.),
  (JBDOUBLE) JBM_F128 (0.), (JBDOUBLE) JBM_F128 (2.),
  (JBDOUBLE) JBM_F128 (1.)
};

JBDOUBLE Epzd[] = {
  (JBDOUBLE) JBM_F128 (1.), (JBDOUBLE) JBM_F128 (0.),
  (JBDOUBLE) JBM_F128 (1.), (JBDOUBLE) JBM_F128 (-1.)
};

JBDOUBLE Bpzd[] = {
  (JBDOUBLE) JBM_F128 (1.), (JBDOUBLE) JBM_F128 (-1.),
  (JBDOUBLE) JBM_F128 (0.)
};

JBDOUBLE Fpzd[] = {
  (JBDOUBLE) JBM_F128 (0.), (JBDOUBLE) JBM_F128 (-1.),
  (JBDOUBLE) JBM_F128 (1.)
};

JBDOUBLE Hpzd[] = {
  (JBDOUBLE) JBM_F128 (5.), (JBDOUBLE) JBM_F128 (5.),
  (JBDOUBLE) JBM_F128 (8.), (JBDOUBLE) JBM_F128 (-7.),
  (JBDOUBLE) JBM_F128 (6.)
};

const JBDOUBLE rmldx[] = {
  (JBDOUBLE) JBM_F128 (0.), (JBDOUBLE) JBM_F128 (0.),
  (JBDOUBLE) JBM_F128 (0.), (JBDOUBLE) JBM_F128 (0.),
  (JBDOUBLE) JBM_F128 (0.), (JBDOUBLE) JBM_F128 (0.),
  (JBDOUBLE) JBM_F128 (1.), (JBDOUBLE) JBM_F128 (1.),
  (JBDOUBLE) JBM_F128 (1.), (JBDOUBLE) JBM_F128 (1.),
  (JBDOUBLE) JBM_F128 (1.), (JBDOUBLE) JBM_F128 (1.),
  (JBDOUBLE) JBM_F128 (2.), (JBDOUBLE) JBM_F128 (2.),
  (JBDOUBLE) JBM_F128 (2.), (JBDOUBLE) JBM_F128 (2.),
  (JBDOUBLE) JBM_F128 (2.), (JBDOUBLE) JBM_F128 (2.),
  (JBDOUBLE) JBM_F128 (3.), (JBDOUBLE) JBM_F128 (3.),
  (JBDOUBLE) JBM_F128 (3.), (JBDOUBLE) JBM_F128 (3.),
  (JBDOUBLE) JBM_F128 (3.), (JBDOUBLE) JBM_F128 (3.),
  (JBDOUBLE) JBM_F128 (4.), (JBDOUBLE) JBM_F128 (4.),
  (JBDOUBLE) JBM_F128 (4.), (JBDOUBLE) JBM_F128 (4.),
  (JBDOUBLE) JBM_F128 (4.), (JBDOUBLE) JBM_F128 (4.),
  (JBDOUBLE) JBM_F128 (5.), (JBDOUBLE) JBM_F128 (5.),
  (JBDOUBLE) JBM_F128 (5.), (JBDOUBLE) JBM_F128 (5.),
  (JBDOUBLE) JBM_F128 (5.), (JBDOUBLE) JBM_F128 (5.)
};

const JBDOUBLE rmldy[] = {
  (JBDOUBLE) JBM_F128 (0.), (JBDOUBLE) JBM_F128 (1.),
  (JBDOUBLE) JBM_F128 (2.), (JBDOUBLE) JBM_F128 (3.),
  (JBDOUBLE) JBM_F128 (4.), (JBDOUBLE) JBM_F128 (5.),
  (JBDOUBLE) JBM_F128 (0.), (JBDOUBLE) JBM_F128 (1.),
  (JBDOUBLE) JBM_F128 (2.), (JBDOUBLE) JBM_F128 (3.),
  (JBDOUBLE) JBM_F128 (4.), (JBDOUBLE) JBM_F128 (5.),
  (JBDOUBLE) JBM_F128 (0.), (JBDOUBLE) JBM_F128 (1.),
  (JBDOUBLE) JBM_F128 (2.), (JBDOUBLE) JBM_F128 (3.),
  (JBDOUBLE) JBM_F128 (4.), (JBDOUBLE) JBM_F128 (5.),
  (JBDOUBLE) JBM_F128 (0.), (JBDOUBLE) JBM_F128 (1.),
  (JBDOUBLE) JBM_F128 (2.), (JBDOUBLE) JBM_F128 (3.),
  (JBDOUBLE) JBM_F128 (4.), (JBDOUBLE) JBM_F128 (5.),
  (JBDOUBLE) JBM_F128 (0.), (JBDOUBLE) JBM_F128 (1.),
  (JBDOUBLE) JBM_F128 (2.), (JBDOUBLE) JBM_F128 (3.),
  (JBDOUBLE) JBM_F128 (4.), (JBDOUBLE) JBM_F128 (5.),
  (JBDOUBLE) JBM_F128 (0.), (JBDOUBLE) JBM_F128 (1.),
  (JBDOUBLE) JBM_F128 (2.), (JBDOUBLE) JBM_F128 (3.),
  (JBDOUBLE) JBM_F128 (4.), (JBDOUBLE) JBM_F128 (5.)
};

const JBDOUBLE rmldf1[] = {
  (JBDOUBLE) JBM_F128 (0.), (JBDOUBLE) JBM_F128 (1.),
  (JBDOUBLE) JBM_F128 (2.), (JBDOUBLE) JBM_F128 (3.),
  (JBDOUBLE) JBM_F128 (4.), (JBDOUBLE) JBM_F128 (5.),
  (JBDOUBLE) JBM_F128 (1.), (JBDOUBLE) JBM_F128 (2.),
  (JBDOUBLE) JBM_F128 (3.), (JBDOUBLE) JBM_F128 (4.),
  (JBDOUBLE) JBM_F128 (5.), (JBDOUBLE) JBM_F128 (6.),
  (JBDOUBLE) JBM_F128 (2.), (JBDOUBLE) JBM_F128 (3.),
  (JBDOUBLE) JBM_F128 (4.), (JBDOUBLE) JBM_F128 (5.),
  (JBDOUBLE) JBM_F128 (6.), (JBDOUBLE) JBM_F128 (7.),
  (JBDOUBLE) JBM_F128 (3.), (JBDOUBLE) JBM_F128 (4.),
  (JBDOUBLE) JBM_F128 (5.), (JBDOUBLE) JBM_F128 (6.),
  (JBDOUBLE) JBM_F128 (7.), (JBDOUBLE) JBM_F128 (8.),
  (JBDOUBLE) JBM_F128 (4.), (JBDOUBLE) JBM_F128 (5.),
  (JBDOUBLE) JBM_F128 (6.), (JBDOUBLE) JBM_F128 (7.),
  (JBDOUBLE) JBM_F128 (8.), (JBDOUBLE) JBM_F128 (9.),
  (JBDOUBLE) JBM_F128 (5.), (JBDOUBLE) JBM_F128 (6.),
  (JBDOUBLE) JBM_F128 (7.), (JBDOUBLE) JBM_F128 (8.),
  (JBDOUBLE) JBM_F128 (9.), (JBDOUBLE) JBM_F128 (10.)
};

const JBDOUBLE rmldf2[] = {
  (JBDOUBLE) JBM_F128 (10.), (JBDOUBLE) JBM_F128 (12.),
  (JBDOUBLE) JBM_F128 (14.), (JBDOUBLE) JBM_F128 (16.),
  (JBDOUBLE) JBM_F128 (18.), (JBDOUBLE) JBM_F128 (20.),
  (JBDOUBLE) JBM_F128 (9.), (JBDOUBLE) JBM_F128 (11.),
  (JBDOUBLE) JBM_F128 (13.), (JBDOUBLE) JBM_F128 (15.),
  (JBDOUBLE) JBM_F128 (17.), (JBDOUBLE) JBM_F128 (19.),
  (JBDOUBLE) JBM_F128 (8.), (JBDOUBLE) JBM_F128 (10.),
  (JBDOUBLE) JBM_F128 (12.), (JBDOUBLE) JBM_F128 (14.),
  (JBDOUBLE) JBM_F128 (16.), (JBDOUBLE) JBM_F128 (18.),
  (JBDOUBLE) JBM_F128 (7.), (JBDOUBLE) JBM_F128 (9.),
  (JBDOUBLE) JBM_F128 (11.), (JBDOUBLE) JBM_F128 (13.),
  (JBDOUBLE) JBM_F128 (15.), (JBDOUBLE) JBM_F128 (17.),
  (JBDOUBLE) JBM_F128 (6.), (JBDOUBLE) JBM_F128 (8.),
  (JBDOUBLE) JBM_F128 (10.), (JBDOUBLE) JBM_F128 (12.),
  (JBDOUBLE) JBM_F128 (14.), (JBDOUBLE) JBM_F128 (16.),
  (JBDOUBLE) JBM_F128 (5.), (JBDOUBLE) JBM_F128 (7.),
  (JBDOUBLE) JBM_F128 (9.), (JBDOUBLE) JBM_F128 (11.),
  (JBDOUBLE) JBM_F128 (13.), (JBDOUBLE) JBM_F128 (15.)
};

JBDOUBLE rmedx[] = {
  (JBDOUBLE) JBM_F128 (1.), (JBDOUBLE) JBM_F128 (1.),
  (JBDOUBLE) JBM_F128 (1.), (JBDOUBLE) JBM_F128 (1.),
  (JBDOUBLE) JBM_F128 (1.), (JBDOUBLE) JBM_F128 (2.),
  (JBDOUBLE) JBM_F128 (2.), (JBDOUBLE) JBM_F128 (2.),
  (JBDOUBLE) JBM_F128 (2.), (JBDOUBLE) JBM_F128 (2.),
  (JBDOUBLE) JBM_F128 (3.), (JBDOUBLE) JBM_F128 (3.),
  (JBDOUBLE) JBM_F128 (3.), (JBDOUBLE) JBM_F128 (3.),
  (JBDOUBLE) JBM_F128 (3.), (JBDOUBLE) JBM_F128 (4.),
  (JBDOUBLE) JBM_F128 (4.), (JBDOUBLE) JBM_F128 (4.),
  (JBDOUBLE) JBM_F128 (4.), (JBDOUBLE) JBM_F128 (4.),
  (JBDOUBLE) JBM_F128 (5.), (JBDOUBLE) JBM_F128 (5.),
  (JBDOUBLE) JBM_F128 (5.), (JBDOUBLE) JBM_F128 (5.),
  (JBDOUBLE) JBM_F128 (5.)
};

JBDOUBLE rmedy[] = {
  (JBDOUBLE) JBM_F128 (1.), (JBDOUBLE) JBM_F128 (2.),
  (JBDOUBLE) JBM_F128 (3.), (JBDOUBLE) JBM_F128 (4.),
  (JBDOUBLE) JBM_F128 (5.), (JBDOUBLE) JBM_F128 (1.),
  (JBDOUBLE) JBM_F128 (2.), (JBDOUBLE) JBM_F128 (3.),
  (JBDOUBLE) JBM_F128 (4.), (JBDOUBLE) JBM_F128 (5.),
  (JBDOUBLE) JBM_F128 (1.), (JBDOUBLE) JBM_F128 (2.),
  (JBDOUBLE) JBM_F128 (3.), (JBDOUBLE) JBM_F128 (4.),
  (JBDOUBLE) JBM_F128 (5.), (JBDOUBLE) JBM_F128 (1.),
  (JBDOUBLE) JBM_F128 (2.), (JBDOUBLE) JBM_F128 (3.),
  (JBDOUBLE) JBM_F128 (4.), (JBDOUBLE) JBM_F128 (5.),
  (JBDOUBLE) JBM_F128 (1.), (JBDOUBLE) JBM_F128 (2.),
  (JBDOUBLE) JBM_F128 (3.), (JBDOUBLE) JBM_F128 (4.),
  (JBDOUBLE) JBM_F128 (5.)
};

JBDOUBLE rmedf1[] = {
  (JBDOUBLE) JBM_F128 (60.), (JBDOUBLE) JBM_F128 (30.),
  (JBDOUBLE) JBM_F128 (20.), (JBDOUBLE) JBM_F128 (15.),
  (JBDOUBLE) JBM_F128 (12.), (JBDOUBLE) JBM_F128 (120.),
  (JBDOUBLE) JBM_F128 (60.), (JBDOUBLE) JBM_F128 (40.),
  (JBDOUBLE) JBM_F128 (30.), (JBDOUBLE) JBM_F128 (24.),
  (JBDOUBLE) JBM_F128 (180.), (JBDOUBLE) JBM_F128 (90.),
  (JBDOUBLE) JBM_F128 (60.), (JBDOUBLE) JBM_F128 (45.),
  (JBDOUBLE) JBM_F128 (36.), (JBDOUBLE) JBM_F128 (240.),
  (JBDOUBLE) JBM_F128 (120.), (JBDOUBLE) JBM_F128 (80.),
  (JBDOUBLE) JBM_F128 (60.), (JBDOUBLE) JBM_F128 (48.),
  (JBDOUBLE) JBM_F128 (300.), (JBDOUBLE) JBM_F128 (150.),
  (JBDOUBLE) JBM_F128 (100.), (JBDOUBLE) JBM_F128 (75.),
  (JBDOUBLE) JBM_F128 (60.)
};

const double p_1[12] = { 1., 2., 4., 8., 16., 32., 64., 128., 256.,
  512., 1024., 2048.
};
const JBFLOAT *rmlf1[] = { rmlff1, rmlfx, rmlfy };
const JBFLOAT *rmlf2[] = { rmlff2, rmlfx, rmlfy };
const JBFLOAT *rmef1[] = { rmeff1, rmefx, rmefy };
const JBDOUBLE *rmld1[] = { rmldf1, rmldx, rmldy };
const JBDOUBLE *rmld2[] = { rmldf2, rmldx, rmldy };
const JBDOUBLE *rmed1[] = { rmedf1, rmedx, rmedy };

void
print_float (const JBFLOAT x, const char *label)
{
  char buffer[JB_BUFFER_SIZE];
  SNPRINTF (buffer, JB_BUFFER_SIZE, FWF, x);
  printf ("%s=%s ", label, buffer);
}

void
print_double (const JBDOUBLE x, const char *label)
{
  char buffer[JB_BUFFER_SIZE];
  SNPRINTF (buffer, JB_BUFFER_SIZE, FWL, x);
  printf ("%s=%s ", label, buffer);
}

void
matrix_print (const JBFLOAT *x, const unsigned int nr, const unsigned int nc)
{
  char buffer[JB_BUFFER_SIZE];
  unsigned int i, j;
  for (i = 0; i < nr; ++i)
    for (j = 0; j < nc; ++j)
      {
        SNPRINTF (buffer, JB_BUFFER_SIZE, FWF, x[i * nc + j]);
        printf ("f[%u,%u]=%s\n", i, j, buffer);
      }
}

void
farray_print (const JBMFarray *fa)
{
  char buffer[JB_BUFFER_SIZE];
  unsigned int i;
  for (i = 0; i < fa->n; ++i)
    {
      SNPRINTF (buffer, JB_BUFFER_SIZE, FWF, fa->x[i]);
      printf ("f[%u]=%s\n", i, buffer);
    }
}

void
darray_print (const JBDOUBLE *fa, const unsigned int n)
{
  char buffer[JB_BUFFER_SIZE];
  unsigned int i;
  for (i = 0; i <= n; ++i)
    {
      SNPRINTF (buffer, JB_BUFFER_SIZE, FWL, fa[i]);
      printf ("f[%u]=%s\n", i, buffer);
    }
}

JBFLOAT
jbm_f_pown (const JBFLOAT x, const int e)
{
  JBFLOAT f, xn;
  unsigned int i;
  f = (JBFLOAT) JBM_F128 (1.);
  if (e < 0)
    {
      f = (JBFLOAT) JBM_F128 (1.) / x;
      i = -(unsigned int) e;
    }
  else
    {
      f = x;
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

JBDOUBLE
jbm_d_pown (const JBDOUBLE x, const int e)
{
  JBDOUBLE f, xn;
  unsigned int i;
  f = (JBDOUBLE) JBM_F128 (1.);
  if (e < 0)
    {
      f = (JBDOUBLE) JBM_F128 (1.) / x;
      i = -(unsigned int) e;
    }
  else
    {
      f = x;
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

DEFINE_F (f, JBFLOAT, JBM_F128 (1.), JBM_MUL);
DEFINE_F (d, JBDOUBLE, JBM_F128 (1.), JBM_MUL);
DEFINE_CHECK_FUNCS (f32, float, fabsf, FLT_EPSILON);
DEFINE_CHECK_FUNCS (f64, double, fabs, DBL_EPSILON);
#ifdef __SSE4_2__
DEFINE_F (_4xf32, __m128, _mm_set1_ps (1.f), _mm_mul_ps);
DEFINE_F (_2xf64, __m128d, _mm_set1_pd (1.), _mm_mul_pd);
DEFINE_CHECK_FUNCS_VEC (f32, __m128, float, 4, fabsf, FLT_EPSILON,
                        _mm_load_ps, _mm_store_ps);
DEFINE_CHECK_FUNCS_VEC (f64, __m128d, double, 2, fabs, DBL_EPSILON,
                        _mm_load_pd, _mm_store_pd);
#ifdef __AVX2__
DEFINE_F (_8xf32, __m256, _mm256_set1_ps (1.f), _mm256_mul_ps);
DEFINE_F (_4xf64, __m256d, _mm256_set1_pd (1.), _mm256_mul_pd);
DEFINE_CHECK_FUNCS_VEC (f32, __m256, float, 8, fabsf, FLT_EPSILON,
                        _mm256_load_ps, _mm256_store_ps);
DEFINE_CHECK_FUNCS_VEC (f64, __m256d, double, 4, fabs, DBL_EPSILON,
                        _mm256_load_pd, _mm256_store_pd);
#ifdef JBM_AVX512
DEFINE_F (_16xf32, __m512, _mm512_set1_ps (1.f), _mm512_mul_ps);
DEFINE_F (_8xf64, __m512d, _mm512_set1_pd (1.), _mm512_mul_pd);
DEFINE_CHECK_FUNCS_VEC (f32, __m512, float, 16, fabsf, FLT_EPSILON,
                        _mm512_load_ps, _mm512_store_ps);
DEFINE_CHECK_FUNCS_VEC (f64, __m512d, double, 8, fabs, DBL_EPSILON,
                        _mm512_load_pd, _mm512_store_pd);
#endif
#endif
#elifdef __riscv_vector
#define JBM_MUL_4x32(a, b) __riscv_vfmul_vv_f32m1 ((a), (b), 4)
#define JBM_MUL_8x32(a, b) __riscv_vfmul_vv_f32m1 ((a), (b), 8)
#define JBM_MUL_16x32(a, b) __riscv_vfmul_vv_f32m1 ((a), (b), 16)
#define JBM_MUL_2x64(a, b) __riscv_vfmul_vv_f64m1 ((a), (b), 2)
#define JBM_MUL_4x64(a, b) __riscv_vfmul_vv_f64m1 ((a), (b), 4)
#define JBM_MUL_8x64(a, b) __riscv_vfmul_vv_f64m1 ((a), (b), 8)
DEFINE_F (_4xf32, vfloat32m1_t, __riscv_vfmv_v_f_f32m1 (1.f, 4), JBM_MUL_4x32);
DEFINE_F (_8xf32, vfloat32m1_t, __riscv_vfmv_v_f_f32m1 (1.f, 8), JBM_MUL_8x32);
DEFINE_F (_16xf32, vfloat32m1_t, __riscv_vfmv_v_f_f32m1 (1.f, 16),
          JBM_MUL_16x32);
DEFINE_F (_2xf64, vfloat64m1_t, __riscv_vfmv_v_f_f64m1 (1., 2), JBM_MUL_2x64);
DEFINE_F (_4xf64, vfloat64m1_t, __riscv_vfmv_v_f_f64m1 (1., 4), JBM_MUL_4x64);
DEFINE_F (_8xf64, vfloat64m1_t, __riscv_vfmv_v_f_f64m1 (1., 8), JBM_MUL_8x64);
#define DEFINE_LS(lanes, bits, vtype, stype) \
static inline vtype \
load_##lanes##xf##bits (const stype *p) \
{ \
  return __riscv_vle##bits##_v_f##bits##m1 (p, lanes); \
} \
static inline void \
store_##lanes##xf##bits (stype *p, const vtype v) \
{ \
  __riscv_vse##bits##_v_f##bits##m1 (p, v, lanes); \
}
DEFINE_LS (4, 32, vfloat32m1_t, float);
DEFINE_LS (2, 64, vfloat64m1_t, double);
DEFINE_LS (8, 32, vfloat32m1_t, float);
DEFINE_LS (4, 64, vfloat64m1_t, double);
DEFINE_LS (16, 32, vfloat32m1_t, float);
DEFINE_LS (8, 64, vfloat64m1_t, double);
DEFINE_CHECK_FUNCS_VEC (f32, vfloat32m1_t, float, 4, fabsf,
                        FLT_EPSILON, load_4xf32, store_4xf32);
DEFINE_CHECK_FUNCS_VEC (f64, vfloat64m1_t, double, 2, fabs,
                        DBL_EPSILON, load_2xf64, store_2xf64);
DEFINE_CHECK_FUNCS_VEC (f32, vfloat32m1_t, float, 8, fabsf,
                        FLT_EPSILON, load_8xf32, store_8xf32);
DEFINE_CHECK_FUNCS_VEC (f64, vfloat64m1_t, double, 4, fabs,
                        DBL_EPSILON, load_4xf64, store_4xf64);
DEFINE_CHECK_FUNCS_VEC (f32, vfloat32m1_t, float, 16, fabsf,
                        FLT_EPSILON, load_16xf32, store_16xf32);
DEFINE_CHECK_FUNCS_VEC (f64, vfloat64m1_t, double, 8, fabs,
                        DBL_EPSILON, load_8xf64, store_8xf64);
#elifdef __ARM_FEATURE_SVE2
#define JBM_MUL_4x32(a, b)  svmul_f32_x (svptrue_pat_b32 (SV_VL4), (a), (b))
#define JBM_MUL_8x32(a, b)  svmul_f32_x (svptrue_pat_b32 (SV_VL8), (a), (b))
#define JBM_MUL_16x32(a, b) svmul_f32_x (svptrue_pat_b32 (SV_VL16), (a), (b))
#define JBM_MUL_2x64(a, b)  svmul_f64_x (svptrue_pat_b64 (SV_VL2), (a), (b))
#define JBM_MUL_4x64(a, b)  svmul_f64_x (svptrue_pat_b64 (SV_VL4), (a), (b))
#define JBM_MUL_8x64(a, b)  svmul_f64_x (svptrue_pat_b64 (SV_VL8), (a), (b))
DEFINE_F (_4xf32, svfloat32_t, svdup_n_f32 (1.f), JBM_MUL_4x32);
DEFINE_F (_8xf32, svfloat32_t, svdup_n_f32 (1.f), JBM_MUL_8x32);
DEFINE_F (_16xf32, svfloat32_t, svdup_n_f32 (1.f), JBM_MUL_16x32);
DEFINE_F (_2xf64, svfloat64_t, svdup_n_f64 (1.), JBM_MUL_2x64);
DEFINE_F (_4xf64, svfloat64_t, svdup_n_f64 (1.), JBM_MUL_4x64);
DEFINE_F (_8xf64, svfloat64_t, svdup_n_f64 (1.), JBM_MUL_8x64);
#define DEFINE_LS(lanes, bits, vtype, stype) \
static inline vtype \
load_##lanes##xf##bits (const stype *p) \
{ \
  return svld1_f##bits (svptrue_pat_b##bits (SV_VL##lanes), p); \
} \
static inline void \
store_##lanes##xf##bits (stype *p, const vtype v) \
{ \
  svst1_f##bits (svptrue_pat_b##bits (SV_VL##lanes), p, v); \
}
DEFINE_LS (4, 32, svfloat32_t, float);
DEFINE_LS (2, 64, svfloat64_t, double);
DEFINE_LS (8, 32, svfloat32_t, float);
DEFINE_LS (4, 64, svfloat64_t, double);
DEFINE_LS (16, 32, svfloat32_t, float);
DEFINE_LS (8, 64, svfloat64_t, double);
DEFINE_CHECK_FUNCS_VEC (f32, svfloat32_t, float, 4, fabsf,
                        FLT_EPSILON, load_4xf32, store_4xf32);
DEFINE_CHECK_FUNCS_VEC (f64, svfloat64_t, double, 2, fabs,
                        DBL_EPSILON, load_2xf64, store_2xf64);
DEFINE_CHECK_FUNCS_VEC (f32, svfloat32_t, float, 8, fabsf,
                        FLT_EPSILON, load_8xf32, store_8xf32);
DEFINE_CHECK_FUNCS_VEC (f64, svfloat64_t, double, 4, fabs,
                        DBL_EPSILON, load_4xf64, store_4xf64);
DEFINE_CHECK_FUNCS_VEC (f32, svfloat32_t, float, 16, fabsf,
                        FLT_EPSILON, load_16xf32, store_16xf32);
DEFINE_CHECK_FUNCS_VEC (f64, svfloat64_t, double, 8, fabs,
                        DBL_EPSILON, load_8xf64, store_8xf64);
#elifdef __ARM_NEON
DEFINE_F (_4xf32, float32x4_t, vdupq_n_f32 (1.f), vmulq_f32);
DEFINE_F (_2xf64, float64x2_t, vdupq_n_f64 (1.), vmulq_f64);
DEFINE_CHECK_FUNCS_VEC (f32, float32x4_t, float, 4, fabsf,
                        FLT_EPSILON, vld1q_f32, vst1q_f32);
DEFINE_CHECK_FUNCS_VEC (f64, float64x2_t, double, 2, fabs,
                        DBL_EPSILON, vld1q_f64, vst1q_f64);
#endif
DEFINE_CHECK_FUNCS (f, JBFLOAT, FABS, JBM_EPSILON);
DEFINE_CHECK_FUNCS (d, JBDOUBLE, FABSL, JBM_EPSILONL);

double
log1 (const double x)
{
  return log (1. + x);
}

float
number_find_f32 (float (*f) (const float), const float y,
                 const float xmin, const float xmax)
{
  float x0, x1, x2, f0, f2;
  unsigned int i;
  x1 = xmin;
  x2 = xmax;
  f0 = f (x1) - y;
  f2 = f (x2) - y;
  if (f0 * f2 > 0.f)
    {
      printf ("Unable to find\n");
      return 0.f;
    }
  if (f0 < 0.f)
    {
      for (i = 0; i < 128; ++i)
        {
          x0 = 0.5f * (x1 + x2);
          f0 = f (x0);
          if (f0 > y)
            x2 = x0;
          else
            x1 = x0;
        }
    }
  else
    {
      for (i = 0; i < 128; ++i)
        {
          x0 = 0.5f * (x1 + x2);
          f0 = f (x0);
          if (f0 < y)
            x2 = x0;
          else
            x1 = x0;
        }
    }
  return x0;
}

float
number_max_f32 (float (*f) (const float))
{
  float x0, x1, x2;
  unsigned int i;
  x2 = x1 = 1.f;
  while (isfinite (x2) && isfinite (f (x2)))
    {
      x1 = x2;
      x2 += x2;
    }
  while (!isfinite (x1) && !isfinite (f (x1)))
    {
      x2 = x1;
      x1 *= 0.5f;
    }
  for (i = 0; i < 128; ++i)
    {
      x0 = 0.5f * (x1 + x2);
      if (isfinite (x0) && isfinite (f (x0)))
        x1 = x0;
      else
        x2 = x0;
    }
  return x1;
}

float
number_min_f32 (float (*f) (const float))
{
  float x0, x1, x2;
  unsigned int i;
  x2 = x1 = 1.f;
  while (x1 > 0.f && isfinite (f (x1)))
    {
      x2 = x1;
      x1 *= 0.5f;
    }
  while (isfinite (x2) && !isfinite (f (x2)))
    {
      x1 = x2;
      x2 += x2;
    }
  for (i = 0; i < 128; ++i)
    {
      x0 = 0.5f * (x1 + x2);
      if (x0 > 0.f && isfinite (x0) && isfinite (f (x0)))
        x2 = x0;
      else
        x1 = x0;
    }
  return x2;
}

double
number_find_f64 (double (*f) (const double), const double y,
                 const double xmin, const double xmax)
{
  double x0, x1, x2, f0, f2;
  unsigned int i;
  x1 = xmin;
  x2 = xmax;
  f0 = f (x1) - y;
  f2 = f (x2) - y;
  if (f0 * f2 > 0.)
    {
      printf ("Unable to find\n");
      return 0.;
    }
  if (f0 < 0.)
    {
      for (i = 0; i < 128; ++i)
        {
          x0 = 0.5 * (x1 + x2);
          f0 = f (x0);
          if (f0 > y)
            x2 = x0;
          else
            x1 = x0;
        }
    }
  else
    {
      for (i = 0; i < 128; ++i)
        {
          x0 = 0.5 * (x1 + x2);
          f0 = f (x0);
          if (f0 < y)
            x2 = x0;
          else
            x1 = x0;
        }
    }
  return x0;
}

double
number_max_f64 (double (*f) (const double))
{
  double x0, x1, x2;
  unsigned int i;
  x2 = x1 = 1.;
  while (isfinite (x2) && isfinite (f (x2)))
    {
      x1 = x2;
      x2 += x2;
    }
  while (!isfinite (x1) && !isfinite (f (x1)))
    {
      x2 = x1;
      x1 *= 0.5;
    }
  for (i = 0; i < 128; ++i)
    {
      x0 = 0.5 * (x1 + x2);
      if (isfinite (x0) && isfinite (f (x0)))
        x1 = x0;
      else
        x2 = x0;
    }
  return x1;
}

double
number_min_f64 (double (*f) (const double))
{
  double x0, x1, x2;
  unsigned int i;
  x2 = x1 = 1.;
  while (x1 > 0. && isfinite (f (x1)))
    {
      x2 = x1;
      x1 *= 0.5;
    }
  while (isfinite (x2) && !isfinite (f (x2)))
    {
      x1 = x2;
      x2 += x2;
    }
  for (i = 0; i < 128; ++i)
    {
      x0 = 0.5 * (x1 + x2);
      if (x0 > 0. && isfinite (x0) && isfinite (f (x0)))
        x2 = x0;
      else
        x1 = x0;
    }
  return x2;
}

int
check_frexp_ldexp_f32 (const float x, const float prec)
{
  int e1, e2;
  const float m1 = jbm_f32_frexp (x, &e1);
  const float m2 = frexpf (x, &e2);
  if (!check_f32 (x, m1, m2, prec)
      || (isfinite (x) && x != 0.f && e1 != e2)
      || (x == 0.f && (e1 != 0 || signbit (m1) != signbit (m2))))
    {
      printf ("FAIL frexp(%.8g): m=%.8g e=%d vs m=%.8g e=%d\n",
              x, m1, e1, m2, e2);
      return 0;
    }
  if (!check_f32 (x, jbm_f32_ldexp (m1, e1), ldexpf (m2, e2), prec))
    {
      printf ("FAIL ldexp(%.8g, %d)\n", m1, e1);
      return 0;
    }
  return 1;
}

int
check_frexp_ldexp_f64 (const double x, const double prec)
{
  int e1, e2;
  const double m1 = jbm_f64_frexp (x, &e1);
  const double m2 = frexp (x, &e2);
  if (!check_f64 (x, m1, m2, prec)
      || (isfinite (x) && x != 0. && e1 != e2)
      || (x == 0. && (e1 != 0 || signbit (m1) != signbit (m2))))
    {
      printf ("FAIL frexp(%.17lg): m=%.17lg e=%d vs m=%.17lg e=%d\n",
              x, m1, e1, m2, e2);
      return 0;
    }
  if (!check_f64 (x, jbm_f64_ldexp (m1, e1), ldexp (m2, e2), prec))
    {
      printf ("FAIL ldexp(%.17lg, %d)\n", m1, e1);
      return 0;
    }
  return 1;
}

int
main (void)
{
  static const double pd[] = {
    4. * DBL_EPSILON, 8. * DBL_EPSILON, 16. * DBL_EPSILON, 32. * DBL_EPSILON,
    64. * DBL_EPSILON, 128. * DBL_EPSILON, 256. * DBL_EPSILON,
    512. * DBL_EPSILON
  };
  static const double hypot_dx[32] = {
    3., -3., 3., -3.,
    5., 8., 0., -0.,
    0., -5., DBL_MAX, DBL_MAX,
    DBL_MIN, DBL_TRUE_MIN, INFINITY, -INFINITY,
    INFINITY, NAN, 1., NAN,
    1e154, -1e154, 1e-154, -1e-154,
    1e200, 1., 1e-200, 1e-200,
    -DBL_MAX, -DBL_MIN, -DBL_TRUE_MIN, 0.5
  };
  static const double hypot_dy[32] = {
    4., 4., -4., -4.,
    12., 15., 0., -0.,
    -5., 0., DBL_MAX, 1.,
    DBL_MIN, DBL_TRUE_MIN, 1., -2.,
    NAN, -INFINITY, NAN, 1.,
    1e154, 1e154, 1e-154, -1e-154,
    1., 1e200, 1e-200, -1e-200,
    -DBL_MAX, -DBL_MIN, -DBL_TRUE_MIN, 1.2
  };
  static const double mod_dx[32] = {
    87., 0., 2., 10.,
    2.5, 1., 0.5, 100.,
    1e10, 1e-10, DBL_MAX, DBL_MAX,
    NAN, DBL_TRUE_MIN, 7., 15.75,
    0.1, 3.14, 123.456, 1024.,
    DBL_MIN, DBL_TRUE_MIN, 4e15, 1e-50,
    99., 42., 8., 16.,
    33.3, 0.001, 500., 1.5
  };
  static const double mod_dy[32] = {
    4., 3., 2., 3.,
    1.5, 1., 0.25, 7.,
    3., 1e-11, DBL_MAX, 0.5 * DBL_MAX,
    1., DBL_MIN, 2., 4.5,
    0.03, 1., 10., 3.,
    DBL_MIN, DBL_TRUE_MIN, 1., 1e-51,
    10., 5., 8., 5.,
    11.1, 0.0003, 13., 0.75
  };
  static const double frexp_dv[32] = {
    0., -0., 0.5, -0.5,
    1., -1., 2., -2.,
    2.5, -2.5, 2501., -2501.,
    1e-16, -1e-16, DBL_MIN, -DBL_MIN,
    1e-320, -1e-320, DBL_TRUE_MIN, -DBL_TRUE_MIN,
    DBL_MAX, -DBL_MAX, INFINITY, -INFINITY,
    NAN, 4., -4., 0.25,
    -0.25, 1e100, -1e100, 1e-300
  };
  static const double cbrt_dv[32] = {
    -INFINITY, -DBL_MAX, -1000., -27.,
    -8., -2., -1., -0.5,
    -0.125, -DBL_MIN, -1e-320, -DBL_TRUE_MIN,
    -0., 0., DBL_TRUE_MIN, 1e-320,
    DBL_MIN, 0.125, 0.5, 1.,
    2., 8., 27., 1000.,
    DBL_MAX, INFINITY, NAN, -64.,
    64., -1e150, 1e150, 0.001
  };
  static const double exp2_dv[32] = {
    -INFINITY, -1100., -1075., -1074.,
    -1063., -1022., -53., -0.5,
    -0., 0., 0.5, 53.,
    1023., 1023.9999999999999, 1024., INFINITY,
    NAN, -1023., -1021., -100.,
    -10., -2., -1., -1e-16,
    1e-16, 1., 2., 10.,
    100., 500., 1022., 1025.
  };
  static const double exp_dv[32] = {
    -INFINITY, -750., -745., -709.,
    -100., -20., -2., -1.,
    -0.5, -0.1, -1e-8, -1e-15,
    -0., 0., 1e-15, 1e-8,
    0.1, 0.5, 1., 2.,
    20., 100., 500., 700.,
    708., 709., 709.7, 710.,
    750., INFINITY, NAN, -300.
  };
  static const double exp10_dv[32] = {
    -INFINITY, -1e308, -330., -324.,
    -320., -308., -100., -20.,
    -2., -1., -0.5, -1e-15,
    -0., 0., 1e-15, 0.5,
    1., 2., 10., 20.,
    50., 100., 200., 300.,
    307., 308., 308.2, 309.,
    320., INFINITY, NAN, -200.
  };
  static const double expm1_dv[32] = {
    -INFINITY, -750., -100., -20.,
    -2., -0.5, -0.1, -1e-4,
    -1e-8, -1e-12, -1e-16, -0.,
    0., 1e-16, 1e-12, 1e-8,
    1e-4, 0.01, 0.1, 0.5,
    1., 2., 20., 100.,
    500., 700., 709., 709.7,
    710., 750., INFINITY, NAN
  };
  static const double log_dv[32] = {
    -INFINITY, -1., -0., 0.,
    DBL_TRUE_MIN, 1e-320, DBL_MIN, 0.1,
    1. / M_E, 0.5, 1., 2.,
    M_E, 10., DBL_MAX, INFINITY,
    NAN, -DBL_MAX, -0.5, 1e-300,
    1e-100, 1e-10, 0.25, 0.75,
    0.9999999999999999, 1.0000000000000002, 4., 8.,
    100., 1e100, 1e200, 1e300
  };
  static const double logp1_dv[32] = {
    -INFINITY, -DBL_MAX, -2., -1.0000000000000002,
    -1., -0.9999999999999999, -0.999999, -0.5,
    -0.3, -0.2928932188134525, -0.25, -0.1,
    -1e-12, -DBL_MIN, -DBL_TRUE_MIN, -0.,
    0., DBL_TRUE_MIN, DBL_MIN, 1e-20,
    1e-12, 0.1, 0.25, 0.4142135623730951,
    0.42, 1., M_E - 1., 9.,
    100., 0x1p53, 1e100, INFINITY
  };
  static const double pow_dx[32] = {
    10., 10., 10., 10.,
    10., 10., 10., 10.,
    10., 0., 0., 1.,
    1., INFINITY, INFINITY, 2.,
    2., 2., 0.5, 0.5,
    3., 3., M_E, M_E,
    10., 10., 100., 0.01,
    DBL_MAX, DBL_MIN, 1.0001, 0.9999
  };
  static const double pow_dy[32] = {
    321.5, 31.5, 31., 0.,
    -31., -31.5, -321., -321.5,
    -400.5, 3., 2., 0.,
    5., 2., -2., 10.,
    -10., 0.5, 10., -10.,
    4., -4., 10., -10.,
    100., -100., 50., 50.,
    0.5, 0.5, 1000., 1000.
  };
  static const double trig_dsp[32] = {
    -0., 0., INFINITY, -INFINITY,
    NAN, -DBL_TRUE_MIN, DBL_TRUE_MIN, -1e-10,
    1e-10, -1e-5, 1e-5, -0.1,
    0.1, -0.5, 0.5, -1.,
    1., -M_PI_4, M_PI_4, -M_PI_2,
    M_PI_2, -M_PI, M_PI, -3. * M_PI_4,
    2. * M_PI, -10., 10., -100.,
    100., -1e5, 1e8, 1e9
  };
  static const double atan_dv[32] = {
    -INFINITY, -1e100, -sqrt (3.), -1.,
    -1. / sqrt (3.), -1e-300, -0., 0.,
    1e-300, 1. / sqrt (3.), 1., sqrt (3.),
    1e100, INFINITY, NAN, 0.5,
    -0.5, -2., 2., -10.,
    10., -100., 100., -1e-10,
    1e-10, -0.25, 0.25, -0.75,
    0.75, -DBL_MAX, DBL_MAX, 3.
  };
  static const double atan2_dy[32] = {
    1., 1., -1., -1.,
    0., -0., 0., -0.,
    1., -1., 1., -1.,
    INFINITY, -INFINITY, 1., -1.,
    NAN, 1., 0.5, -0.5,
    2., -2., INFINITY, -INFINITY,
    0., -0., DBL_MAX, -DBL_MAX,
    DBL_MIN, -DBL_MIN, NAN, 0.
  };
  static const double atan2_dx[32] = {
    1., -1., 1., -1.,
    1., 1., -1., -1.,
    0., -0., INFINITY, -INFINITY,
    1., -1., NAN, NAN,
    1., 0., 2., 2.,
    0.5, 0.5, 0., -0.,
    INFINITY, -INFINITY, DBL_MAX, DBL_MAX,
    DBL_MIN, -DBL_MIN, NAN, -1.
  };
  static const double arc_dv[32] = {
    -1.5, -1., -0.999999999999, -0.5,
    -1e-100, -0., 0., 1e-100,
    0.5, 0.999999999999, 1., 1.5,
    -INFINITY, INFINITY, NAN, 0.25,
    -0.25, -0.75, 0.75, -0.9,
    0.9, -0.99, 0.99, -0.1,
    0.1, -1e-10, 1e-10, -2.,
    2., -DBL_MAX, DBL_MAX, 0.6
  };
  static const double hyp_dv[32] = {
    -INFINITY, -1024., -710., -709.,
    -40., -1., -0.5 * M_LN2, -1e-12,
    -0., 0., 1e-12, 0.5 * M_LN2,
    1., 40., 709., 710.,
    1024., INFINITY, NAN, -100.,
    -10., -5., -2., -0.1,
    -1e-6, 1e-6, 0.1, 2.,
    5., 10., 100., DBL_MAX
  };
  static const double asinh_dv[32] = {
    -INFINITY, -DBL_MAX, -1e150, -100.,
    -10., -1., -0.5, -1e-8,
    -1e-100, -0., 0., 1e-100,
    1e-8, 0.5, 1., 10.,
    100., 1e150, DBL_MAX, INFINITY,
    NAN, -1e50, -1e10, -5.,
    -2., -0.1, -1e-15, 1e-15,
    0.1, 2., 5., 1e10
  };
  static const double acosh_dv[32] = {
    -INFINITY, -1., -0., 0.,
    0.5, 0.999999, 1., 1.000001,
    1.001, 1.5, 2., 10.,
    100., 1e150, DBL_MAX, INFINITY,
    NAN, -DBL_MAX, -10., 0.9,
    1.00000001, 1.01, 1.1, 1.25,
    3., 5., 20., 50.,
    1000., 1e50, 1e100, 1e250
  };
  static const double atanh_dv[32] = {
    -INFINITY, -2., -1.0001, -1.,
    -0.999999, -0.99, -0.5, -0.1,
    -1e-9, -1e-100, -0., 0.,
    1e-100, 1e-9, 0.1, 0.5,
    0.99, 0.999999, 1., 1.0001,
    2., INFINITY, NAN, -DBL_MAX,
    -10., -0.75, -0.25, -1e-4,
    1e-4, 0.25, 0.75, DBL_MAX
  };
  static const double erf_dv[32] = {
    -INFINITY, -30., -10., -4.,
    -1.5, -1., -0.5, -1e-100,
    -0., 0., 1e-100, 0.5,
    1., 1.5, 4., 10.,
    30., INFINITY, NAN, -DBL_MAX,
    -6., -3., -2., -0.75,
    -0.25, -1e-5, 1e-5, 0.25,
    0.75, 2., 3., 6.
  };
  static const double copysign_dx[16] = {
    1., -1., 0., -0., INFINITY, -INFINITY, NAN, -NAN,
    2.5, -2.5, DBL_MIN, -DBL_MIN, DBL_MAX, -DBL_MAX, 0., -0.
  };
  static const double copysign_dy[16] = {
    -2., 2., -3., 3., -1., 1., -1., 1.,
    -0., 0., -INFINITY, INFINITY, -NAN, NAN, -0., 0.
  };
  static const double modmin_da[16] = {
    3., -3., 3., -3., 5., -5., 0., -0.,
    4., -4., 1e100, -1e100, 1e-100, -1e-100, 2., -2.
  };
  static const double modmin_db[16] = {
    4., 4., -4., -4., 3., -3., 5., -5.,
    0., -0., 2e100, -2e100, 2e-100, -2e-100, 2., -2.
  };
  static const double flim_dd1[16] = {
    -2., -0.5, 0., 0.1, 0.25, 1. / 3., 0.5, 0.75,
    1., 1.5, 2., 2.5, 3., 10., 1., -1.
  };
  static const double flim_dd2[16] = {
    1., 1., 1., 1., 1., 1., 1., 1.,
    1., 1., 1., 1., 1., 1., 0., -0.
  };
  static const double eq_da[16] = {
    1., 1., 1., 1., 1., 1., 1., 1.,
    2., 0., 0., 1., 1., 1., 1., 1.
  };
  static const double eq_db[16] = {
    -6., -6., -6., -6., -1., 0., 0., -1e6,
    -12., 1., 0., -3., 3., -2., 1., -10.
  };
  static const double eq_dc[16] = {
    11., 11., 11., 12., 1., 0., 1e-6, 1.,
    22., -5., 2., 3., 3., -1., 0., 31.
  };
  static const double eq_dd[16] = {
    -6., -6., -6., -8., -1., -8., -1., -1.,
    -12., 6., -6., -1., 1., 2., -1., -30.
  };
  static const double eq_dx1[16] = {
    0.5, 1.5, 2.5, 1.5, 0.5, 1.5, 0.5, 0.,
    2.5, 2.5, 2.5, 0.5, -1.5, 1.5, 0.5, 4.5
  };
  static const double eq_dx2[16] = {
    1.5, 2.5, 3.5, 2.5, 1.5, 2.5, 1.5, 2.,
    3.5, 3.5, 3.5, 1.5, -0.5, 2.5, 1.5, 5.5
  };
  static const double pown_dx[32] = {
    10., -10., 2., -2., 10., -10., 2., -2.,
    10., -10., 2., -2., 10., -10., 2., -2.,
    10., -10., 2., -2., 10., -10., 2., -2.,
    10., -10., 2., -2., 10., -10., 2., -2.
  };
  static const int pown_de[32] = {
    -400, -324, -323, -321, -308, -200, -100, -50,
    -31, -10, -2, -1, 0, 1, 2, 10,
    31, 50, 100, 200, 300, 307, 308, 309,
    -320, -310, -15, -3, 3, 15, 250, 305
  };
  static const double int_dx1[16] = {
    0., 0., 1., -1., 0.5, -2., 1., -3.,
    0., 0.1, -0.5, 2., -1.5, 0.25, -0.25, 1.5
  };
  static const double int_dx2[16] = {
    1., 2., 2., 0., 1.5, -1., 3., -1.,
    0.5, 1.1, 1.5, 4., 0.5, 1.25, 0.75, 2.5
  };
  static const float p[] = {
    4.f * FLT_EPSILON, 8.f * FLT_EPSILON, 16.f * FLT_EPSILON,
    32.f * FLT_EPSILON, 64.f * FLT_EPSILON
  };
  static const float hypot_x[32] = {
    3.f, -3.f, 3.f, -3.f,
    5.f, 8.f, 0.f, -0.f,
    0.f, -5.f, FLT_MAX, FLT_MAX,
    FLT_MIN, FLT_TRUE_MIN, INFINITY, -INFINITY,
    INFINITY, NAN, 1.f, NAN,
    1e19f, -1e19f, 1e-19f, -1e-19f,
    1e25f, 1.f, 1e-25f, 1e-25f,
    -FLT_MAX, -FLT_MIN, -FLT_TRUE_MIN, 0.5f
  };
  static const float hypot_y[32] = {
    4.f, 4.f, -4.f, -4.f,
    12.f, 15.f, 0.f, -0.f,
    -5.f, 0.f, FLT_MAX, 1.f,
    FLT_MIN, FLT_TRUE_MIN, 1.f, -2.f,
    NAN, -INFINITY, NAN, 1.f,
    1e19f, 1e19f, 1e-19f, -1e-19f,
    1.f, 1e25f, 1e-25f, -1e-25f,
    -FLT_MAX, -FLT_MIN, -FLT_TRUE_MIN, 1.2f
  };
  static const float mod_x[32] = {
    87.f, 0.f, 2.f, 10.f,
    2.5f, 1.f, 0.5f, 100.f,
    1e5f, 1e-5f, FLT_MAX, FLT_MAX,
    NAN, FLT_TRUE_MIN, 7.f, 15.75f,
    0.1f, 3.14f, 123.456f, 1024.f,
    FLT_MIN, FLT_TRUE_MIN, 8e6f, 1e-10f,
    99.f, 42.f, 8.f, 16.f,
    33.3f, 0.001f, 500.f, 1.5f
  };
  static const float mod_y[32] = {
    4.f, 3.f, 2.f, 3.f,
    1.5f, 1.f, 0.25f, 7.f,
    3.f, 1e-6f, FLT_MAX, 0.5f * FLT_MAX,
    1.f, FLT_MIN, 2.f, 4.5f,
    0.03f, 1.f, 10.f, 3.f,
    FLT_MIN, FLT_TRUE_MIN, 1.f, 1e-11f,
    10.f, 5.f, 8.f, 5.f,
    11.1f, 0.0003f, 13.f, 0.75f
  };
  static const float frexp_v[32] = {
    0.f, -0.f, 0.5f, -0.5f,
    1.f, -1.f, 2.f, -2.f,
    2.5f, -2.5f, 2501.f, -2501.f,
    1e-16f, -1e-16f, FLT_MIN, -FLT_MIN,
    1e-40f, -1e-40f, FLT_TRUE_MIN, -FLT_TRUE_MIN,
    FLT_MAX, -FLT_MAX, INFINITY, -INFINITY,
    NAN, 4.f, -4.f, 0.25f,
    -0.25f, 1e20f, -1e20f, 1e-35f
  };
  static const float cbrt_v[32] = {
    -INFINITY, -FLT_MAX, -1000.f, -27.f,
    -8.f, -2.f, -1.f, -0.5f,
    -0.125f, -FLT_MIN, -1e-40f, -FLT_TRUE_MIN,
    -0.f, 0.f, FLT_TRUE_MIN, 1e-40f,
    FLT_MIN, 0.125f, 0.5f, 1.f,
    2.f, 8.f, 27.f, 1000.f,
    FLT_MAX, INFINITY, NAN, -64.f,
    64.f, -1e20f, 1e20f, 0.001f
  };
  static const float exp2_v[32] = {
    -INFINITY, -160.f, -150.f, -149.f,
    -130.f, -126.f, -53.f, -0.5f,
    -0.f, 0.f, 0.5f, 53.f,
    127.f, 127.99999f, 128.f, INFINITY,
    NAN, -127.f, -125.f, -100.f,
    -10.f, -2.f, -1.f, -1e-7f,
    1e-7f, 1.f, 2.f, 10.f,
    50.f, 100.f, 126.f, 130.f
  };
  static const float exp_v[32] = {
    -INFINITY, -110.f, -103.f, -88.f,
    -50.f, -20.f, -2.f, -1.f,
    -0.5f, -0.1f, -1e-4f, -1e-7f,
    -0.f, 0.f, 1e-7f, 1e-4f,
    0.1f, 0.5f, 1.f, 2.f,
    20.f, 50.f, 70.f, 85.f,
    87.f, 88.f, 88.7f, 89.f,
    100.f, INFINITY, NAN, -40.f
  };
  static const float exp10_v[32] = {
    -INFINITY, -1.7014118e38f, -50.f, -45.f,
    -40.f, -38.f, -20.f, -10.f,
    -2.f, -1.f, -0.5f, -1e-7f,
    -0.f, 0.f, 1e-7f, 0.5f,
    1.f, 2.f, 5.f, 10.f,
    20.f, 30.f, 35.f, 37.f,
    38.f, 38.5f, 39.f, 40.f,
    50.f, INFINITY, NAN, -25.f
  };
  static const float expm1_v[32] = {
    -INFINITY, -100.f, -50.f, -20.f,
    -2.f, -0.5f, -0.1f, -1e-3f,
    -1e-5f, -1e-7f, -1e-9f, -0.f,
    0.f, 1e-9f, 1e-7f, 1e-5f,
    1e-3f, 0.01f, 0.1f, 0.5f,
    1.f, 2.f, 20.f, 50.f,
    70.f, 85.f, 88.f, 88.7f,
    89.f, 100.f, INFINITY, NAN
  };
  static const float log_v[32] = {
    -INFINITY, -1.f, -0.f, 0.f,
    FLT_TRUE_MIN, 1e-40f, FLT_MIN, 0.1f,
    1.f / M_Ef, 0.5f, 1.f, 2.f,
    M_Ef, 10.f, FLT_MAX, INFINITY,
    NAN, -FLT_MAX, -0.5f, 1e-35f,
    1e-20f, 1e-10f, 0.25f, 0.75f,
    0.99999994f, 1.0000001f, 4.f, 8.f,
    100.f, 1e10f, 1e20f, 1e35f
  };
  static const float logp1_v[32] = {
    -INFINITY, -FLT_MAX, -2.f, -1.0000001f,
    -1.f, -0.99999994f, -0.9999f, -0.5f,
    -0.3f, -0.2928932f, -0.25f, -0.1f,
    -1e-6f, -FLT_MIN, -FLT_TRUE_MIN, -0.f,
    0.f, FLT_TRUE_MIN, FLT_MIN, 1e-10f,
    1e-6f, 0.1f, 0.25f, 0.41421356f,
    0.42f, 1.f, M_Ef - 1.f, 9.f,
    100.f, 0x1p24f, 1e20f, INFINITY
  };
  static const float pow_x[32] = {
    10.f, 10.f, 10.f, 10.f,
    10.f, 10.f, 10.f, 10.f,
    10.f, 0.f, 0.f, 1.f,
    1.f, INFINITY, INFINITY, 2.f,
    2.f, 2.f, 0.5f, 0.5f,
    3.f, 3.f, M_Ef, M_Ef,
    10.f, 10.f, 100.f, 0.01f,
    FLT_MAX, FLT_MIN, 1.0001f, 0.9999f
  };
  static const float pow_y[32] = {
    40.5f, 31.5f, 31.f, 0.f,
    -31.f, -31.5f, -40.f, -40.5f,
    -50.f, 3.f, 2.f, 0.f,
    5.f, 2.f, -2.f, 10.f,
    -10.f, 0.5f, 10.f, -10.f,
    4.f, -4.f, 10.f, -10.f,
    20.f, -20.f, 10.f, 10.f,
    0.5f, 0.5f, 100.f, 100.f
  };
  static const float trig_sp[32] = {
    -0.f, 0.f, INFINITY, -INFINITY,
    NAN, -FLT_TRUE_MIN, FLT_TRUE_MIN, -1e-6f,
    1e-6f, -1e-4f, 1e-4f, -0.1f,
    0.1f, -0.5f, 0.5f, -1.f,
    1.f, -M_PI_4f, M_PI_4f, -M_PI_2f,
    M_PI_2f, -M_PIf, M_PIf, -3.f * M_PI_4f,
    2.f * M_PIf, -10.f, 10.f, -100.f,
    100.f, -1e4f, 1e5f, 6.5e6f
  };
  static const float atan_v[32] = {
    -INFINITY, -1e20f, -sqrtf (3.f), -1.f,
    -1.f / sqrtf (3.f), -1e-40f, -0.f, 0.f,
    1e-40f, 1.f / sqrtf (3.f), 1.f, sqrtf (3.f),
    1e20f, INFINITY, NAN, 0.5f,
    -0.5f, -2.f, 2.f, -10.f,
    10.f, -100.f, 100.f, -1e-6f,
    1e-6f, -0.25f, 0.25f, -0.75f,
    0.75f, -FLT_MAX, FLT_MAX, 3.f
  };
  static const float atan2_y[32] = {
    1.f, 1.f, -1.f, -1.f,
    0.f, -0.f, 0.f, -0.f,
    1.f, -1.f, 1.f, -1.f,
    INFINITY, -INFINITY, 1.f, -1.f,
    NAN, 1.f, 0.5f, -0.5f,
    2.f, -2.f, INFINITY, -INFINITY,
    0.f, -0.f, FLT_MAX, -FLT_MAX,
    FLT_MIN, -FLT_MIN, NAN, 0.f
  };
  static const float atan2_x[32] = {
    1.f, -1.f, 1.f, -1.f,
    1.f, 1.f, -1.f, -1.f,
    0.f, -0.f, INFINITY, -INFINITY,
    1.f, -1.f, NAN, NAN,
    1.f, 0.f, 2.f, 2.f,
    0.5f, 0.5f, 0.f, -0.f,
    INFINITY, -INFINITY, FLT_MAX, FLT_MAX,
    FLT_MIN, -FLT_MIN, NAN, -1.f
  };
  static const float arc_v[32] = {
    -1.5f, -1.f, -0.9999f, -0.5f,
    -1e-20f, -0.f, 0.f, 1e-20f,
    0.5f, 0.9999f, 1.f, 1.5f,
    -INFINITY, INFINITY, NAN, 0.25f,
    -0.25f, -0.75f, 0.75f, -0.9f,
    0.9f, -0.99f, 0.99f, -0.1f,
    0.1f, -1e-6f, 1e-6f, -2.f,
    2.f, -FLT_MAX, FLT_MAX, 0.6f
  };
  static const float hyp_v[32] = {
    -INFINITY, -128.f, -89.f, -88.f,
    -20.f, -1.f, -0.5f * M_LN2f, -1e-6f,
    -0.f, 0.f, 1e-6f, 0.5f * M_LN2f,
    1.f, 20.f, 88.f, 89.f,
    128.f, INFINITY, NAN, -50.f,
    -10.f, -5.f, -2.f, -0.1f,
    -1e-4f, 1e-4f, 0.1f, 2.f,
    5.f, 10.f, 50.f, FLT_MAX
  };
  static const float asinh_v[32] = {
    -INFINITY, -FLT_MAX, -1e20f, -100.f,
    -10.f, -1.f, -0.5f, -1e-5f,
    -1e-20f, -0.f, 0.f, 1e-20f,
    1e-5f, 0.5f, 1.f, 10.f,
    100.f, 1e20f, FLT_MAX, INFINITY,
    NAN, -1e10f, -1e5f, -5.f,
    -2.f, -0.1f, -1e-8f, 1e-8f,
    0.1f, 2.f, 5.f, 1e5f
  };
  static const float acosh_v[32] = {
    -INFINITY, -1.f, -0.f, 0.f,
    0.5f, 0.9999f, 1.f, 1.00001f,
    1.001f, 1.5f, 2.f, 10.f,
    100.f, 1e20f, FLT_MAX, INFINITY,
    NAN, -FLT_MAX, -10.f, 0.9f,
    1.0001f, 1.01f, 1.1f, 1.25f,
    3.f, 5.f, 20.f, 50.f,
    1000.f, 1e10f, 1e15f, 1e30f
  };
  static const float atanh_v[32] = {
    -INFINITY, -2.f, -1.0001f, -1.f,
    -0.9999f, -0.99f, -0.5f, -0.1f,
    -1e-6f, -1e-20f, -0.f, 0.f,
    1e-20f, 1e-6f, 0.1f, 0.5f,
    0.99f, 0.9999f, 1.f, 1.0001f,
    2.f, INFINITY, NAN, -FLT_MAX,
    -10.f, -0.75f, -0.25f, -1e-3f,
    1e-3f, 0.25f, 0.75f, FLT_MAX
  };
  static const float erf_v[32] = {
    -INFINITY, -20.f, -10.f, -4.f,
    -1.5f, -1.f, -0.5f, -1e-20f,
    -0.f, 0.f, 1e-20f, 0.5f,
    1.f, 1.5f, 4.f, 10.f,
    20.f, INFINITY, NAN, -FLT_MAX,
    -6.f, -3.f, -2.f, -0.75f,
    -0.25f, -1e-4f, 1e-4f, 0.25f,
    0.75f, 2.f, 3.f, 6.f
  };
  static const float copysign_x[16] = {
    1.f, -1.f, 0.f, -0.f, INFINITY, -INFINITY, NAN, -NAN,
    2.5f, -2.5f, FLT_MIN, -FLT_MIN, FLT_MAX, -FLT_MAX, 0.f, -0.f
  };
  static const float copysign_y[16] = {
    -2.f, 2.f, -3.f, 3.f, -1.f, 1.f, -1.f, 1.f,
    -0.f, 0.f, -INFINITY, INFINITY, -NAN, NAN, -0.f, 0.f
  };
  static const float modmin_a[16] = {
    3.f, -3.f, 3.f, -3.f, 5.f, -5.f, 0.f, -0.f,
    4.f, -4.f, 1e10f, -1e10f, 1e-10f, -1e-10f, 2.f, -2.f
  };
  static const float modmin_b[16] = {
    4.f, 4.f, -4.f, -4.f, 3.f, -3.f, 5.f, -5.f,
    0.f, -0.f, 2e10f, -2e10f, 2e-10f, -2e-10f, 2.f, -2.f
  };
  static const float flim_d1[16] = {
    -2.f, -0.5f, 0.f, 0.1f, 0.25f, 1.f / 3.f, 0.5f, 0.75f,
    1.f, 1.5f, 2.f, 2.5f, 3.f, 10.f, 1.f, -1.f
  };
  static const float flim_d2[16] = {
    1.f, 1.f, 1.f, 1.f, 1.f, 1.f, 1.f, 1.f,
    1.f, 1.f, 1.f, 1.f, 1.f, 1.f, 0.f, -0.f
  };
  static const float eq_a[16] = {
    1.f, 1.f, 1.f, 1.f, 1.f, 1.f, 1.f, 1.f,
    2.f, 0.f, 0.f, 1.f, 1.f, 1.f, 1.f, 1.f
  };
  static const float eq_b[16] = {
    -6.f, -6.f, -6.f, -6.f, -1.f, 0.f, 0.f, -1e6f,
    -12.f, 1.f, 0.f, -3.f, 3.f, -2.f, 1.f, -10.f
  };
  static const float eq_c[16] = {
    11.f, 11.f, 11.f, 12.f, 1.f, 0.f, 1e-6f, 1.f,
    22.f, -5.f, 2.f, 3.f, 3.f, -1.f, 0.f, 31.f
  };
  static const float eq_d[16] = {
    -6.f, -6.f, -6.f, -8.f, -1.f, -8.f, -1.f, -1.f,
    -12.f, 6.f, -6.f, -1.f, 1.f, 2.f, -1.f, -30.f
  };
  static const float eq_x1[16] = {
    0.5f, 1.5f, 2.5f, 1.5f, 0.5f, 1.5f, 0.5f, 0.f,
    2.5f, 2.5f, 2.5f, 0.5f, -1.5f, 1.5f, 0.5f, 4.5f
  };
  static const float eq_x2[16] = {
    1.5f, 2.5f, 3.5f, 2.5f, 1.5f, 2.5f, 1.5f, 2.f,
    3.5f, 3.5f, 3.5f, 1.5f, -0.5f, 2.5f, 1.5f, 5.5f
  };
  static const float pown_x[32] = {
    10.f, -10.f, 2.f, -2.f, 10.f, -10.f, 2.f, -2.f,
    10.f, -10.f, 2.f, -2.f, 10.f, -10.f, 2.f, -2.f,
    10.f, -10.f, 2.f, -2.f, 10.f, -10.f, 2.f, -2.f,
    10.f, -10.f, 2.f, -2.f, 10.f, -10.f, 2.f, -2.f
  };
  static const int pown_e[32] = {
    -51, -50, -45, -40, -38, -35, -31, -20,
    -10, -5, -2, -1, 0, 1, 2, 5,
    10, 20, 31, 35, 37, 38, 39, 40,
    -44, -39, -15, -3, 3, 15, 25, 36
  };
  static const float int_x1[16] = {
    0.f, 0.f, 1.f, -1.f, 0.5f, -2.f, 1.f, -3.f,
    0.f, 0.1f, -0.5f, 2.f, -1.5f, 0.25f, -0.25f, 1.5f
  };
  static const float int_x2[16] = {
    1.f, 2.f, 2.f, 0.f, 1.5f, -1.f, 3.f, -1.f,
    0.5f, 1.1f, 1.5f, 4.f, 0.5f, 1.25f, 0.75f, 2.5f
  };
  double trig_dv[32], tan_dv[32];
  float trig_v[32], tan_v[32];
  MatrixDouble cd[4], czd[5];
  MatrixFloat cf[4], czf[5];
  JBDOUBLE darray[15], darray2[15], kd[3];
  JBFLOAT farray[15], farray2[15], kf[3];
  char buffer[JB_BUFFER_SIZE], buffer2[JB_BUFFER_SIZE];
  JBMFarray *fa, *fa2, *fa3;
  JBDOUBLE *darray3;
  JBFLOAT *farray3, *A1f, *A2f, *A3f;
  JBDOUBLE d, d2;
  JBFLOAT f, f2;
  double x, y;
  float xf, yf;
  size_t vlmax32, vlmax64;
#ifdef __SSE4_2__
  double *d_1, *d_2;
  uint64_t *L_1;
  __m128d d_2xf64, d2_2xf64;
#ifdef __AVX2__
  __m256d d_4xf64, d2_4xf64;
#ifdef JBM_AVX512
  __m512d d_8xf64, d2_8xf64;
  __mmask8 m_8;
#endif
#endif
#elifdef __riscv_vector
  double *d_1, *d_2;
  uint64_t *L_1;
  vfloat64m1_t d_2xf64, d2_2xf64, d_4xf64, d2_4xf64, d_8xf64, d2_8xf64;
  vuint64m1_t m_2xf64, m2_2xf64, m_4xf64, m2_4xf64, m_8xf64, m2_8xf64;
#elifdef __ARM_FEATURE_SVE2
  size_t vlmax32, vlmax64;
  double *d_1, *d_2;
  uint64_t *L_1;
  vfloat64m1_t d_2xf64, d2_2xf64, d_4xf64, d2_4xf64, d_8xf64, d2_8xf64;
  vuint64m1_t m_2xf64, m2_2xf64, m_4xf64, m2_4xf64, m_8xf64, m2_8xf64;
#elifdef __ARM_NEON
  double *d_1, *d_2;
  uint64_t *L_1;
  float64x2_t d_2xf64, d2_2xf64;
  uint64x2_t m_2xf64, m2_2xf64;
#endif
  long long int iL, iL2;
  unsigned long long int uL, uL2;
  long int il, il2;
  unsigned long int ul, ul2;
  int i, is, is2;
  unsigned int n, us, us2;

#define TOL_BASE_f32  p[0]
#define TOL_BASE_f64  pd[0]
#define TOL_EXP_f32   p[3]
#define TOL_EXP_f64   pd[6]
#define TOL_EXP10_f32 p[4]
#define TOL_EXP10_f64 pd[7]
#define TOL_POW_f32   p[3]
#define TOL_POW_f64   pd[5]
#define TOL_ARC_f32   p[1]
#define TOL_ARC_f64   pd[0]
#define TOL_HYP_f32   p[2]
#define TOL_HYP_f64   pd[6]

  // constants
  printf ("FLT_MIN=%.7e FLT_MAX=%.7e\n", FLT_MIN, FLT_MAX);
  printf ("FLT_EPSILON=%.7e FLT_TRUE_MIN=%.7e\n", FLT_EPSILON, FLT_TRUE_MIN);
  printf ("DBL_MIN=%.16le DBL_MAX=%.16le\n", DBL_MIN, DBL_MAX);
  printf ("DBL_EPSILON=%.16le DBL_TRUE_MIN=%.16le\n",
          DBL_EPSILON, DBL_TRUE_MIN);

  // extreme values
  printf ("max x for exp2=%.7e=%.7e\n",
          number_max_f32 (jbm_f32_exp2), (float) FLT_MAX_EXP);

  printf ("max x for exp=%.7e\n", number_max_f32 (jbm_f32_exp));
  printf ("max x for exp10=%.7e=%.7e\n",
          number_max_f32 (jbm_f32_exp10), (float) FLT_MAX_10_EXP);
  printf ("max x for expm1=%.7e\n", number_max_f32 (jbm_f32_expm1));
  printf ("min x for log2=%.7e\n", number_min_f32 (jbm_f32_log2));
  printf ("min x for log=%.7e\n", number_min_f32 (jbm_f32_log));
  printf ("min x for log10=%.7e\n", number_min_f32 (jbm_f32_log10));
  printf ("max x for sinh=%.7e\n", number_max_f32 (jbm_f32_sinh));
  printf ("max x for cosh=%.7e\n", number_max_f32 (jbm_f32_cosh));
  x = number_find_f64 (erfc, (double) JBM_FLT_MIN, 1., 100.);
  printf ("erfc(x)=JBM_FLT_MIN => x=%.16le\n", x);

  printf ("max x for exp2=%.16le=%.16le\n",
          number_max_f64 (jbm_f64_exp2), (double) DBL_MAX_EXP);
  printf ("max x for exp=%.16le\n", number_max_f64 (jbm_f64_exp));
  printf ("max x for exp10=%.16le=%.16le\n",
          number_max_f64 (jbm_f64_exp10), (double) DBL_MAX_10_EXP);
  printf ("max x for expm1=%.16le\n", number_max_f64 (jbm_f64_expm1));
  printf ("min x for log2=%.16le\n", number_min_f64 (jbm_f64_log2));
  printf ("min x for log=%.16le\n", number_min_f64 (jbm_f64_log));
  printf ("min x for log10=%.16le\n", number_min_f64 (jbm_f64_log10));
  printf ("max x for sinh=%.16le\n", number_max_f64 (jbm_f64_sinh));
  printf ("max x for cosh=%.16le\n", number_max_f64 (jbm_f64_cosh));
  x = number_find_f64 (erfc, (double) JBM_DBL_MIN, 1., 100.);
  printf ("erfc(x)=JBM_DBL_MIN => x=%.16le\n", x);

  // init some vectors
  for (i = 0; i < 32; ++i)
    {
      trig_v[i] = (float) (i - 16) * M_PIf / 6.f;
      trig_dv[i] = (double) (i - 16) * M_PI / 6.;
    }
  is = 0;
  for (i = -18; i < 20; ++i)
    if (i % 3 != 0 || i % 6 == 0)
      {
        tan_v[is] = (float) i *M_PIf / 6.f;
        tan_dv[is] = (double) i *M_PI / 6.;
        ++is;
      }

  // checks

  // scalar 32 bits
  printf ("Checking 32 bits functions\n");
  for (i = 0; i < (int) N_ELEMENTS (frexp_v); ++i)
    if (!check_frexp_ldexp_f32 (frexp_v[i], p[0]))
      return 1;
  EDGE_SUITE (f32, 1, f,);
  RANGE_SUITE (f32, 1, f);

  // scalar 64 bits
  printf ("Checking 64 bits functions\n");
  for (i = 0; i < (int) N_ELEMENTS (frexp_dv); ++i)
    if (!check_frexp_ldexp_f64 (frexp_dv[i], pd[0]))
      return 1;
  EDGE_SUITE (f64, 1,, d);
  RANGE_SUITE (f64, 1,);

#if JBM_VECTORIZED

  // 128 bits
  EDGE_SUITE (f32, 4, f,);
  RANGE_SUITE (f32, 4, f);
  EDGE_SUITE (f64, 2,, d);
  RANGE_SUITE (f64, 2,);

  // 256 bits
#if defined (__AVX2__) || defined (__riscv_vector) \
  || defined (__ARM_FEATURE_SVE2)
  EDGE_SUITE (f32, 8, f,);
  RANGE_SUITE (f32, 8, f);
  EDGE_SUITE (f64, 4,, d);
  RANGE_SUITE (f64, 4,);
#endif

  // 512 bits
#if defined (JBM_AVX512) || defined (__riscv_vector) \
  || defined (__ARM_FEATURE_SVE2)
  EDGE_SUITE (f32, 16, f,);
  RANGE_SUITE (f32, 16, f);
  EDGE_SUITE (f64, 8,, d);
  RANGE_SUITE (f64, 8,);
#endif

#endif

  for (i = 0; i < 3; ++i)
    cf[i].C = Cf[i], cf[i].E = Ef[i];
  for (i = 0; i < 4; ++i)
    cf[i].D = Df[i], cf[i].H = Hf[i];
  for (i = 0; i < 4; ++i)
    czf[i].C = Czf[i], czf[i].E = Ezf[i];
  for (i = 0; i < 5; ++i)
    czf[i].D = Dzf[i], czf[i].H = Hzf[i];
  for (i = 0; i < 3; ++i)
    cd[i].C = Cd[i], cd[i].E = Ed[i];
  for (i = 0; i < 4; ++i)
    cd[i].D = Dd[i], cd[i].H = Hd[i];
  for (i = 0; i < 4; ++i)
    czd[i].C = Czd[i], czd[i].E = Ezd[i];
  for (i = 0; i < 5; ++i)
    czd[i].D = Dzd[i], czd[i].H = Hzd[i];
  is = jbm_min (1, -1);
  printf ("min(1,-1)=%d\n", is);
  is = jbm_max (1, -1);
  printf ("max(1,-1)=%d\n", is);
  is = jbm_modmin (1, -1);
  printf ("modmin(1,-1)=%d\n", is);
  is = jbm_modmin (1, 2);
  printf ("modmin(1,2)=%d\n", is);
  is = jbm_modmin (-2, -1);
  printf ("modmin(-2,-1)=%d\n", is);
  is = jbm_dbl (1);
  printf ("dbl(1)=%d\n", is);
  is = jbm_sqr (-1);
  printf ("sqr(-1)=%d\n", is);
  is = 1, is2 = -1;
  jbm_change (&is, &is2);
  printf ("change(1,-1)=(%d,%d)\n", is, is2);
  us = jbm_minu (1, 2);
  printf ("minu(1,2)=%u\n", us);
  us = jbm_maxu (1, 2);
  printf ("maxu(1,2)=%u\n", us);
  us = jbm_dblu (1);
  printf ("dblu(1)=%u\n", us);
  us = jbm_sqru (1);
  printf ("sqru(1)=%u\n", us);
  us = 1, us2 = 2;
  jbm_changeu (&us, &us2);
  printf ("changeu(1,2)=(%u,%u)\n", us, us2);
  il = jbm_minl (1l, -1l);
  printf ("minl(1l,-1l)=%ld\n", il);
  il = jbm_maxl (1l, -1l);
  printf ("maxl(1l,-1l)=%ld\n", il);
  il = jbm_modminl (1l, -1l);
  printf ("modminl(1l,-1l)=%ld\n", il);
  il = jbm_modminl (1l, 2l);
  printf ("modminl(1l,2l)=%ld\n", il);
  il = jbm_modminl (-2l, -1l);
  printf ("modminl(-2l,-1l)=%ld\n", il);
  il = jbm_dbll (1l);
  printf ("dbll(1l)=%ld\n", il);
  il = jbm_sqrl (-1l);
  printf ("sqrl(-1l)=%ld\n", il);
  il = 1l, il2 = -1l;
  jbm_changel (&il, &il2);
  printf ("changel(1l,-1l)=(%ld,%ld)\n", il, il2);
  ul = jbm_minul (1l, 2l);
  printf ("minul(1l,2l)=%lu\n", ul);
  ul = jbm_maxul (1l, 2l);
  printf ("maxul(1l,2l)=%lu\n", ul);
  ul = jbm_dblul (1l);
  printf ("dblul(1l)=%lu\n", ul);
  ul = jbm_sqrul (1l);
  printf ("sqrul(1l)=%lu\n", ul);
  ul = 1l, ul2 = 2l;
  jbm_changeul (&ul, &ul2);
  printf ("changeul(1l,2l)=(%lu,%lu)\n", ul, ul2);
  iL = jbm_minll (1L, -1L);
  printf ("minll(1L,-1L)=%lld\n", iL);
  iL = jbm_maxll (1L, -1L);
  printf ("maxll(1L,-1L)=%lld\n", iL);
  iL = jbm_modminll (1L, -1L);
  printf ("modminll(1L,-1L)=%lld\n", iL);
  iL = jbm_modminll (1L, 2L);
  printf ("modminll(1L,2L)=%lld\n", iL);
  iL = jbm_modminll (-2L, -1L);
  printf ("modminll(-2L,-1L)=%lld\n", iL);
  iL = jbm_dblll (1L);
  printf ("dbll((1L)=%lld\n", iL);
  iL = jbm_sqrll (-1L);
  printf ("sqrll(-1L)=%lld\n", iL);
  iL = 1L, iL2 = -1L;
  jbm_changell (&iL, &iL2);
  printf ("changell(1L,-1L)=(%lld,%lld)\n", iL, iL2);
  uL = jbm_minull (1L, 2L);
  printf ("minull(1L,2L)=%llu\n", uL);
  uL = jbm_maxull (1L, 2L);
  printf ("maxull(1L,2L)=%llu\n", uL);
  uL = jbm_dblull (1L);
  printf ("dbLull(1L)=%llu\n", uL);
  uL = jbm_sqrull (1L);
  printf ("sqrull(1L)=%llu\n", uL);
  uL = 1L, uL2 = 2L;
  jbm_changeull (&uL, &uL2);
  printf ("changeull(1L,2L)=(%llu,%llu)\n", uL, uL2);

  printf ("small(0)=%d\n", jbm_small ((JBFLOAT) 0.));
  printf ("small(1)=%d\n", jbm_small ((JBFLOAT) 1.));
  SNPRINTF (buffer, JB_BUFFER_SIZE, FWF,
            jbm_fmodmin ((JBFLOAT) 1., (JBFLOAT) 2.));
  printf ("fmodmin(1,2)=%s\n", buffer);
  SNPRINTF (buffer, JB_BUFFER_SIZE, FWF,
            jbm_fmodmin ((JBFLOAT) - 1., (JBFLOAT) - 2.));
  printf ("fmodmin(-1,-2)=%s\n", buffer);
  SNPRINTF (buffer, JB_BUFFER_SIZE, FWF,
            jbm_fmodmin ((JBFLOAT) 1., (JBFLOAT) - 2.));
  printf ("fmodmin(1,-2)=%s\n", buffer);
  SNPRINTF (buffer, JB_BUFFER_SIZE, FWF, jbm_fdbl ((JBFLOAT) 1.));
  printf ("fdbl(1)=%s\n", buffer);
  SNPRINTF (buffer, JB_BUFFER_SIZE, FWF, jbm_fsqr ((JBFLOAT) - 2.));
  printf ("fsqr(-2)=%s\n", buffer);
  SNPRINTF (buffer, JB_BUFFER_SIZE, FWF,
            jbm_extrapolate ((JBFLOAT) 0., (JBFLOAT) 1., (JBFLOAT) - 2.,
                             (JBFLOAT) 3., (JBFLOAT) 2.));
  printf ("extrapolate(0,1,-2,3,2)=%s\n", buffer);
  SNPRINTF (buffer, JB_BUFFER_SIZE, FWF,
            jbm_interpolate ((JBFLOAT) 0., (JBFLOAT) - 2., (JBFLOAT) 1.,
                             (JBFLOAT) 3., (JBFLOAT) 2.));
  printf ("interpolate(0,-2,1,3,2)=%s\n", buffer);
  SNPRINTF (buffer, JB_BUFFER_SIZE, FWF,
            jbm_interpolate ((JBFLOAT) 1., (JBFLOAT) - 2., (JBFLOAT) 0.,
                             (JBFLOAT) 3., (JBFLOAT) 2.));
  printf ("interpolate(1,-2,0,3,2)=%s\n", buffer);
  SNPRINTF (buffer, JB_BUFFER_SIZE, FWF,
            jbm_interpolate ((JBFLOAT) - 2., (JBFLOAT) 0., (JBFLOAT) 1.,
                             (JBFLOAT) 3., (JBFLOAT) 2.));
  printf ("interpolate(-2,0,1,3,2)=%s\n", buffer);
  SNPRINTF (buffer, JB_BUFFER_SIZE, FWF,
            jbm_v2_length ((JBFLOAT) 0., (JBFLOAT) 1., (JBFLOAT) - 2.,
                           (JBFLOAT) 3.));
  printf ("v2_length(0,1,-2,3)=%s\n", buffer);
  SNPRINTF (buffer, JB_BUFFER_SIZE, FWF,
            jbm_v3_length ((JBFLOAT) 0., (JBFLOAT) 1., (JBFLOAT) - 2.,
                           (JBFLOAT) 3., (JBFLOAT) 2., (JBFLOAT) - 3.));
  printf ("v3_length(0,1,-2,3,2,-3)=%s\n", buffer);
  f = (JBFLOAT) 1., f2 = (JBFLOAT) - 2.;
  jbm_fchange (&f, &f2);
  SNPRINTF (buffer, JB_BUFFER_SIZE, FWF, f);
  SNPRINTF (buffer2, JB_BUFFER_SIZE, FWF, f2);
  printf ("fchange(1,-2)=(%s,%s)\n", buffer, buffer2);
  SNPRINTF (buffer, JB_BUFFER_SIZE, FWF, jbm_polynomial_11 ((JBFLOAT) 0.5, pf));
  printf ("polynomial_11(0.5,pf)=%s\n", buffer);
  SNPRINTF (buffer, JB_BUFFER_SIZE, FWF, jbm_polynomial_11 ((JBFLOAT) 1., pf));
  printf ("polynomial_11(1,pf)=%s\n", buffer);
  SNPRINTF (buffer, JB_BUFFER_SIZE, FWF,
            jbm_solve_quadratic ((JBFLOAT) 2., (JBFLOAT) - 1., (JBFLOAT) - 1.,
                                 (JBFLOAT) 0., (JBFLOAT) 2.));
  printf ("solve_quadratic(2,-1,-1,0,2)=%s\n", buffer);
  SNPRINTF (buffer, JB_BUFFER_SIZE, FWF,
            jbm_solve_quadratic ((JBFLOAT) 0., (JBFLOAT) - 2., (JBFLOAT) 1.,
                                 (JBFLOAT) 0., (JBFLOAT) 2.));
  printf ("solve_quadratic(0,-2,1,0,2)=%s\n", buffer);
  SNPRINTF (buffer, JB_BUFFER_SIZE, FWF,
            jbm_solve_cubic ((JBFLOAT) 0.5, (JBFLOAT) 1., (JBFLOAT) 1.,
                             (JBFLOAT) 0.5, (JBFLOAT) - 2., (JBFLOAT) 0.));
  printf ("solve_cubic(0.5,1,1,0.5,-2,0)=%s\n", buffer);
  SNPRINTF (buffer, JB_BUFFER_SIZE, FWF,
            jbm_solve_cubic ((JBFLOAT) 0., (JBFLOAT) 2., (JBFLOAT) - 1.,
                             (JBFLOAT) - 1., (JBFLOAT) 0., (JBFLOAT) 2.));
  printf ("solve_cubic(0,2,-1,-1,0,2)=%s\n", buffer);

  SNPRINTF (buffer, JB_BUFFER_SIZE, FWF,
            jbm_flux_limiter ((JBFLOAT) 1., (JBFLOAT) 3.,
                              JBM_FLUX_LIMITER_TYPE_TOTAL));
  printf ("flux_limiter_total(1,3)=%s\n", buffer);
  SNPRINTF (buffer, JB_BUFFER_SIZE, FWF,
            jbm_flux_limiter ((JBFLOAT) 1., (JBFLOAT) 3.,
                              JBM_FLUX_LIMITER_TYPE_NULL));
  printf ("flux_limiter_null(1,3)=%s\n", buffer);
  SNPRINTF (buffer, JB_BUFFER_SIZE, FWF,
            jbm_flux_limiter ((JBFLOAT) 1., (JBFLOAT) 3.,
                              JBM_FLUX_LIMITER_TYPE_CENTRED));
  printf ("flux_limiter_centred(1,3)=%s\n", buffer);
  SNPRINTF (buffer, JB_BUFFER_SIZE, FWF,
            jbm_flux_limiter ((JBFLOAT) 1., (JBFLOAT) 0.,
                              JBM_FLUX_LIMITER_TYPE_CENTRED));
  printf ("flux_limiter_centred(1,0)=%s\n", buffer);
  SNPRINTF (buffer, JB_BUFFER_SIZE, FWF,
            jbm_flux_limiter ((JBFLOAT) - 1., (JBFLOAT) 1.,
                              JBM_FLUX_LIMITER_TYPE_SUPERBEE));
  printf ("flux_limiter_superbee(-1,1)=%s\n", buffer);
  SNPRINTF (buffer, JB_BUFFER_SIZE, FWF,
            jbm_flux_limiter ((JBFLOAT) 1., (JBFLOAT) 3.,
                              JBM_FLUX_LIMITER_TYPE_SUPERBEE));
  printf ("flux_limiter_superbee(1,3)=%s\n", buffer);
  SNPRINTF (buffer, JB_BUFFER_SIZE, FWF,
            jbm_flux_limiter ((JBFLOAT) 2., (JBFLOAT) 3.,
                              JBM_FLUX_LIMITER_TYPE_SUPERBEE));
  printf ("flux_limiter_superbee(2,3)=%s\n", buffer);
  SNPRINTF (buffer, JB_BUFFER_SIZE, FWF,
            jbm_flux_limiter ((JBFLOAT) 3., (JBFLOAT) 2.,
                              JBM_FLUX_LIMITER_TYPE_SUPERBEE));
  printf ("flux_limiter_superbee(3,2)=%s\n", buffer);
  SNPRINTF (buffer, JB_BUFFER_SIZE, FWF,
            jbm_flux_limiter ((JBFLOAT) 3., (JBFLOAT) 1.,
                              JBM_FLUX_LIMITER_TYPE_SUPERBEE));
  printf ("flux_limiter_superbee(3,1)=%s\n", buffer);
  SNPRINTF (buffer, JB_BUFFER_SIZE, FWF,
            jbm_flux_limiter ((JBFLOAT) - 1., (JBFLOAT) 1.,
                              JBM_FLUX_LIMITER_TYPE_MINMOD));
  printf ("flux_limiter_minmod(-1,1)=%s\n", buffer);
  SNPRINTF (buffer, JB_BUFFER_SIZE, FWF,
            jbm_flux_limiter ((JBFLOAT) 2., (JBFLOAT) 3.,
                              JBM_FLUX_LIMITER_TYPE_MINMOD));
  printf ("flux_limiter_minmod(2,3)=%s\n", buffer);
  SNPRINTF (buffer, JB_BUFFER_SIZE, FWF,
            jbm_flux_limiter ((JBFLOAT) 3., (JBFLOAT) 1.,
                              JBM_FLUX_LIMITER_TYPE_MINMOD));
  printf ("flux_limiter_minmod(3,1)=%s\n", buffer);
  SNPRINTF (buffer, JB_BUFFER_SIZE, FWF,
            jbm_flux_limiter ((JBFLOAT) - 1., (JBFLOAT) 1.,
                              JBM_FLUX_LIMITER_TYPE_VAN_LEER));
  printf ("flux_limiter_VanLeer(-1,1)=%s\n", buffer);
  SNPRINTF (buffer, JB_BUFFER_SIZE, FWF,
            jbm_flux_limiter ((JBFLOAT) 2., (JBFLOAT) 3.,
                              JBM_FLUX_LIMITER_TYPE_VAN_LEER));
  printf ("flux_limiter_VanLeer(2,3)=%s\n", buffer);
  SNPRINTF (buffer, JB_BUFFER_SIZE, FWF,
            jbm_flux_limiter ((JBFLOAT) - 1., (JBFLOAT) 1.,
                              JBM_FLUX_LIMITER_TYPE_VAN_ALBADA));
  printf ("flux_limiter_VanAlbada(-1,1)=%s\n", buffer);
  SNPRINTF (buffer, JB_BUFFER_SIZE, FWF,
            jbm_flux_limiter ((JBFLOAT) 2., (JBFLOAT) 3.,
                              JBM_FLUX_LIMITER_TYPE_VAN_ALBADA));
  printf ("flux_limiter_VanAlbada(2,3)=%s\n", buffer);
  SNPRINTF (buffer, JB_BUFFER_SIZE, FWF,
            jbm_flux_limiter ((JBFLOAT) - 1., (JBFLOAT) 1.,
                              JBM_FLUX_LIMITER_TYPE_MINSUPER));
  printf ("flux_limiter_minsuper(-1,1)=%s\n", buffer);
  SNPRINTF (buffer, JB_BUFFER_SIZE, FWF,
            jbm_flux_limiter ((JBFLOAT) 2., (JBFLOAT) 3.,
                              JBM_FLUX_LIMITER_TYPE_MINSUPER));
  printf ("flux_limiter_minsuper(2,3)=%s\n", buffer);
  SNPRINTF (buffer, JB_BUFFER_SIZE, FWF,
            jbm_flux_limiter ((JBFLOAT) 3., (JBFLOAT) 1.,
                              JBM_FLUX_LIMITER_TYPE_MINSUPER));
  printf ("flux_limiter_minsuper(3,1)=%s\n", buffer);
  SNPRINTF (buffer, JB_BUFFER_SIZE, FWF,
            jbm_flux_limiter ((JBFLOAT) - 1., (JBFLOAT) 1.,
                              JBM_FLUX_LIMITER_TYPE_SUPERMIN));
  printf ("flux_limiter_supermin(-1,1)=%s\n", buffer);
  SNPRINTF (buffer, JB_BUFFER_SIZE, FWF,
            jbm_flux_limiter ((JBFLOAT) 1., (JBFLOAT) 3.,
                              JBM_FLUX_LIMITER_TYPE_SUPERMIN));
  printf ("flux_limiter_supermin(1,3)=%s\n", buffer);
  SNPRINTF (buffer, JB_BUFFER_SIZE, FWF,
            jbm_flux_limiter ((JBFLOAT) 3., (JBFLOAT) 1.,
                              JBM_FLUX_LIMITER_TYPE_SUPERMIN));
  printf ("flux_limiter_supermin(3,1)=%s\n", buffer);
  SNPRINTF (buffer, JB_BUFFER_SIZE, FWF,
            jbm_flux_limiter ((JBFLOAT) - 1., (JBFLOAT) 1.,
                              JBM_FLUX_LIMITER_TYPE_MONOTONIZED_CENTRAL));
  printf ("flux_limiter_monotonized_central(-1,1)=%s\n", buffer);
  SNPRINTF (buffer, JB_BUFFER_SIZE, FWF,
            jbm_flux_limiter ((JBFLOAT) 0.5, (JBFLOAT) 3.,
                              JBM_FLUX_LIMITER_TYPE_MONOTONIZED_CENTRAL));
  printf ("flux_limiter_monotonized_central(0.5,3)=%s\n", buffer);
  SNPRINTF (buffer, JB_BUFFER_SIZE, FWF,
            jbm_flux_limiter ((JBFLOAT) 2., (JBFLOAT) 3.,
                              JBM_FLUX_LIMITER_TYPE_MONOTONIZED_CENTRAL));
  printf ("flux_limiter_monotonized_central(2,3)=%s\n", buffer);
  SNPRINTF (buffer, JB_BUFFER_SIZE, FWF,
            jbm_flux_limiter ((JBFLOAT) 3., (JBFLOAT) 0.5,
                              JBM_FLUX_LIMITER_TYPE_MONOTONIZED_CENTRAL));
  printf ("flux_limiter_monotonized_central(3,0.5)=%s\n", buffer);
  SNPRINTF (buffer, JB_BUFFER_SIZE, FWF,
            jbm_flux_limiter ((JBFLOAT) - 1., (JBFLOAT) 1.,
                              JBM_FLUX_LIMITER_TYPE_MEAN));
  printf ("flux_limiter_mean(-1,1)=%s\n", buffer);
  SNPRINTF (buffer, JB_BUFFER_SIZE, FWF,
            jbm_flux_limiter ((JBFLOAT) 2., (JBFLOAT) 3.,
                              JBM_FLUX_LIMITER_TYPE_MEAN));
  printf ("flux_limiter_mean(2,3)=%s\n", buffer);
  SNPRINTF (buffer, JB_BUFFER_SIZE, FWF,
            jbm_integral (fn0f, (JBFLOAT) 0., (JBFLOAT) 1.));
  printf ("integral(1,0,1)=%s\n", buffer);
  SNPRINTF (buffer, JB_BUFFER_SIZE, FWF,
            jbm_integral (fn1f, (JBFLOAT) 0., (JBFLOAT) 1.));
  printf ("integral(x,0,1)=%s\n", buffer);
  SNPRINTF (buffer, JB_BUFFER_SIZE, FWF,
            jbm_integral (fn2f, (JBFLOAT) 0., (JBFLOAT) 1.));
  printf ("integral(x^2,0,1)=%s\n", buffer);
  SNPRINTF (buffer, JB_BUFFER_SIZE, FWF,
            jbm_integral (fn3f, (JBFLOAT) 0., (JBFLOAT) 1.));
  printf ("integral(x^3,0,1)=%s\n", buffer);
  SNPRINTF (buffer, JB_BUFFER_SIZE, FWF,
            jbm_integral (fn4f, (JBFLOAT) 0., (JBFLOAT) 1.));
  printf ("integral(x^4,0,1)=%s\n", buffer);
  SNPRINTF (buffer, JB_BUFFER_SIZE, FWF,
            jbm_integral (fn5f, (JBFLOAT) 0., (JBFLOAT) 1.));
  printf ("integral(x^5,0,1)=%s\n", buffer);
  SNPRINTF (buffer, JB_BUFFER_SIZE, FWF,
            jbm_integral (fn6f, (JBFLOAT) 0., (JBFLOAT) 1.));
  printf ("integral(x^6,0,1)=%s\n", buffer);
  SNPRINTF (buffer, JB_BUFFER_SIZE, FWF,
            jbm_integral (fn7f, (JBFLOAT) 0., (JBFLOAT) 1.));
  printf ("integral(x^7,0,1)=%s\n", buffer);
  SNPRINTF (buffer, JB_BUFFER_SIZE, FWF,
            jbm_integral (fn8f, (JBFLOAT) 0., (JBFLOAT) 1.));
  printf ("integral(x^8,0,1)=%s\n", buffer);
  SNPRINTF (buffer, JB_BUFFER_SIZE, FWF,
            jbm_integral (fn9f, (JBFLOAT) 0., (JBFLOAT) 1.));
  printf ("integral(x^9,0,1)=%s\n", buffer);
  SNPRINTF (buffer, JB_BUFFER_SIZE, FWF,
            jbm_integral (fn10f, (JBFLOAT) 0., (JBFLOAT) 1.));
  printf ("integral(x^10,0,1)=%s\n", buffer);
  SNPRINTF (buffer, JB_BUFFER_SIZE, FWF,
            jbm_integral (fn11f, (JBFLOAT) 0., (JBFLOAT) 1.));
  printf ("integral(x^11,0,1)=%s\n", buffer);
  SNPRINTF (buffer, JB_BUFFER_SIZE, FWF,
            jbm_integral (fn12f, (JBFLOAT) 0., (JBFLOAT) 1.));
  printf ("integral(x^12,0,1)=%s\n", buffer);
  SNPRINTF (buffer, JB_BUFFER_SIZE, FWF,
            jbm_integral (fn13f, (JBFLOAT) 0., (JBFLOAT) 1.));
  printf ("integral(x^13,0,1)=%s\n", buffer);
  SNPRINTF (buffer, JB_BUFFER_SIZE, FWF,
            jbm_integral (fn14f, (JBFLOAT) 0., (JBFLOAT) 1.));
  printf ("integral(x^14,0,1)=%s\n", buffer);

  printf ("smalll(0)=%d\n", jbm_smalll ((JBDOUBLE) 0.));
  printf ("smalll(1)=%d\n", jbm_smalll ((JBDOUBLE) 1.));
  SNPRINTFL (buffer, JB_BUFFER_SIZE, FWL,
             jbm_fmodminl ((JBDOUBLE) 1., (JBDOUBLE) 2.));
  printf ("fmodminl(1,2)=%s\n", buffer);
  SNPRINTFL (buffer, JB_BUFFER_SIZE, FWL,
             jbm_fmodminl ((JBDOUBLE) - 1., (JBDOUBLE) - 2.));
  printf ("fmodminl(-1,-2)=%s\n", buffer);
  SNPRINTFL (buffer, JB_BUFFER_SIZE, FWL,
             jbm_fmodminl ((JBDOUBLE) 1., (JBDOUBLE) - 2.));
  printf ("fmodminl(1,-2)=%s\n", buffer);
  SNPRINTFL (buffer, JB_BUFFER_SIZE, FWL, jbm_fdbll ((JBDOUBLE) 1.));
  printf ("fdbll(1)=%s\n", buffer);
  SNPRINTFL (buffer, JB_BUFFER_SIZE, FWL, jbm_fsqrl ((JBDOUBLE) - 2.));
  printf ("fsqrl(-2)=%s\n", buffer);
  SNPRINTFL (buffer, JB_BUFFER_SIZE, FWL,
             jbm_extrapolatel ((JBDOUBLE) 0., (JBDOUBLE) 1., (JBDOUBLE) - 2.,
                               (JBDOUBLE) 3., (JBDOUBLE) 2.));
  printf ("extrapolatel(0,1,-2,3,2)=%s\n", buffer);
  SNPRINTFL (buffer, JB_BUFFER_SIZE, FWL,
             jbm_interpolatel ((JBDOUBLE) 0., (JBDOUBLE) - 2., (JBDOUBLE) 1.,
                               (JBDOUBLE) 3., (JBDOUBLE) 2.));
  printf ("interpolatel(0,-2,1,3,2)=%s\n", buffer);
  SNPRINTFL (buffer, JB_BUFFER_SIZE, FWL,
             jbm_interpolatel ((JBDOUBLE) 1., (JBDOUBLE) - 2., (JBDOUBLE) 0.,
                               (JBDOUBLE) 3., (JBDOUBLE) 2.));
  printf ("interpolatel(1,-2,0,3,2)=%s\n", buffer);
  SNPRINTFL (buffer, JB_BUFFER_SIZE, FWL,
             jbm_interpolatel ((JBDOUBLE) - 2., (JBDOUBLE) 0., (JBDOUBLE) 1.,
                               (JBDOUBLE) 3., (JBDOUBLE) 2.));
  printf ("interpolatel(-2,0,1,3,2)=%s\n", buffer);
  SNPRINTFL (buffer, JB_BUFFER_SIZE, FWL,
             jbm_v2_lengthl ((JBDOUBLE) 0., (JBDOUBLE) 1., (JBDOUBLE) - 2.,
                             (JBDOUBLE) 3.));
  printf ("v2_lengthl(0,1,-2,3)=%s\n", buffer);
  SNPRINTFL (buffer, JB_BUFFER_SIZE, FWL,
             jbm_v3_lengthl ((JBDOUBLE) 0., (JBDOUBLE) 1., (JBDOUBLE) - 2.,
                             (JBDOUBLE) 3., (JBDOUBLE) 2., (JBDOUBLE) - 3.));
  printf ("v3_lengthl(0,1,-2,3,2,-3)=%s\n", buffer);
  d = (JBDOUBLE) 1., d2 = (JBDOUBLE) - 2.;
  jbm_fchangel (&d, &d2);
  SNPRINTFL (buffer, JB_BUFFER_SIZE, FWL, d);
  SNPRINTFL (buffer2, JB_BUFFER_SIZE, FWL, d2);
  printf ("fchangel(1,-2)=(%s,%s)\n", buffer, buffer2);
  SNPRINTFL (buffer, JB_BUFFER_SIZE, FWL,
             jbm_polynomial_11l ((JBDOUBLE) 0.5, pd));
  printf ("polynomial_11l(0.5,pd)=%s\n", buffer);
  SNPRINTFL (buffer, JB_BUFFER_SIZE, FWL,
             jbm_polynomial_11l ((JBDOUBLE) 1., pd));
  printf ("polynomial_11l(1,pd)=%s\n", buffer);
  SNPRINTFL (buffer, JB_BUFFER_SIZE, FWL,
             jbm_solve_quadraticl ((JBDOUBLE) 2., (JBDOUBLE) - 1.,
                                   (JBDOUBLE) - 1., (JBDOUBLE) 0.,
                                   (JBDOUBLE) 2.));
  printf ("solve_quadraticl(2,-1,-1,0,2)=%s\n", buffer);
  SNPRINTFL (buffer, JB_BUFFER_SIZE, FWL,
             jbm_solve_quadraticl ((JBDOUBLE) 0., (JBDOUBLE) - 2.,
                                   (JBDOUBLE) 1., (JBDOUBLE) 0.,
                                   (JBDOUBLE) 2.));
  printf ("solve_quadraticl(0,-2,1,0,2)=%s\n", buffer);
  SNPRINTFL (buffer, JB_BUFFER_SIZE, FWL,
             jbm_solve_cubicl ((JBDOUBLE) 0.5, (JBDOUBLE) 1., (JBDOUBLE) 1.,
                               (JBDOUBLE) 0.5, (JBDOUBLE) - 2., (JBDOUBLE) 0.));
  printf ("solve_cubicl(0.5,1,1,0.5,-2,0)=%s\n", buffer);
  SNPRINTFL (buffer, JB_BUFFER_SIZE, FWL,
             jbm_solve_cubicl ((JBDOUBLE) 0., (JBDOUBLE) 2., (JBDOUBLE) - 1.,
                               (JBDOUBLE) - 1., (JBDOUBLE) 0., (JBDOUBLE) 2.));
  printf ("solve_cubicl(0,2,-1,-1,0,2)=%s\n", buffer);

  SNPRINTFL (buffer, JB_BUFFER_SIZE, FWL,
             jbm_flux_limiterl ((JBDOUBLE) 1., (JBDOUBLE) 3.,
                                JBM_FLUX_LIMITER_TYPE_TOTAL));
  printf ("flux_limiter_totall(1,3)=%s\n", buffer);
  SNPRINTFL (buffer, JB_BUFFER_SIZE, FWL,
             jbm_flux_limiterl ((JBDOUBLE) 1., (JBDOUBLE) 3.,
                                JBM_FLUX_LIMITER_TYPE_NULL));
  printf ("flux_limiter_nulll(1,3)=%s\n", buffer);
  SNPRINTFL (buffer, JB_BUFFER_SIZE, FWL,
             jbm_flux_limiterl ((JBDOUBLE) 1., (JBDOUBLE) 3.,
                                JBM_FLUX_LIMITER_TYPE_CENTRED));
  printf ("flux_limiter_centredl(1,3)=%s\n", buffer);
  SNPRINTFL (buffer, JB_BUFFER_SIZE, FWL,
             jbm_flux_limiterl ((JBDOUBLE) 1., (JBDOUBLE) 0.,
                                JBM_FLUX_LIMITER_TYPE_CENTRED));
  printf ("flux_limiter_centredl(1,0)=%s\n", buffer);
  SNPRINTFL (buffer, JB_BUFFER_SIZE, FWL,
             jbm_flux_limiterl ((JBDOUBLE) - 1., (JBDOUBLE) 1.,
                                JBM_FLUX_LIMITER_TYPE_SUPERBEE));
  printf ("flux_limiter_superbeel(-1,1)=%s\n", buffer);
  SNPRINTFL (buffer, JB_BUFFER_SIZE, FWL,
             jbm_flux_limiterl ((JBDOUBLE) 1., (JBDOUBLE) 3.,
                                JBM_FLUX_LIMITER_TYPE_SUPERBEE));
  printf ("flux_limiter_superbeel(1,3)=%s\n", buffer);
  SNPRINTFL (buffer, JB_BUFFER_SIZE, FWL,
             jbm_flux_limiterl ((JBDOUBLE) 2., (JBDOUBLE) 3.,
                                JBM_FLUX_LIMITER_TYPE_SUPERBEE));
  printf ("flux_limiter_superbeel(2,3)=%s\n", buffer);
  SNPRINTFL (buffer, JB_BUFFER_SIZE, FWL,
             jbm_flux_limiterl ((JBDOUBLE) 3., (JBDOUBLE) 2.,
                                JBM_FLUX_LIMITER_TYPE_SUPERBEE));
  printf ("flux_limiter_superbeel(3,2)=%s\n", buffer);
  SNPRINTFL (buffer, JB_BUFFER_SIZE, FWL,
             jbm_flux_limiterl ((JBDOUBLE) 3., (JBDOUBLE) 1.,
                                JBM_FLUX_LIMITER_TYPE_SUPERBEE));
  printf ("flux_limiter_superbeel(3,1)=%s\n", buffer);
  SNPRINTFL (buffer, JB_BUFFER_SIZE, FWL,
             jbm_flux_limiterl ((JBDOUBLE) - 1., (JBDOUBLE) 1.,
                                JBM_FLUX_LIMITER_TYPE_MINMOD));
  printf ("flux_limiter_minmodl(-1,1)=%s\n", buffer);
  SNPRINTFL (buffer, JB_BUFFER_SIZE, FWL,
             jbm_flux_limiterl ((JBDOUBLE) 2., (JBDOUBLE) 3.,
                                JBM_FLUX_LIMITER_TYPE_MINMOD));
  printf ("flux_limiter_minmodl(2,3)=%s\n", buffer);
  SNPRINTFL (buffer, JB_BUFFER_SIZE, FWL,
             jbm_flux_limiterl ((JBDOUBLE) 3., (JBDOUBLE) 1.,
                                JBM_FLUX_LIMITER_TYPE_MINMOD));
  printf ("flux_limiter_minmodl(3,1)=%s\n", buffer);
  SNPRINTFL (buffer, JB_BUFFER_SIZE, FWL,
             jbm_flux_limiterl ((JBDOUBLE) - 1., (JBDOUBLE) 1.,
                                JBM_FLUX_LIMITER_TYPE_VAN_LEER));
  printf ("flux_limiter_VanLeerl(-1,1)=%s\n", buffer);
  SNPRINTFL (buffer, JB_BUFFER_SIZE, FWL,
             jbm_flux_limiterl ((JBDOUBLE) 2., (JBDOUBLE) 3.,
                                JBM_FLUX_LIMITER_TYPE_VAN_LEER));
  printf ("flux_limiter_VanLeerl(2,3)=%s\n", buffer);
  SNPRINTFL (buffer, JB_BUFFER_SIZE, FWL,
             jbm_flux_limiterl ((JBDOUBLE) - 1., (JBDOUBLE) 1.,
                                JBM_FLUX_LIMITER_TYPE_VAN_ALBADA));
  printf ("flux_limiter_VanAlbadal(-1,1)=%s\n", buffer);
  SNPRINTFL (buffer, JB_BUFFER_SIZE, FWL,
             jbm_flux_limiterl ((JBDOUBLE) 2., (JBDOUBLE) 3.,
                                JBM_FLUX_LIMITER_TYPE_VAN_ALBADA));
  printf ("flux_limiter_VanAlbadal(2,3)=%s\n", buffer);
  SNPRINTFL (buffer, JB_BUFFER_SIZE, FWL,
             jbm_flux_limiterl ((JBDOUBLE) - 1., (JBDOUBLE) 1.,
                                JBM_FLUX_LIMITER_TYPE_MINSUPER));
  printf ("flux_limiter_minsuperl(-1,1)=%s\n", buffer);
  SNPRINTFL (buffer, JB_BUFFER_SIZE, FWL,
             jbm_flux_limiterl ((JBDOUBLE) 2., (JBDOUBLE) 3.,
                                JBM_FLUX_LIMITER_TYPE_MINSUPER));
  printf ("flux_limiter_minsuperl(2,3)=%s\n", buffer);
  SNPRINTFL (buffer, JB_BUFFER_SIZE, FWL,
             jbm_flux_limiterl ((JBDOUBLE) 3., (JBDOUBLE) 1.,
                                JBM_FLUX_LIMITER_TYPE_MINSUPER));
  printf ("flux_limiter_minsuperl(3,1)=%s\n", buffer);
  SNPRINTFL (buffer, JB_BUFFER_SIZE, FWL,
             jbm_flux_limiterl ((JBDOUBLE) - 1., (JBDOUBLE) 1.,
                                JBM_FLUX_LIMITER_TYPE_SUPERMIN));
  printf ("flux_limiter_superminl(-1,1)=%s\n", buffer);
  SNPRINTFL (buffer, JB_BUFFER_SIZE, FWL,
             jbm_flux_limiterl ((JBDOUBLE) 1., (JBDOUBLE) 3.,
                                JBM_FLUX_LIMITER_TYPE_SUPERMIN));
  printf ("flux_limiter_superminl(1,3)=%s\n", buffer);
  SNPRINTFL (buffer, JB_BUFFER_SIZE, FWL,
             jbm_flux_limiterl ((JBDOUBLE) 3., (JBDOUBLE) 1.,
                                JBM_FLUX_LIMITER_TYPE_SUPERMIN));
  printf ("flux_limiter_superminl(3,1)=%s\n", buffer);
  SNPRINTFL (buffer, JB_BUFFER_SIZE, FWL,
             jbm_flux_limiterl ((JBDOUBLE) - 1., (JBDOUBLE) 1.,
                                JBM_FLUX_LIMITER_TYPE_MONOTONIZED_CENTRAL));
  printf ("flux_limiter_monotonized_centrall(-1,1)=%s\n", buffer);
  SNPRINTFL (buffer, JB_BUFFER_SIZE, FWL,
             jbm_flux_limiterl ((JBDOUBLE) 0.5, (JBDOUBLE) 3.,
                                JBM_FLUX_LIMITER_TYPE_MONOTONIZED_CENTRAL));
  printf ("flux_limiter_monotonized_centrall(0.5,3)=%s\n", buffer);
  SNPRINTFL (buffer, JB_BUFFER_SIZE, FWL,
             jbm_flux_limiterl ((JBDOUBLE) 2., (JBDOUBLE) 3.,
                                JBM_FLUX_LIMITER_TYPE_MONOTONIZED_CENTRAL));
  printf ("flux_limiter_monotonized_centrall(2,3)=%s\n", buffer);
  SNPRINTFL (buffer, JB_BUFFER_SIZE, FWL,
             jbm_flux_limiterl ((JBDOUBLE) 3., (JBDOUBLE) 0.5,
                                JBM_FLUX_LIMITER_TYPE_MONOTONIZED_CENTRAL));
  printf ("flux_limiter_monotonized_centrall(3,0.5)=%s\n", buffer);
  SNPRINTFL (buffer, JB_BUFFER_SIZE, FWL,
             jbm_flux_limiterl ((JBDOUBLE) - 1., (JBDOUBLE) 1.,
                                JBM_FLUX_LIMITER_TYPE_MEAN));
  printf ("flux_limiter_meanl(-1,1)=%s\n", buffer);
  SNPRINTFL (buffer, JB_BUFFER_SIZE, FWL,
             jbm_flux_limiterl ((JBDOUBLE) 2., (JBDOUBLE) 3.,
                                JBM_FLUX_LIMITER_TYPE_MEAN));
  printf ("flux_limiter_meanl(2,3)=%s\n", buffer);
  SNPRINTFL (buffer, JB_BUFFER_SIZE, FWL,
             jbm_integrall (fn0d, (JBDOUBLE) 0., (JBDOUBLE) 1.));
  printf ("integrall(1,0,1)=%s\n", buffer);
  SNPRINTFL (buffer, JB_BUFFER_SIZE, FWL,
             jbm_integrall (fn1d, (JBDOUBLE) 0., (JBDOUBLE) 1.));
  printf ("integrall(x,0,1)=%s\n", buffer);
  SNPRINTFL (buffer, JB_BUFFER_SIZE, FWL,
             jbm_integrall (fn2d, (JBDOUBLE) 0., (JBDOUBLE) 1.));
  printf ("integrall(x^2,0,1)=%s\n", buffer);
  SNPRINTFL (buffer, JB_BUFFER_SIZE, FWL,
             jbm_integrall (fn3d, (JBDOUBLE) 0., (JBDOUBLE) 1.));
  printf ("integrall(x^3,0,1)=%s\n", buffer);
  SNPRINTFL (buffer, JB_BUFFER_SIZE, FWL,
             jbm_integrall (fn4d, (JBDOUBLE) 0., (JBDOUBLE) 1.));
  printf ("integrall(x^4,0,1)=%s\n", buffer);
  SNPRINTFL (buffer, JB_BUFFER_SIZE, FWL,
             jbm_integrall (fn5d, (JBDOUBLE) 0., (JBDOUBLE) 1.));
  printf ("integrall(x^5,0,1)=%s\n", buffer);
  SNPRINTFL (buffer, JB_BUFFER_SIZE, FWL,
             jbm_integrall (fn6d, (JBDOUBLE) 0., (JBDOUBLE) 1.));
  printf ("integrall(x^6,0,1)=%s\n", buffer);
  SNPRINTFL (buffer, JB_BUFFER_SIZE, FWL,
             jbm_integrall (fn7d, (JBDOUBLE) 0., (JBDOUBLE) 1.));
  printf ("integrall(x^7,0,1)=%s\n", buffer);
  SNPRINTFL (buffer, JB_BUFFER_SIZE, FWL,
             jbm_integrall (fn8d, (JBDOUBLE) 0., (JBDOUBLE) 1.));
  printf ("integrall(x^8,0,1)=%s\n", buffer);
  SNPRINTFL (buffer, JB_BUFFER_SIZE, FWL,
             jbm_integrall (fn9d, (JBDOUBLE) 0., (JBDOUBLE) 1.));
  printf ("integrall(x^9,0,1)=%s\n", buffer);
  SNPRINTFL (buffer, JB_BUFFER_SIZE, FWL,
             jbm_integrall (fn10d, (JBDOUBLE) 0., (JBDOUBLE) 1.));
  printf ("integrall(x^10,0,1)=%s\n", buffer);
  SNPRINTFL (buffer, JB_BUFFER_SIZE, FWL,
             jbm_integrall (fn11d, (JBDOUBLE) 0., (JBDOUBLE) 1.));
  printf ("integrall(x^11,0,1)=%s\n", buffer);
  SNPRINTFL (buffer, JB_BUFFER_SIZE, FWL,
             jbm_integrall (fn12d, (JBDOUBLE) 0., (JBDOUBLE) 1.));
  printf ("integrall(x^12,0,1)=%s\n", buffer);
  SNPRINTFL (buffer, JB_BUFFER_SIZE, FWL,
             jbm_integrall (fn13d, (JBDOUBLE) 0., (JBDOUBLE) 1.));
  printf ("integrall(x^13,0,1)=%s\n", buffer);
  SNPRINTFL (buffer, JB_BUFFER_SIZE, FWL,
             jbm_integrall (fn14d, (JBDOUBLE) 0., (JBDOUBLE) 1.));
  printf ("integrall(x^14,0,1)=%s\n", buffer);

#ifdef __SSE4_2__

  printf ("check SSE 4.2 functions\n");
  d_1 = aligned_alloc (16, 2 * sizeof (double));
  L_1 = (uint64_t *) d_1;
  d_2 = aligned_alloc (16, 2 * sizeof (double));
  d_2xf64 = jbm_2xf64_abs (_mm_set_pd (-1., 1));
  _mm_store_pd (d_1, d_2xf64);
  printf ("2xf64_abs([1,-1])=[%.17lg,%.17lg]\n", d_1[0], d_1[1]);
  d_2xf64 = jbm_2xf64_small (_mm_set_pd (1., 0.));
  _mm_store_pd (d_1, d_2xf64);
  printf ("small_2xf64([0,1])=[%16" PRIx64 ",%16" PRIx64 "]\n", L_1[0], L_1[1]);
  d_2xf64 = jbm_2xf64_modmin (_mm_set_pd (-1., 1.), _mm_set_pd (-2., 0.5));
  _mm_store_pd (d_1, d_2xf64);
  printf ("modmin_2xf64([1,-1],[0.5,-2])=[%.17lg,%.17lg]\n", d_1[0], d_1[1]);
  d_2xf64 = jbm_2xf64_modmin (_mm_set_pd (1.0, 0.), _mm_set_pd (-2., 1.));
  _mm_store_pd (d_1, d_2xf64);
  printf ("modmin_2xf64([0,1],[1,-2])=[%.17lg,%.17lg]\n", d_1[0], d_1[1]);
  d_2xf64 = _mm_set_pd (1., 0.);
  d2_2xf64 = _mm_set_pd (-2., 1.);
  jbm_2xf64_change (&d_2xf64, &d2_2xf64);
  _mm_store_pd (d_1, d_2xf64);
  _mm_store_pd (d_2, d2_2xf64);
  printf ("2xf64_change([0,1],[1,-2])=([%.17lg,%.17lg],[%.17lg,%.17lg])\n",
          d_1[0], d_1[1], d_2[0], d_2[1]);
  d2_2xf64 = jbm_2xf64_dbl (d_2xf64);
  _mm_store_pd (d_1, d2_2xf64);
  printf ("2xf64_dbl([1,-2])=[%.17lg,%.17lg]\n", d_1[0], d_1[1]);
  d_2xf64 = jbm_2xf64_sqr (d_2xf64);
  _mm_store_pd (d_1, d_2xf64);
  printf ("2xf64_sqr([1,-2])=[%.17lg,%.17lg]\n", d_1[0], d_1[1]);
  d_2xf64 = jbm_2xf64_extrapolate (_mm_set_pd (-1., 1.),
                                   _mm_set1_pd (0.),
                                   _mm_set1_pd (2.),
                                   _mm_set1_pd (1.), _mm_set1_pd (4.));
  _mm_store_pd (d_1, d_2xf64);
  printf ("2xf64_extrapolate([1,-1],[0,0],[2,2],[1,1],[4,4])=[%.17lg,%.17lg]\n",
          d_1[0], d_1[1]);
  d_2xf64 = jbm_2xf64_interpolate (_mm_set_pd (-1., 1.),
                                   _mm_set1_pd (0.),
                                   _mm_set1_pd (2.),
                                   _mm_set1_pd (1.), _mm_set1_pd (4.));
  _mm_store_pd (d_1, d_2xf64);
  printf ("2xf64_interpolate([1,-1],[0,0],[2,2],[1,1],[4,4])=[%.17lg,%.17lg]\n",
          d_1[0], d_1[1]);
  d_2xf64 = jbm_2xf64_interpolate (_mm_set_pd (3., 1.),
                                   _mm_set_pd (0., 0.),
                                   _mm_set_pd (2., 2.),
                                   _mm_set_pd (1., 1.), _mm_set_pd (4., 4.));
  _mm_store_pd (d_1, d_2xf64);
  printf ("2xf64_interpolate([1,3],[0,0],[2,2],[1,1],[4,4])=[%.17lg,%.17lg]\n",
          d_1[0], d_1[1]);
  d_2xf64 = jbm_2xf64_v2_length (_mm_set_pd (2., 1.),
                                 _mm_set_pd (-1., 4.),
                                 _mm_set_pd (5., -3.), _mm_set_pd (3., 1.));
  _mm_store_pd (d_1, d_2xf64);
  printf ("2xf64_v2_length([1,2],[4,-1],[-3,5],[1,3])=[%.17lg,%.17lg]\n",
          d_1[0], d_1[1]);
  d_2xf64 = jbm_2xf64_v3_length (_mm_set_pd (2., 1.),
                                 _mm_set_pd (-1., 4.),
                                 _mm_set_pd (1., 3.),
                                 _mm_set_pd (4., -1.),
                                 _mm_set_pd (2., 1.), _mm_set_pd (-5., 9.));
  _mm_store_pd (d_1, d_2xf64);
  printf ("2xf64_v3_length([1,2],[4,-1],[3,1],[-1,4],[1,2],[9,-5])"
          "=[%.17lg,%.17lg]\n", d_1[0], d_1[1]);
  d_2xf64 = jbm_2xf64_polynomial_11 (_mm_set_pd (1., 0.5), p_1);
  _mm_store_pd (d_1, d_2xf64);
  printf
    ("2xf64_polynomial_11([0.5,1],[1,2,4,8,16,32,64,128,256,512,1024,2048])"
     "=[%.17lg,%.17lg]\n", d_1[0], d_1[1]);
  d_2xf64 =
    jbm_2xf64_solve_quadratic (_mm_set_pd (0., 2.), _mm_set_pd (-2., -1.),
                               _mm_set_pd (1., -1.), _mm_set_pd (0., 0.),
                               _mm_set_pd (2., 2.));
  _mm_store_pd (d_1, d_2xf64);
  printf ("2xf64_solve_quadratic([2,0],[-1,-2][-1,1],[0,0],[2,2])"
          "=[%.17lg,%.17lg]\n", d_1[0], d_1[1]);
  d_2xf64 = jbm_2xf64_flux_limiter (_mm_setzero_pd (),
                                    _mm_set1_pd (1.),
                                    JBM_FLUX_LIMITER_TYPE_TOTAL);
  _mm_store_pd (d_1, d_2xf64);
  printf ("2xf64_flux_limiter_total([0,0],[1,1])=[%.17lg,%.17lg]\n",
          d_1[0], d_1[1]);
  d_2xf64 = jbm_2xf64_flux_limiter (_mm_setzero_pd (),
                                    _mm_set1_pd (1.),
                                    JBM_FLUX_LIMITER_TYPE_NULL);
  _mm_store_pd (d_1, d_2xf64);
  printf ("2xf64_flux_limiter_null([0,0],[1,1])=[%.17lg,%.17lg]\n",
          d_1[0], d_1[1]);
  d_2xf64 = jbm_2xf64_flux_limiter (_mm_set_pd (3., 1.),
                                    _mm_set_pd (0., 1.),
                                    JBM_FLUX_LIMITER_TYPE_CENTRED);
  _mm_store_pd (d_1, d_2xf64);
  printf ("2xf64_flux_limiter_centred([1,3],[1,0])=[%.17lg,%.17lg]\n",
          d_1[0], d_1[1]);
  d_2xf64 = jbm_2xf64_flux_limiter (_mm_set_pd (1., -1.),
                                    _mm_set_pd (3., 1.),
                                    JBM_FLUX_LIMITER_TYPE_SUPERBEE);
  _mm_store_pd (d_1, d_2xf64);
  printf ("2xf64_flux_limiter_superbee([-1,1],[1,3])=[%.17lg,%.17lg]\n",
          d_1[0], d_1[1]);
  d_2xf64 = jbm_2xf64_flux_limiter (_mm_set_pd (3., 2.),
                                    _mm_set_pd (2., 3.),
                                    JBM_FLUX_LIMITER_TYPE_SUPERBEE);
  _mm_store_pd (d_1, d_2xf64);
  printf ("2xf64_flux_limiter_superbee([2,3],[3,2])=[%.17lg,%.17lg]\n",
          d_1[0], d_1[1]);
  d_2xf64 = jbm_2xf64_flux_limiter (_mm_set_pd (1., 3.),
                                    _mm_set_pd (1., 1.),
                                    JBM_FLUX_LIMITER_TYPE_SUPERBEE);
  _mm_store_pd (d_1, d_2xf64);
  printf ("2xf64_flux_limiter_superbee([3,1],[1,1])=[%.17lg,%.17lg]\n",
          d_1[0], d_1[1]);
  d_2xf64 = jbm_2xf64_flux_limiter (_mm_set_pd (2., -1.),
                                    _mm_set_pd (3., 1.),
                                    JBM_FLUX_LIMITER_TYPE_MINMOD);
  _mm_store_pd (d_1, d_2xf64);
  printf ("2xf64_flux_limiter_minmod([-1,2],[1,3])=[%.17lg,%.17lg]\n",
          d_1[0], d_1[1]);
  d_2xf64 = jbm_2xf64_flux_limiter (_mm_set_pd (1., 3.),
                                    _mm_set_pd (1., 1.),
                                    JBM_FLUX_LIMITER_TYPE_MINMOD);
  _mm_store_pd (d_1, d_2xf64);
  printf ("2xf64_flux_limiter_minmod([3,1],[1,1])=[%.17lg,%.17lg]\n",
          d_1[0], d_1[1]);
  d_2xf64 = jbm_2xf64_flux_limiter (_mm_set_pd (2., -1.),
                                    _mm_set_pd (3., 1.),
                                    JBM_FLUX_LIMITER_TYPE_VAN_LEER);
  _mm_store_pd (d_1, d_2xf64);
  printf ("2xf64_flux_limiter_VanLeer([-1,2],[1,3])=[%.17lg,%.17lg]\n",
          d_1[0], d_1[1]);
  d_2xf64 = jbm_2xf64_flux_limiter (_mm_set_pd (2., -1.),
                                    _mm_set_pd (3., 1.),
                                    JBM_FLUX_LIMITER_TYPE_VAN_ALBADA);
  _mm_store_pd (d_1, d_2xf64);
  printf ("2xf64_flux_limiter_VanAlbada([-1,2],[1,3])=[%.17lg,%.17lg]\n",
          d_1[0], d_1[1]);
  d_2xf64 = jbm_2xf64_flux_limiter (_mm_set_pd (2., -1.),
                                    _mm_set_pd (3., 1.),
                                    JBM_FLUX_LIMITER_TYPE_MINSUPER);
  _mm_store_pd (d_1, d_2xf64);
  printf ("2xf64_flux_limiter_minsuper([-1,2],[1,3])=[%.17lg,%.17lg]\n",
          d_1[0], d_1[1]);
  d_2xf64 = jbm_2xf64_flux_limiter (_mm_set_pd (1., 3.),
                                    _mm_set_pd (1., 1.),
                                    JBM_FLUX_LIMITER_TYPE_MINSUPER);
  _mm_store_pd (d_1, d_2xf64);
  printf ("2xf64_flux_limiter_minsuper([3,1],[1,1])=[%.17lg,%.17lg]\n",
          d_1[0], d_1[1]);
  d_2xf64 = jbm_2xf64_flux_limiter (_mm_set_pd (1., -1.),
                                    _mm_set_pd (3., 1.),
                                    JBM_FLUX_LIMITER_TYPE_SUPERMIN);
  _mm_store_pd (d_1, d_2xf64);
  printf ("2xf64_flux_limiter_supermin([-1,1],[1,3])=[%.17lg,%.17lg]\n",
          d_1[0], d_1[1]);
  d_2xf64 = jbm_2xf64_flux_limiter (_mm_set_pd (1., 3.),
                                    _mm_set_pd (1., 1.),
                                    JBM_FLUX_LIMITER_TYPE_SUPERMIN);
  _mm_store_pd (d_1, d_2xf64);
  printf ("2xf64_flux_limiter_supermin([3,1],[1,1])=[%.17lg,%.17lg]\n",
          d_1[0], d_1[1]);
  d_2xf64 = jbm_2xf64_flux_limiter (_mm_set_pd (0.5, -1.),
                                    _mm_set_pd (3., 1.),
                                    JBM_FLUX_LIMITER_TYPE_MONOTONIZED_CENTRAL);
  _mm_store_pd (d_1, d_2xf64);
  printf ("2xf64_flux_limiter_monotonized_central([-1,0.5],[1,3])"
          "=[%.17lg,%.17lg]\n", d_1[0], d_1[1]);
  d_2xf64 = jbm_2xf64_flux_limiter (_mm_set_pd (3., 2.),
                                    _mm_set_pd (0.5, 3.),
                                    JBM_FLUX_LIMITER_TYPE_MONOTONIZED_CENTRAL);
  _mm_store_pd (d_1, d_2xf64);
  printf ("2xf64_flux_limiter_monotonized_central([2,3],[3,0.5])"
          "=[%.17lg,%.17lg]\n", d_1[0], d_1[1]);
  d_2xf64 = jbm_2xf64_flux_limiter (_mm_set_pd (2., -1.),
                                    _mm_set_pd (3., 1.),
                                    JBM_FLUX_LIMITER_TYPE_MEAN);
  _mm_store_pd (d_1, d_2xf64);
  printf ("2xf64_flux_limiter_mean([-1,2],[1,3])=[%.17lg,%.17lg]\n",
          d_1[0], d_1[1]);
  d_2xf64 =
    jbm_2xf64_integral (fn0_2xf64, _mm_set_pd (-1., 0.), _mm_set1_pd (1.));
  _mm_store_pd (d_1, d_2xf64);
  printf ("2xf64_integral(1,[0,-1],[1,1])=[%.17lg,%.17lg]\n", d_1[0], d_1[1]);
  d_2xf64 =
    jbm_2xf64_integral (fn1_2xf64, _mm_set_pd (-1., 0.), _mm_set1_pd (1.));
  _mm_store_pd (d_1, d_2xf64);
  printf ("2xf64_integral(x,[0,-1],[1,1])=[%.17lg,%.17lg]\n", d_1[0], d_1[1]);
  d_2xf64 =
    jbm_2xf64_integral (fn2_2xf64, _mm_set_pd (-1., 0.), _mm_set1_pd (1.));
  _mm_store_pd (d_1, d_2xf64);
  printf ("2xf64_integral(x^2,[0,-1],[1,1])=[%.17lg,%.17lg]\n", d_1[0], d_1[1]);
  d_2xf64 =
    jbm_2xf64_integral (fn3_2xf64, _mm_set_pd (-1., 0.), _mm_set1_pd (1.));
  _mm_store_pd (d_1, d_2xf64);
  printf ("2xf64_integral(x^3,[0,-1],[1,1])=[%.17lg,%.17lg]\n", d_1[0], d_1[1]);
  d_2xf64 =
    jbm_2xf64_integral (fn4_2xf64, _mm_set_pd (-1., 0.), _mm_set1_pd (1.));
  _mm_store_pd (d_1, d_2xf64);
  printf ("2xf64_integral(x^4,[0,-1],[1,1])=[%.17lg,%.17lg]\n", d_1[0], d_1[1]);
  d_2xf64 =
    jbm_2xf64_integral (fn5_2xf64, _mm_set_pd (-1., 0.), _mm_set1_pd (1.));
  _mm_store_pd (d_1, d_2xf64);
  printf ("2xf64_integral(x^5,[0,-1],[1,1])=[%.17lg,%.17lg]\n", d_1[0], d_1[1]);
  d_2xf64 =
    jbm_2xf64_integral (fn6_2xf64, _mm_set_pd (-1., 0.), _mm_set1_pd (1.));
  _mm_store_pd (d_1, d_2xf64);
  printf ("2xf64_integral(x^6,[0,-1],[1,1])=[%.17lg,%.17lg]\n", d_1[0], d_1[1]);
  d_2xf64 =
    jbm_2xf64_integral (fn7_2xf64, _mm_set_pd (-1., 0.), _mm_set1_pd (1.));
  _mm_store_pd (d_1, d_2xf64);
  printf ("2xf64_integral(x^7,[0,-1],[1,1])=[%.17lg,%.17lg]\n", d_1[0], d_1[1]);
  d_2xf64 =
    jbm_2xf64_integral (fn8_2xf64, _mm_set_pd (-1., 0.), _mm_set1_pd (1.));
  _mm_store_pd (d_1, d_2xf64);
  printf ("2xf64_integral(x^8,[0,-1],[1,1])=[%.17lg,%.17lg]\n", d_1[0], d_1[1]);
  d_2xf64 =
    jbm_2xf64_integral (fn9_2xf64, _mm_set_pd (-1., 0.), _mm_set1_pd (1.));
  _mm_store_pd (d_1, d_2xf64);
  printf ("2xf64_integral(x^9,[0,-1],[1,1])=[%.17lg,%.17lg]\n", d_1[0], d_1[1]);
  d_2xf64 =
    jbm_2xf64_integral (fn10_2xf64, _mm_set_pd (-1., 0.), _mm_set1_pd (1.));
  _mm_store_pd (d_1, d_2xf64);
  printf ("2xf64_integral(x^10,[0,-1],[1,1])=[%.17lg,%.17lg]\n", d_1[0],
          d_1[1]);
  d_2xf64 =
    jbm_2xf64_integral (fn11_2xf64, _mm_set_pd (-1., 0.), _mm_set1_pd (1.));
  _mm_store_pd (d_1, d_2xf64);
  printf ("2xf64_integral(x^11,[0,-1],[1,1])=[%.17lg,%.17lg]\n", d_1[0],
          d_1[1]);
  d_2xf64 =
    jbm_2xf64_integral (fn12_2xf64, _mm_set_pd (-1., 0.), _mm_set1_pd (1.));
  _mm_store_pd (d_1, d_2xf64);
  printf ("2xf64_integral(x^12,[0,-1],[1,1])=[%.17lg,%.17lg]\n", d_1[0],
          d_1[1]);
  d_2xf64 =
    jbm_2xf64_integral (fn13_2xf64, _mm_set_pd (-1., 0.), _mm_set1_pd (1.));
  _mm_store_pd (d_1, d_2xf64);
  printf ("2xf64_integral(x^13,[0,-1],[1,1])=[%.17lg,%.17lg]\n", d_1[0],
          d_1[1]);
  d_2xf64 =
    jbm_2xf64_integral (fn14_2xf64, _mm_set_pd (-1., 0.), _mm_set1_pd (1.));
  _mm_store_pd (d_1, d_2xf64);
  printf ("2xf64_integral(x^14,[0,-1],[1,1])=[%.17lg,%.17lg]\n", d_1[0],
          d_1[1]);
  aligned_free (d_2);
  aligned_free (d_1);

#ifdef __AVX2__

  printf ("check AVX functions\n");
  d_1 = aligned_alloc (32, 4 * sizeof (double));
  L_1 = (uint64_t *) d_1;
  d_2 = aligned_alloc (32, 4 * sizeof (double));
  d_4xf64 = jbm_4xf64_abs (_mm256_set_pd (2., 0., -1., 1));
  _mm256_store_pd (d_1, d_4xf64);
  printf ("4xf64_abs([1,-1,0,2])=[%.17lg,%.17lg,%.17lg,%.17lg]\n",
          d_1[0], d_1[1], d_1[2], d_1[3]);
  d_4xf64 = jbm_4xf64_small (_mm256_set_pd (-1., 1., -0., 0.));
  _mm256_store_pd (d_1, d_4xf64);
  printf ("small_4xf64([0,-0,1,-1])=[%16" PRIx64 ",%16" PRIx64 ",%16" PRIx64
          ",%16" PRIx64 "]\n", L_1[0], L_1[1], L_1[2], L_1[3]);
  d_4xf64 = jbm_4xf64_modmin (_mm256_set_pd (1., 0., -1., 1.),
                              _mm256_set_pd (-2., 1., -2., 0.5));
  _mm256_store_pd (d_1, d_4xf64);
  printf ("modmin_4xf64([1,-1,0,1],[0.5,-2,1,-2])"
          "=[%.17lg,%.17lg,%.17lg,%.17lg]\n", d_1[0], d_1[1], d_1[2], d_1[3]);
  d_4xf64 = _mm256_set_pd (3., -1., 1., 0.);
  d2_4xf64 = _mm256_set_pd (-4., 7., -2., 1.);
  jbm_4xf64_change (&d_4xf64, &d2_4xf64);
  _mm256_store_pd (d_1, d_4xf64);
  _mm256_store_pd (d_2, d2_4xf64);
  printf ("4xf64_change([0,1,-1,3],[1,-2,7,-4])"
          "=([%.17lg,%.17lg,%.17lg,%.17lg],[%.17lg,%.17lg,%.17lg,%.17lg])\n",
          d_1[0], d_1[1], d_1[2], d_1[3], d_2[0], d_2[1], d_2[2], d_2[3]);
  d2_4xf64 = jbm_4xf64_dbl (d_4xf64);
  _mm256_store_pd (d_1, d2_4xf64);
  printf ("4xf64_dbl([1,-2,7,-4])=[%.17lg,%.17lg,%.17lg,%.17lg]\n",
          d_1[0], d_1[1], d_1[2], d_1[3]);
  d2_4xf64 = jbm_4xf64_sqr (d_4xf64);
  _mm256_store_pd (d_1, d2_4xf64);
  printf ("4xf64_sqr([1,-2,7,-4])=[%.17lg,%.17lg,%.17lg,%.17lg]\n",
          d_1[0], d_1[1], d_1[2], d_1[3]);
  d_4xf64 = jbm_4xf64_extrapolate (_mm256_set_pd (0., 3., -1., 1.),
                                   _mm256_set1_pd (0.),
                                   _mm256_set1_pd (2.),
                                   _mm256_set1_pd (1.), _mm256_set1_pd (4.));
  _mm256_store_pd (d_1, d_4xf64);
  printf
    ("4xf64_extrapolate([1,-1,3,0],[0,0,0,0],[2,2,2,2],[1,1,1,1],[4,4,4,4])"
     "=[%.17lg,%.17lg,%.17lg,%.17lg]\n", d_1[0], d_1[1], d_1[2], d_1[3]);
  d_4xf64 =
    jbm_4xf64_interpolate (_mm256_set_pd (0., 3., -1., 1.), _mm256_set1_pd (0.),
                           _mm256_set1_pd (2.), _mm256_set1_pd (1.),
                           _mm256_set1_pd (4.));
  _mm256_store_pd (d_1, d_4xf64);
  printf
    ("4xf64_interpolate([1,-1,3,0],[0,0,0,0],[2,2,2,2],[1,1,1,1],[4,4,4,4])"
     "=[%.17lg,%.17lg,%.17lg,%.17lg]\n", d_1[0], d_1[1], d_1[2], d_1[3]);
  d_4xf64 =
    jbm_4xf64_v2_length (_mm256_set_pd (-1., 3., 2., 1.),
                         _mm256_set_pd (2., 3., -1., 4.), _mm256_set_pd (2., 0.,
                                                                         5.,
                                                                         -3.),
                         _mm256_set_pd (6., 7., 3., 1.));
  _mm256_store_pd (d_1, d_4xf64);
  printf ("4xf64_v2_length([1,2,3,-1],[4,-1,3,2],[-3,5,0,2],[1,3,7,6])"
          "=[%.17lg,%.17lg,%.17lg,%.17lg]\n", d_1[0], d_1[1], d_1[2], d_1[3]);
  d_4xf64 = jbm_4xf64_v3_length (_mm256_set_pd (-1., 3., 2., 1.),
                                 _mm256_set_pd (2., 3., -1., 4.),
                                 _mm256_set_pd (5., 0., 1., 3.),
                                 _mm256_set_pd (1., 2., 4., -1.),
                                 _mm256_set_pd (5., 5., 3., 0.),
                                 _mm256_set_pd (-1., 2., 5., 7.));
  _mm256_store_pd (d_1, d_4xf64);
  printf
    ("4xf64_v3_length([1,2,3,-1],[4,-1,3,2],[3,1,0,5],[-1,4,1,1],[1,2,1,4],"
     "[9,-5,2,0])=[%.17lg,%.17lg,%.17lg,%.17lg]\n", d_1[0], d_1[1], d_1[2],
     d_1[3]);
  d_4xf64 = jbm_4xf64_polynomial_11 (_mm256_set_pd (-1., 0., 1., 0.5), p_1);
  _mm256_store_pd (d_1, d_4xf64);
  printf ("polynomial_11_2xdbl([0.5,1,0,-1],"
          "[1,2,4,8,16,32,64,128,256,512,1024,2048])"
          "=[%.17lg,%.17lg,%.17lg,%.17lg]\n", d_1[0], d_1[1], d_1[2], d_1[3]);
  d_4xf64 = jbm_4xf64_solve_quadratic (_mm256_set_pd (1., 1., 0., 2.),
                                       _mm256_set_pd (0., 0., -2., -1.),
                                       _mm256_set_pd (-1., -1., 1., -1.),
                                       _mm256_set_pd (-2., 0., 0., 0.),
                                       _mm256_set_pd (0., 2., 2., 2.));
  _mm256_store_pd (d_1, d_4xf64);
  printf ("4xf64_solve_quadratic([2,0,1,1],[-1,-2,0,0][-1,1,-1,-1],[0,0,0,-2],"
          "[2,2,2,0])=[%.17lg,%.17lg,%.17lg,%.17lg]\n",
          d_1[0], d_1[1], d_1[2], d_1[3]);
  d_4xf64 = jbm_4xf64_flux_limiter (_mm256_setzero_pd (),
                                    _mm256_set1_pd (1.),
                                    JBM_FLUX_LIMITER_TYPE_TOTAL);
  _mm256_store_pd (d_1, d_4xf64);
  printf ("4xf64_flux_limiter_total([0,0,0,0],[1,1,1,1])"
          "=[%.17lg,%.17lg,%.17lg,%.17lg]\n", d_1[0], d_1[1], d_1[2], d_1[3]);
  d_4xf64 = jbm_4xf64_flux_limiter (_mm256_setzero_pd (),
                                    _mm256_set1_pd (1.),
                                    JBM_FLUX_LIMITER_TYPE_NULL);
  _mm256_store_pd (d_1, d_4xf64);
  printf ("4xf64_flux_limiter_null([0,0,0,0],[1,1,1,1])"
          "=[%.17lg,%.17lg,%.17lg,%.17lg]\n", d_1[0], d_1[1], d_1[2], d_1[3]);
  d_4xf64 = jbm_4xf64_flux_limiter (_mm256_set_pd (0., 1., 3., 1.),
                                    _mm256_set_pd (0., 3., 0., 1.),
                                    JBM_FLUX_LIMITER_TYPE_CENTRED);
  _mm256_store_pd (d_1, d_4xf64);
  printf ("4xf64_flux_limiter_centred([1,3,1,0],[1,0,3,0])"
          "=[%.17lg,%.17lg,%.17lg,%.17lg]\n", d_1[0], d_1[1], d_1[2], d_1[3]);
  d_4xf64 = jbm_4xf64_flux_limiter (_mm256_set_pd (3., 2., 1., -1.),
                                    _mm256_set_pd (2., 3., 3., 1.),
                                    JBM_FLUX_LIMITER_TYPE_SUPERBEE);
  _mm256_store_pd (d_1, d_4xf64);
  printf ("4xf64_flux_limiter_superbee([-1,1,2,3],[1,3,3,2])"
          "=[%.17lg,%.17lg,%.17lg,%.17lg]\n", d_1[0], d_1[1], d_1[2], d_1[3]);
  d_4xf64 = jbm_4xf64_flux_limiter (_mm256_set_pd (1., 0., 1., 0.),
                                    _mm256_set_pd (1., 1., 0., 0.),
                                    JBM_FLUX_LIMITER_TYPE_SUPERBEE);
  _mm256_store_pd (d_1, d_4xf64);
  printf ("4xf64_flux_limiter_superbee([0,1,0,1],[0,0,1,1])"
          "=[%.17lg,%.17lg,%.17lg,%.17lg]\n", d_1[0], d_1[1], d_1[2], d_1[3]);
  d_4xf64 = jbm_4xf64_flux_limiter (_mm256_set_pd (1., 3., 2., -1.),
                                    _mm256_set_pd (1., 1., 3., 1.),
                                    JBM_FLUX_LIMITER_TYPE_MINMOD);
  _mm256_store_pd (d_1, d_4xf64);
  printf ("4xf64_flux_limiter_minmod([-1,2,3,1],[1,3,1,1])"
          "=[%.17lg,%.17lg,%.17lg,%.17lg]\n", d_1[0], d_1[1], d_1[2], d_1[3]);
  d_4xf64 = jbm_4xf64_flux_limiter (_mm256_set_pd (1., 0., 2., -1.),
                                    _mm256_set_pd (0., 0., 3., 1.),
                                    JBM_FLUX_LIMITER_TYPE_VAN_LEER);
  _mm256_store_pd (d_1, d_4xf64);
  printf ("4xf64_flux_limiter_VanLeer([-1,2,0,1],[1,3,0,0])"
          "=[%.17lg,%.17lg,%.17lg,%.17lg]\n", d_1[0], d_1[1], d_1[2], d_1[3]);
  d_4xf64 = jbm_4xf64_flux_limiter (_mm256_set_pd (1., 0., 2., -1.),
                                    _mm256_set_pd (0., 0., 3., 1.),
                                    JBM_FLUX_LIMITER_TYPE_VAN_ALBADA);
  _mm256_store_pd (d_1, d_4xf64);
  printf ("4xf64_flux_limiter_VanAlbada([-1,2,0,1],[1,3,0,0])"
          "=[%.17lg,%.17lg,%.17lg,%.17lg]\n", d_1[0], d_1[1], d_1[2], d_1[3]);
  d_4xf64 = jbm_4xf64_flux_limiter (_mm256_set_pd (1., 3., 2., -1.),
                                    _mm256_set_pd (1., 1., 3., 1.),
                                    JBM_FLUX_LIMITER_TYPE_MINSUPER);
  _mm256_store_pd (d_1, d_4xf64);
  printf ("4xf64_flux_limiter_minsuper([-1,2,3,1],[1,3,1,1])"
          "=[%.17lg,%.17lg,%.17lg,%.17lg]\n", d_1[0], d_1[1], d_1[2], d_1[3]);
  d_4xf64 = jbm_4xf64_flux_limiter (_mm256_set_pd (1., 3., 1., -1.),
                                    _mm256_set_pd (1., 1., 3., 1.),
                                    JBM_FLUX_LIMITER_TYPE_SUPERMIN);
  _mm256_store_pd (d_1, d_4xf64);
  printf ("4xf64_flux_limiter_supermin([-1,1,3,1],[1,3,1,1])"
          "=[%.17lg,%.17lg,%.17lg,%.17lg]\n", d_1[0], d_1[1], d_1[2], d_1[3]);
  d_4xf64 = jbm_4xf64_flux_limiter (_mm256_set_pd (3., 2., 0.5, -1.),
                                    _mm256_set_pd (0.5, 3., 3., 1.),
                                    JBM_FLUX_LIMITER_TYPE_MONOTONIZED_CENTRAL);
  _mm256_store_pd (d_1, d_4xf64);
  printf ("4xf64_flux_limiter_monotonized_central([-1,0.5,2,3],[1,3,3,0.5])"
          "=[%.17lg,%.17lg,%.17lg,%.17lg]\n", d_1[0], d_1[1], d_1[2], d_1[3]);
  d_4xf64 = jbm_4xf64_flux_limiter (_mm256_set_pd (1., 0., 2., -1.),
                                    _mm256_set_pd (0., 0., 3., 1.),
                                    JBM_FLUX_LIMITER_TYPE_MEAN);
  _mm256_store_pd (d_1, d_4xf64);
  printf ("4xf64_flux_limiter_mean([-1,2,0,1],[1,3,0,0])"
          "=[%.17lg,%.17lg,%.17lg,%.17lg]\n", d_1[0], d_1[1], d_1[2], d_1[3]);
  d_4xf64 = jbm_4xf64_integral (fn0_4xf64, _mm256_set_pd (-2., 0., -1., 0.),
                                _mm256_set_pd (2., 2., 1., 1.));
  _mm256_store_pd (d_1, d_4xf64);
  printf ("4xf64_integral(1,[0,-1,0,-2],[1,1,2,2])"
          "=[%.17lg,%.17lg,%.17lg,%.17lg]\n", d_1[0], d_1[1], d_1[2], d_1[3]);
  d_4xf64 = jbm_4xf64_integral (fn1_4xf64, _mm256_set_pd (-2., 0., -1., 0.),
                                _mm256_set_pd (2., 2., 1., 1.));
  _mm256_store_pd (d_1, d_4xf64);
  printf ("4xf64_integral(x,[0,-1,0,-2],[1,1,2,2])"
          "=[%.17lg,%.17lg,%.17lg,%.17lg]\n", d_1[0], d_1[1], d_1[2], d_1[3]);
  d_4xf64 = jbm_4xf64_integral (fn2_4xf64, _mm256_set_pd (-2., 0., -1., 0.),
                                _mm256_set_pd (2., 2., 1., 1.));
  _mm256_store_pd (d_1, d_4xf64);
  printf ("4xf64_integral(x^2,[0,-1,0,-2],[1,1,2,2])"
          "=[%.17lg,%.17lg,%.17lg,%.17lg]\n", d_1[0], d_1[1], d_1[2], d_1[3]);
  d_4xf64 = jbm_4xf64_integral (fn3_4xf64, _mm256_set_pd (-2., 0., -1., 0.),
                                _mm256_set_pd (2., 2., 1., 1.));
  _mm256_store_pd (d_1, d_4xf64);
  printf ("4xf64_integral(x^3,[0,-1,0,-2],[1,1,2,2])"
          "=[%.17lg,%.17lg,%.17lg,%.17lg]\n", d_1[0], d_1[1], d_1[2], d_1[3]);
  d_4xf64 = jbm_4xf64_integral (fn4_4xf64, _mm256_set_pd (-2., 0., -1., 0.),
                                _mm256_set_pd (2., 2., 1., 1.));
  _mm256_store_pd (d_1, d_4xf64);
  printf ("4xf64_integral(x^4,[0,-1,0,-2],[1,1,2,2])"
          "=[%.17lg,%.17lg,%.17lg,%.17lg]\n", d_1[0], d_1[1], d_1[2], d_1[3]);
  d_4xf64 = jbm_4xf64_integral (fn5_4xf64, _mm256_set_pd (-2., 0., -1., 0.),
                                _mm256_set_pd (2., 2., 1., 1.));
  _mm256_store_pd (d_1, d_4xf64);
  printf ("4xf64_integral(x^5,[0,-1,0,-2],[1,1,2,2])"
          "=[%.17lg,%.17lg,%.17lg,%.17lg]\n", d_1[0], d_1[1], d_1[2], d_1[3]);
  d_4xf64 = jbm_4xf64_integral (fn6_4xf64, _mm256_set_pd (-2., 0., -1., 0.),
                                _mm256_set_pd (2., 2., 1., 1.));
  _mm256_store_pd (d_1, d_4xf64);
  printf ("4xf64_integral(x^6,[0,-1,0,-2],[1,1,2,2])"
          "=[%.17lg,%.17lg,%.17lg,%.17lg]\n", d_1[0], d_1[1], d_1[2], d_1[3]);
  d_4xf64 = jbm_4xf64_integral (fn7_4xf64, _mm256_set_pd (-2., 0., -1., 0.),
                                _mm256_set_pd (2., 2., 1., 1.));
  _mm256_store_pd (d_1, d_4xf64);
  printf ("4xf64_integral(x^7,[0,-1,0,-2],[1,1,2,2])"
          "=[%.17lg,%.17lg,%.17lg,%.17lg]\n", d_1[0], d_1[1], d_1[2], d_1[3]);
  d_4xf64 = jbm_4xf64_integral (fn8_4xf64, _mm256_set_pd (-2., 0., -1., 0.),
                                _mm256_set_pd (2., 2., 1., 1.));
  _mm256_store_pd (d_1, d_4xf64);
  printf ("4xf64_integral(x^9,[0,-1,0,-2],[1,1,2,2])"
          "=[%.17lg,%.17lg,%.17lg,%.17lg]\n", d_1[0], d_1[1], d_1[2], d_1[3]);
  d_4xf64 = jbm_4xf64_integral (fn9_4xf64, _mm256_set_pd (-2., 0., -1., 0.),
                                _mm256_set_pd (2., 2., 1., 1.));
  _mm256_store_pd (d_1, d_4xf64);
  printf ("4xf64_integral(x^9,[0,-1,0,-2],[1,1,2,2])"
          "=[%.17lg,%.17lg,%.17lg,%.17lg]\n", d_1[0], d_1[1], d_1[2], d_1[3]);
  d_4xf64 = jbm_4xf64_integral (fn10_4xf64, _mm256_set_pd (-2., 0., -1., 0.),
                                _mm256_set_pd (2., 2., 1., 1.));
  _mm256_store_pd (d_1, d_4xf64);
  printf ("4xf64_integral(x^10,[0,-1,0,-2],[1,1,2,2])"
          "=[%.17lg,%.17lg,%.17lg,%.17lg]\n", d_1[0], d_1[1], d_1[2], d_1[3]);
  d_4xf64 = jbm_4xf64_integral (fn11_4xf64, _mm256_set_pd (-2., 0., -1., 0.),
                                _mm256_set_pd (2., 2., 1., 1.));
  _mm256_store_pd (d_1, d_4xf64);
  printf ("4xf64_integral(x^11,[0,-1,0,-2],[1,1,2,2])"
          "=[%.17lg,%.17lg,%.17lg,%.17lg]\n", d_1[0], d_1[1], d_1[2], d_1[3]);
  d_4xf64 = jbm_4xf64_integral (fn12_4xf64, _mm256_set_pd (-2., 0., -1., 0.),
                                _mm256_set_pd (2., 2., 1., 1.));
  _mm256_store_pd (d_1, d_4xf64);
  printf ("4xf64_integral(x^12,[0,-1,0,-2],[1,1,2,2])"
          "=[%.17lg,%.17lg,%.17lg,%.17lg]\n", d_1[0], d_1[1], d_1[2], d_1[3]);
  d_4xf64 = jbm_4xf64_integral (fn13_4xf64, _mm256_set_pd (-2., 0., -1., 0.),
                                _mm256_set_pd (2., 2., 1., 1.));
  _mm256_store_pd (d_1, d_4xf64);
  printf ("4xf64_integral(x^13,[0,-1,0,-2],[1,1,2,2])"
          "=[%.17lg,%.17lg,%.17lg,%.17lg]\n", d_1[0], d_1[1], d_1[2], d_1[3]);
  d_4xf64 = jbm_4xf64_integral (fn14_4xf64, _mm256_set_pd (-2., 0., -1., 0.),
                                _mm256_set_pd (2., 2., 1., 1.));
  _mm256_store_pd (d_1, d_4xf64);
  printf ("4xf64_integral(x^14,[0,-1,0,-2],[1,1,2,2])"
          "=[%.17lg,%.17lg,%.17lg,%.17lg]\n", d_1[0], d_1[1], d_1[2], d_1[3]);
  aligned_free (d_2);
  aligned_free (d_1);

#if JBM_AVX512

  printf ("check AVX512 functions\n");
  d_1 = aligned_alloc (64, 8 * sizeof (double));
  d_2 = aligned_alloc (64, 8 * sizeof (double));
  d_8xf64 = jbm_8xf64_abs (_mm512_set_pd (4., -3., 3., -2., 2., 0., -1., 1));
  _mm512_store_pd (d_1, d_8xf64);
  printf ("8xf64_abs([1,-1,0,2,-2,3,-3,4])"
          "=[%.17lg,%.17lg,%.17lg,%.17lg,%.17lg,%.17lg,%.17lg,%.17lg]\n",
          d_1[0], d_1[1], d_1[2], d_1[3], d_1[4], d_1[5], d_1[6], d_1[7]);
  m_8 = jbm_8xf64_small (_mm512_set_pd (-3., 3., -2., 2., -1., 1., -0., 0.));
  printf ("small_8xf64([0,-0,1,-1,2,-2,3,-3])=%08b\n", (unsigned int) m_8);
  d_8xf64 = jbm_8xf64_modmin (_mm512_set_pd (-2., 0., 0., 3., 1., 0., -1., 1.),
                              _mm512_set_pd (-1., 2., 3., 1., -2., 1., -2.,
                                             0.5));
  _mm512_store_pd (d_1, d_8xf64);
  printf ("modmin_8xf64([1,-1,0,1,3,0,0,-2],[0.5,-2,1,-2,1,3,2,-1])"
          "=[%.17lg,%.17lg,%.17lg,%.17lg,%.17lg,%.17lg,%.17lg,%.17lg]\n",
          d_1[0], d_1[1], d_1[2], d_1[3], d_1[4], d_1[5], d_1[6], d_1[7]);
  d_8xf64 = _mm512_set_pd (0., 2., -1, 0., 3., -1., 1., 0.);
  d2_8xf64 = _mm512_set_pd (3., 0., 2., -1, -4., 7., -2., 1.);
  jbm_8xf64_change (&d_8xf64, &d2_8xf64);
  _mm512_store_pd (d_1, d_8xf64);
  _mm512_store_pd (d_2, d2_8xf64);
  printf ("8xf64_change([0,1,-1,3,0,-1,2,0],[1,-2,7,-4,-1,2,0,3])"
          "=[%.17lg,%.17lg,%.17lg,%.17lg,%.17lg,%.17lg,%.17lg,%.17lg]"
          ",[%.17lg,%.17lg,%.17lg,%.17lg,%.17lg,%.17lg,%.17lg,%.17lg]\n",
          d_1[0], d_1[1], d_1[2], d_1[3], d_1[4], d_1[5], d_1[6], d_1[7],
          d_2[0], d_2[1], d_2[2], d_2[3], d_2[4], d_2[5], d_2[6], d_2[7]);
  d2_8xf64 = jbm_8xf64_dbl (d_8xf64);
  _mm512_store_pd (d_1, d2_8xf64);
  printf ("8xf64_dbl([1,-2,7,-4,-1,2,0,3])="
          "[%.17lg,%.17lg,%.17lg,%.17lg,%.17lg,%.17lg,%.17lg,%.17lg]\n",
          d_1[0], d_1[1], d_1[2], d_1[3], d_1[4], d_1[5], d_1[6], d_1[7]);
  d2_8xf64 = jbm_8xf64_sqr (d_8xf64);
  _mm512_store_pd (d_1, d2_8xf64);
  printf ("8xf64_sqr([1,-2,7,-4,-1,2,0,3])="
          "[%.17lg,%.17lg,%.17lg,%.17lg,%.17lg,%.17lg,%.17lg,%.17lg]\n",
          d_1[0], d_1[1], d_1[2], d_1[3], d_1[4], d_1[5], d_1[6], d_1[7]);
  d_8xf64
    = jbm_8xf64_extrapolate (_mm512_set_pd (2., -2., 4., -3., 0., 3., -1., 1.),
                             _mm512_set1_pd (0.),
                             _mm512_set1_pd (2.),
                             _mm512_set1_pd (1.), _mm512_set1_pd (4.));
  _mm512_store_pd (d_1, d_8xf64);
  printf ("8xf64_extrapolate([1,-1,3,0,-3,4,-2,2],[0,0,0,0,0,0,0,0],"
          "[2,2,2,2,2,2,2,2],[1,1,1,1,1,1,1,1],[4,4,4,4,4,4,4,4])"
          "[%.17lg,%.17lg,%.17lg,%.17lg,%.17lg,%.17lg,%.17lg,%.17lg]\n",
          d_1[0], d_1[1], d_1[2], d_1[3], d_1[4], d_1[5], d_1[6], d_1[7]);
  d_8xf64
    = jbm_8xf64_interpolate (_mm512_set_pd (2., -2., 4., -3., 0., 3., -1., 1.),
                             _mm512_set1_pd (0.),
                             _mm512_set1_pd (2.),
                             _mm512_set1_pd (1.), _mm512_set1_pd (4.));
  _mm512_store_pd (d_1, d_8xf64);
  printf ("8xf64_interpolate([1,-1,3,0,-3,4,-2,2],[0,0,0,0,0,0,0,0],"
          "[2,2,2,2,2,2,2,2],[1,1,1,1,1,1,1,1],[4,4,4,4,4,4,4,4])"
          "[%.17lg,%.17lg,%.17lg,%.17lg,%.17lg,%.17lg,%.17lg,%.17lg]\n",
          d_1[0], d_1[1], d_1[2], d_1[3], d_1[4], d_1[5], d_1[6], d_1[7]);
  d_8xf64 =
    jbm_8xf64_v2_length (_mm512_set_pd (2., 3., -1., 4., -1., 3., 2., 1.),
                         _mm512_set_pd (-1., 3., 2., 1., 2., 3., -1., 4.),
                         _mm512_set_pd (6., 7., 3., 1., 2., 0., 5., -3.),
                         _mm512_set_pd (2., 0., 5., -3., 6., 7., 3., 1.));
  _mm512_store_pd (d_1, d_8xf64);
  printf ("8xf64_v2_length([1,2,3,-1,4,-1,3,2],[4,-1,3,2,1,2,3,-1],"
          "[-3,5,0,2,1,3,7,6],[1,3,7,6,-3,5,0,2])"
          "[%.17lg,%.17lg,%.17lg,%.17lg,%.17lg,%.17lg,%.17lg,%.17lg]\n",
          d_1[0], d_1[1], d_1[2], d_1[3], d_1[4], d_1[5], d_1[6], d_1[7]);
  d_8xf64 =
    jbm_8xf64_v3_length (_mm512_set_pd (2., 3., -1., 4., -1., 3., 2., 1.),
                         _mm512_set_pd (-1., 3., 2., 1., 2., 3., -1., 4.),
                         _mm512_set_pd (5., 0., 1., 3., 5., 0., 1., 3.),
                         _mm512_set_pd (5., 5., 3., 0., 1., 2., 4., -1.),
                         _mm512_set_pd (1., 2., 4., -1., 5., 5., 3., 0.),
                         _mm512_set_pd (-1., 2., 5., 7., -1., 2., 5., 7.));
  _mm512_store_pd (d_1, d_8xf64);
  printf ("8xf64_v3_length([1,2,3,-1,4,-1,3,2],[4,-1,3,2,1,2,3,-1],"
          "[5,0,1,3,5,1,0,3],[-1,4,2,1,0,3,5,5],[0,3,5,5,-1,4,2,1],"
          "[7,5,2,-1,7,5,2,-1])="
          "[%.17lg,%.17lg,%.17lg,%.17lg,%.17lg,%.17lg,%.17lg,%.17lg]\n",
          d_1[0], d_1[1], d_1[2], d_1[3], d_1[4], d_1[5], d_1[6], d_1[7]);
  d_8xf64
    =
    jbm_8xf64_polynomial_11 (_mm512_set_pd
                             (-0.25, 0.25, 0., -0.5, -1., 0., 1., 0.5), p_1);
  _mm512_store_pd (d_1, d_8xf64);
  printf ("polynomial_11_4xdbl([0.5,1,0,-1,-0.5,0,0.25,-0.25],"
          "[1,2,4,8,16,32,64,128,512,512,1024,2048])="
          "[%.17lg,%.17lg,%.17lg,%.17lg,%.17lg,%.17lg,%.17lg,%.17lg]\n",
          d_1[0], d_1[1], d_1[2], d_1[3], d_1[4], d_1[5], d_1[6], d_1[7]);
/*
  d_8xf64 = jbm_8xf64_solve_quadratic (_mm512_set_pd (1., 1., 0., 2.),
                                   _mm512_set_pd (0., 0., -2., -1.),
                                   _mm512_set_pd (-1., -1., 1., -1.),
                                   _mm512_set_pd (-2., 0., 0., 0.),
                                   _mm512_set_pd (0., 2., 2., 2.));
  _mm512_store_pd (d_1, d_8xf64);
  printf ("8xf64_solve_quadratic([2,0,1,1],[-1,-2,0,0][-1,1,-1,-1],[0,0,0,-2],"
          "[2,2,2,0])=[%.17lg,%.17lg,%.17lg,%.17lg]\n",
          d_1[0], d_1[1], d_1[2], d_1[3]);
  d_8xf64 = jbm_8xf64_flux_limiter (_mm512_setzero_pd (),
                                _mm512_set1_pd (1.),
                                JBM_FLUX_LIMITER_TYPE_TOTAL);
  _mm512_store_pd (d_1, d_8xf64);
  printf ("8xf64_flux_limiter_total([0,0,0,0],[1,1,1,1])"
          "=[%.17lg,%.17lg,%.17lg,%.17lg]\n", d_1[0], d_1[1], d_1[2], d_1[3]);
  d_8xf64 = jbm_8xf64_flux_limiter (_mm512_setzero_pd (),
                                _mm512_set1_pd (1.),
                                JBM_FLUX_LIMITER_TYPE_NULL);
  _mm512_store_pd (d_1, d_8xf64);
  printf ("8xf64_flux_limiter_null([0,0,0,0],[1,1,1,1])"
          "=[%.17lg,%.17lg,%.17lg,%.17lg]\n", d_1[0], d_1[1], d_1[2], d_1[3]);
  d_8xf64 = jbm_8xf64_flux_limiter (_mm512_set_pd (0., 1., 3., 1.),
                                _mm512_set_pd (0., 3., 0., 1.),
                                JBM_FLUX_LIMITER_TYPE_CENTRED);
  _mm512_store_pd (d_1, d_8xf64);
  printf ("8xf64_flux_limiter_centred([1,3,1,0],[1,0,3,0])"
          "=[%.17lg,%.17lg,%.17lg,%.17lg]\n", d_1[0], d_1[1], d_1[2], d_1[3]);
  d_8xf64 = jbm_8xf64_flux_limiter (_mm512_set_pd (3., 2., 1., -1.),
                                _mm512_set_pd (2., 3., 3., 1.),
                                JBM_FLUX_LIMITER_TYPE_SUPERBEE);
  _mm512_store_pd (d_1, d_8xf64);
  printf ("8xf64_flux_limiter_superbee([-1,1,2,3],[1,3,3,2])"
          "=[%.17lg,%.17lg,%.17lg,%.17lg]\n", d_1[0], d_1[1], d_1[2], d_1[3]);
  d_8xf64 = jbm_8xf64_flux_limiter (_mm512_set_pd (1., 0., 1., 0.),
                                _mm512_set_pd (1., 1., 0., 0.),
                                JBM_FLUX_LIMITER_TYPE_SUPERBEE);
  _mm512_store_pd (d_1, d_8xf64);
  printf ("8xf64_flux_limiter_superbee([0,1,0,1],[0,0,1,1])"
          "=[%.17lg,%.17lg,%.17lg,%.17lg]\n", d_1[0], d_1[1], d_1[2], d_1[3]);
  d_8xf64 = jbm_8xf64_flux_limiter (_mm512_set_pd (1., 3., 2., -1.),
                                _mm512_set_pd (1., 1., 3., 1.),
                                JBM_FLUX_LIMITER_TYPE_MINMOD);
  _mm512_store_pd (d_1, d_8xf64);
  printf ("8xf64_flux_limiter_minmod([-1,2,3,1],[1,3,1,1])"
          "=[%.17lg,%.17lg,%.17lg,%.17lg]\n", d_1[0], d_1[1], d_1[2], d_1[3]);
  d_8xf64 = jbm_8xf64_flux_limiter (_mm512_set_pd (1., 0., 2., -1.),
                                _mm512_set_pd (0., 0., 3., 1.),
                                JBM_FLUX_LIMITER_TYPE_VAN_LEER);
  _mm512_store_pd (d_1, d_8xf64);
  printf ("8xf64_flux_limiter_VanLeer([-1,2,0,1],[1,3,0,0])"
          "=[%.17lg,%.17lg,%.17lg,%.17lg]\n", d_1[0], d_1[1], d_1[2], d_1[3]);
  d_8xf64 = jbm_8xf64_flux_limiter (_mm512_set_pd (1., 0., 2., -1.),
                                _mm512_set_pd (0., 0., 3., 1.),
                                JBM_FLUX_LIMITER_TYPE_VAN_ALBADA);
  _mm512_store_pd (d_1, d_8xf64);
  printf ("8xf64_flux_limiter_VanAlbada([-1,2,0,1],[1,3,0,0])"
          "=[%.17lg,%.17lg,%.17lg,%.17lg]\n", d_1[0], d_1[1], d_1[2], d_1[3]);
  d_8xf64 = jbm_8xf64_flux_limiter (_mm512_set_pd (1., 3., 2., -1.),
                                _mm512_set_pd (1., 1., 3., 1.),
                                JBM_FLUX_LIMITER_TYPE_MINSUPER);
  _mm512_store_pd (d_1, d_8xf64);
  printf ("8xf64_flux_limiter_minsuper([-1,2,3,1],[1,3,1,1])"
          "=[%.17lg,%.17lg,%.17lg,%.17lg]\n", d_1[0], d_1[1], d_1[2], d_1[3]);
  d_8xf64 = jbm_8xf64_flux_limiter (_mm512_set_pd (1., 3., 1., -1.),
                                _mm512_set_pd (1., 1., 3., 1.),
                                JBM_FLUX_LIMITER_TYPE_SUPERMIN);
  _mm512_store_pd (d_1, d_8xf64);
  printf ("8xf64_flux_limiter_supermin([-1,1,3,1],[1,3,1,1])"
          "=[%.17lg,%.17lg,%.17lg,%.17lg]\n", d_1[0], d_1[1], d_1[2], d_1[3]);
  d_8xf64 = jbm_8xf64_flux_limiter (_mm512_set_pd (3., 2., 0.5, -1.),
                                _mm512_set_pd (0.5, 3., 3., 1.),
                                JBM_FLUX_LIMITER_TYPE_MONOTONIZED_CENTRAL);
  _mm512_store_pd (d_1, d_8xf64);
  printf ("8xf64_flux_limiter_monotonized_central([-1,0.5,2,3],[1,3,3,0.5])"
          "=[%.17lg,%.17lg,%.17lg,%.17lg]\n", d_1[0], d_1[1], d_1[2], d_1[3]);
  d_8xf64 = jbm_8xf64_flux_limiter (_mm512_set_pd (1., 0., 2., -1.),
                                _mm512_set_pd (0., 0., 3., 1.),
                                JBM_FLUX_LIMITER_TYPE_MEAN);
  _mm512_store_pd (d_1, d_8xf64);
  printf ("8xf64_flux_limiter_mean([-1,2,0,1],[1,3,0,0])"
          "=[%.17lg,%.17lg,%.17lg,%.17lg]\n", d_1[0], d_1[1], d_1[2], d_1[3]);
  d_8xf64 = jbm_8xf64_integral (fn0_8xf64, _mm512_set_pd (-2., 0., -1., 0.),
                            _mm512_set_pd (2., 2., 1., 1.));
  _mm512_store_pd (d_1, d_8xf64);
  printf ("8xf64_integral(1,[0,-1,0,-2],[1,1,2,2])"
          "=[%.17lg,%.17lg,%.17lg,%.17lg]\n", d_1[0], d_1[1], d_1[2], d_1[3]);
  d_8xf64 = jbm_8xf64_integral (fn1_8xf64, _mm512_set_pd (-2., 0., -1., 0.),
                            _mm512_set_pd (2., 2., 1., 1.));
  _mm512_store_pd (d_1, d_8xf64);
  printf ("8xf64_integral(x,[0,-1,0,-2],[1,1,2,2])"
          "=[%.17lg,%.17lg,%.17lg,%.17lg]\n", d_1[0], d_1[1], d_1[2], d_1[3]);
  d_8xf64 = jbm_8xf64_integral (fn2_8xf64, _mm512_set_pd (-2., 0., -1., 0.),
                            _mm512_set_pd (2., 2., 1., 1.));
  _mm512_store_pd (d_1, d_8xf64);
  printf ("8xf64_integral(x^2,[0,-1,0,-2],[1,1,2,2])"
          "=[%.17lg,%.17lg,%.17lg,%.17lg]\n", d_1[0], d_1[1], d_1[2], d_1[3]);
  d_8xf64 = jbm_8xf64_integral (fn3_8xf64, _mm512_set_pd (-2., 0., -1., 0.),
                            _mm512_set_pd (2., 2., 1., 1.));
  _mm512_store_pd (d_1, d_8xf64);
  printf ("8xf64_integral(x^3,[0,-1,0,-2],[1,1,2,2])"
          "=[%.17lg,%.17lg,%.17lg,%.17lg]\n", d_1[0], d_1[1], d_1[2], d_1[3]);
  d_8xf64 = jbm_8xf64_integral (fn4_8xf64, _mm512_set_pd (-2., 0., -1., 0.),
                            _mm512_set_pd (2., 2., 1., 1.));
  _mm512_store_pd (d_1, d_8xf64);
  printf ("8xf64_integral(x^4,[0,-1,0,-2],[1,1,2,2])"
          "=[%.17lg,%.17lg,%.17lg,%.17lg]\n", d_1[0], d_1[1], d_1[2], d_1[3]);
  d_8xf64 = jbm_8xf64_integral (fn5_8xf64, _mm512_set_pd (-2., 0., -1., 0.),
                            _mm512_set_pd (2., 2., 1., 1.));
  _mm512_store_pd (d_1, d_8xf64);
  printf ("8xf64_integral(x^5,[0,-1,0,-2],[1,1,2,2])"
          "=[%.17lg,%.17lg,%.17lg,%.17lg]\n", d_1[0], d_1[1], d_1[2], d_1[3]);
  d_8xf64 = jbm_8xf64_integral (fn6_8xf64, _mm512_set_pd (-2., 0., -1., 0.),
                            _mm512_set_pd (2., 2., 1., 1.));
  _mm512_store_pd (d_1, d_8xf64);
  printf ("8xf64_integral(x^6,[0,-1,0,-2],[1,1,2,2])"
          "=[%.17lg,%.17lg,%.17lg,%.17lg]\n", d_1[0], d_1[1], d_1[2], d_1[3]);
  d_8xf64 = jbm_8xf64_integral (fn7_8xf64, _mm512_set_pd (-2., 0., -1., 0.),
                            _mm512_set_pd (2., 2., 1., 1.));
  _mm512_store_pd (d_1, d_8xf64);
  printf ("8xf64_integral(x^7,[0,-1,0,-2],[1,1,2,2])"
          "=[%.17lg,%.17lg,%.17lg,%.17lg]\n", d_1[0], d_1[1], d_1[2], d_1[3]);
  d_8xf64 = jbm_8xf64_integral (fn8_8xf64, _mm512_set_pd (-2., 0., -1., 0.),
                            _mm512_set_pd (2., 2., 1., 1.));
  _mm512_store_pd (d_1, d_8xf64);
  printf ("8xf64_integral(x^9,[0,-1,0,-2],[1,1,2,2])"
          "=[%.17lg,%.17lg,%.17lg,%.17lg]\n", d_1[0], d_1[1], d_1[2], d_1[3]);
  d_8xf64 = jbm_8xf64_integral (fn9_8xf64, _mm512_set_pd (-2., 0., -1., 0.),
                            _mm512_set_pd (2., 2., 1., 1.));
  _mm512_store_pd (d_1, d_8xf64);
  printf ("8xf64_integral(x^9,[0,-1,0,-2],[1,1,2,2])"
          "=[%.17lg,%.17lg,%.17lg,%.17lg]\n", d_1[0], d_1[1], d_1[2], d_1[3]);
  d_8xf64 = jbm_8xf64_integral (fn10_8xf64, _mm512_set_pd (-2., 0., -1., 0.),
                            _mm512_set_pd (2., 2., 1., 1.));
  _mm512_store_pd (d_1, d_8xf64);
  printf ("8xf64_integral(x^10,[0,-1,0,-2],[1,1,2,2])"
          "=[%.17lg,%.17lg,%.17lg,%.17lg]\n", d_1[0], d_1[1], d_1[2], d_1[3]);
  d_8xf64 = jbm_8xf64_integral (fn11_8xf64, _mm512_set_pd (-2., 0., -1., 0.),
                            _mm512_set_pd (2., 2., 1., 1.));
  _mm512_store_pd (d_1, d_8xf64);
  printf ("8xf64_integral(x^11,[0,-1,0,-2],[1,1,2,2])"
          "=[%.17lg,%.17lg,%.17lg,%.17lg]\n", d_1[0], d_1[1], d_1[2], d_1[3]);
  d_8xf64 = jbm_8xf64_integral (fn12_8xf64, _mm512_set_pd (-2., 0., -1., 0.),
                            _mm512_set_pd (2., 2., 1., 1.));
  _mm512_store_pd (d_1, d_8xf64);
  printf ("8xf64_integral(x^12,[0,-1,0,-2],[1,1,2,2])"
          "=[%.17lg,%.17lg,%.17lg,%.17lg]\n", d_1[0], d_1[1], d_1[2], d_1[3]);
  d_8xf64 = jbm_8xf64_integral (fn13_8xf64, _mm512_set_pd (-2., 0., -1., 0.),
                            _mm512_set_pd (2., 2., 1., 1.));
  _mm512_store_pd (d_1, d_8xf64);
  printf ("8xf64_integral(x^13,[0,-1,0,-2],[1,1,2,2])"
          "=[%.17lg,%.17lg,%.17lg,%.17lg]\n", d_1[0], d_1[1], d_1[2], d_1[3]);
  d_8xf64 = jbm_8xf64_integral (fn14_8xf64, _mm512_set_pd (-2., 0., -1., 0.),
                            _mm512_set_pd (2., 2., 1., 1.));
  _mm512_store_pd (d_1, d_8xf64);
  printf ("8xf64_integral(x^14,[0,-1,0,-2],[1,1,2,2])"
          "=[%.17lg,%.17lg,%.17lg,%.17lg]\n", d_1[0], d_1[1], d_1[2], d_1[3]);
*/
  aligned_free (d_2);
  aligned_free (d_1);

#endif

#endif

#elifdef __ARM_NEON

  printf ("check NEON functions\n");
  d_1 = aligned_alloc (16, 2 * sizeof (double));
  L_1 = (uint64_t *) d_1;
  d_2 = aligned_alloc (16, 2 * sizeof (double));
  d_2xf64 = jbm_2xf64_abs (set_float64x2_t (-1., 1));
  vst1q_f64 (d_1, d_2xf64);
  printf ("2xf64_abs([1,-1])=[%.17lg,%.17lg]\n", d_1[0], d_1[1]);
  m_2xf64 = jbm_2xf64_small (set_float64x2_t (1., 0.));
  vst1q_u64 (L_1, m_2xf64);
  printf ("small_2xf64([0,1])=[%16" PRIx64 ",%16" PRIx64 "]\n", L_1[0], L_1[1]);
  d_2xf64
    = jbm_2xf64_modmin (set_float64x2_t (-1., 1.), set_float64x2_t (-2., 0.5));
  vst1q_f64 (d_1, d_2xf64);
  printf ("modmin_2xf64([1,-1],[0.5,-2])=[%.17lg,%.17lg]\n", d_1[0], d_1[1]);
  d_2xf64
    = jbm_2xf64_modmin (set_float64x2_t (1.0, 0.), set_float64x2_t (-2., 1.));
  vst1q_f64 (d_1, d_2xf64);
  printf ("modmin_2xf64([0,1],[1,-2])=[%.17lg,%.17lg]\n", d_1[0], d_1[1]);
  d_2xf64 = set_float64x2_t (1., 0.);
  d2_2xf64 = set_float64x2_t (-2., 1.);
  jbm_2xf64_change (&d_2xf64, &d2_2xf64);
  vst1q_f64 (d_1, d_2xf64);
  vst1q_f64 (d_2, d2_2xf64);
  printf ("2xf64_change([0,1],[1,-2])=([%.17lg,%.17lg],[%.17lg,%.17lg])\n",
          d_1[0], d_1[1], d_2[0], d_2[1]);
  d2_2xf64 = jbm_2xf64_dbl (d_2xf64);
  vst1q_f64 (d_1, d2_2xf64);
  printf ("2xf64_dbl([1,-2])=[%.17lg,%.17lg]\n", d_1[0], d_1[1]);
  d_2xf64 = jbm_2xf64_sqr (d_2xf64);
  vst1q_f64 (d_1, d_2xf64);
  printf ("2xf64_sqr([1,-2])=[%.17lg,%.17lg]\n", d_1[0], d_1[1]);
  d_2xf64 = jbm_2xf64_extrapolate (set_float64x2_t (-1., 1.),
                                   vdupq_n_f64 (0.), vdupq_n_f64 (2.),
                                   vdupq_n_f64 (1.), vdupq_n_f64 (4.));
  vst1q_f64 (d_1, d_2xf64);
  printf ("2xf64_extrapolate([1,-1],[0,0],[2,2],[1,1],[4,4])=[%.17lg,%.17lg]\n",
          d_1[0], d_1[1]);
  d_2xf64 = jbm_2xf64_interpolate (set_float64x2_t (-1., 1.),
                                   vdupq_n_f64 (0.), vdupq_n_f64 (2.),
                                   vdupq_n_f64 (1.), vdupq_n_f64 (4.));
  vst1q_f64 (d_1, d_2xf64);
  printf ("2xf64_interpolate([1,-1],[0,0],[2,2],[1,1],[4,4])=[%.17lg,%.17lg]\n",
          d_1[0], d_1[1]);
  d_2xf64 = jbm_2xf64_interpolate (set_float64x2_t (3., 1.),
                                   set_float64x2_t (0., 0.),
                                   set_float64x2_t (2., 2.),
                                   set_float64x2_t (1., 1.),
                                   set_float64x2_t (4., 4.));
  vst1q_f64 (d_1, d_2xf64);
  printf ("2xf64_interpolate([1,3],[0,0],[2,2],[1,1],[4,4])=[%.17lg,%.17lg]\n",
          d_1[0], d_1[1]);
  d_2xf64 = jbm_2xf64_v2_length (set_float64x2_t (2., 1.),
                                 set_float64x2_t (-1., 4.),
                                 set_float64x2_t (5., -3.),
                                 set_float64x2_t (3., 1.));
  vst1q_f64 (d_1, d_2xf64);
  printf ("2xf64_v2_length([1,2],[4,-1],[-3,5],[1,3])=[%.17lg,%.17lg]\n",
          d_1[0], d_1[1]);
  d_2xf64 = jbm_2xf64_v3_length (set_float64x2_t (2., 1.),
                                 set_float64x2_t (-1., 4.),
                                 set_float64x2_t (1., 3.),
                                 set_float64x2_t (4., -1.),
                                 set_float64x2_t (2., 1.),
                                 set_float64x2_t (-5., 9.));
  vst1q_f64 (d_1, d_2xf64);
  printf ("2xf64_v3_length([1,2],[4,-1],[3,1],[-1,4],[1,2],[9,-5])"
          "=[%.17lg,%.17lg]\n", d_1[0], d_1[1]);
  d_2xf64 = jbm_2xf64_polynomial_11 (set_float64x2_t (1., 0.5), p_1);
  vst1q_f64 (d_1, d_2xf64);
  printf
    ("2xf64_polynomial_11([0.5,1],[1,2,4,8,16,32,64,128,256,512,1024,2048])"
     "=[%.17lg,%.17lg]\n", d_1[0], d_1[1]);
  d_2xf64 =
    jbm_2xf64_solve_quadratic (set_float64x2_t (0., 2.),
                               set_float64x2_t (-2., -1.),
                               set_float64x2_t (1., -1.),
                               set_float64x2_t (0., 0.),
                               set_float64x2_t (2., 2.));
  vst1q_f64 (d_1, d_2xf64);
  printf ("2xf64_solve_quadratic([2,0],[-1,-2][-1,1],[0,0],[2,2])"
          "=[%.17lg,%.17lg]\n", d_1[0], d_1[1]);
  d_2xf64 = jbm_2xf64_flux_limiter (vdupq_n_f64 (0.),
                                    vdupq_n_f64 (1.),
                                    JBM_FLUX_LIMITER_TYPE_TOTAL);
  vst1q_f64 (d_1, d_2xf64);
  printf ("2xf64_flux_limiter_total([0,0],[1,1])=[%.17lg,%.17lg]\n",
          d_1[0], d_1[1]);
  d_2xf64 = jbm_2xf64_flux_limiter (vdupq_n_f64 (0.),
                                    vdupq_n_f64 (1.),
                                    JBM_FLUX_LIMITER_TYPE_NULL);
  vst1q_f64 (d_1, d_2xf64);
  printf ("2xf64_flux_limiter_null([0,0],[1,1])=[%.17lg,%.17lg]\n",
          d_1[0], d_1[1]);
  d_2xf64 = jbm_2xf64_flux_limiter (set_float64x2_t (3., 1.),
                                    set_float64x2_t (0., 1.),
                                    JBM_FLUX_LIMITER_TYPE_CENTRED);
  vst1q_f64 (d_1, d_2xf64);
  printf ("2xf64_flux_limiter_centred([1,3],[1,0])=[%.17lg,%.17lg]\n",
          d_1[0], d_1[1]);
  d_2xf64 = jbm_2xf64_flux_limiter (set_float64x2_t (1., -1.),
                                    set_float64x2_t (3., 1.),
                                    JBM_FLUX_LIMITER_TYPE_SUPERBEE);
  vst1q_f64 (d_1, d_2xf64);
  printf ("2xf64_flux_limiter_superbee([-1,1],[1,3])=[%.17lg,%.17lg]\n",
          d_1[0], d_1[1]);
  d_2xf64 = jbm_2xf64_flux_limiter (set_float64x2_t (3., 2.),
                                    set_float64x2_t (2., 3.),
                                    JBM_FLUX_LIMITER_TYPE_SUPERBEE);
  vst1q_f64 (d_1, d_2xf64);
  printf ("2xf64_flux_limiter_superbee([2,3],[3,2])=[%.17lg,%.17lg]\n",
          d_1[0], d_1[1]);
  d_2xf64 = jbm_2xf64_flux_limiter (set_float64x2_t (1., 3.),
                                    set_float64x2_t (1., 1.),
                                    JBM_FLUX_LIMITER_TYPE_SUPERBEE);
  vst1q_f64 (d_1, d_2xf64);
  printf ("2xf64_flux_limiter_superbee([3,1],[1,1])=[%.17lg,%.17lg]\n",
          d_1[0], d_1[1]);
  d_2xf64 = jbm_2xf64_flux_limiter (set_float64x2_t (2., -1.),
                                    set_float64x2_t (3., 1.),
                                    JBM_FLUX_LIMITER_TYPE_MINMOD);
  vst1q_f64 (d_1, d_2xf64);
  printf ("2xf64_flux_limiter_minmod([-1,2],[1,3])=[%.17lg,%.17lg]\n",
          d_1[0], d_1[1]);
  d_2xf64 = jbm_2xf64_flux_limiter (set_float64x2_t (1., 3.),
                                    set_float64x2_t (1., 1.),
                                    JBM_FLUX_LIMITER_TYPE_MINMOD);
  vst1q_f64 (d_1, d_2xf64);
  printf ("2xf64_flux_limiter_minmod([3,1],[1,1])=[%.17lg,%.17lg]\n",
          d_1[0], d_1[1]);
  d_2xf64 = jbm_2xf64_flux_limiter (set_float64x2_t (2., -1.),
                                    set_float64x2_t (3., 1.),
                                    JBM_FLUX_LIMITER_TYPE_VAN_LEER);
  vst1q_f64 (d_1, d_2xf64);
  printf ("2xf64_flux_limiter_VanLeer([-1,2],[1,3])=[%.17lg,%.17lg]\n",
          d_1[0], d_1[1]);
  d_2xf64 = jbm_2xf64_flux_limiter (set_float64x2_t (2., -1.),
                                    set_float64x2_t (3., 1.),
                                    JBM_FLUX_LIMITER_TYPE_VAN_ALBADA);
  vst1q_f64 (d_1, d_2xf64);
  printf ("2xf64_flux_limiter_VanAlbada([-1,2],[1,3])=[%.17lg,%.17lg]\n",
          d_1[0], d_1[1]);
  d_2xf64 = jbm_2xf64_flux_limiter (set_float64x2_t (2., -1.),
                                    set_float64x2_t (3., 1.),
                                    JBM_FLUX_LIMITER_TYPE_MINSUPER);
  vst1q_f64 (d_1, d_2xf64);
  printf ("2xf64_flux_limiter_minsuper([-1,2],[1,3])=[%.17lg,%.17lg]\n",
          d_1[0], d_1[1]);
  d_2xf64 = jbm_2xf64_flux_limiter (set_float64x2_t (1., 3.),
                                    set_float64x2_t (1., 1.),
                                    JBM_FLUX_LIMITER_TYPE_MINSUPER);
  vst1q_f64 (d_1, d_2xf64);
  printf ("2xf64_flux_limiter_minsuper([3,1],[1,1])=[%.17lg,%.17lg]\n",
          d_1[0], d_1[1]);
  d_2xf64 = jbm_2xf64_flux_limiter (set_float64x2_t (1., -1.),
                                    set_float64x2_t (3., 1.),
                                    JBM_FLUX_LIMITER_TYPE_SUPERMIN);
  vst1q_f64 (d_1, d_2xf64);
  printf ("2xf64_flux_limiter_supermin([-1,1],[1,3])=[%.17lg,%.17lg]\n",
          d_1[0], d_1[1]);
  d_2xf64 = jbm_2xf64_flux_limiter (set_float64x2_t (1., 3.),
                                    set_float64x2_t (1., 1.),
                                    JBM_FLUX_LIMITER_TYPE_SUPERMIN);
  vst1q_f64 (d_1, d_2xf64);
  printf ("2xf64_flux_limiter_supermin([3,1],[1,1])=[%.17lg,%.17lg]\n",
          d_1[0], d_1[1]);
  d_2xf64 = jbm_2xf64_flux_limiter (set_float64x2_t (0.5, -1.),
                                    set_float64x2_t (3., 1.),
                                    JBM_FLUX_LIMITER_TYPE_MONOTONIZED_CENTRAL);
  vst1q_f64 (d_1, d_2xf64);
  printf ("2xf64_flux_limiter_monotonized_central([-1,0.5],[1,3])"
          "=[%.17lg,%.17lg]\n", d_1[0], d_1[1]);
  d_2xf64 = jbm_2xf64_flux_limiter (set_float64x2_t (3., 2.),
                                    set_float64x2_t (0.5, 3.),
                                    JBM_FLUX_LIMITER_TYPE_MONOTONIZED_CENTRAL);
  vst1q_f64 (d_1, d_2xf64);
  printf ("2xf64_flux_limiter_monotonized_central([2,3],[3,0.5])"
          "=[%.17lg,%.17lg]\n", d_1[0], d_1[1]);
  d_2xf64 = jbm_2xf64_flux_limiter (set_float64x2_t (2., -1.),
                                    set_float64x2_t (3., 1.),
                                    JBM_FLUX_LIMITER_TYPE_MEAN);
  vst1q_f64 (d_1, d_2xf64);
  printf ("2xf64_flux_limiter_mean([-1,2],[1,3])=[%.17lg,%.17lg]\n",
          d_1[0], d_1[1]);
  d_2xf64 =
    jbm_2xf64_integral (fn0_2xf64, set_float64x2_t (-1., 0.), vdupq_n_f64 (1.));
  vst1q_f64 (d_1, d_2xf64);
  printf ("2xf64_integral(1,[0,-1],[1,1])=[%.17lg,%.17lg]\n", d_1[0], d_1[1]);
  d_2xf64 =
    jbm_2xf64_integral (fn1_2xf64, set_float64x2_t (-1., 0.), vdupq_n_f64 (1.));
  vst1q_f64 (d_1, d_2xf64);
  printf ("2xf64_integral(x,[0,-1],[1,1])=[%.17lg,%.17lg]\n", d_1[0], d_1[1]);
  d_2xf64 =
    jbm_2xf64_integral (fn2_2xf64, set_float64x2_t (-1., 0.), vdupq_n_f64 (1.));
  vst1q_f64 (d_1, d_2xf64);
  printf ("2xf64_integral(x^2,[0,-1],[1,1])=[%.17lg,%.17lg]\n", d_1[0], d_1[1]);
  d_2xf64 =
    jbm_2xf64_integral (fn3_2xf64, set_float64x2_t (-1., 0.), vdupq_n_f64 (1.));
  vst1q_f64 (d_1, d_2xf64);
  printf ("2xf64_integral(x^3,[0,-1],[1,1])=[%.17lg,%.17lg]\n", d_1[0], d_1[1]);
  d_2xf64 =
    jbm_2xf64_integral (fn4_2xf64, set_float64x2_t (-1., 0.), vdupq_n_f64 (1.));
  vst1q_f64 (d_1, d_2xf64);
  printf ("2xf64_integral(x^4,[0,-1],[1,1])=[%.17lg,%.17lg]\n", d_1[0], d_1[1]);
  d_2xf64 =
    jbm_2xf64_integral (fn5_2xf64, set_float64x2_t (-1., 0.), vdupq_n_f64 (1.));
  vst1q_f64 (d_1, d_2xf64);
  printf ("2xf64_integral(x^5,[0,-1],[1,1])=[%.17lg,%.17lg]\n", d_1[0], d_1[1]);
  d_2xf64 =
    jbm_2xf64_integral (fn6_2xf64, set_float64x2_t (-1., 0.), vdupq_n_f64 (1.));
  vst1q_f64 (d_1, d_2xf64);
  printf ("2xf64_integral(x^6,[0,-1],[1,1])=[%.17lg,%.17lg]\n", d_1[0], d_1[1]);
  d_2xf64 =
    jbm_2xf64_integral (fn7_2xf64, set_float64x2_t (-1., 0.), vdupq_n_f64 (1.));
  vst1q_f64 (d_1, d_2xf64);
  printf ("2xf64_integral(x^7,[0,-1],[1,1])=[%.17lg,%.17lg]\n", d_1[0], d_1[1]);
  d_2xf64 =
    jbm_2xf64_integral (fn8_2xf64, set_float64x2_t (-1., 0.), vdupq_n_f64 (1.));
  vst1q_f64 (d_1, d_2xf64);
  printf ("2xf64_integral(x^8,[0,-1],[1,1])=[%.17lg,%.17lg]\n", d_1[0], d_1[1]);
  d_2xf64 =
    jbm_2xf64_integral (fn9_2xf64, set_float64x2_t (-1., 0.), vdupq_n_f64 (1.));
  vst1q_f64 (d_1, d_2xf64);
  printf ("2xf64_integral(x^9,[0,-1],[1,1])=[%.17lg,%.17lg]\n", d_1[0], d_1[1]);
  d_2xf64 =
    jbm_2xf64_integral (fn10_2xf64, set_float64x2_t (-1., 0.),
                        vdupq_n_f64 (1.));
  vst1q_f64 (d_1, d_2xf64);
  printf ("2xf64_integral(x^10,[0,-1],[1,1])=[%.17lg,%.17lg]\n", d_1[0],
          d_1[1]);
  d_2xf64 =
    jbm_2xf64_integral (fn11_2xf64, set_float64x2_t (-1., 0.),
                        vdupq_n_f64 (1.));
  vst1q_f64 (d_1, d_2xf64);
  printf ("2xf64_integral(x^11,[0,-1],[1,1])=[%.17lg,%.17lg]\n", d_1[0],
          d_1[1]);
  d_2xf64 =
    jbm_2xf64_integral (fn12_2xf64, set_float64x2_t (-1., 0.),
                        vdupq_n_f64 (1.));
  vst1q_f64 (d_1, d_2xf64);
  printf ("2xf64_integral(x^12,[0,-1],[1,1])=[%.17lg,%.17lg]\n", d_1[0],
          d_1[1]);
  d_2xf64 =
    jbm_2xf64_integral (fn13_2xf64, set_float64x2_t (-1., 0.),
                        vdupq_n_f64 (1.));
  vst1q_f64 (d_1, d_2xf64);
  printf ("2xf64_integral(x^13,[0,-1],[1,1])=[%.17lg,%.17lg]\n", d_1[0],
          d_1[1]);
  d_2xf64 =
    jbm_2xf64_integral (fn14_2xf64, set_float64x2_t (-1., 0.),
                        vdupq_n_f64 (1.));
  vst1q_f64 (d_1, d_2xf64);
  printf ("2xf64_integral(x^14,[0,-1],[1,1])=[%.17lg,%.17lg]\n", d_1[0],
          d_1[1]);
  aligned_free (d_2);
  aligned_free (d_1);

#endif

  printf ("check farray functions\n");
  fa = jbm_farray_create (pf, 11);
  printf ("fa=%zu fa->x=%zu\n", (size_t) fa, (size_t) fa->x);
  fa2 = jbm_farray_new (11);
  fa3 = jbm_farray_new (11);
  for (i = 0; i < 11; ++i)
    fa2->x[i] = pf[11 - i];
  printf ("farray_add([1,2,4,...],[2048,1024,512,...],11)\n");
  jbm_farray_add (fa3, fa, fa2);
  farray_print (fa3);
  printf ("farray_sub([1,2,4,...],[2048,1024,512,...],11)\n");
  jbm_farray_sub (fa3, fa, fa2);
  farray_print (fa3);
  printf ("farray_mul1([1,2,4,...],3,11)\n");
  jbm_farray_mul1 (fa3, fa, (JBFLOAT) 3.);
  farray_print (fa3);
  printf ("farray_div1([1,2,4,...],3,11)\n");
  jbm_farray_div1 (fa3, fa, (JBFLOAT) 3.);
  farray_print (fa3);
  printf ("farray_mul([1,2,4,...],[2048,1024,512,...],11)\n");
  jbm_farray_mul (fa3, fa, fa2);
  farray_print (fa3);
  printf ("farray_div([1,2,4,...],[2048,1024,512,...],11)\n");
  jbm_farray_div (fa3, fa, fa2);
  farray_print (fa3);
  printf ("farray_dbl([1,2,4,...],11)\n");
  jbm_farray_dbl (fa3, fa);
  farray_print (fa3);
  printf ("farray_sqr([1,2,4,...],11)\n");
  jbm_farray_sqr (fa3, fa);
  farray_print (fa3);
  printf ("farray_search(2048,[1,2,4,...],11)=%d\n",
          jbm_farray_search (fa, pf[11]));
  printf ("farray_search_extended(2048,[1,2,4,...],11)=%d\n",
          jbm_farray_search_extended (fa, pf[11]));
  jbm_farray_destroy (fa);
  fa = jbm_farray_create (pf, 11);
  printf ("farray_search(-1,[1,2,4,...],11)=%d\n",
          jbm_farray_search (fa, (JBFLOAT) - 1.));
  printf ("farray_search_extended(-1,[1,2,4,...],11)=%d\n",
          jbm_farray_search_extended (fa, (JBFLOAT) - 1.));
  printf ("farray_search_extended(3,[1,2,4,...],11)=%d\n",
          jbm_farray_search_extended (fa, (JBFLOAT) 3.));
  printf ("farray_search_extended(2048,[1,2,4,...],11)=%d\n",
          jbm_farray_search_extended (fa, pf[11]));
  SNPRINTF (buffer, JB_BUFFER_SIZE, FWF, jbm_farray_max (fa));
  printf ("farray_max([1,2,4,...],11)=%s\n", buffer);
  jbm_farray_destroy (fa);
  fa = jbm_farray_create (pf, 10);
  SNPRINTF (buffer, JB_BUFFER_SIZE, FWF, jbm_farray_max (fa));
  printf ("farray_max([1,2,4,...],10)=%s\n", buffer);
  jbm_farray_destroy (fa);
  fa = jbm_farray_create (pf, 9);
  SNPRINTF (buffer, JB_BUFFER_SIZE, FWF, jbm_farray_max (fa));
  printf ("farray_max([1,2,4,...],9)=%s\n", buffer);
  jbm_farray_destroy (fa);
  fa = jbm_farray_create (pf, 3);
  SNPRINTF (buffer, JB_BUFFER_SIZE, FWF, jbm_farray_max (fa));
  printf ("farray_max([1,2,4,...],3)=%s\n", buffer);
  jbm_farray_destroy (fa);
  fa = jbm_farray_create (pf, 2);
  SNPRINTF (buffer, JB_BUFFER_SIZE, FWF, jbm_farray_max (fa));
  printf ("farray_max([1,2,4,...],2)=%s\n", buffer);
  jbm_farray_destroy (fa);
  fa = jbm_farray_create (pf, 1);
  SNPRINTF (buffer, JB_BUFFER_SIZE, FWF, jbm_farray_max (fa));
  printf ("farray_max([1,2,4,...],1)=%s\n", buffer);
  jbm_farray_destroy (fa);
  fa = jbm_farray_create (pf, 11);
  SNPRINTF (buffer, JB_BUFFER_SIZE, FWF, jbm_farray_min (fa));
  printf ("farray_min([1,2,4,...],11)=%s\n", buffer);
  jbm_farray_maxmin (fa, &f, &f2);
  SNPRINTF (buffer, JB_BUFFER_SIZE, FWF, f);
  SNPRINTF (buffer2, JB_BUFFER_SIZE, FWF, f2);
  printf ("farray_maxmin([1,2,4,...],11)=(%s,%s)\n", buffer, buffer2);
  printf ("farray_change\n");
  jbm_farray_change (fa, fa2);
  farray_print (fa);
  jbm_farray_change (fa, fa2);
  farray_print (fa);
  SNPRINTF (buffer, JB_BUFFER_SIZE, FWF,
            jbm_farray_interpolate (fa, fa2, (JBFLOAT) 3.));
  printf ("farray_interpolate(3,[1,2,4,...],[2048,1024,512,...],11)=%s\n",
          buffer);
  SNPRINTF (buffer, JB_BUFFER_SIZE, FWF,
            jbm_farray_interpolate (fa, fa2, (JBFLOAT) 0.));
  printf ("farray_interpolate(0,[1,2,4,...],[2048,1024,512,...],11)=%s\n",
          buffer);
  SNPRINTF (buffer, JB_BUFFER_SIZE, FWF,
            jbm_farray_interpolate (fa, fa2,
                                    EXP ((JBFLOAT) 3. * (JBFLOAT) 3.)));
  printf ("farray_interpolate(exp(9),[1,2,4,...],[2048,1024,512,...],11)=%s\n",
          buffer);
  jbm_farray_dbl (fa2, fa);
  printf ("farray_merge([1,2,4,..],[2,4,8,...],11)\n");
  jbm_farray_destroy (fa3);
  fa3 = jbm_farray_merge (fa, fa2);
  farray_print (fa3);
  SNPRINTF (buffer, JB_BUFFER_SIZE, FWF,
            jbm_farray_integral (fa, fa2, (JBFLOAT) 0., (JBFLOAT) 0.5));
  printf ("farray_integral([1,2,4,...],[2,4,8,...],11,0,0.5)=%s\n", buffer);
  SNPRINTF (buffer, JB_BUFFER_SIZE, FWF,
            jbm_farray_integral (fa, fa2, pf[10], pf[11]));
  printf ("farray_integral([1,2,4,...],[2,4,8,...],11,2048,4096)=%s\n", buffer);
  SNPRINTF (buffer, JB_BUFFER_SIZE, FWF,
            jbm_farray_integral (fa, fa2, (JBFLOAT) 2., (JBFLOAT) 3.));
  printf ("farray_integral([1,2,4,...],[2,4,8,...],11,2,3)=%s\n", buffer);
  jbm_farray_init (fa, 10);
  SNPRINTF (buffer, JB_BUFFER_SIZE, FWF,
            jbm_farray_root_mean_square_error (fa, fa, fa2, fa2));
  printf ("farray_root_mean_square_error([1,2,4,...],[1,2,4,...],10,"
          "[2,4,8,...],[2,4,8,...],11)=%s\n", buffer);
  jbm_farray_init (fa, 11);
  SNPRINTF (buffer, JB_BUFFER_SIZE, FWF,
            jbm_farray_root_mean_square_error (fa, fa, fa, fa2));
  printf ("farray_root_mean_square_error([1,2,4,...],[1,2,4,...],11,"
          "[1,2,4,...],[2,4,8,...],11)=%s\n", buffer);
  printf ("matrix_solve\n");
  jbm_matrix_solve (mxf, 4);
  SNPRINTF (buffer, JB_BUFFER_SIZE, FWF, mxf[4]);
  SNPRINTF (buffer2, JB_BUFFER_SIZE, FWF, myf[0]);
  printf ("mxf0=%s mxf0=%s\n", buffer, buffer2);
  SNPRINTF (buffer, JB_BUFFER_SIZE, FWF, mxf[9]);
  SNPRINTF (buffer2, JB_BUFFER_SIZE, FWF, myf[1]);
  printf ("mxf1=%s mxf1=%s\n", buffer, buffer2);
  SNPRINTF (buffer, JB_BUFFER_SIZE, FWF, mxf[14]);
  SNPRINTF (buffer2, JB_BUFFER_SIZE, FWF, myf[2]);
  printf ("mxf2=%s mxf2=%s\n", buffer, buffer2);
  SNPRINTF (buffer, JB_BUFFER_SIZE, FWF, mxf[19]);
  SNPRINTF (buffer2, JB_BUFFER_SIZE, FWF, myf[3]);
  printf ("mxf3=%s mxf3=%s\n", buffer, buffer2);
  printf ("matrix_solve_tridiagonal\n");
  jbm_matrix_solve_tridiagonal (Cf, Df, Ef, Hf, 4);
  jbm_farray_set (fa3, Hf, 4);
  farray_print (fa3);
  printf ("matrix_solve_tridiagonal_zero\n");
  jbm_matrix_solve_tridiagonal_zero (Czf, Dzf, Ezf, Hzf, 5);
  jbm_farray_set (fa3, Hzf, 5);
  farray_print (fa3);
  printf ("matrix_solve_pentadiagonal\n");
  jbm_matrix_solve_pentadiagonal (Bpf, Cpf, Dpf, Epf, Fpf, Hpf, 4);
  jbm_farray_set (fa3, Hpf, 4);
  farray_print (fa3);
  printf ("matrix_solve_pentadiagonal_zero\n");
  jbm_matrix_solve_pentadiagonal_zero (Bpzf, Cpzf, Dpzf, Epzf, Fpzf, Hpzf, 5);
  jbm_farray_set (fa3, Hpzf, 5);
  farray_print (fa3);
  jbm_regression_linear (fa, fa2, &f, &f2);
  SNPRINTF (buffer, JB_BUFFER_SIZE, FWF, f);
  SNPRINTF (buffer2, JB_BUFFER_SIZE, FWF, f2);
  printf ("regression_linear([1,2,4,...],[2,4,8,...],11)=(%s,%s)\n",
          buffer, buffer2);
  for (i = 0; i < 11; ++i)
    fa2->x[i] = pf[11 - i];
  jbm_regression_linear (fa, fa2, &f, &f2);
  SNPRINTF (buffer, JB_BUFFER_SIZE, FWF, f);
  SNPRINTF (buffer2, JB_BUFFER_SIZE, FWF, f2);
  printf ("regression_linear([1,2,4,...],[2048,1024,512,...],11)=(%s,%s)\n",
          buffer, buffer2);
  jbm_regression_exponential (fa, fa2, &f, &f2);
  SNPRINTF (buffer, JB_BUFFER_SIZE, FWF, f);
  SNPRINTF (buffer2, JB_BUFFER_SIZE, FWF, f2);
  printf ("regression_exponential([1,2,4,...],[2048,1024,512,...],11)"
          "=(%s,%s)\n", buffer, buffer2);
  jbm_farray_set (fa, pf, 11);
  jbm_farray_dbl (fa2, fa);
  jbm_regression_exponential (fa, fa2, &f, &f2);
  SNPRINTF (buffer, JB_BUFFER_SIZE, FWF, f);
  SNPRINTF (buffer2, JB_BUFFER_SIZE, FWF, f2);
  printf ("regression_exponential([1,2,4,...],[2,4,8,...],11)=(%s,%s)\n",
          buffer, buffer2);
  jbm_farray_set (fa, pf, 11);
  jbm_farray_dbl (fa2, fa);
  jbm_farray_destroy (fa3);
  jbm_regression_polynomial (fa, fa2, &fa3, 2);
  printf ("regression_polynomial([1,2,4,...],[2,4,8,...],11,f,2)\n");
  farray_print (fa3);
  for (i = 0; i < 11; ++i)
    fa2->x[i] = pf[11 - i];
  jbm_farray_destroy (fa3);
  jbm_regression_polynomial (fa, fa2, &fa3, 3);
  printf ("regression_polynomial([1,2,4,...],[2048,1024,512,...],11,f,3)\n");
  farray_print (fa3);
  jbm_farray_destroy (fa3);
  jbm_farray_destroy (fa2);
  jbm_farray_destroy (fa);
/*
  printf ("regression_multilinear\n");
  jbm_regression_multilinear (rmlf1, 36, kf, 2);
  farray_print (kf, 3);
  jbm_regression_multilinear (rmlf2, 36, kf, 2);
  farray_print (kf, 3);
  printf ("regression_multiexponential\n");
  jbm_regression_multiexponential (rmef1, 25, kf, 2);
  farray_print (kf, 3);
  printf ("spline_cubic\n");
  jbm_spline_cubic (farray, farray2, 12, &A1f, &A2f, &A3f);
  farray_print (A1f, 11);
  farray_print (A2f, 11);
  farray_print (A3f, 11);
  free (A1f);
  printf ("varray_solve_tridiagonal\n");
  jbm_varray_solve_tridiagonal (&cf[0].C, &cf[0].D, &cf[0].E, &cf[0].H,
                                sizeof (MatrixFloat), 3);
  for (i = 0; i < 4; ++i)
    {
      SNPRINTF (buffer, JB_BUFFER_SIZE, FWF, cf[i].H);
      printf ("x%d=%s\n", i, buffer);
    }
  printf ("varray_solve_tridiagonal_zero\n");
  jbm_varray_solve_tridiagonal_zero (&czf[0].C, &czf[0].D, &czf[0].E, &czf[0].H,
                                     sizeof (MatrixFloat), 4);
  for (i = 0; i < 5; ++i)
    {
      SNPRINTF (buffer, JB_BUFFER_SIZE, FWF, czf[i].H);
      printf ("x%d=%s\n", i, buffer);
    }
*/
  return 0;
}

#ifdef SPLINE_CUBIC

#define FWF2 FWF" "

JBFLOAT x[] = { 0., 1., 2., 3., 4., 5. };
JBFLOAT y[] = { 0., 1., 3., 6., 8., 7. };

JBFLOAT A[] = { 1., 2., -1. };
JBFLOAT B[] = { 3., 1., 4., 7. };
JBFLOAT C[] = { -1., 2., -3., 4., 2. };
JBFLOAT D[] = { -2., -1., 3., 1. };
JBFLOAT E[] = { -3., 1., 2. };
JBFLOAT H[] = { -20., 13., 14., 52., 48. };

int
main (void)
{
  int i;
  FILE *file;
  JBFLOAT *c, *d, *e;
  jbm_matrix_solve_pentadiagonal (A, B, C, D, E, H, 5);
  for (i = 0; i < 5; ++i)
    printf ("i=%d x=" FWF "\n", i, H[i]);
  jbm_spline_cubic (x, y, 6, &c, &d, &e);
  file = fopen ("out", "w");
  for (i = 0; i < 5; ++i)
    {
      printf ("i=%d c=" FWF " d=" FWF " e=" FWF "\n", i, c[i], d[i], e[i]);
      fprintf (file, FWF2 FWF2 FWF2 FWF2 FWF "\n",
               x[i], y[i], c[i], d[i], e[i]);
    }
  fclose (file);
  jbm_regression (x, y, 6, &c, 2);
  for (i = 0; i <= 2; ++i)
    printf ("i=%d c=" FWF "\n", i, c[i]);
  jbm_regression (x, y, 6, &c, 3);
  for (i = 0; i <= 3; ++i)
    printf ("i=%d c=" FWF "\n", i, c[i]);
  return 0;
}

#else

#ifdef TRANSVERSAL_SECTION_REGIONS

int n = 24;
JBFLOAT l[25] =
  { 0., -1., -1., 0., 2., 0., 0., 2., 1., 3., 2., 4., 5., 5., 3., 3., 6., 4.,
  2., 3., 6., 6., 7., 5., 5.
};

JBFLOAT z[25] =
  { 6., 6., 3., 5., 3., 3., 2., 2., 3., 2., 0., 0., 1., 3., 3., 4., 3., 5.,
  4.,
  6., 5., 4., 5., 6., 7.
};

int
main (void)
{
  JBFLOAT *zz;
  int *ni, *nj, *nij, nmax, nmin;
  stderr = fopen ("log", "w");
  jbm_transversal_section_regions (l, z, n, &zz, &ni, &nj, &nij, &nmax, &nmin);
  return 0;
}

#endif

#ifdef FARRAY_MEAN_SQUARE_ERROR

int na = 6, nr = 2;
JBFLOAT xa[7] = { 0., 1., 2., 3., 4., 5., 6. };
JBFLOAT ya[7] = { 3., 2., -1., 4., 7., 3., 1. };
JBFLOAT xr[3] = { 1.5, 3.2, 4.8 };
JBFLOAT yr[3] = { 2., 3., 1. };

int
main (void)
{
  printf ("MSE = " FWF "\n",
          jbm_farray_mean_square_error (xa, ya, na, xr, yr, nr));
  return 0;
}

#endif

#ifdef VARRAY_MEAN_SQUARE_ERROR

typedef struct
{
  JBFLOAT x, y, z;
} P3;

typedef struct
{
  JBFLOAT x, y;
} P2;

int na = 6, nr = 2;
P2 va[7] = { 0., 3., 1., 2., 2., -1., 3., 4., 4., 7., 5., 3., 6., 1. };
P3 vr[3] = { 1.5, 2., 0., 3.2, 3., 0., 4.8, 1., 0 };

int
main (void)
{
  printf ("MSE = " FWF "\n",
          jbm_varray_mean_square_error
          (&(va->x), &(va->y), sizeof (P2), na,
           &(vr->x), &(vr->y), sizeof (P3), nr));
  return 0;
}

#endif

#ifdef FILE_MEAN_SQUARE_ERROR

int
main (void)
{
  printf
    ("MSE = " FWF "\n",
     jbm_file_mean_square_error ("msea", 1, 2, 2, "mser", 1, 2, 3));
  return 0;
}

#endif

#endif
