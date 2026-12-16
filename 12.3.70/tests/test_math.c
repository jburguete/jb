#include "../src/math.h"

#define MAX_ITERATIONS 1024
#define MAX_CHECKS 10000

#define JBM_DEFINE_F(sfx, type, one, mul) \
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
}

#define JBM_DEFINE_CHECK_FUNCS(sfx, type, abs_fn, eps, fmt) \
int \
check_##sfx (const type x, const type f0, const type g0, const type prec) \
{ \
  if (f0 == g0 || (isnan (f0) && isnan (g0))) \
    return 1; \
  if (!(abs_fn (f0 / g0 - (type) 1.) <= prec \
        || abs_fn (f0 - g0) <= prec)) \
    { \
      printf ("f/g-1=" fmt " f-g=" fmt " p=" fmt "\n", \
              f0 / g0 - (type) 1., f0 - g0, prec); \
      printf ("x=" fmt " f=" fmt " g=" fmt "\n", x, f0, g0); \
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
}

#define JBM_DEFINE_CHECK_FUNCS_VEC(sfx, vtype, stype, lanes, abs_fn, \
                                   eps, load, store) \
int \
check_uni_##lanes##x##sfx (vtype (*f) (const vtype), stype (*g) (const stype), \
                           const stype prec, const stype xmin, \
			   const stype xmax, const unsigned int n) \
{ \
  stype x[lanes] JB_ALIGNED, f0[lanes] JB_ALIGNED, g0[lanes] JB_ALIGNED; \
  stype xm, dx; \
  int i, j, idx, n1; \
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
            x[j] = xm + (stype) (2 * idx - n1) * dx; \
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
  stype x[lanes] JB_ALIGNED, f0[lanes] JB_ALIGNED, g0[lanes] JB_ALIGNED; \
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
int \
check_1_##lanes##x##sfx (const char *label, vtype (*f) (const vtype), \
                            stype (*g) (const stype), const stype *vx, \
                            const size_t n, const stype prec, \
                            const char *fmt) \
{ \
  stype x[lanes] JB_ALIGNED, f0[lanes] JB_ALIGNED; \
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
              printf ("FAIL %ux%s %s: x=", (unsigned int) (lanes), #sfx, \
                      label); \
              printf (fmt, x[j]); \
              printf (" f="); \
              printf (fmt, f0[j]); \
              printf (" g="); \
              printf (fmt, g0); \
              printf ("\n"); \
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
                            const size_t n, const stype prec, \
                            const char *fmt) \
{ \
  stype x[lanes] JB_ALIGNED, y[lanes] JB_ALIGNED, f0[lanes] JB_ALIGNED; \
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
              printf ("FAIL %ux%s %s: x=", (unsigned int) (lanes), #sfx, \
                      label); \
              printf (fmt, x[j]); \
              printf (" y="); \
              printf (fmt, y[j]); \
              printf (" f="); \
              printf (fmt, f0[j]); \
              printf (" g="); \
              printf (fmt, g0); \
              printf ("\n"); \
              return 0; \
            } \
        } \
    } \
  return 1; \
}

#define CHECK_1(sfx, label, x, f0, g0, prec, fmt) \
  if (!check_##sfx ((x), (f0), (g0), (prec))) \
    { \
      printf ("FAIL: %s x=" fmt " f=" fmt " g=" fmt "\n", (label), x, f0, g0); \
      return 1; \
    }

#define N_ELEMENTS(a) (sizeof (a) / sizeof ((a)[0]))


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

JBM_DEFINE_F (f, JBFLOAT, JBM_F128 (1.), JBM_MUL);
JBM_DEFINE_F (d, JBDOUBLE, JBM_F128 (1.), JBM_MUL);
JBM_DEFINE_CHECK_FUNCS (f32, float, fabsf, FLT_EPSILON, "%.8g");
JBM_DEFINE_CHECK_FUNCS (f64, double, fabs, DBL_EPSILON, "%.17lg");
#ifdef __SSE4_2__
JBM_DEFINE_F (_4xf32, __m128, _mm_set1_ps (1.f), _mm_mul_ps);
JBM_DEFINE_F (_2xf64, __m128d, _mm_set1_pd (1.), _mm_mul_pd);
JBM_DEFINE_CHECK_FUNCS_VEC (f32, __m128, float, 4, fabsf, FLT_EPSILON,
                            _mm_load_ps, _mm_store_ps);
JBM_DEFINE_CHECK_FUNCS_VEC (f64, __m128d, double, 2, fabs, DBL_EPSILON,
                            _mm_load_pd, _mm_store_pd);
#ifdef __AVX2__
JBM_DEFINE_F (_8xf32, __m256, _mm256_set1_ps (1.f), _mm256_mul_ps);
JBM_DEFINE_F (_4xf64, __m256d, _mm256_set1_pd (1.), _mm256_mul_pd);
JBM_DEFINE_CHECK_FUNCS_VEC (f32, __m256, float, 8, fabsf, FLT_EPSILON,
                            _mm256_load_ps, _mm256_store_ps);
JBM_DEFINE_CHECK_FUNCS_VEC (f64, __m256d, double, 4, fabs, DBL_EPSILON,
                            _mm256_load_pd, _mm256_store_pd);
#ifdef JBM_AVX512
JBM_DEFINE_F (_16xf32, __m512, _mm512_set1_ps (1.f), _mm512_mul_ps);
JBM_DEFINE_F (_8xf64, __m512d, _mm512_set1_pd (1.), _mm512_mul_pd);
JBM_DEFINE_CHECK_FUNCS_VEC (f32, __m512, float, 16, fabsf, FLT_EPSILON,
                            _mm512_load_ps, _mm512_store_ps);
JBM_DEFINE_CHECK_FUNCS_VEC (f64, __m512d, double, 8, fabs, DBL_EPSILON,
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
JBM_DEFINE_F (_4xf32, vfloat32m1_t, __riscv_vfmv_v_f_f32m1 (1.f, 4),
              JBM_MUL_4x32);
JBM_DEFINE_F (_8xf32, vfloat32m1_t, __riscv_vfmv_v_f_f32m1 (1.f, 8),
              JBM_MUL_8x32);
JBM_DEFINE_F (_16xf32, vfloat32m1_t, __riscv_vfmv_v_f_f32m1 (1.f, 16),
              JBM_MUL_16x32);
JBM_DEFINE_F (_2xf64, vfloat64m1_t, __riscv_vfmv_v_f_f64m1 (1., 2),
              JBM_MUL_2x64);
JBM_DEFINE_F (_4xf64, vfloat64m1_t, __riscv_vfmv_v_f_f64m1 (1., 4),
              JBM_MUL_4x64);
JBM_DEFINE_F (_8xf64, vfloat64m1_t, __riscv_vfmv_v_f_f64m1 (1., 8),
              JBM_MUL_8x64);
#define JBM_DEFINE_LS(lanes, bits, vtype, stype) \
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
JBM_DEFINE_LS (4, 32, vfloat32m1_t, float);
JBM_DEFINE_LS (2, 64, vfloat64m1_t, double);
JBM_DEFINE_LS (8, 32, vfloat32m1_t, float);
JBM_DEFINE_LS (4, 64, vfloat64m1_t, double);
JBM_DEFINE_LS (16, 32, vfloat32m1_t, float);
JBM_DEFINE_LS (8, 64, vfloat64m1_t, double);
JBM_DEFINE_CHECK_FUNCS_VEC (f32, vfloat32m1_t, float, 4, fabsf,
                            FLT_EPSILON, load_4xf32, store_4xf32);
JBM_DEFINE_CHECK_FUNCS_VEC (f64, vfloat64m1_t, double, 2, fabs,
                            DBL_EPSILON, load_2xf64, store_2xf64);
JBM_DEFINE_CHECK_FUNCS_VEC (f32, vfloat32m1_t, float, 8, fabsf,
                            FLT_EPSILON, load_8xf32, store_8xf32);
JBM_DEFINE_CHECK_FUNCS_VEC (f64, vfloat64m1_t, double, 4, fabs,
                            DBL_EPSILON, load_4xf64, store_4xf64);
JBM_DEFINE_CHECK_FUNCS_VEC (f32, vfloat32m1_t, float, 16, fabsf,
                            FLT_EPSILON, load_16xf32, store_16xf32);
JBM_DEFINE_CHECK_FUNCS_VEC (f64, vfloat64m1_t, double, 8, fabs,
                            DBL_EPSILON, load_8xf64, store_8xf64);
#elifdef __ARM_FEATURE_SVE2
#define JBM_MUL_4x32(a, b)  svmul_f32_x (svptrue_pat_b32 (SV_VL4), (a), (b))
#define JBM_MUL_8x32(a, b)  svmul_f32_x (svptrue_pat_b32 (SV_VL8), (a), (b))
#define JBM_MUL_16x32(a, b) svmul_f32_x (svptrue_pat_b32 (SV_VL16), (a), (b))
#define JBM_MUL_2x64(a, b)  svmul_f64_x (svptrue_pat_b64 (SV_VL2), (a), (b))
#define JBM_MUL_4x64(a, b)  svmul_f64_x (svptrue_pat_b64 (SV_VL4), (a), (b))
#define JBM_MUL_8x64(a, b)  svmul_f64_x (svptrue_pat_b64 (SV_VL8), (a), (b))
JBM_DEFINE_F (_4xf32, svfloat32_t, svdup_n_f32 (1.f), JBM_MUL_4x32);
JBM_DEFINE_F (_8xf32, svfloat32_t, svdup_n_f32 (1.f), JBM_MUL_8x32);
JBM_DEFINE_F (_16xf32, svfloat32_t, svdup_n_f32 (1.f), JBM_MUL_16x32);
JBM_DEFINE_F (_2xf64, svfloat64_t, svdup_n_f64 (1.), JBM_MUL_2x64);
JBM_DEFINE_F (_4xf64, svfloat64_t, svdup_n_f64 (1.), JBM_MUL_4x64);
JBM_DEFINE_F (_8xf64, svfloat64_t, svdup_n_f64 (1.), JBM_MUL_8x64);
#define JBM_DEFINE_LS(lanes, bits, vtype, stype) \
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
JBM_DEFINE_LS (4, 32, svfloat32_t, float);
JBM_DEFINE_LS (2, 64, svfloat64_t, double);
JBM_DEFINE_LS (8, 32, svfloat32_t, float);
JBM_DEFINE_LS (4, 64, svfloat64_t, double);
JBM_DEFINE_LS (16, 32, svfloat32_t, float);
JBM_DEFINE_LS (8, 64, svfloat64_t, double);
JBM_DEFINE_CHECK_FUNCS_VEC (f32, svfloat32_t, float, 4, fabsf,
                            FLT_EPSILON, load_4xf32, store_4xf32);
JBM_DEFINE_CHECK_FUNCS_VEC (f64, svfloat64_t, double, 2, fabs,
                            DBL_EPSILON, load_2xf64, store_2xf64);
JBM_DEFINE_CHECK_FUNCS_VEC (f32, svfloat32_t, float, 8, fabsf,
                            FLT_EPSILON, load_8xf32, store_8xf32);
JBM_DEFINE_CHECK_FUNCS_VEC (f64, svfloat64_t, double, 4, fabs,
                            DBL_EPSILON, load_4xf64, store_4xf64);
JBM_DEFINE_CHECK_FUNCS_VEC (f32, svfloat32_t, float, 16, fabsf,
                            FLT_EPSILON, load_16xf32, store_16xf32);
JBM_DEFINE_CHECK_FUNCS_VEC (f64, svfloat64_t, double, 8, fabs,
                            DBL_EPSILON, load_8xf64, store_8xf64);
#elifdef __ARM_NEON
JBM_DEFINE_F (_4xf32, float32x4_t, vdupq_n_f32 (1.f), vmulq_f32);
JBM_DEFINE_F (_2xf64, float64x2_t, vdupq_n_f64 (1.), vmulq_f64);
JBM_DEFINE_CHECK_FUNCS_VEC (f32, float32x4_t, float, 4, fabsf,
                            FLT_EPSILON, vld1q_f32, vst1q_f32);
JBM_DEFINE_CHECK_FUNCS_VEC (f64, float64x2_t, double, 2, fabs,
                            DBL_EPSILON, vld1q_f64, vst1q_f64);
#endif
JBM_DEFINE_CHECK_FUNCS (f, JBFLOAT, FABS, JBM_EPSILON, FPF);
JBM_DEFINE_CHECK_FUNCS (d, JBDOUBLE, FABSL, JBM_EPSILONL, FPL);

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
  const double pd[] = {
    4. * DBL_EPSILON, 8. * DBL_EPSILON, 16. * DBL_EPSILON, 32. * DBL_EPSILON,
    64. * DBL_EPSILON, 128. * DBL_EPSILON, 256. * DBL_EPSILON,
    512. * DBL_EPSILON
  };
  const double hypot_dx[32] = {
    3., -3., 3., -3.,
    5., 8., 0., -0.,
    0., -5., DBL_MAX, DBL_MAX,
    DBL_MIN, DBL_TRUE_MIN, INFINITY, -INFINITY,
    INFINITY, NAN, 1., NAN,
    1e154, -1e154, 1e-154, -1e-154,
    1e200, 1., 1e-200, 1e-200,
    -DBL_MAX, -DBL_MIN, -DBL_TRUE_MIN, 0.5
  };
  const double hypot_dy[32] = {
    4., 4., -4., -4.,
    12., 15., 0., -0.,
    -5., 0., DBL_MAX, 1.,
    DBL_MIN, DBL_TRUE_MIN, 1., -2.,
    NAN, -INFINITY, NAN, 1.,
    1e154, 1e154, 1e-154, -1e-154,
    1., 1e200, 1e-200, -1e-200,
    -DBL_MAX, -DBL_MIN, -DBL_TRUE_MIN, 1.2
  };
  const double mod_dx[32] = {
    87., 0., 2., 10.,
    2.5, 1., 0.5, 100.,
    1e10, 1e-10, DBL_MAX, DBL_MAX,
    NAN, DBL_TRUE_MIN, 7., 15.75,
    0.1, 3.14, 123.456, 1024.,
    DBL_MIN, DBL_TRUE_MIN, 4e15, 1e-50,
    99., 42., 8., 16.,
    33.3, 0.001, 500., 1.5
  };
  const double mod_dy[32] = {
    4., 3., 2., 3.,
    1.5, 1., 0.25, 7.,
    3., 1e-11, DBL_MAX, 0.5 * DBL_MAX,
    1., DBL_MIN, 2., 4.5,
    0.03, 1., 10., 3.,
    DBL_MIN, DBL_TRUE_MIN, 1., 1e-51,
    10., 5., 8., 5.,
    11.1, 0.0003, 13., 0.75
  };
  const double frexp_dv[32] = {
    0., -0., 0.5, -0.5,
    1., -1., 2., -2.,
    2.5, -2.5, 2501., -2501.,
    1e-16, -1e-16, DBL_MIN, -DBL_MIN,
    1e-320, -1e-320, DBL_TRUE_MIN, -DBL_TRUE_MIN,
    DBL_MAX, -DBL_MAX, INFINITY, -INFINITY,
    NAN, 4., -4., 0.25,
    -0.25, 1e100, -1e100, 1e-300
  };
  const int exp2n_dv[32] = {
    -1100, -1075, -1074, -1063, -1024, -1023, -1022, -500,
    -100, -53, -10, -2, -1, 0, 1, 2,
    10, 53, 100, 500, 1020, 1021, 1022, 1023,
    1024, 1025, 1100, -1073, -1050, -1025, 1026, 2000
  };
  const double cbrt_dv[32] = {
    -INFINITY, -DBL_MAX, -1000., -27.,
    -8., -2., -1., -0.5,
    -0.125, -DBL_MIN, -1e-320, -DBL_TRUE_MIN,
    -0., 0., DBL_TRUE_MIN, 1e-320,
    DBL_MIN, 0.125, 0.5, 1.,
    2., 8., 27., 1000.,
    DBL_MAX, INFINITY, NAN, -64.,
    64., -1e150, 1e150, 0.001
  };
  const double exp2_dv[32] = {
    -INFINITY, -1100., -1075., -1074.,
    -1063., -1022., -53., -0.5,
    -0., 0., 0.5, 53.,
    1023., 1023.9999999999999, 1024., INFINITY,
    NAN, -1023., -1021., -100.,
    -10., -2., -1., -1e-16,
    1e-16, 1., 2., 10.,
    100., 500., 1022., 1025.
  };
  const double exp_dv[32] = {
    -INFINITY, -750., -745., -709.,
    -100., -20., -2., -1.,
    -0.5, -0.1, -1e-8, -1e-15,
    -0., 0., 1e-15, 1e-8,
    0.1, 0.5, 1., 2.,
    20., 100., 500., 700.,
    708., 709., 709.7, 710.,
    750., INFINITY, NAN, -300.
  };
  const double exp10_dv[32] = {
    -INFINITY, -1e308, -330., -324.,
    -320., -308., -100., -20.,
    -2., -1., -0.5, -1e-15,
    -0., 0., 1e-15, 0.5,
    1., 2., 10., 20.,
    50., 100., 200., 300.,
    307., 308., 308.2, 309.,
    320., INFINITY, NAN, -200.
  };
  const double expm1_dv[32] = {
    -INFINITY, -750., -100., -20.,
    -2., -0.5, -0.1, -1e-4,
    -1e-8, -1e-12, -1e-16, -0.,
    0., 1e-16, 1e-12, 1e-8,
    1e-4, 0.01, 0.1, 0.5,
    1., 2., 20., 100.,
    500., 700., 709., 709.7,
    710., 750., INFINITY, NAN
  };
  const double log_dv[32] = {
    -INFINITY, -1., -0., 0.,
    DBL_TRUE_MIN, 1e-320, DBL_MIN, 0.1,
    1. / M_E, 0.5, 1., 2.,
    M_E, 10., DBL_MAX, INFINITY,
    NAN, -DBL_MAX, -0.5, 1e-300,
    1e-100, 1e-10, 0.25, 0.75,
    0.9999999999999999, 1.0000000000000002, 4., 8.,
    100., 1e100, 1e200, 1e300
  };
  const double logp1_dv[32] = {
    -INFINITY, -DBL_MAX, -2., -1.0000000000000002,
    -1., -0.9999999999999999, -0.999999, -0.5,
    -0.3, -0.2928932188134525, -0.25, -0.1,
    -1e-12, -DBL_MIN, -DBL_TRUE_MIN, -0.,
    0., DBL_TRUE_MIN, DBL_MIN, 1e-20,
    1e-12, 0.1, 0.25, 0.4142135623730951,
    0.42, 1., M_E - 1., 9.,
    100., 0x1p53, 1e100, INFINITY
  };
  const int pown_de[32] = {
    -400, -324, -323, -321, -308, -200, -100, -50,
    -31, -10, -2, -1, 0, 1, 2, 10,
    31, 50, 100, 200, 300, 307, 308, 309,
    -320, -310, -15, -3, 3, 15, 250, 305
  };
  const double pow_dx[32] = {
    10., 10., 10., 10.,
    10., 10., 10., 10.,
    10., 0., 0., 1.,
    1., INFINITY, INFINITY, 2.,
    2., 2., 0.5, 0.5,
    3., 3., M_E, M_E,
    10., 10., 100., 0.01,
    DBL_MAX, DBL_MIN, 1.0001, 0.9999
  };
  const double pow_dy[32] = {
    321.5, 31.5, 31., 0.,
    -31., -31.5, -321., -321.5,
    -400.5, 3., 2., 0.,
    5., 2., -2., 10.,
    -10., 0.5, 10., -10.,
    4., -4., 10., -10.,
    100., -100., 50., 50.,
    0.5, 0.5, 1000., 1000.
  };
  const double trig_dsp[32] = {
    -0., 0., INFINITY, -INFINITY,
    NAN, -DBL_TRUE_MIN, DBL_TRUE_MIN, -1e-10,
    1e-10, -1e-5, 1e-5, -0.1,
    0.1, -0.5, 0.5, -1.,
    1., -M_PI_4, M_PI_4, -M_PI_2,
    M_PI_2, -M_PI, M_PI, -3. * M_PI_4,
    2. * M_PI, -10., 10., -100.,
    100., -1e5, 1e8, 1e9
  };
  const double atan_dv[32] = {
    -INFINITY, -1e100, -sqrt (3.), -1.,
    -1. / sqrt (3.), -1e-300, -0., 0.,
    1e-300, 1. / sqrt (3.), 1., sqrt (3.),
    1e100, INFINITY, NAN, 0.5,
    -0.5, -2., 2., -10.,
    10., -100., 100., -1e-10,
    1e-10, -0.25, 0.25, -0.75,
    0.75, -DBL_MAX, DBL_MAX, 3.
  };
  const double atan2_dy[32] = {
    1., 1., -1., -1.,
    0., -0., 0., -0.,
    1., -1., 1., -1.,
    INFINITY, -INFINITY, 1., -1.,
    NAN, 1., 0.5, -0.5,
    2., -2., INFINITY, -INFINITY,
    0., -0., DBL_MAX, -DBL_MAX,
    DBL_MIN, -DBL_MIN, NAN, 0.
  };
  const double atan2_dx[32] = {
    1., -1., 1., -1.,
    1., 1., -1., -1.,
    0., -0., INFINITY, -INFINITY,
    1., -1., NAN, NAN,
    1., 0., 2., 2.,
    0.5, 0.5, 0., -0.,
    INFINITY, -INFINITY, DBL_MAX, DBL_MAX,
    DBL_MIN, -DBL_MIN, NAN, -1.
  };
  const double arc_dv[32] = {
    -1.5, -1., -0.999999999999, -0.5,
    -1e-100, -0., 0., 1e-100,
    0.5, 0.999999999999, 1., 1.5,
    -INFINITY, INFINITY, NAN, 0.25,
    -0.25, -0.75, 0.75, -0.9,
    0.9, -0.99, 0.99, -0.1,
    0.1, -1e-10, 1e-10, -2.,
    2., -DBL_MAX, DBL_MAX, 0.6
  };
  const double hyp_dv[32] = {
    -INFINITY, -1024., -710., -709.,
    -40., -1., -0.5 * M_LN2, -1e-12,
    -0., 0., 1e-12, 0.5 * M_LN2,
    1., 40., 709., 710.,
    1024., INFINITY, NAN, -100.,
    -10., -5., -2., -0.1,
    -1e-6, 1e-6, 0.1, 2.,
    5., 10., 100., DBL_MAX
  };
  const double asinh_dv[32] = {
    -INFINITY, -DBL_MAX, -1e150, -100.,
    -10., -1., -0.5, -1e-8,
    -1e-100, -0., 0., 1e-100,
    1e-8, 0.5, 1., 10.,
    100., 1e150, DBL_MAX, INFINITY,
    NAN, -1e50, -1e10, -5.,
    -2., -0.1, -1e-15, 1e-15,
    0.1, 2., 5., 1e10
  };
  const double acosh_dv[32] = {
    -INFINITY, -1., -0., 0.,
    0.5, 0.999999, 1., 1.000001,
    1.001, 1.5, 2., 10.,
    100., 1e150, DBL_MAX, INFINITY,
    NAN, -DBL_MAX, -10., 0.9,
    1.00000001, 1.01, 1.1, 1.25,
    3., 5., 20., 50.,
    1000., 1e50, 1e100, 1e250
  };
  const double atanh_dv[32] = {
    -INFINITY, -2., -1.0001, -1.,
    -0.999999, -0.99, -0.5, -0.1,
    -1e-9, -1e-100, -0., 0.,
    1e-100, 1e-9, 0.1, 0.5,
    0.99, 0.999999, 1., 1.0001,
    2., INFINITY, NAN, -DBL_MAX,
    -10., -0.75, -0.25, -1e-4,
    1e-4, 0.25, 0.75, DBL_MAX
  };
  const double erf_dv[32] = {
    -INFINITY, -30., -10., -4.,
    -1.5, -1., -0.5, -1e-100,
    -0., 0., 1e-100, 0.5,
    1., 1.5, 4., 10.,
    30., INFINITY, NAN, -DBL_MAX,
    -6., -3., -2., -0.75,
    -0.25, -1e-5, 1e-5, 0.25,
    0.75, 2., 3., 6.
  };
  const float p[] = {
    4.f * FLT_EPSILON, 8.f * FLT_EPSILON, 16.f * FLT_EPSILON,
    32.f * FLT_EPSILON, 64.f * FLT_EPSILON
  };
  const float hypot_x[32] = {
    3.f, -3.f, 3.f, -3.f,
    5.f, 8.f, 0.f, -0.f,
    0.f, -5.f, FLT_MAX, FLT_MAX,
    FLT_MIN, FLT_TRUE_MIN, INFINITY, -INFINITY,
    INFINITY, NAN, 1.f, NAN,
    1e19f, -1e19f, 1e-19f, -1e-19f,
    1e25f, 1.f, 1e-25f, 1e-25f,
    -FLT_MAX, -FLT_MIN, -FLT_TRUE_MIN, 0.5f
  };
  const float hypot_y[32] = {
    4.f, 4.f, -4.f, -4.f,
    12.f, 15.f, 0.f, -0.f,
    -5.f, 0.f, FLT_MAX, 1.f,
    FLT_MIN, FLT_TRUE_MIN, 1.f, -2.f,
    NAN, -INFINITY, NAN, 1.f,
    1e19f, 1e19f, 1e-19f, -1e-19f,
    1.f, 1e25f, 1e-25f, -1e-25f,
    -FLT_MAX, -FLT_MIN, -FLT_TRUE_MIN, 1.2f
  };
  const float mod_x[32] = {
    87.f, 0.f, 2.f, 10.f,
    2.5f, 1.f, 0.5f, 100.f,
    1e5f, 1e-5f, FLT_MAX, FLT_MAX,
    NAN, FLT_TRUE_MIN, 7.f, 15.75f,
    0.1f, 3.14f, 123.456f, 1024.f,
    FLT_MIN, FLT_TRUE_MIN, 8e6f, 1e-10f,
    99.f, 42.f, 8.f, 16.f,
    33.3f, 0.001f, 500.f, 1.5f
  };
  const float mod_y[32] = {
    4.f, 3.f, 2.f, 3.f,
    1.5f, 1.f, 0.25f, 7.f,
    3.f, 1e-6f, FLT_MAX, 0.5f * FLT_MAX,
    1.f, FLT_MIN, 2.f, 4.5f,
    0.03f, 1.f, 10.f, 3.f,
    FLT_MIN, FLT_TRUE_MIN, 1.f, 1e-11f,
    10.f, 5.f, 8.f, 5.f,
    11.1f, 0.0003f, 13.f, 0.75f
  };
  const float frexp_v[32] = {
    0.f, -0.f, 0.5f, -0.5f,
    1.f, -1.f, 2.f, -2.f,
    2.5f, -2.5f, 2501.f, -2501.f,
    1e-16f, -1e-16f, FLT_MIN, -FLT_MIN,
    1e-40f, -1e-40f, FLT_TRUE_MIN, -FLT_TRUE_MIN,
    FLT_MAX, -FLT_MAX, INFINITY, -INFINITY,
    NAN, 4.f, -4.f, 0.25f,
    -0.25f, 1e20f, -1e20f, 1e-35f
  };
  const int exp2n_v[32] = {
    -160, -150, -149, -140, -127, -126, -125, -100,
    -53, -20, -10, -2, -1, 0, 1, 2,
    10, 20, 53, 100, 124, 125, 126, 127,
    128, 129, 160, -148, -135, -128, 130, 300
  };
  const float cbrt_v[32] = {
    -INFINITY, -FLT_MAX, -1000.f, -27.f,
    -8.f, -2.f, -1.f, -0.5f,
    -0.125f, -FLT_MIN, -1e-40f, -FLT_TRUE_MIN,
    -0.f, 0.f, FLT_TRUE_MIN, 1e-40f,
    FLT_MIN, 0.125f, 0.5f, 1.f,
    2.f, 8.f, 27.f, 1000.f,
    FLT_MAX, INFINITY, NAN, -64.f,
    64.f, -1e20f, 1e20f, 0.001f
  };
  const float exp2_v[32] = {
    -INFINITY, -160.f, -150.f, -149.f,
    -130.f, -126.f, -53.f, -0.5f,
    -0.f, 0.f, 0.5f, 53.f,
    127.f, 127.99999f, 128.f, INFINITY,
    NAN, -127.f, -125.f, -100.f,
    -10.f, -2.f, -1.f, -1e-7f,
    1e-7f, 1.f, 2.f, 10.f,
    50.f, 100.f, 126.f, 130.f
  };
  const float exp_v[32] = {
    -INFINITY, -110.f, -103.f, -88.f,
    -50.f, -20.f, -2.f, -1.f,
    -0.5f, -0.1f, -1e-4f, -1e-7f,
    -0.f, 0.f, 1e-7f, 1e-4f,
    0.1f, 0.5f, 1.f, 2.f,
    20.f, 50.f, 70.f, 85.f,
    87.f, 88.f, 88.7f, 89.f,
    100.f, INFINITY, NAN, -40.f
  };
  const float exp10_v[32] = {
    -INFINITY, -1.7014118e38f, -50.f, -45.f,
    -40.f, -38.f, -20.f, -10.f,
    -2.f, -1.f, -0.5f, -1e-7f,
    -0.f, 0.f, 1e-7f, 0.5f,
    1.f, 2.f, 5.f, 10.f,
    20.f, 30.f, 35.f, 37.f,
    38.f, 38.5f, 39.f, 40.f,
    50.f, INFINITY, NAN, -25.f
  };
  const float expm1_v[32] = {
    -INFINITY, -100.f, -50.f, -20.f,
    -2.f, -0.5f, -0.1f, -1e-3f,
    -1e-5f, -1e-7f, -1e-9f, -0.f,
    0.f, 1e-9f, 1e-7f, 1e-5f,
    1e-3f, 0.01f, 0.1f, 0.5f,
    1.f, 2.f, 20.f, 50.f,
    70.f, 85.f, 88.f, 88.7f,
    89.f, 100.f, INFINITY, NAN
  };
  const float log_v[32] = {
    -INFINITY, -1.f, -0.f, 0.f,
    FLT_TRUE_MIN, 1e-40f, FLT_MIN, 0.1f,
    1.f / M_Ef, 0.5f, 1.f, 2.f,
    M_Ef, 10.f, FLT_MAX, INFINITY,
    NAN, -FLT_MAX, -0.5f, 1e-35f,
    1e-20f, 1e-10f, 0.25f, 0.75f,
    0.99999994f, 1.0000001f, 4.f, 8.f,
    100.f, 1e10f, 1e20f, 1e35f
  };
  const float logp1_v[32] = {
    -INFINITY, -FLT_MAX, -2.f, -1.0000001f,
    -1.f, -0.99999994f, -0.9999f, -0.5f,
    -0.3f, -0.2928932f, -0.25f, -0.1f,
    -1e-6f, -FLT_MIN, -FLT_TRUE_MIN, -0.f,
    0.f, FLT_TRUE_MIN, FLT_MIN, 1e-10f,
    1e-6f, 0.1f, 0.25f, 0.41421356f,
    0.42f, 1.f, M_Ef - 1.f, 9.f,
    100.f, 0x1p24f, 1e20f, INFINITY
  };
  const int pown_e[32] = {
    -51, -50, -45, -40, -38, -35, -31, -20,
    -10, -5, -2, -1, 0, 1, 2, 5,
    10, 20, 31, 35, 37, 38, 39, 40,
    -44, -39, -15, -3, 3, 15, 25, 36
  };
  const float pow_x[32] = {
    10.f, 10.f, 10.f, 10.f,
    10.f, 10.f, 10.f, 10.f,
    10.f, 0.f, 0.f, 1.f,
    1.f, INFINITY, INFINITY, 2.f,
    2.f, 2.f, 0.5f, 0.5f,
    3.f, 3.f, M_Ef, M_Ef,
    10.f, 10.f, 100.f, 0.01f,
    FLT_MAX, FLT_MIN, 1.0001f, 0.9999f
  };
  const float pow_y[32] = {
    40.5f, 31.5f, 31.f, 0.f,
    -31.f, -31.5f, -40.f, -40.5f,
    -50.f, 3.f, 2.f, 0.f,
    5.f, 2.f, -2.f, 10.f,
    -10.f, 0.5f, 10.f, -10.f,
    4.f, -4.f, 10.f, -10.f,
    20.f, -20.f, 10.f, 10.f,
    0.5f, 0.5f, 100.f, 100.f
  };
  const float trig_sp[32] = {
    -0.f, 0.f, INFINITY, -INFINITY,
    NAN, -FLT_TRUE_MIN, FLT_TRUE_MIN, -1e-6f,
    1e-6f, -1e-4f, 1e-4f, -0.1f,
    0.1f, -0.5f, 0.5f, -1.f,
    1.f, -M_PI_4f, M_PI_4f, -M_PI_2f,
    M_PI_2f, -M_PIf, M_PIf, -3.f * M_PI_4f,
    2.f * M_PIf, -10.f, 10.f, -100.f,
    100.f, -1e4f, 1e5f, 6.5e6f
  };
  const float atan_v[32] = {
    -INFINITY, -1e20f, -sqrtf (3.f), -1.f,
    -1.f / sqrtf (3.f), -1e-40f, -0.f, 0.f,
    1e-40f, 1.f / sqrtf (3.f), 1.f, sqrtf (3.f),
    1e20f, INFINITY, NAN, 0.5f,
    -0.5f, -2.f, 2.f, -10.f,
    10.f, -100.f, 100.f, -1e-6f,
    1e-6f, -0.25f, 0.25f, -0.75f,
    0.75f, -FLT_MAX, FLT_MAX, 3.f
  };
  const float atan2_y[32] = {
    1.f, 1.f, -1.f, -1.f,
    0.f, -0.f, 0.f, -0.f,
    1.f, -1.f, 1.f, -1.f,
    INFINITY, -INFINITY, 1.f, -1.f,
    NAN, 1.f, 0.5f, -0.5f,
    2.f, -2.f, INFINITY, -INFINITY,
    0.f, -0.f, FLT_MAX, -FLT_MAX,
    FLT_MIN, -FLT_MIN, NAN, 0.f
  };
  const float atan2_x[32] = {
    1.f, -1.f, 1.f, -1.f,
    1.f, 1.f, -1.f, -1.f,
    0.f, -0.f, INFINITY, -INFINITY,
    1.f, -1.f, NAN, NAN,
    1.f, 0.f, 2.f, 2.f,
    0.5f, 0.5f, 0.f, -0.f,
    INFINITY, -INFINITY, FLT_MAX, FLT_MAX,
    FLT_MIN, -FLT_MIN, NAN, -1.f
  };
  const float arc_v[32] = {
    -1.5f, -1.f, -0.9999f, -0.5f,
    -1e-20f, -0.f, 0.f, 1e-20f,
    0.5f, 0.9999f, 1.f, 1.5f,
    -INFINITY, INFINITY, NAN, 0.25f,
    -0.25f, -0.75f, 0.75f, -0.9f,
    0.9f, -0.99f, 0.99f, -0.1f,
    0.1f, -1e-6f, 1e-6f, -2.f,
    2.f, -FLT_MAX, FLT_MAX, 0.6f
  };
  const float hyp_v[32] = {
    -INFINITY, -128.f, -89.f, -88.f,
    -20.f, -1.f, -0.5f * M_LN2f, -1e-6f,
    -0.f, 0.f, 1e-6f, 0.5f * M_LN2f,
    1.f, 20.f, 88.f, 89.f,
    128.f, INFINITY, NAN, -50.f,
    -10.f, -5.f, -2.f, -0.1f,
    -1e-4f, 1e-4f, 0.1f, 2.f,
    5.f, 10.f, 50.f, FLT_MAX
  };
  const float asinh_v[32] = {
    -INFINITY, -FLT_MAX, -1e20f, -100.f,
    -10.f, -1.f, -0.5f, -1e-5f,
    -1e-20f, -0.f, 0.f, 1e-20f,
    1e-5f, 0.5f, 1.f, 10.f,
    100.f, 1e20f, FLT_MAX, INFINITY,
    NAN, -1e10f, -1e5f, -5.f,
    -2.f, -0.1f, -1e-8f, 1e-8f,
    0.1f, 2.f, 5.f, 1e5f
  };
  const float acosh_v[32] = {
    -INFINITY, -1.f, -0.f, 0.f,
    0.5f, 0.9999f, 1.f, 1.00001f,
    1.001f, 1.5f, 2.f, 10.f,
    100.f, 1e20f, FLT_MAX, INFINITY,
    NAN, -FLT_MAX, -10.f, 0.9f,
    1.0001f, 1.01f, 1.1f, 1.25f,
    3.f, 5.f, 20.f, 50.f,
    1000.f, 1e10f, 1e15f, 1e30f
  };
  const float atanh_v[32] = {
    -INFINITY, -2.f, -1.0001f, -1.f,
    -0.9999f, -0.99f, -0.5f, -0.1f,
    -1e-6f, -1e-20f, -0.f, 0.f,
    1e-20f, 1e-6f, 0.1f, 0.5f,
    0.99f, 0.9999f, 1.f, 1.0001f,
    2.f, INFINITY, NAN, -FLT_MAX,
    -10.f, -0.75f, -0.25f, -1e-3f,
    1e-3f, 0.25f, 0.75f, FLT_MAX
  };
  const float erf_v[32] = {
    -INFINITY, -20.f, -10.f, -4.f,
    -1.5f, -1.f, -0.5f, -1e-20f,
    -0.f, 0.f, 1e-20f, 0.5f,
    1.f, 1.5f, 4.f, 10.f,
    20.f, INFINITY, NAN, -FLT_MAX,
    -6.f, -3.f, -2.f, -0.75f,
    -0.25f, -1e-4f, 1e-4f, 0.25f,
    0.75f, 2.f, 3.f, 6.f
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
  size_t vlmax32, vlmax64;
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

  // checks

  printf ("checking float functions\n");
  n = test_uni_f32 (jbm_f32_abs, fabsf, -FLT_MAX, FLT_MAX);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check abs: OK(%u)\n", n);
  n = test_uni_f32 (jbm_f32_cbrt, cbrtf, -FLT_MAX, FLT_MAX);
  if (n == MAX_ITERATIONS)
    return 1;
  n = test_uni_f32 (jbm_f32_cbrt, cbrtf, -1.f, 1.f);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check cbrt: OK(%u)\n", n);
  n = test_f32_log (jbm_f32_exp2, exp2f);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check exp2: OK(%u)\n", n);
  n = test_f32_log (jbm_f32_exp, expf);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check exp: OK(%u)\n", n);
  n = test_f32_log (jbm_f32_exp10, exp10f);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check exp10: OK(%u)\n", n);
  n = test_f32_log (jbm_f32_expm1, expm1f);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check expm1: OK(%u)\n", n);
  n = test_logn_f32 (jbm_f32_log2, log2f, 1.f);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check log2: OK(%u)\n", n);
  n = test_logn_f32 (jbm_f32_log, logf, 1.f);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check log: OK(%u)\n", n);
  n = test_logn_f32 (jbm_f32_log10, log10f, 1.f);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check log10: OK(%u)\n", n);
  n = test_uni_f32 (jbm_f32_sin, sinf, -2.f * M_PIf, 2.f * M_PIf);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check sin: OK(%u)\n", n);
  n = test_uni_f32 (jbm_f32_cos, cosf, -2.f * M_PIf, 2.f * M_PIf);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check cos: OK(%u)\n", n);
  n = test_uni_f32 (jbm_f32_tan, tanf, -2.f * M_PIf, 2.f * M_PIf);
  if (n == MAX_ITERATIONS)
    printf ("check tan: No\n");
  n = test_f32_log (jbm_f32_atan, atanf);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check atan: OK(%u)\n", n);
  n = test_uni_f32 (jbm_f32_asin, asinf, -1.f, 1.f);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check asin: OK(%u)\n", n);
  n = test_uni_f32 (jbm_f32_acos, acosf, -1.f, 1.f);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check acos: OK(%u)\n", n);
  n = test_f32_log (jbm_f32_sinh, sinhf);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check sinh: OK(%u)\n", n);
  n = test_f32_log (jbm_f32_cosh, coshf);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check cosh: OK(%u)\n", n);
  n = test_f32_log (jbm_f32_tanh, tanhf);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check tanh: OK(%u)\n", n);
  n = test_uni_f32 (jbm_f32_erf, erff, -FLT_MAX_EXP, FLT_MAX_EXP);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check erf: OK(%u)\n", n);
  n = test_uni_f32 (jbm_f32_erfc, erfcf, -FLT_MAX_EXP, FLT_MAX_EXP);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check erfc: OK(%u)\n", n);

  printf ("checking double functions\n");
  n = test_uni_f64 (jbm_f64_abs, fabs, -0.5f * DBL_MAX, 0.5f * DBL_MAX);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check abs: OK(%u)\n", n);
  n = test_uni_f64 (jbm_f64_cbrt, cbrt, -0.5f * DBL_MAX, 0.5f * DBL_MAX);
  if (n == MAX_ITERATIONS)
    return 1;
  n = test_uni_f64 (jbm_f64_cbrt, cbrt, -1., 1.);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check cbrt: OK(%u)\n", n);
  n = test_f64_log (jbm_f64_exp2, exp2);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check exp2: OK(%u)\n", n);
  n = test_f64_log (jbm_f64_exp, exp);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check exp: OK(%u)\n", n);
  n = test_f64_log (jbm_f64_exp10, exp10);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check exp10: OK(%u)\n", n);
  n = test_f64_log (jbm_f64_expm1, expm1);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check expm1: OK(%u)\n", n);
  n = test_logn_f64 (jbm_f64_log2, log2, 1.);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check log2: OK(%u)\n", n);
  n = test_logn_f64 (jbm_f64_log, log, 1.);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check log: OK(%u)\n", n);
  n = test_logn_f64 (jbm_f64_log10, log10, 1.);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check log10: OK(%u)\n", n);
  n = test_uni_f64 (jbm_f64_sin, sin, -2. * M_PI, 2. * M_PI);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check sin: OK(%u)\n", n);
  n = test_uni_f64 (jbm_f64_cos, cos, -2. * M_PI, 2. * M_PI);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check cos: OK(%u)\n", n);
  n = test_uni_f64 (jbm_f64_tan, tan, -2. * M_PI, 2. * M_PI);
  if (n == MAX_ITERATIONS)
    printf ("check tan: No\n");
  n = test_f64_log (jbm_f64_atan, atan);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check atan: OK(%u)\n", n);
  n = test_uni_f64 (jbm_f64_asin, asin, -1., 1.);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check asin: OK(%u)\n", n);
  n = test_uni_f64 (jbm_f64_acos, acos, -1., 1.);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check acos: OK(%u)\n", n);
  n = test_f64_log (jbm_f64_sinh, sinh);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check sinh: OK(%u)\n", n);
  n = test_f64_log (jbm_f64_cosh, cosh);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check cosh: OK(%u)\n", n);
  n = test_f64_log (jbm_f64_tanh, tanh);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check tanh: OK(%u)\n", n);
  n = test_uni_f64 (jbm_f64_erf, erf, -DBL_MAX_EXP, DBL_MAX_EXP);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check erf: OK(%u)\n", n);
  n = test_uni_f64 (jbm_f64_erfc, erfc, -DBL_MAX_EXP, DBL_MAX_EXP);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check erfc: OK(%u)\n", n);

#ifdef JBM_VECTORIZED

#ifdef __riscv_vector
  printf ("check RISCV vector functions\n");
  vlmax32 = __riscv_vsetvlmax_e32m1 ();
  vlmax64 = __riscv_vsetvlmax_e64m1 ();
  printf ("maximum 32 bits vector size=%lu\n", vlmax32);
  printf ("maximum 64 bits vector size=%lu\n", vlmax64);
#elifdef __ARM_FEATURE_SVE2
  printf ("check ARM SVE2 vector functions\n");
  vlmax32 = svcntw ();
  vlmax64 = svcntd ();
  printf ("maximum 32 bits vector size=%lu\n", (unsigned long) vlmax32);
  printf ("maximum 64 bits vector size=%lu\n", (unsigned long) vlmax64);
#endif

#ifdef __SSE4_2__
  printf ("checking __m128 functions\n");
#elifdef __riscv_vector
  if (vlmax32 < 4)
    goto no_length;
  printf ("checking vfloat32m1_t functions (128 bits)\n");
#elifdef __ARM_FEATURE_SVE2
  printf ("checking svfloat32_t functions (128 bits)\n");
#elifdef __ARM_NEON
  printf ("checking float32x4_t functions\n");
#endif

  n = test_uni_4xf32 (jbm_4xf32_abs, fabsf, -FLT_MAX, FLT_MAX);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check abs: OK(%u)\n", n);
  n = test_uni_4xf32 (jbm_4xf32_cbrt, cbrtf, -FLT_MAX, FLT_MAX);
  if (n == MAX_ITERATIONS)
    return 1;
  n = test_uni_4xf32 (jbm_4xf32_cbrt, cbrtf, -1.f, 1.f);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check cbrt: OK(%u)\n", n);
  n = test_4xf32_log (jbm_4xf32_exp2, exp2f);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check exp2: OK(%u)\n", n);
  n = test_4xf32_log (jbm_4xf32_exp, expf);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check exp: OK(%u)\n", n);
  n = test_4xf32_log (jbm_4xf32_exp10, exp10f);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check exp10: OK(%u)\n", n);
  n = test_4xf32_log (jbm_4xf32_expm1, expm1f);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check expm1: OK(%u)\n", n);
  n = test_logn_4xf32 (jbm_4xf32_log2, log2f, 1.f);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check log2: OK(%u)\n", n);
  n = test_logn_4xf32 (jbm_4xf32_log, logf, 1.f);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check log: OK(%u)\n", n);
  n = test_logn_4xf32 (jbm_4xf32_log10, log10f, 1.f);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check log10: OK(%u)\n", n);
  n = test_uni_4xf32 (jbm_4xf32_sin, sinf, -2.f * M_PIf, 2.f * M_PIf);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check sin: OK(%u)\n", n);
  n = test_uni_4xf32 (jbm_4xf32_cos, cosf, -2.f * M_PIf, 2.f * M_PIf);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check cos: OK(%u)\n", n);
  n = test_uni_4xf32 (jbm_4xf32_tan, tanf, -2.f * M_PIf, 2.f * M_PIf);
  if (n == MAX_ITERATIONS)
    printf ("check tan: No\n");
  n = test_4xf32_log (jbm_4xf32_atan, atanf);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check atan: OK(%u)\n", n);
  n = test_uni_4xf32 (jbm_4xf32_asin, asinf, -1.f, 1.f);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check asin: OK(%u)\n", n);
  n = test_uni_4xf32 (jbm_4xf32_acos, acosf, -1.f, 1.f);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check acos: OK(%u)\n", n);
  n = test_4xf32_log (jbm_4xf32_sinh, sinhf);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check sinh: OK(%u)\n", n);
  n = test_4xf32_log (jbm_4xf32_cosh, coshf);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check cosh: OK(%u)\n", n);
  n = test_4xf32_log (jbm_4xf32_tanh, tanhf);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check tanh: OK(%u)\n", n);
  n = test_uni_4xf32 (jbm_4xf32_erf, erff, -FLT_MAX_EXP, FLT_MAX_EXP);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check erf: OK(%u)\n", n);
  n = test_uni_4xf32 (jbm_4xf32_erfc, erfcf, -FLT_MAX_EXP, FLT_MAX_EXP);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check erfc: OK(%u)\n", n);

#ifdef __SSE4_2__
  printf ("checking __m128d functions\n");
#elifdef __riscv_vector
  if (vlmax64 < 2)
    goto no_length;
  printf ("checking vfloat64m1_t functions (128 bits)\n");
#elifdef __ARM_SVE2
  printf ("checking svfloat64_t functions (128 bits)\n");
#elifdef __ARM_NEON
  printf ("checking float64x2_t functions\n");
#endif

  n = test_uni_2xf64 (jbm_2xf64_abs, fabs, -0.5f * DBL_MAX, 0.5f * DBL_MAX);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check abs: OK(%u)\n", n);
  n = test_uni_2xf64 (jbm_2xf64_cbrt, cbrt, -0.5f * DBL_MAX, 0.5f * DBL_MAX);
  if (n == MAX_ITERATIONS)
    return 1;
  n = test_uni_2xf64 (jbm_2xf64_cbrt, cbrt, -1., 1.);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check cbrt: OK(%u)\n", n);
  n = test_2xf64_log (jbm_2xf64_exp2, exp2);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check exp2: OK(%u)\n", n);
  n = test_2xf64_log (jbm_2xf64_exp, exp);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check exp: OK(%u)\n", n);
  n = test_2xf64_log (jbm_2xf64_exp10, exp10);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check exp10: OK(%u)\n", n);
  n = test_2xf64_log (jbm_2xf64_expm1, expm1);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check expm1: OK(%u)\n", n);
  n = test_logn_2xf64 (jbm_2xf64_log2, log2, 1.);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check log2: OK(%u)\n", n);
  n = test_logn_2xf64 (jbm_2xf64_log, log, 1.);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check log: OK(%u)\n", n);
  n = test_logn_2xf64 (jbm_2xf64_log10, log10, 1.);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check log10: OK(%u)\n", n);
  n = test_uni_2xf64 (jbm_2xf64_sin, sin, -2. * M_PI, 2. * M_PI);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check sin: OK(%u)\n", n);
  n = test_uni_2xf64 (jbm_2xf64_cos, cos, -2. * M_PI, 2. * M_PI);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check cos: OK(%u)\n", n);
  n = test_uni_2xf64 (jbm_2xf64_tan, tan, -2. * M_PI, 2. * M_PI);
  if (n == MAX_ITERATIONS)
    printf ("check tan: No\n");
  n = test_2xf64_log (jbm_2xf64_atan, atan);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check atan: OK(%u)\n", n);
  n = test_uni_2xf64 (jbm_2xf64_asin, asin, -1., 1.);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check asin: OK(%u)\n", n);
  n = test_uni_2xf64 (jbm_2xf64_acos, acos, -1., 1.);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check acos: OK(%u)\n", n);
  n = test_2xf64_log (jbm_2xf64_sinh, sinh);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check sinh: OK(%u)\n", n);
  n = test_2xf64_log (jbm_2xf64_cosh, cosh);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check cosh: OK(%u)\n", n);
  n = test_2xf64_log (jbm_2xf64_tanh, tanh);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check tanh: OK(%u)\n", n);
  n = test_uni_2xf64 (jbm_2xf64_erf, erf, -DBL_MAX_EXP, DBL_MAX_EXP);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check erf: OK(%u)\n", n);
  n = test_uni_2xf64 (jbm_2xf64_erfc, erfc, -DBL_MAX_EXP, DBL_MAX_EXP);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check erfc: OK(%u)\n", n);

#endif

#if defined (__AVX2__) || defined (__riscv_vector) \
  || defined (__ARM_FEATURE_SVE2)

#ifdef __AVX2__
  printf ("checking __m256 functions\n");
#elifdef __riscv_vector
  if (vlmax32 < 8)
    goto no_length;
  printf ("checking vfloat32m1_t functions (256 bits)\n");
#elifdef __ARM_FEATURE_SVE2
  if (vlmax32 < 8)
    goto no_length;
  printf ("checking svfloat32_t functions (256 bits)\n");
#endif

  n = test_uni_8xf32 (jbm_8xf32_abs, fabsf, -FLT_MAX, FLT_MAX);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check abs: OK(%u)\n", n);
  n = test_uni_8xf32 (jbm_8xf32_cbrt, cbrtf, -FLT_MAX, FLT_MAX);
  if (n == MAX_ITERATIONS)
    return 1;
  n = test_uni_8xf32 (jbm_8xf32_cbrt, cbrtf, -1.f, 1.f);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check cbrt: OK(%u)\n", n);
  n = test_8xf32_log (jbm_8xf32_exp2, exp2f);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check exp2: OK(%u)\n", n);
  n = test_8xf32_log (jbm_8xf32_exp, expf);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check exp: OK(%u)\n", n);
  n = test_8xf32_log (jbm_8xf32_exp10, exp10f);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check exp10: OK(%u)\n", n);
  n = test_8xf32_log (jbm_8xf32_expm1, expm1f);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check expm1: OK(%u)\n", n);
  n = test_logn_8xf32 (jbm_8xf32_log2, log2f, 1.f);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check log2: OK(%u)\n", n);
  n = test_logn_8xf32 (jbm_8xf32_log, logf, 1.f);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check log: OK(%u)\n", n);
  n = test_logn_8xf32 (jbm_8xf32_log10, log10f, 1.f);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check log10: OK(%u)\n", n);
  n = test_uni_8xf32 (jbm_8xf32_sin, sinf, -2.f * M_PIf, 2.f * M_PIf);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check sin: OK(%u)\n", n);
  n = test_uni_8xf32 (jbm_8xf32_cos, cosf, -2.f * M_PIf, 2.f * M_PIf);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check cos: OK(%u)\n", n);
  n = test_uni_8xf32 (jbm_8xf32_tan, tanf, -2.f * M_PIf, 2.f * M_PIf);
  if (n == MAX_ITERATIONS)
    printf ("check tan: No\n");
  n = test_8xf32_log (jbm_8xf32_atan, atanf);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check atan: OK(%u)\n", n);
  n = test_uni_8xf32 (jbm_8xf32_asin, asinf, -1.f, 1.f);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check asin: OK(%u)\n", n);
  n = test_uni_8xf32 (jbm_8xf32_acos, acosf, -1.f, 1.f);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check acos: OK(%u)\n", n);
  n = test_8xf32_log (jbm_8xf32_sinh, sinhf);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check sinh: OK(%u)\n", n);
  n = test_8xf32_log (jbm_8xf32_cosh, coshf);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check cosh: OK(%u)\n", n);
  n = test_8xf32_log (jbm_8xf32_tanh, tanhf);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check tanh: OK(%u)\n", n);
  n = test_uni_8xf32 (jbm_8xf32_erf, erff, -FLT_MAX_EXP, FLT_MAX_EXP);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check erf: OK(%u)\n", n);
  n = test_uni_8xf32 (jbm_8xf32_erfc, erfcf, -FLT_MAX_EXP, FLT_MAX_EXP);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check erfc: OK(%u)\n", n);

#ifdef __AVX2__
  printf ("checking __m256d functions\n");
#elifdef __riscv_vector
  if (vlmax64 < 4)
    goto no_length;
  printf ("checking vfloat64m1_t functions (256 bits)\n");
#elifdef __ARM_FEATURE_SVE2
  if (vlmax64 < 4)
    goto no_length;
  printf ("checking svfloat64_t functions (256 bits)\n");
#endif

  n = test_uni_4xf64 (jbm_4xf64_abs, fabs, -0.5f * DBL_MAX, 0.5f * DBL_MAX);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check abs: OK(%u)\n", n);
  n = test_uni_4xf64 (jbm_4xf64_cbrt, cbrt, -0.5f * DBL_MAX, 0.5f * DBL_MAX);
  if (n == MAX_ITERATIONS)
    return 1;
  n = test_uni_4xf64 (jbm_4xf64_cbrt, cbrt, -1., 1.);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check cbrt: OK(%u)\n", n);
  n = test_4xf64_log (jbm_4xf64_exp2, exp2);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check exp2: OK(%u)\n", n);
  n = test_4xf64_log (jbm_4xf64_exp, exp);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check exp: OK(%u)\n", n);
  n = test_4xf64_log (jbm_4xf64_exp10, exp10);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check exp10: OK(%u)\n", n);
  n = test_4xf64_log (jbm_4xf64_expm1, expm1);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check expm1: OK(%u)\n", n);
  n = test_logn_4xf64 (jbm_4xf64_log2, log2, 1.);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check log2: OK(%u)\n", n);
  n = test_logn_4xf64 (jbm_4xf64_log, log, 1.);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check log: OK(%u)\n", n);
  n = test_logn_4xf64 (jbm_4xf64_log10, log10, 1.);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check log10: OK(%u)\n", n);
  n = test_uni_4xf64 (jbm_4xf64_sin, sin, -2. * M_PI, 2. * M_PI);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check sin: OK(%u)\n", n);
  n = test_uni_4xf64 (jbm_4xf64_cos, cos, -2. * M_PI, 2. * M_PI);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check cos: OK(%u)\n", n);
  n = test_uni_4xf64 (jbm_4xf64_tan, tan, -2. * M_PI, 2. * M_PI);
  if (n == MAX_ITERATIONS)
    printf ("check tan: No\n");
  n = test_4xf64_log (jbm_4xf64_atan, atan);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check atan: OK(%u)\n", n);
  n = test_uni_4xf64 (jbm_4xf64_asin, asin, -1., 1.);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check asin: OK(%u)\n", n);
  n = test_uni_4xf64 (jbm_4xf64_acos, acos, -1., 1.);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check acos: OK(%u)\n", n);
  n = test_4xf64_log (jbm_4xf64_sinh, sinh);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check sinh: OK(%u)\n", n);
  n = test_4xf64_log (jbm_4xf64_cosh, cosh);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check cosh: OK(%u)\n", n);
  n = test_4xf64_log (jbm_4xf64_tanh, tanh);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check tanh: OK(%u)\n", n);
  n = test_uni_4xf64 (jbm_4xf64_erf, erf, -DBL_MAX_EXP, DBL_MAX_EXP);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check erf: OK(%u)\n", n);
  n = test_uni_4xf64 (jbm_4xf64_erfc, erfc, -DBL_MAX_EXP, DBL_MAX_EXP);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check erfc: OK(%u)\n", n);

#endif

#if defined (JBM_AVX512) || defined (__riscv_vector) \
  || defined (__ARM_FEATURE_SVE2)

#ifdef JBM_AVX512
  printf ("checking __m512 functions\n");
#elifdef __riscv_vector
  if (vlmax32 < 16)
    goto no_length;
  printf ("checking vfloat32m1_t functions (512 bits)\n");
#elifdef __ARM_FEATURE_SVE2
  if (vlmax32 < 16)
    goto no_length;
  printf ("checking svfloat32_t functions (512 bits)\n");
#endif

  n = test_uni_16xf32 (jbm_16xf32_abs, fabsf, -FLT_MAX, FLT_MAX);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check abs: OK(%u)\n", n);
  n = test_uni_16xf32 (jbm_16xf32_cbrt, cbrtf, -FLT_MAX, FLT_MAX);
  if (n == MAX_ITERATIONS)
    return 1;
  n = test_uni_16xf32 (jbm_16xf32_cbrt, cbrtf, -1.f, 1.f);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check cbrt: OK(%u)\n", n);
  n = test_16xf32_log (jbm_16xf32_exp2, exp2f);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check exp2: OK(%u)\n", n);
  n = test_16xf32_log (jbm_16xf32_exp, expf);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check exp: OK(%u)\n", n);
  n = test_16xf32_log (jbm_16xf32_exp10, exp10f);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check exp10: OK(%u)\n", n);
  n = test_16xf32_log (jbm_16xf32_expm1, expm1f);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check expm1: OK(%u)\n", n);
  n = test_logn_16xf32 (jbm_16xf32_log2, log2f, 1.f);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check log2: OK(%u)\n", n);
  n = test_logn_16xf32 (jbm_16xf32_log, logf, 1.f);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check log: OK(%u)\n", n);
  n = test_logn_16xf32 (jbm_16xf32_log10, log10f, 1.f);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check log10: OK(%u)\n", n);
  n = test_uni_16xf32 (jbm_16xf32_sin, sinf, -2.f * M_PIf, 2.f * M_PIf);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check sin: OK(%u)\n", n);
  n = test_uni_16xf32 (jbm_16xf32_cos, cosf, -2.f * M_PIf, 2.f * M_PIf);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check cos: OK(%u)\n", n);
  n = test_uni_16xf32 (jbm_16xf32_tan, tanf, -2.f * M_PIf, 2.f * M_PIf);
  if (n == MAX_ITERATIONS)
    printf ("check tan: No\n");
  n = test_16xf32_log (jbm_16xf32_atan, atanf);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check atan: OK(%u)\n", n);
  n = test_uni_16xf32 (jbm_16xf32_asin, asinf, -1.f, 1.f);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check asin: OK(%u)\n", n);
  n = test_uni_16xf32 (jbm_16xf32_acos, acosf, -1.f, 1.f);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check acos: OK(%u)\n", n);
  n = test_16xf32_log (jbm_16xf32_sinh, sinhf);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check sinh: OK(%u)\n", n);
  n = test_16xf32_log (jbm_16xf32_cosh, coshf);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check cosh: OK(%u)\n", n);
  n = test_16xf32_log (jbm_16xf32_tanh, tanhf);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check tanh: OK(%u)\n", n);
  n = test_uni_16xf32 (jbm_16xf32_erf, erff, -FLT_MAX_EXP, FLT_MAX_EXP);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check erf: OK(%u)\n", n);
  n = test_uni_16xf32 (jbm_16xf32_erfc, erfcf, -FLT_MAX_EXP, FLT_MAX_EXP);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check erfc: OK(%u)\n", n);

#ifdef JBM_AVX512
  printf ("checking __m512d functions\n");
#elifdef __riscv_vector
  if (vlmax64 < 8)
    goto no_length;
  printf ("checking vfloat64m1_t functions (512 bits)\n");
#elifdef __ARM_FEATURE_SVE2
  if (vlmax64 < 8)
    goto no_length;
  printf ("checking svfloat64_t functions (512 bits)\n");
#endif

  n = test_uni_8xf64 (jbm_8xf64_abs, fabs, -0.5f * DBL_MAX, 0.5f * DBL_MAX);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check abs: OK(%u)\n", n);
  n = test_uni_8xf64 (jbm_8xf64_cbrt, cbrt, -0.5f * DBL_MAX, 0.5f * DBL_MAX);
  if (n == MAX_ITERATIONS)
    return 1;
  n = test_uni_8xf64 (jbm_8xf64_cbrt, cbrt, -1., 1.);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check cbrt: OK(%u)\n", n);
  n = test_8xf64_log (jbm_8xf64_exp2, exp2);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check exp2: OK(%u)\n", n);
  n = test_8xf64_log (jbm_8xf64_exp, exp);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check exp: OK(%u)\n", n);
  n = test_8xf64_log (jbm_8xf64_exp10, exp10);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check exp10: OK(%u)\n", n);
  n = test_8xf64_log (jbm_8xf64_expm1, expm1);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check expm1: OK(%u)\n", n);
  n = test_logn_8xf64 (jbm_8xf64_log2, log2, 1.);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check log2: OK(%u)\n", n);
  n = test_logn_8xf64 (jbm_8xf64_log, log, 1.);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check log: OK(%u)\n", n);
  n = test_logn_8xf64 (jbm_8xf64_log10, log10, 1.);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check log10: OK(%u)\n", n);
  n = test_uni_8xf64 (jbm_8xf64_sin, sin, -2. * M_PI, 2. * M_PI);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check sin: OK(%u)\n", n);
  n = test_uni_8xf64 (jbm_8xf64_cos, cos, -2. * M_PI, 2. * M_PI);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check cos: OK(%u)\n", n);
  n = test_uni_8xf64 (jbm_8xf64_tan, tan, -2. * M_PI, 2. * M_PI);
  if (n == MAX_ITERATIONS)
    printf ("check tan: No\n");
  n = test_8xf64_log (jbm_8xf64_atan, atan);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check atan: OK(%u)\n", n);
  n = test_uni_8xf64 (jbm_8xf64_asin, asin, -1., 1.);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check asin: OK(%u)\n", n);
  n = test_uni_8xf64 (jbm_8xf64_acos, acos, -1., 1.);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check acos: OK(%u)\n", n);
  n = test_8xf64_log (jbm_8xf64_sinh, sinh);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check sinh: OK(%u)\n", n);
  n = test_8xf64_log (jbm_8xf64_cosh, cosh);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check cosh: OK(%u)\n", n);
  n = test_8xf64_log (jbm_8xf64_tanh, tanh);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check tanh: OK(%u)\n", n);
  n = test_uni_8xf64 (jbm_8xf64_erf, erf, -DBL_MAX_EXP, DBL_MAX_EXP);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check erf: OK(%u)\n", n);
  n = test_uni_8xf64 (jbm_8xf64_erfc, erfc, -DBL_MAX_EXP, DBL_MAX_EXP);
  if (n == MAX_ITERATIONS)
    return 1;
  printf ("check erfc: OK(%u)\n", n);

#if defined (__riscv_vector) || defined (__ARM_FEATURE_SVE2)
no_length:
#endif

#endif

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

  // tests
  printf ("Checking 32 bits functions\n");

  // hypot
  for (i = 0; i < (int) (sizeof (hypot_x) / sizeof (float)); ++i)
    {
      xf = hypot_x[i];
      yf = hypot_y[i];
      CHECK_1 (f32, "hypot", xf, jbm_f32_hypot (xf, yf), hypotf (xf, yf), p[0],
               "%.8g");
    }

  // mod
  for (i = 0; i < (int) (sizeof (mod_x) / sizeof (float)); ++i)
    {
      xf = mod_x[i];
      yf = mod_y[i];
      CHECK_1 (f32, "mod", xf, jbm_f32_mod (xf, yf), fmodf (xf, yf), p[0],
               "%.8g");
    }

  // frexp & ldexp
  for (i = 0; i < (int) (sizeof (frexp_v) / sizeof (float)); ++i)
    if (!check_frexp_ldexp_f32 (frexp_v[i], p[0]))
      return 1;

  // exp2n
  for (i = 0; i < (int) (sizeof (exp2n_v) / sizeof (int)); ++i)
    {
      is = exp2n_v[i];
      CHECK_1 (f32, "exp2n", (float) is, jbm_f32_exp2n (is),
               exp2f ((float) is), p[0], "%.8g");
    }

  // cbrt
  for (i = 0; i < (int) (sizeof (cbrt_v) / sizeof (float)); ++i)
    {
      xf = cbrt_v[i];
      CHECK_1 (f32, "cbrt", xf, jbm_f32_cbrt (xf), cbrtf (xf), p[0], "%.8g");
    }

  // exp2
  for (i = 0; i < (int) (sizeof (exp2_v) / sizeof (float)); ++i)
    {
      xf = exp2_v[i];
      CHECK_1 (f32, "exp2", xf, jbm_f32_exp2 (xf), exp2f (xf), p[0], "%.8g");
    }

  // exp
  for (i = 0; i < (int) (sizeof (exp_v) / sizeof (float)); ++i)
    {
      xf = exp_v[i];
      CHECK_1 (f32, "exp", xf, jbm_f32_exp (xf), expf (xf), p[3], "%.8g");
    }

  // exp10
  for (i = 0; i < (int) (sizeof (exp10_v) / sizeof (float)); ++i)
    {
      xf = exp10_v[i];
      CHECK_1 (f32, "exp10", xf, jbm_f32_exp10 (xf), exp10f (xf), p[4], "%.8g");
    }

  // expm1
  for (i = 0; i < (int) (sizeof (expm1_v) / sizeof (float)); ++i)
    {
      xf = expm1_v[i];
      CHECK_1 (f32, "expm1", xf, jbm_f32_expm1 (xf), expm1f (xf), p[3], "%.8g");
    }

  // log2, log, log10
  for (i = 0; i < (int) (sizeof (log_v) / sizeof (float)); ++i)
    {
      xf = log_v[i];
      CHECK_1 (f32, "log2", xf, jbm_f32_log2 (xf), log2f (xf), p[0], "%.8g");
      CHECK_1 (f32, "log", xf, jbm_f32_log (xf), logf (xf), p[0], "%.8g");
      CHECK_1 (f32, "log10", xf, jbm_f32_log10 (xf), log10f (xf), p[0], "%.8g");
    }

  // log2p1, log1p, log10p1
  for (i = 0; i < (int) (sizeof (log_v) / sizeof (float)); ++i)
    {
      xf = logp1_v[i];
      CHECK_1 (f32, "log2p1", xf, jbm_f32_log2p1 (xf), log2p1f (xf), p[0],
               "%.8g");
      CHECK_1 (f32, "log1p", xf, jbm_f32_log1p (xf), log1pf (xf), p[0], "%.8g");
      CHECK_1 (f32, "log10p1", xf, jbm_f32_log10p1 (xf), log10p1f (xf), p[0],
               "%.8g");
    }

  // pown
  for (i = 0; i < (int) (sizeof (pown_e) / sizeof (int)); ++i)
    {
      is = pown_e[i];
      CHECK_1 (f32, "pown", (float) is, jbm_f32_pown (10.f, is),
               powf (10.f, (float) is), p[1], "%.8g");
      CHECK_1 (f32, "pown", (float) is, jbm_f32_pown (-10.f, is),
               powf (-10.f, (float) is), p[1], "%.8g");
    }

  // pow
  for (i = 0; i < (int) (sizeof (pow_x) / sizeof (float)); ++i)
    {
      xf = pow_x[i];
      yf = pow_y[i];
      CHECK_1 (f32, "pow", xf, jbm_f32_pow (xf, yf), powf (xf, yf), p[3],
               "%.8g");
    }

  // sin, cos, tan
  for (i = -12; i <= 12; ++i)
    {
      xf = (float) i *M_PIf / 6.f;
      CHECK_1 (f32, "sin", xf, jbm_f32_sin (xf), sinf (xf), p[3], "%.8g");
      CHECK_1 (f32, "cos", xf, jbm_f32_cos (xf), cosf (xf), p[2], "%.8g");
      if (i % 3 != 0 || i % 6 == 0)
        CHECK_1 (f32, "tan", xf, jbm_f32_tan (xf), tanf (xf), p[3], "%.8g");
    }
  for (i = 0; i < (int) (sizeof (trig_sp) / sizeof (float)); ++i)
    {
      xf = trig_sp[i];
      CHECK_1 (f32, "sin", xf, jbm_f32_sin (xf), sinf (xf), p[3], "%.8g");
      CHECK_1 (f32, "cos", xf, jbm_f32_cos (xf), cosf (xf), p[2], "%.8g");
      CHECK_1 (f32, "tan", xf, jbm_f32_tan (xf), tanf (xf), p[3], "%.8g");
    }

  // atan
  for (i = 0; i < (int) (sizeof (atan_v) / sizeof (float)); ++i)
    {
      xf = atan_v[i];
      CHECK_1 (f32, "atan", xf, jbm_f32_atan (xf), atanf (xf), p[0], "%.8g");
    }

  // atan2
  for (i = 0; i < (int) (sizeof (atan2_y) / sizeof (float)); ++i)
    {
      yf = atan2_y[i];
      xf = atan2_x[i];
      CHECK_1 (f32, "atan2", yf, jbm_f32_atan2 (yf, xf), atan2f (yf, xf), p[0],
               "%.8g");
    }

  // asin & acos
  for (i = 0; i < (int) (sizeof (arc_v) / sizeof (float)); ++i)
    {
      xf = arc_v[i];
      CHECK_1 (f32, "asin", xf, jbm_f32_asin (xf), asinf (xf), p[1], "%.8g");
      CHECK_1 (f32, "acos", xf, jbm_f32_acos (xf), acosf (xf), p[1], "%.8g");
    }

  // sinh, cosh, tanh
  for (i = 0; i < (int) (sizeof (hyp_v) / sizeof (float)); ++i)
    {
      xf = hyp_v[i];
      CHECK_1 (f32, "sinh", xf, jbm_f32_sinh (xf), sinhf (xf), p[2], "%.8g");
      CHECK_1 (f32, "cosh", xf, jbm_f32_cosh (xf), coshf (xf), p[2], "%.8g");
      CHECK_1 (f32, "tanh", xf, jbm_f32_tanh (xf), tanhf (xf), p[0], "%.8g");
    }

  // asinh
  for (i = 0; i < (int) (sizeof (asinh_v) / sizeof (float)); ++i)
    {
      xf = asinh_v[i];
      CHECK_1 (f32, "asinh", xf, jbm_f32_asinh (xf), asinhf (xf), p[1], "%.8g");
    }

  // acosh
  for (i = 0; i < (int) (sizeof (acosh_v) / sizeof (float)); ++i)
    {
      xf = acosh_v[i];
      CHECK_1 (f32, "acosh", xf, jbm_f32_acosh (xf), acoshf (xf), p[1], "%.8g");
    }

  // atanh
  for (i = 0; i < (int) (sizeof (atanh_v) / sizeof (float)); ++i)
    {
      xf = atanh_v[i];
      CHECK_1 (f32, "atanh", xf, jbm_f32_atanh (xf), atanhf (xf), p[1], "%.8g");
    }

  // erf & erfc
  for (i = 0; i < (int) (sizeof (erf_v) / sizeof (float)); ++i)
    {
      xf = erf_v[i];
      CHECK_1 (f32, "erf", xf, jbm_f32_erf (xf), erff (xf), p[0], "%.8g");
      CHECK_1 (f32, "erfc", xf, jbm_f32_erfc (xf), erfcf (xf), p[1], "%.8g");
    }

  printf ("Checking 64 bits functions\n");

  // hypot
  for (i = 0; i < (int) (sizeof (hypot_dx) / sizeof (double)); ++i)
    {
      x = hypot_dx[i];
      y = hypot_dy[i];
      CHECK_1 (f64, "hypot", x, jbm_f64_hypot (x, y), hypot (x, y), pd[0],
               "%.17lg");
    }

  // mod
  for (i = 0; i < (int) (sizeof (mod_dx) / sizeof (double)); ++i)
    {
      x = mod_dx[i];
      y = mod_dy[i];
      CHECK_1 (f64, "mod", x, jbm_f64_mod (x, y), fmod (x, y), pd[0], "%.17lg");
    }

  // frexp & ldexp
  for (i = 0; i < (int) (sizeof (frexp_dv) / sizeof (double)); ++i)
    if (!check_frexp_ldexp_f64 (frexp_dv[i], pd[0]))
      return 1;

  // exp2n
  for (i = 0; i < (int) (sizeof (exp2n_dv) / sizeof (int)); ++i)
    {
      is = exp2n_dv[i];
      CHECK_1 (f64, "exp2n", (double) is, jbm_f64_exp2n (is),
               exp2 ((double) is), pd[0], "%.17lg");
    }

  // cbrt
  for (i = 0; i < (int) (sizeof (cbrt_dv) / sizeof (double)); ++i)
    {
      x = cbrt_dv[i];
      CHECK_1 (f64, "cbrt", x, jbm_f64_cbrt (x), cbrt (x), pd[0], "%.17lg");
    }

  // exp2
  for (i = 0; i < (int) (sizeof (exp2_dv) / sizeof (double)); ++i)
    {
      x = exp2_dv[i];
      CHECK_1 (f64, "exp2", x, jbm_f64_exp2 (x), exp2 (x), pd[0], "%.17lg");
    }

  // exp
  for (i = 0; i < (int) (sizeof (exp_dv) / sizeof (double)); ++i)
    {
      x = exp_dv[i];
      CHECK_1 (f64, "exp", x, jbm_f64_exp (x), exp (x), pd[6], "%.17lg");
    }

  // exp10
  for (i = 0; i < (int) (sizeof (exp10_dv) / sizeof (double)); ++i)
    {
      x = exp10_dv[i];
      CHECK_1 (f64, "exp10", x, jbm_f64_exp10 (x), exp10 (x), pd[7], "%.17lg");
    }

  // expm1
  for (i = 0; i < (int) (sizeof (expm1_dv) / sizeof (double)); ++i)
    {
      x = expm1_dv[i];
      CHECK_1 (f64, "expm1", x, jbm_f64_expm1 (x), expm1 (x), pd[6], "%.17lg");
    }

  // log2, log, log10
  for (i = 0; i < (int) (sizeof (log_dv) / sizeof (double)); ++i)
    {
      x = log_dv[i];
      CHECK_1 (f64, "log2", x, jbm_f64_log2 (x), log2 (x), pd[0], "%.17lg");
      CHECK_1 (f64, "log", x, jbm_f64_log (x), log (x), pd[0], "%.17lg");
      CHECK_1 (f64, "log10", x, jbm_f64_log10 (x), log10 (x), pd[0], "%.17lg");
    }

  // log2p1, log1p, log10p1
  for (i = 0; i < (int) (sizeof (logp1_dv) / sizeof (double)); ++i)
    {
      xf = logp1_dv[i];
      CHECK_1 (f64, "log2p1", x, jbm_f64_log2p1 (x), log2p1 (x), p[0], "%.17g");
      CHECK_1 (f64, "log1p", x, jbm_f64_log1p (x), log1p (x), p[0], "%.17g");
      CHECK_1 (f64, "log10p1", x, jbm_f64_log10p1 (x), log10p1 (x), p[0],
               "%.17g");
    }

  // pown
  for (i = 0; i < (int) (sizeof (pown_de) / sizeof (int)); ++i)
    {
      is = pown_de[i];
      CHECK_1 (f64, "pown", (double) is, jbm_f64_pown (10., is),
               pow (10., (double) is), pd[1], "%.17lg");
      CHECK_1 (f64, "pown", (double) is, jbm_f64_pown (-10., is),
               pow (-10., (double) is), pd[1], "%.17lg");
    }

  // pow
  for (i = 0; i < (int) (sizeof (pow_dx) / sizeof (double)); ++i)
    {
      x = pow_dx[i];
      y = pow_dy[i];
      CHECK_1 (f64, "pow", x, jbm_f64_pow (x, y), pow (x, y), pd[5], "%.17lg");
    }

  // sin, cos, tan
  for (i = -12; i <= 12; ++i)
    {
      x = (double) i *M_PI / 6.;
      CHECK_1 (f64, "sin", x, jbm_f64_sin (x), sin (x), pd[0], "%.17lg");
      CHECK_1 (f64, "cos", x, jbm_f64_cos (x), cos (x), pd[0], "%.17lg");
      if (i % 3 != 0 || i % 6 == 0)
        CHECK_1 (f64, "tan", x, jbm_f64_tan (x), tan (x), pd[1], "%.17lg");
    }
  for (i = 0; i < (int) (sizeof (trig_dsp) / sizeof (double)); ++i)
    {
      x = trig_dsp[i];
      CHECK_1 (f64, "sin", x, jbm_f64_sin (x), sin (x), pd[0], "%.17lg");
      CHECK_1 (f64, "cos", x, jbm_f64_cos (x), cos (x), pd[0], "%.17lg");
      CHECK_1 (f64, "tan", x, jbm_f64_tan (x), tan (x), pd[0], "%.17lg");
    }

  // atan
  for (i = 0; i < (int) (sizeof (atan_dv) / sizeof (double)); ++i)
    {
      x = atan_dv[i];
      CHECK_1 (f64, "atan", x, jbm_f64_atan (x), atan (x), pd[0], "%.17lg");
    }

  // atan2
  for (i = 0; i < (int) (sizeof (atan2_dy) / sizeof (double)); ++i)
    {
      y = atan2_dy[i];
      x = atan2_dx[i];
      CHECK_1 (f64, "atan2", y, jbm_f64_atan2 (y, x), atan2 (y, x), pd[0],
               "%.17lg");
    }

  // asin & acos
  for (i = 0; i < (int) (sizeof (arc_dv) / sizeof (double)); ++i)
    {
      x = arc_dv[i];
      CHECK_1 (f64, "asin", x, jbm_f64_asin (x), asin (x), pd[0], "%.17lg");
      CHECK_1 (f64, "acos", x, jbm_f64_acos (x), acos (x), pd[0], "%.17lg");
    }

  // sinh, cosh, tanh
  for (i = 0; i < (int) (sizeof (hyp_dv) / sizeof (double)); ++i)
    {
      x = hyp_dv[i];
      CHECK_1 (f64, "sinh", x, jbm_f64_sinh (x), sinh (x), pd[6], "%.17lg");
      CHECK_1 (f64, "cosh", x, jbm_f64_cosh (x), cosh (x), pd[6], "%.17lg");
      CHECK_1 (f64, "tanh", x, jbm_f64_tanh (x), tanh (x), pd[0], "%.17lg");
    }

  // asinh
  for (i = 0; i < (int) (sizeof (asinh_dv) / sizeof (double)); ++i)
    {
      x = asinh_dv[i];
      CHECK_1 (f64, "asinh", x, jbm_f64_asinh (x), asinh (x), pd[0], "%.17lg");
    }

  // acosh
  for (i = 0; i < (int) (sizeof (acosh_dv) / sizeof (double)); ++i)
    {
      x = acosh_dv[i];
      CHECK_1 (f64, "acosh", x, jbm_f64_acosh (x), acosh (x), pd[0], "%.17lg");
    }

  // atanh
  for (i = 0; i < (int) (sizeof (atanh_dv) / sizeof (double)); ++i)
    {
      x = atanh_dv[i];
      CHECK_1 (f64, "atanh", x, jbm_f64_atanh (x), atanh (x), pd[0], "%.17lg");
    }

  // erf & erfc
  for (i = 0; i < (int) (sizeof (erf_dv) / sizeof (double)); ++i)
    {
      x = erf_dv[i];
      CHECK_1 (f64, "erf", x, jbm_f64_erf (x), erf (x), pd[0], "%.17lg");
      CHECK_1 (f64, "erfc", x, jbm_f64_erfc (x), erfc (x), pd[1], "%.17lg");
    }

#if JBM_VECTORIZED

  printf ("Checking 4x32 bits functions\n");

  if (!check_2_4xf32 ("hypot", jbm_4xf32_hypot, hypotf,
                      hypot_x, hypot_y, N_ELEMENTS (hypot_x), p[0], "%.8g"))
    return 1;
  if (!check_2_4xf32 ("mod", jbm_4xf32_mod, fmodf,
                      mod_x, mod_y, N_ELEMENTS (mod_x), p[0], "%.8g"))
    return 1;
  if (!check_1_4xf32 ("cbrt", jbm_4xf32_cbrt, cbrtf,
                      cbrt_v, N_ELEMENTS (cbrt_v), p[0], "%.8g"))
    return 1;
  if (!check_1_4xf32 ("exp2", jbm_4xf32_exp2, exp2f,
                      exp2_v, N_ELEMENTS (exp2_v), p[0], "%.8g"))
    return 1;
  if (!check_1_4xf32 ("exp", jbm_4xf32_exp, expf,
                      exp_v, N_ELEMENTS (exp_v), p[3], "%.8g"))
    return 1;
  if (!check_1_4xf32 ("exp10", jbm_4xf32_exp10, exp10f,
                      exp10_v, N_ELEMENTS (exp10_v), p[4], "%.8g"))
    return 1;
  if (!check_1_4xf32 ("expm1", jbm_4xf32_expm1, expm1f,
                      expm1_v, N_ELEMENTS (expm1_v), p[3], "%.8g"))
    return 1;
  if (!check_1_4xf32 ("log2", jbm_4xf32_log2, log2f,
                      log_v, N_ELEMENTS (log_v), p[0], "%.8g"))
    return 1;
  if (!check_1_4xf32 ("log", jbm_4xf32_log, logf,
                      log_v, N_ELEMENTS (log_v), p[0], "%.8g"))
    return 1;
  if (!check_1_4xf32 ("log10", jbm_4xf32_log10, log10f,
                      log_v, N_ELEMENTS (log_v), p[0], "%.8g"))
    return 1;
  if (!check_1_4xf32 ("log2p1", jbm_4xf32_log2p1, log2p1f,
                      logp1_v, N_ELEMENTS (logp1_v), p[0], "%.8g"))
    return 1;
  if (!check_1_4xf32 ("log1p", jbm_4xf32_log1p, log1pf,
                      logp1_v, N_ELEMENTS (logp1_v), p[0], "%.8g"))
    return 1;
  if (!check_1_4xf32 ("log10p1", jbm_4xf32_log10p1, log10p1f,
                      logp1_v, N_ELEMENTS (logp1_v), p[0], "%.8g"))
    return 1;
  if (!check_2_4xf32 ("pow", jbm_4xf32_pow, powf,
                      pow_x, pow_y, N_ELEMENTS (pow_x), p[3], "%.8g"))
    return 1;
  if (!check_1_4xf32 ("sin", jbm_4xf32_sin, sinf,
                      trig_v, N_ELEMENTS (trig_v), p[0], "%.8g"))
    return 1;
  if (!check_1_4xf32 ("cos", jbm_4xf32_cos, cosf,
                      trig_v, N_ELEMENTS (trig_v), p[0], "%.8g"))
    return 1;
  if (!check_1_4xf32 ("tan", jbm_4xf32_tan, tanf,
                      tan_v, N_ELEMENTS (tan_v), p[0], "%.8g"))
    return 1;
  if (!check_1_4xf32 ("sin_sp", jbm_4xf32_sin, sinf,
                      trig_sp, N_ELEMENTS (trig_sp), p[0], "%.8g"))
    return 1;
  if (!check_1_4xf32 ("cos_sp", jbm_4xf32_cos, cosf,
                      trig_sp, N_ELEMENTS (trig_sp), p[0], "%.8g"))
    return 1;
  if (!check_1_4xf32 ("tan_sp", jbm_4xf32_tan, tanf,
                      trig_sp, N_ELEMENTS (trig_sp), p[0], "%.8g"))
    return 1;
  if (!check_1_4xf32 ("atan", jbm_4xf32_atan, atanf,
                      atan_v, N_ELEMENTS (atan_v), p[0], "%.8g"))
    return 1;
  if (!check_2_4xf32 ("atan2", jbm_4xf32_atan2, atan2f,
                      atan2_y, atan2_x, N_ELEMENTS (atan2_y), p[0], "%.8g"))
    return 1;
  if (!check_1_4xf32 ("asin", jbm_4xf32_asin, asinf,
                      arc_v, N_ELEMENTS (arc_v), p[1], "%.8g"))
    return 1;
  if (!check_1_4xf32 ("acos", jbm_4xf32_acos, acosf,
                      arc_v, N_ELEMENTS (arc_v), p[1], "%.8g"))
    return 1;
  if (!check_1_4xf32 ("sinh", jbm_4xf32_sinh, sinhf,
                      hyp_v, N_ELEMENTS (hyp_v), p[2], "%.8g"))
    return 1;
  if (!check_1_4xf32 ("cosh", jbm_4xf32_cosh, coshf,
                      hyp_v, N_ELEMENTS (hyp_v), p[2], "%.8g"))
    return 1;
  if (!check_1_4xf32 ("tanh", jbm_4xf32_tanh, tanhf,
                      hyp_v, N_ELEMENTS (hyp_v), p[0], "%.8g"))
    return 1;
  if (!check_1_4xf32 ("asinh", jbm_4xf32_asinh, asinhf,
                      asinh_v, N_ELEMENTS (asinh_v), p[0], "%.8g"))
    return 1;
  if (!check_1_4xf32 ("acosh", jbm_4xf32_acosh, acoshf,
                      acosh_v, N_ELEMENTS (acosh_v), p[0], "%.8g"))
    return 1;
  if (!check_1_4xf32 ("atanh", jbm_4xf32_atanh, atanhf,
                      atanh_v, N_ELEMENTS (atanh_v), p[0], "%.8g"))
    return 1;
  if (!check_1_4xf32 ("erf", jbm_4xf32_erf, erff,
                      erf_v, N_ELEMENTS (erf_v), p[0], "%.8g"))
    return 1;
  if (!check_1_4xf32 ("erfc", jbm_4xf32_erfc, erfcf,
                      erf_v, N_ELEMENTS (erf_v), p[0], "%.8g"))
    return 1;

  printf ("Checking 2x64 bits functions\n");

  if (!check_2_2xf64 ("hypot", jbm_2xf64_hypot, hypot, hypot_dx, hypot_dy,
                      N_ELEMENTS (hypot_dx), pd[0], "%.17lg"))
    return 1;
  if (!check_2_2xf64 ("mod", jbm_2xf64_mod, fmod,
                      mod_dx, mod_dy, N_ELEMENTS (mod_dx), pd[0], "%.17lg"))
    return 1;
  if (!check_1_2xf64 ("cbrt", jbm_2xf64_cbrt, cbrt,
                      cbrt_dv, N_ELEMENTS (cbrt_dv), pd[0], "%.17lg"))
    return 1;
  if (!check_1_2xf64 ("exp2", jbm_2xf64_exp2, exp2,
                      exp2_dv, N_ELEMENTS (exp2_dv), pd[0], "%.17lg"))
    return 1;
  if (!check_1_2xf64 ("exp", jbm_2xf64_exp, exp,
                      exp_dv, N_ELEMENTS (exp_dv), pd[6], "%.17lg"))
    return 1;
  if (!check_1_2xf64 ("exp10", jbm_2xf64_exp10, exp10,
                      exp10_dv, N_ELEMENTS (exp10_dv), pd[7], "%.17lg"))
    return 1;
  if (!check_1_2xf64 ("expm1", jbm_2xf64_expm1, expm1,
                      expm1_dv, N_ELEMENTS (expm1_dv), pd[6], "%.17lg"))
    return 1;
  if (!check_1_2xf64 ("log2", jbm_2xf64_log2, log2,
                      log_dv, N_ELEMENTS (log_dv), pd[0], "%.17lg"))
    return 1;
  if (!check_1_2xf64 ("log", jbm_2xf64_log, log,
                      log_dv, N_ELEMENTS (log_dv), pd[0], "%.17lg"))
    return 1;
  if (!check_1_2xf64 ("log10", jbm_2xf64_log10, log10,
                      log_dv, N_ELEMENTS (log_dv), pd[0], "%.17lg"))
    return 1;
  if (!check_1_2xf64 ("log2p1", jbm_2xf64_log2p1, log2p1,
                      logp1_dv, N_ELEMENTS (logp1_dv), pd[0], "%.17lg"))
    return 1;
  if (!check_1_2xf64 ("log1p", jbm_2xf64_log1p, log1p,
                      logp1_dv, N_ELEMENTS (logp1_dv), pd[0], "%.17lg"))
    return 1;
  if (!check_1_2xf64 ("log10p1", jbm_2xf64_log10p1, log10p1,
                      logp1_dv, N_ELEMENTS (logp1_dv), pd[0], "%.17lg"))
    return 1;
  if (!check_2_2xf64 ("pow", jbm_2xf64_pow, pow,
                      pow_dx, pow_dy, N_ELEMENTS (pow_dx), pd[5], "%.17lg"))
    return 1;
  if (!check_1_2xf64 ("sin", jbm_2xf64_sin, sin,
                      trig_dv, N_ELEMENTS (trig_dv), pd[0], "%.17lg"))
    return 1;
  if (!check_1_2xf64 ("cos", jbm_2xf64_cos, cos,
                      trig_dv, N_ELEMENTS (trig_dv), pd[0], "%.17lg"))
    return 1;
  if (!check_1_2xf64 ("tan", jbm_2xf64_tan, tan,
                      tan_dv, N_ELEMENTS (tan_dv), pd[0], "%.17lg"))
    return 1;
  if (!check_1_2xf64 ("sin_sp", jbm_2xf64_sin, sin,
                      trig_dsp, N_ELEMENTS (trig_dsp), pd[0], "%.17lg"))
    return 1;
  if (!check_1_2xf64 ("cos_sp", jbm_2xf64_cos, cos,
                      trig_dsp, N_ELEMENTS (trig_dsp), pd[0], "%.17lg"))
    return 1;
  if (!check_1_2xf64 ("tan_sp", jbm_2xf64_tan, tan,
                      trig_dsp, N_ELEMENTS (trig_dsp), pd[0], "%.17lg"))
    return 1;
  if (!check_1_2xf64 ("atan", jbm_2xf64_atan, atan,
                      atan_dv, N_ELEMENTS (atan_dv), pd[0], "%.17lg"))
    return 1;
  if (!check_2_2xf64 ("atan2", jbm_2xf64_atan2, atan2, atan2_dy, atan2_dx,
                      N_ELEMENTS (atan2_dy), pd[0], "%.17lg"))
    return 1;
  if (!check_1_2xf64 ("asin", jbm_2xf64_asin, asin,
                      arc_dv, N_ELEMENTS (arc_dv), pd[0], "%.17lg"))
    return 1;
  if (!check_1_2xf64 ("acos", jbm_2xf64_acos, acos,
                      arc_dv, N_ELEMENTS (arc_dv), pd[0], "%.17lg"))
    return 1;
  if (!check_1_2xf64 ("sinh", jbm_2xf64_sinh, sinh,
                      hyp_dv, N_ELEMENTS (hyp_dv), pd[6], "%.17lg"))
    return 1;
  if (!check_1_2xf64 ("cosh", jbm_2xf64_cosh, cosh,
                      hyp_dv, N_ELEMENTS (hyp_dv), pd[6], "%.17lg"))
    return 1;
  if (!check_1_2xf64 ("tanh", jbm_2xf64_tanh, tanh,
                      hyp_dv, N_ELEMENTS (hyp_dv), pd[0], "%.17lg"))
    return 1;
  if (!check_1_2xf64 ("asinh", jbm_2xf64_asinh, asinh,
                      asinh_dv, N_ELEMENTS (asinh_dv), pd[0], "%.17lg"))
    return 1;
  if (!check_1_2xf64 ("acosh", jbm_2xf64_acosh, acosh,
                      acosh_dv, N_ELEMENTS (acosh_dv), pd[0], "%.17lg"))
    return 1;
  if (!check_1_2xf64 ("atanh", jbm_2xf64_atanh, atanh,
                      atanh_dv, N_ELEMENTS (atanh_dv), pd[0], "%.17lg"))
    return 1;
  if (!check_1_2xf64 ("erf", jbm_2xf64_erf, erf,
                      erf_dv, N_ELEMENTS (erf_dv), pd[0], "%.17lg"))
    return 1;
  if (!check_1_2xf64 ("erfc", jbm_2xf64_erfc, erfc,
                      erf_dv, N_ELEMENTS (erf_dv), pd[0], "%.17lg"))
    return 1;

#if defined (__AVX2__) || defined (__riscv_vector) \
  || defined (__ARM_FEATURE_SVE2)

#ifdef __riscv_vector
  if (vlmax32 < 8)
    goto no_length_2;
#elifdef __ARM_FEATURE_SVE2
  if (vlmax32 < 8)
    goto no_length_2;
#endif

  printf ("Checking 8x32 bits functions\n");

  if (!check_2_8xf32 ("hypot", jbm_8xf32_hypot, hypotf,
                      hypot_x, hypot_y, N_ELEMENTS (hypot_x), p[0], "%.8g"))
    return 1;
  if (!check_2_8xf32 ("mod", jbm_8xf32_mod, fmodf,
                      mod_x, mod_y, N_ELEMENTS (mod_x), p[0], "%.8g"))
    return 1;
  if (!check_1_8xf32 ("cbrt", jbm_8xf32_cbrt, cbrtf,
                      cbrt_v, N_ELEMENTS (cbrt_v), p[0], "%.8g"))
    return 1;
  if (!check_1_8xf32 ("exp2", jbm_8xf32_exp2, exp2f,
                      exp2_v, N_ELEMENTS (exp2_v), p[0], "%.8g"))
    return 1;
  if (!check_1_8xf32 ("exp", jbm_8xf32_exp, expf,
                      exp_v, N_ELEMENTS (exp_v), p[3], "%.8g"))
    return 1;
  if (!check_1_8xf32 ("exp10", jbm_8xf32_exp10, exp10f,
                      exp10_v, N_ELEMENTS (exp10_v), p[4], "%.8g"))
    return 1;
  if (!check_1_8xf32 ("expm1", jbm_8xf32_expm1, expm1f,
                      expm1_v, N_ELEMENTS (expm1_v), p[3], "%.8g"))
    return 1;
  if (!check_1_8xf32 ("log2", jbm_8xf32_log2, log2f,
                      log_v, N_ELEMENTS (log_v), p[0], "%.8g"))
    return 1;
  if (!check_1_8xf32 ("log", jbm_8xf32_log, logf,
                      log_v, N_ELEMENTS (log_v), p[0], "%.8g"))
    return 1;
  if (!check_1_8xf32 ("log10", jbm_8xf32_log10, log10f,
                      log_v, N_ELEMENTS (log_v), p[0], "%.8g"))
    return 1;
  if (!check_1_8xf32 ("log2p1", jbm_8xf32_log2p1, log2p1f,
                      logp1_v, N_ELEMENTS (logp1_v), p[0], "%.8g"))
    return 1;
  if (!check_1_8xf32 ("log1p", jbm_8xf32_log1p, log1pf,
                      logp1_v, N_ELEMENTS (logp1_v), p[0], "%.8g"))
    return 1;
  if (!check_1_8xf32 ("log10p1", jbm_8xf32_log10p1, log10p1f,
                      logp1_v, N_ELEMENTS (logp1_v), p[0], "%.8g"))
    return 1;
  if (!check_2_8xf32 ("pow", jbm_8xf32_pow, powf,
                      pow_x, pow_y, N_ELEMENTS (pow_x), p[3], "%.8g"))
    return 1;
  if (!check_1_8xf32 ("sin", jbm_8xf32_sin, sinf,
                      trig_v, N_ELEMENTS (trig_v), p[0], "%.8g"))
    return 1;
  if (!check_1_8xf32 ("cos", jbm_8xf32_cos, cosf,
                      trig_v, N_ELEMENTS (trig_v), p[0], "%.8g"))
    return 1;
  if (!check_1_8xf32 ("tan", jbm_8xf32_tan, tanf,
                      tan_v, N_ELEMENTS (tan_v), p[0], "%.8g"))
    return 1;
  if (!check_1_8xf32 ("sin_sp", jbm_8xf32_sin, sinf,
                      trig_sp, N_ELEMENTS (trig_sp), p[0], "%.8g"))
    return 1;
  if (!check_1_8xf32 ("cos_sp", jbm_8xf32_cos, cosf,
                      trig_sp, N_ELEMENTS (trig_sp), p[0], "%.8g"))
    return 1;
  if (!check_1_8xf32 ("tan_sp", jbm_8xf32_tan, tanf,
                      trig_sp, N_ELEMENTS (trig_sp), p[0], "%.8g"))
    return 1;
  if (!check_1_8xf32 ("atan", jbm_8xf32_atan, atanf,
                      atan_v, N_ELEMENTS (atan_v), p[0], "%.8g"))
    return 1;
  if (!check_2_8xf32 ("atan2", jbm_8xf32_atan2, atan2f,
                      atan2_y, atan2_x, N_ELEMENTS (atan2_y), p[0], "%.8g"))
    return 1;
  if (!check_1_8xf32 ("asin", jbm_8xf32_asin, asinf,
                      arc_v, N_ELEMENTS (arc_v), p[1], "%.8g"))
    return 1;
  if (!check_1_8xf32 ("acos", jbm_8xf32_acos, acosf,
                      arc_v, N_ELEMENTS (arc_v), p[1], "%.8g"))
    return 1;
  if (!check_1_8xf32 ("sinh", jbm_8xf32_sinh, sinhf,
                      hyp_v, N_ELEMENTS (hyp_v), p[2], "%.8g"))
    return 1;
  if (!check_1_8xf32 ("cosh", jbm_8xf32_cosh, coshf,
                      hyp_v, N_ELEMENTS (hyp_v), p[2], "%.8g"))
    return 1;
  if (!check_1_8xf32 ("tanh", jbm_8xf32_tanh, tanhf,
                      hyp_v, N_ELEMENTS (hyp_v), p[0], "%.8g"))
    return 1;
  if (!check_1_8xf32 ("asinh", jbm_8xf32_asinh, asinhf,
                      asinh_v, N_ELEMENTS (asinh_v), p[0], "%.8g"))
    return 1;
  if (!check_1_8xf32 ("acosh", jbm_8xf32_acosh, acoshf,
                      acosh_v, N_ELEMENTS (acosh_v), p[0], "%.8g"))
    return 1;
  if (!check_1_8xf32 ("atanh", jbm_8xf32_atanh, atanhf,
                      atanh_v, N_ELEMENTS (atanh_v), p[0], "%.8g"))
    return 1;
  if (!check_1_8xf32 ("erf", jbm_8xf32_erf, erff,
                      erf_v, N_ELEMENTS (erf_v), p[0], "%.8g"))
    return 1;
  if (!check_1_8xf32 ("erfc", jbm_8xf32_erfc, erfcf,
                      erf_v, N_ELEMENTS (erf_v), p[0], "%.8g"))
    return 1;

#ifdef __riscv_vector
  if (vlmax64 < 4)
    goto no_length_2;
#elifdef __ARM_FEATURE_SVE2
  if (vlmax64 < 4)
    goto no_length_2;
#endif

  printf ("Checking 4x64 bits functions\n");

  if (!check_2_4xf64 ("hypot", jbm_4xf64_hypot, hypot, hypot_dx, hypot_dy,
                      N_ELEMENTS (hypot_dx), pd[0], "%.17lg"))
    return 1;
  if (!check_2_4xf64 ("mod", jbm_4xf64_mod, fmod,
                      mod_dx, mod_dy, N_ELEMENTS (mod_dx), pd[0], "%.17lg"))
    return 1;
  if (!check_1_4xf64 ("cbrt", jbm_4xf64_cbrt, cbrt,
                      cbrt_dv, N_ELEMENTS (cbrt_dv), pd[0], "%.17lg"))
    return 1;
  if (!check_1_4xf64 ("exp2", jbm_4xf64_exp2, exp2,
                      exp2_dv, N_ELEMENTS (exp2_dv), pd[0], "%.17lg"))
    return 1;
  if (!check_1_4xf64 ("exp", jbm_4xf64_exp, exp,
                      exp_dv, N_ELEMENTS (exp_dv), pd[6], "%.17lg"))
    return 1;
  if (!check_1_4xf64 ("exp10", jbm_4xf64_exp10, exp10,
                      exp10_dv, N_ELEMENTS (exp10_dv), pd[7], "%.17lg"))
    return 1;
  if (!check_1_4xf64 ("expm1", jbm_4xf64_expm1, expm1,
                      expm1_dv, N_ELEMENTS (expm1_dv), pd[6], "%.17lg"))
    return 1;
  if (!check_1_4xf64 ("log2", jbm_4xf64_log2, log2,
                      log_dv, N_ELEMENTS (log_dv), pd[0], "%.17lg"))
    return 1;
  if (!check_1_4xf64 ("log", jbm_4xf64_log, log,
                      log_dv, N_ELEMENTS (log_dv), pd[0], "%.17lg"))
    return 1;
  if (!check_1_4xf64 ("log10", jbm_4xf64_log10, log10,
                      log_dv, N_ELEMENTS (log_dv), pd[0], "%.17lg"))
    return 1;
  if (!check_1_4xf64 ("log2p1", jbm_4xf64_log2p1, log2p1,
                      logp1_dv, N_ELEMENTS (logp1_dv), pd[0], "%.17lg"))
    return 1;
  if (!check_1_4xf64 ("log1p", jbm_4xf64_log1p, log1p,
                      logp1_dv, N_ELEMENTS (logp1_dv), pd[0], "%.17lg"))
    return 1;
  if (!check_1_4xf64 ("log10p1", jbm_4xf64_log10p1, log10p1,
                      logp1_dv, N_ELEMENTS (logp1_dv), pd[0], "%.17lg"))
    return 1;
  if (!check_2_4xf64 ("pow", jbm_4xf64_pow, pow,
                      pow_dx, pow_dy, N_ELEMENTS (pow_dx), pd[5], "%.17lg"))
    return 1;
  if (!check_1_4xf64 ("sin", jbm_4xf64_sin, sin,
                      trig_dv, N_ELEMENTS (trig_dv), pd[0], "%.17lg"))
    return 1;
  if (!check_1_4xf64 ("cos", jbm_4xf64_cos, cos,
                      trig_dv, N_ELEMENTS (trig_dv), pd[0], "%.17lg"))
    return 1;
  if (!check_1_4xf64 ("tan", jbm_4xf64_tan, tan,
                      tan_dv, N_ELEMENTS (tan_dv), pd[0], "%.17lg"))
    return 1;
  if (!check_1_4xf64 ("sin_sp", jbm_4xf64_sin, sin,
                      trig_dsp, N_ELEMENTS (trig_dsp), pd[0], "%.17lg"))
    return 1;
  if (!check_1_4xf64 ("cos_sp", jbm_4xf64_cos, cos,
                      trig_dsp, N_ELEMENTS (trig_dsp), pd[0], "%.17lg"))
    return 1;
  if (!check_1_4xf64 ("tan_sp", jbm_4xf64_tan, tan,
                      trig_dsp, N_ELEMENTS (trig_dsp), pd[0], "%.17lg"))
    return 1;
  if (!check_1_4xf64 ("atan", jbm_4xf64_atan, atan,
                      atan_dv, N_ELEMENTS (atan_dv), pd[0], "%.17lg"))
    return 1;
  if (!check_2_4xf64 ("atan2", jbm_4xf64_atan2, atan2, atan2_dy, atan2_dx,
                      N_ELEMENTS (atan2_dy), pd[0], "%.17lg"))
    return 1;
  if (!check_1_4xf64 ("asin", jbm_4xf64_asin, asin,
                      arc_dv, N_ELEMENTS (arc_dv), pd[0], "%.17lg"))
    return 1;
  if (!check_1_4xf64 ("acos", jbm_4xf64_acos, acos,
                      arc_dv, N_ELEMENTS (arc_dv), pd[0], "%.17lg"))
    return 1;
  if (!check_1_4xf64 ("sinh", jbm_4xf64_sinh, sinh,
                      hyp_dv, N_ELEMENTS (hyp_dv), pd[6], "%.17lg"))
    return 1;
  if (!check_1_4xf64 ("cosh", jbm_4xf64_cosh, cosh,
                      hyp_dv, N_ELEMENTS (hyp_dv), pd[6], "%.17lg"))
    return 1;
  if (!check_1_4xf64 ("tanh", jbm_4xf64_tanh, tanh,
                      hyp_dv, N_ELEMENTS (hyp_dv), pd[0], "%.17lg"))
    return 1;
  if (!check_1_4xf64 ("asinh", jbm_4xf64_asinh, asinh,
                      asinh_dv, N_ELEMENTS (asinh_dv), pd[0], "%.17lg"))
    return 1;
  if (!check_1_4xf64 ("acosh", jbm_4xf64_acosh, acosh,
                      acosh_dv, N_ELEMENTS (acosh_dv), pd[0], "%.17lg"))
    return 1;
  if (!check_1_4xf64 ("atanh", jbm_4xf64_atanh, atanh,
                      atanh_dv, N_ELEMENTS (atanh_dv), pd[0], "%.17lg"))
    return 1;
  if (!check_1_4xf64 ("erf", jbm_4xf64_erf, erf,
                      erf_dv, N_ELEMENTS (erf_dv), pd[0], "%.17lg"))
    return 1;
  if (!check_1_4xf64 ("erfc", jbm_4xf64_erfc, erfc,
                      erf_dv, N_ELEMENTS (erf_dv), pd[0], "%.17lg"))
    return 1;

#endif

#if defined (JBM_AVX512) || defined (__riscv_vector) \
  || defined (__ARM_FEATURE_SVE2)

#ifdef __riscv_vector
  if (vlmax32 < 16)
    goto no_length_2;
#elifdef __ARM_FEATURE_SVE2
  if (vlmax32 < 16)
    goto no_length_2;
#endif

  printf ("Checking 16x32 bits functions\n");

  if (!check_2_16xf32 ("hypot", jbm_16xf32_hypot, hypotf,
                       hypot_x, hypot_y, N_ELEMENTS (hypot_x), p[0], "%.8g"))
    return 1;
  if (!check_2_16xf32 ("mod", jbm_16xf32_mod, fmodf,
                       mod_x, mod_y, N_ELEMENTS (mod_x), p[0], "%.8g"))
    return 1;
  if (!check_1_16xf32 ("cbrt", jbm_16xf32_cbrt, cbrtf,
                       cbrt_v, N_ELEMENTS (cbrt_v), p[0], "%.8g"))
    return 1;
  if (!check_1_16xf32 ("exp2", jbm_16xf32_exp2, exp2f,
                       exp2_v, N_ELEMENTS (exp2_v), p[0], "%.8g"))
    return 1;
  if (!check_1_16xf32 ("exp", jbm_16xf32_exp, expf,
                       exp_v, N_ELEMENTS (exp_v), p[3], "%.8g"))
    return 1;
  if (!check_1_16xf32 ("exp10", jbm_16xf32_exp10, exp10f,
                       exp10_v, N_ELEMENTS (exp10_v), p[4], "%.8g"))
    return 1;
  if (!check_1_16xf32 ("expm1", jbm_16xf32_expm1, expm1f,
                       expm1_v, N_ELEMENTS (expm1_v), p[3], "%.8g"))
    return 1;
  if (!check_1_16xf32 ("log2", jbm_16xf32_log2, log2f,
                       log_v, N_ELEMENTS (log_v), p[0], "%.8g"))
    return 1;
  if (!check_1_16xf32 ("log", jbm_16xf32_log, logf,
                       log_v, N_ELEMENTS (log_v), p[0], "%.8g"))
    return 1;
  if (!check_1_16xf32 ("log10", jbm_16xf32_log10, log10f,
                       log_v, N_ELEMENTS (log_v), p[0], "%.8g"))
    return 1;
  if (!check_1_16xf32 ("log2p1", jbm_16xf32_log2p1, log2p1f,
                       logp1_v, N_ELEMENTS (logp1_v), p[0], "%.8g"))
    return 1;
  if (!check_1_16xf32 ("log1p", jbm_16xf32_log1p, log1pf,
                       logp1_v, N_ELEMENTS (logp1_v), p[0], "%.8g"))
    return 1;
  if (!check_1_16xf32 ("log10p1", jbm_16xf32_log10p1, log10p1f,
                       logp1_v, N_ELEMENTS (logp1_v), p[0], "%.8g"))
    return 1;
  if (!check_2_16xf32 ("pow", jbm_16xf32_pow, powf,
                       pow_x, pow_y, N_ELEMENTS (pow_x), p[3], "%.8g"))
    return 1;
  if (!check_1_16xf32 ("sin", jbm_16xf32_sin, sinf,
                       trig_v, N_ELEMENTS (trig_v), p[0], "%.8g"))
    return 1;
  if (!check_1_16xf32 ("cos", jbm_16xf32_cos, cosf,
                       trig_v, N_ELEMENTS (trig_v), p[0], "%.8g"))
    return 1;
  if (!check_1_16xf32 ("tan", jbm_16xf32_tan, tanf,
                       tan_v, N_ELEMENTS (tan_v), p[0], "%.8g"))
    return 1;
  if (!check_1_16xf32 ("sin_sp", jbm_16xf32_sin, sinf,
                       trig_sp, N_ELEMENTS (trig_sp), p[0], "%.8g"))
    return 1;
  if (!check_1_16xf32 ("cos_sp", jbm_16xf32_cos, cosf,
                       trig_sp, N_ELEMENTS (trig_sp), p[0], "%.8g"))
    return 1;
  if (!check_1_16xf32 ("tan_sp", jbm_16xf32_tan, tanf,
                       trig_sp, N_ELEMENTS (trig_sp), p[0], "%.8g"))
    return 1;
  if (!check_1_16xf32 ("atan", jbm_16xf32_atan, atanf,
                       atan_v, N_ELEMENTS (atan_v), p[0], "%.8g"))
    return 1;
  if (!check_2_16xf32 ("atan2", jbm_16xf32_atan2, atan2f,
                       atan2_y, atan2_x, N_ELEMENTS (atan2_y), p[0], "%.8g"))
    return 1;
  if (!check_1_16xf32 ("asin", jbm_16xf32_asin, asinf,
                       arc_v, N_ELEMENTS (arc_v), p[1], "%.8g"))
    return 1;
  if (!check_1_16xf32 ("acos", jbm_16xf32_acos, acosf,
                       arc_v, N_ELEMENTS (arc_v), p[1], "%.8g"))
    return 1;
  if (!check_1_16xf32 ("sinh", jbm_16xf32_sinh, sinhf,
                       hyp_v, N_ELEMENTS (hyp_v), p[2], "%.8g"))
    return 1;
  if (!check_1_16xf32 ("cosh", jbm_16xf32_cosh, coshf,
                       hyp_v, N_ELEMENTS (hyp_v), p[2], "%.8g"))
    return 1;
  if (!check_1_16xf32 ("tanh", jbm_16xf32_tanh, tanhf,
                       hyp_v, N_ELEMENTS (hyp_v), p[0], "%.8g"))
    return 1;
  if (!check_1_16xf32 ("asinh", jbm_16xf32_asinh, asinhf,
                       asinh_v, N_ELEMENTS (asinh_v), p[0], "%.8g"))
    return 1;
  if (!check_1_16xf32 ("acosh", jbm_16xf32_acosh, acoshf,
                       acosh_v, N_ELEMENTS (acosh_v), p[0], "%.8g"))
    return 1;
  if (!check_1_16xf32 ("atanh", jbm_16xf32_atanh, atanhf,
                       atanh_v, N_ELEMENTS (atanh_v), p[0], "%.8g"))
    return 1;
  if (!check_1_16xf32 ("erf", jbm_16xf32_erf, erff,
                       erf_v, N_ELEMENTS (erf_v), p[0], "%.8g"))
    return 1;
  if (!check_1_16xf32 ("erfc", jbm_16xf32_erfc, erfcf,
                       erf_v, N_ELEMENTS (erf_v), p[0], "%.8g"))
    return 1;

#ifdef __riscv_vector
  if (vlmax64 < 8)
    goto no_length_2;
#elifdef __ARM_FEATURE_SVE2
  if (vlmax64 < 8)
    goto no_length_2;
#endif

  printf ("Checking 8x64 bits functions\n");

  if (!check_2_8xf64 ("hypot", jbm_8xf64_hypot, hypot, hypot_dx, hypot_dy,
                      N_ELEMENTS (hypot_dx), pd[0], "%.17lg"))
    return 1;
  if (!check_2_8xf64 ("mod", jbm_8xf64_mod, fmod,
                      mod_dx, mod_dy, N_ELEMENTS (mod_dx), pd[0], "%.17lg"))
    return 1;
  if (!check_1_8xf64 ("cbrt", jbm_8xf64_cbrt, cbrt,
                      cbrt_dv, N_ELEMENTS (cbrt_dv), pd[0], "%.17lg"))
    return 1;
  if (!check_1_8xf64 ("exp2", jbm_8xf64_exp2, exp2,
                      exp2_dv, N_ELEMENTS (exp2_dv), pd[0], "%.17lg"))
    return 1;
  if (!check_1_8xf64 ("exp", jbm_8xf64_exp, exp,
                      exp_dv, N_ELEMENTS (exp_dv), pd[6], "%.17lg"))
    return 1;
  if (!check_1_8xf64 ("exp10", jbm_8xf64_exp10, exp10,
                      exp10_dv, N_ELEMENTS (exp10_dv), pd[7], "%.17lg"))
    return 1;
  if (!check_1_8xf64 ("expm1", jbm_8xf64_expm1, expm1,
                      expm1_dv, N_ELEMENTS (expm1_dv), pd[6], "%.17lg"))
    return 1;
  if (!check_1_8xf64 ("log2", jbm_8xf64_log2, log2,
                      log_dv, N_ELEMENTS (log_dv), pd[0], "%.17lg"))
    return 1;
  if (!check_1_8xf64 ("log", jbm_8xf64_log, log,
                      log_dv, N_ELEMENTS (log_dv), pd[0], "%.17lg"))
    return 1;
  if (!check_1_8xf64 ("log10", jbm_8xf64_log10, log10,
                      log_dv, N_ELEMENTS (log_dv), pd[0], "%.17lg"))
    return 1;
  if (!check_1_8xf64 ("log2p1", jbm_8xf64_log2p1, log2p1,
                      logp1_dv, N_ELEMENTS (logp1_dv), pd[0], "%.17lg"))
    return 1;
  if (!check_1_8xf64 ("log1p", jbm_8xf64_log1p, log1p,
                      logp1_dv, N_ELEMENTS (logp1_dv), pd[0], "%.17lg"))
    return 1;
  if (!check_1_8xf64 ("log10p1", jbm_8xf64_log10p1, log10p1,
                      logp1_dv, N_ELEMENTS (logp1_dv), pd[0], "%.17lg"))
    return 1;
  if (!check_2_8xf64 ("pow", jbm_8xf64_pow, pow,
                      pow_dx, pow_dy, N_ELEMENTS (pow_dx), pd[5], "%.17lg"))
    return 1;
  if (!check_1_8xf64 ("sin", jbm_8xf64_sin, sin,
                      trig_dv, N_ELEMENTS (trig_dv), pd[0], "%.17lg"))
    return 1;
  if (!check_1_8xf64 ("cos", jbm_8xf64_cos, cos,
                      trig_dv, N_ELEMENTS (trig_dv), pd[0], "%.17lg"))
    return 1;
  if (!check_1_8xf64 ("tan", jbm_8xf64_tan, tan,
                      tan_dv, N_ELEMENTS (tan_dv), pd[0], "%.17lg"))
    return 1;
  if (!check_1_8xf64 ("sin_sp", jbm_8xf64_sin, sin,
                      trig_dsp, N_ELEMENTS (trig_dsp), pd[0], "%.17lg"))
    return 1;
  if (!check_1_8xf64 ("cos_sp", jbm_8xf64_cos, cos,
                      trig_dsp, N_ELEMENTS (trig_dsp), pd[0], "%.17lg"))
    return 1;
  if (!check_1_8xf64 ("tan_sp", jbm_8xf64_tan, tan,
                      trig_dsp, N_ELEMENTS (trig_dsp), pd[0], "%.17lg"))
    return 1;
  if (!check_1_8xf64 ("atan", jbm_8xf64_atan, atan,
                      atan_dv, N_ELEMENTS (atan_dv), pd[0], "%.17lg"))
    return 1;
  if (!check_2_8xf64 ("atan2", jbm_8xf64_atan2, atan2, atan2_dy, atan2_dx,
                      N_ELEMENTS (atan2_dy), pd[0], "%.17lg"))
    return 1;
  if (!check_1_8xf64 ("asin", jbm_8xf64_asin, asin,
                      arc_dv, N_ELEMENTS (arc_dv), pd[0], "%.17lg"))
    return 1;
  if (!check_1_8xf64 ("acos", jbm_8xf64_acos, acos,
                      arc_dv, N_ELEMENTS (arc_dv), pd[0], "%.17lg"))
    return 1;
  if (!check_1_8xf64 ("sinh", jbm_8xf64_sinh, sinh,
                      hyp_dv, N_ELEMENTS (hyp_dv), pd[6], "%.17lg"))
    return 1;
  if (!check_1_8xf64 ("cosh", jbm_8xf64_cosh, cosh,
                      hyp_dv, N_ELEMENTS (hyp_dv), pd[6], "%.17lg"))
    return 1;
  if (!check_1_8xf64 ("tanh", jbm_8xf64_tanh, tanh,
                      hyp_dv, N_ELEMENTS (hyp_dv), pd[0], "%.17lg"))
    return 1;
  if (!check_1_8xf64 ("asinh", jbm_8xf64_asinh, asinh,
                      asinh_dv, N_ELEMENTS (asinh_dv), pd[0], "%.17lg"))
    return 1;
  if (!check_1_8xf64 ("acosh", jbm_8xf64_acosh, acosh,
                      acosh_dv, N_ELEMENTS (acosh_dv), pd[0], "%.17lg"))
    return 1;
  if (!check_1_8xf64 ("atanh", jbm_8xf64_atanh, atanh,
                      atanh_dv, N_ELEMENTS (atanh_dv), pd[0], "%.17lg"))
    return 1;
  if (!check_1_8xf64 ("erf", jbm_8xf64_erf, erf,
                      erf_dv, N_ELEMENTS (erf_dv), pd[0], "%.17lg"))
    return 1;
  if (!check_1_8xf64 ("erfc", jbm_8xf64_erfc, erfc,
                      erf_dv, N_ELEMENTS (erf_dv), pd[0], "%.17lg"))
    return 1;

#endif

#if defined (__riscv_vector) || defined (__ARM_FEATURE_SVE2)
no_length_2:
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
