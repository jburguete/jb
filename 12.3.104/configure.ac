# Header
AC_PREREQ([2.69])
AC_INIT([jb],[12.3.96],[https://github.com/jburguete/jb])

# Checks for operative systems
AC_CANONICAL_HOST
AM_INIT_AUTOMAKE
AC_MSG_NOTICE([Build: $build])
AC_MSG_NOTICE([Host: $host])
AC_MSG_NOTICE([CPU: $host_cpu])
AC_MSG_NOTICE([Host OS: $host_os])
font_path="/usr/share"
win=0
mac=0
haiku=0
case $host_os in
    *freebsd* | *openbsd* | *dragonfly*)
        font_path="/usr/local/share"
        ;;
    *netbsd*)
        font_path="/usr/pkg/share"
        ;;
    *solaris*)
        LDFLAGS_RELEASE="-s"
        AC_SUBST(gnu, [/usr/gnu/bin/])
        ;;
    *darwin*)
        DARWIN_FRAMEWORKS="-framework OpenGL -framework Cocoa"
        LDFLAGS_RELEASE="-Wl,-dead_strip -Wl,-x -Wl,-S"
        font_path="/opt/local/share/fonts"
        mac=1
        ;;
    *haiku*)
        font_path="/boot/system/data/fonts"
        haiku=1
        ;;
    *mingw*)
        font_path="/ucrt64/share/fonts"
        win=1
        ;;
    *)
        ;;
esac
if test $mac = 0; then
    AC_SUBST(RPATH, [-rpath=])
    AC_SUBST(BIN, [bin/])
    AC_SUBST(BINPGO, [binpgo/])
    AC_SUBST(TEST_DATA_FILE, [../test_data])
    AC_SUBST(LOGO_FILE, [../test.png])
    AC_SUBST(STRIP, [strip])
else
    AC_SUBST(RPATH, [-rpath,])
    AC_SUBST(BIN, [./])
    AC_SUBST(BINPGO, [./])
    AC_SUBST(TEST_DATA_FILE, [./test_data])
    AC_SUBST(LOGO_FILE, [./test.png])
    AC_SUBST(STRIP, ["strip -x"])
fi

# Checks for programs
AC_PROG_CC([gcc-16 gcc16 gcc-15 gcc15 gcc-14 gcc14 gcc-13 gcc13 egcc gcc clang])
AC_MSG_NOTICE([Compiler: $CC])
$CC -v
AC_PROG_LN_S
AC_PROG_MAKE_SET
AC_LANG([C])
PKG_PROG_PKG_CONFIG
if test "`command -v gmake`"; then
    AC_SUBST(MAKE, [gmake])
else
    AC_SUBST(MAKE, [make])
fi
if test $win = 1; then
    AC_SUBST(SO, [.dll])
    AC_SUBST(EXE, [.exe])
else
    AC_SUBST(SO, [.so])
fi
if test $CC = "clang"; then
    AC_CHECK_PROGS([LLVM_PROFDATA], [llvm-profdata], 0)
    if test $LLVM_PROFDATA = 0; then
              AC_MSG_ERROR([No llvm-profdata])
    fi
    AC_MSG_NOTICE([llvm-profdata: $LLVM_PROFDATA])
fi
AC_CHECK_PROGS([DOXYGEN], [doxygen])

# Checks for compiler flags
compiler=$CC

# Checking -march=native compiler flag
AC_ARG_WITH([native], AS_HELP_STRING([--with-native],
    [Build using -march=native compiler flag]))
if test "x$with_native" = "xyes"; then
    AC_MSG_NOTICE([Machine: $host_cpu])
    case $host_cpu in
        riscv64)
            CANDIDATE_FLAGS="-march=rv64gcv -mabi=lp64d -mcmodel=medany -mtune=sifive-u74";;
        *)
            CANDIDATE_FLAGS="-march=native";;
    esac
    for flag in $CANDIDATE_FLAGS; do
            AX_CHECK_COMPILE_FLAG([$flag], [CFLAGS="$CFLAGS $flag"],
                [AC_MSG_WARN([Compiler doesn't support $flag])])
    done
    CC="$CC $CFLAGS"
    AC_LINK_IFELSE([AC_LANG_PROGRAM([[]], [[]])], [arch=1], [arch=0])
    CC=$compiler
    if test $arch = 0; then
        AC_MSG_NOTICE([checking for -march=native... no])
    else
        AC_MSG_NOTICE([checking for -march=native... yes])
    fi
fi

# Checking -flto compiler flag
CC="$CC -flto"
lto=0
case $host_cpu in
riscv*) # LTO is not working in gcc 14-15 for RISCV
    ;;
*)
    AC_LINK_IFELSE([AC_LANG_PROGRAM([[]], [[]])], [lto=1])
    ;;
esac
CC=$compiler
if test $lto = 0; then
    AC_MSG_NOTICE([checking for -flto... no])
else
    AC_MSG_NOTICE([checking for -flto... yes])
    AC_SUBST(LTO, "-flto")
fi

# Checking PGO optimiztion
AC_ARG_WITH([pgo], AS_HELP_STRING([--with-pgo], [Build using PGO]))
pgo=0
if test "x$with_pgo" = "xyes"; then
    CC="$CC -fprofile-generate"
    AC_LINK_IFELSE([AC_LANG_PROGRAM([[]], [[]])], [pgo=1])
    CC=$compiler
    if test $pgo = 0; then
        CC="$CC -fprofile-instr-generate"
        AC_LINK_IFELSE([AC_LANG_PROGRAM([[]], [[]])], [pgo=1])
        CC=$compiler
    fi
fi
if test $pgo = 0; then
        AC_MSG_NOTICE("checking for PGO... no")
else
        AC_MSG_NOTICE("checking for PGO... yes")
fi
AC_SUBST(PGO, [$pgo])

# Checks for libraries
AC_SEARCH_LIBS([fmaxl], [m])
AC_SEARCH_LIBS([textdomain], [intl])
PKG_CHECK_MODULES([XML], [libxml-2.0])
PKG_CHECK_MODULES([GLIB], [glib-2.0])
PKG_CHECK_MODULES([GTHREAD], [gthread-2.0])
PKG_CHECK_MODULES([JSON], [json-glib-1.0])
PKG_CHECK_MODULES([GTOP], [libgtop-2.0],
    AC_DEFINE([HAVE_GTOP], [1], [Define if libgtop is available]),
    AC_MSG_NOTICE([No libgtop]))
PKG_CHECK_MODULES([GSL], [gsl])

# Checks for GTK interface
AC_ARG_WITH([gtk], AS_HELP_STRING([--with-gtk],
    [Build using a version of GTK (3 (--with-gtk=3) or 4 (--with-gtk=4))]))
gtk4=0
gtk3=0
gtk=0
if test "x$with_gtk" = "x4"; then
    PKG_CHECK_MODULES([GTK], [gtk4], [gtk4=1], [gtk4=0])
    gtk3=1
elif test "x$with_gtk" = "x3"; then
    gtk3=1
fi
if test $gtk4 = 1; then
    AC_SUBST(JBW, [-DJBW=2])
    gtk=1
elif test $gtk3 = 1; then
    PKG_CHECK_MODULES([GTK], [gtk+-3.0],
        [AC_MSG_NOTICE([With GTK])],
        [AC_MSG_NOTICE([Without GTK])])
    AC_SUBST(JBW, [-DJBW=2])
    gtk=1
else
    AC_SUBST(JBW, [-DJBW=1])
fi

# Checks for graphic interface
if test $gtk = 1; then
    AC_SEARCH_LIBS([glViewport], [GL opengl32], 
        AC_MSG_NOTICE([OpenGL OK]),
        AC_MSG_ERROR([OpenGL not found]))
    PKG_CHECK_MODULES([PNG], [libpng])
    PKG_CHECK_MODULES([FREETYPE], [freetype2])
    if test $haiku = 1; then
        AC_MSG_NOTICE([Haiku])
        AC_SUBST(GLEW_LIBS, "-lGLEW -lGLU")
    else
        PKG_CHECK_MODULES([GLEW], [glew])
    fi
    AC_ARG_WITH([vulkan],
        AS_HELP_STRING([--with-vulkan],
            [Build graphic window with Vulkan support]))
    if test "x$with_vulkan" = "xyes"; then
        PKG_CHECK_MODULES([VULKAN], [vulkan],
            AC_DEFINE([HAVE_VULKAN], [1], [Define if Vulkan is available])
            AC_SUBST(VULKAN, "1"),
            AC_MSG_NOTICE([No vulkan])
            AC_SUBST(VULKAN, "0"))
    fi
    AC_SUBST(EXEBIN,
        "\$(exebin) \$(exe) \$(testsbin) \$(tests) \$(shaders)")
    AC_SUBST(LIB_FILES, "\$(exebin) \$(exe)")
    AC_SUBST(EXE_FILES, "\$(testsbin) \$(tests)")
else
    AC_SUBST(EXEBIN, "\$(exebin) \$(testsbin)")
    AC_SUBST(LIB_FILES, "\$(exebin)")
    AC_SUBST(EXE_FILES, "\$(testsbin)")
fi

# Checks for GtkGLArea, GLFW or SDL to draw the graphic window
if test $gtk = 1; then
    AC_ARG_WITH([gtkglarea],
        AS_HELP_STRING([--with-gtkglarea],
            [Build graphic window with GtkGLArea]))
    AC_ARG_WITH([glfw],
        AS_HELP_STRING([--with-glfw], [Build graphic window with GLFW]))
    AC_ARG_WITH([sdl],
        AS_HELP_STRING([--with-sdl], [Build graphic window with SDL]))
    if test "x$with_glfw" = "xyes"; then
        AC_SUBST(GRAPHIC, "-DHAVE_GLFW=1")
        PKG_CHECK_MODULES([GLFW], [glfw3])
    elif test "x$with_sdl" = "xyes"; then
        AC_SUBST(GRAPHIC, "-DHAVE_SDL=1")
        PKG_CHECK_MODULES([SDL], [sdl2])
    else
        AC_SUBST(GRAPHIC, "-DHAVE_GTKGLAREA=1")
    fi
fi

# Checks for header files
AC_CHECK_HEADERS([stdlib.h string.h unistd.h],,
    AC_MSG_ERROR([Missing standard headers]))
AC_CHECK_HEADER([sys/sysinfo.h],
    AC_DEFINE([HAVE_SYSINFO], [1], [Define if sys/sysinfo.h is available]))
AC_CHECK_HEADER([quadmath.h],
    AC_DEFINE([HAVE_QUADMATH], [1], [Define if quadmath.h is available]))

# Checks for typedefs, structures, and compiler characteristics.
AC_C_INLINE
AC_TYPE_SIZE_T

# Checks for library functions
AC_CHECK_FUNC([exp10],
    AC_DEFINE([HAVE_EXP10], [1], [Define if exp10 is available]))
AC_CHECK_FUNC([fmemopen],
    AC_DEFINE([HAVE_FMEMOPEN], [1], [Define if fmemopen is available]))
AC_CHECK_FUNC([get_nprocs],
    AC_DEFINE([HAVE_GET_NPROCS], [1], [Define if get_nprocs is available]))
AC_CHECK_FUNC([aligned_alloc],
    AC_DEFINE([HAVE_ALIGNED_ALLOC], [1],
        [Define if aligned_alloc is available]))

# Check for intrinsics
AS_CASE([$host_cpu],
    [aarch64*|arm64*],
    [
        AC_MSG_CHECKING([for vmvnq_u64 intrinsic])
        AC_COMPILE_IFELSE([AC_LANG_PROGRAM(
            [[#include <arm_neon.h>]],
            [[uint64x2_t a = vdupq_n_u64 (0);
              uint64x2_t b = vmvnq_u64 (a);
              (void) b;]])],
            [AC_MSG_RESULT([yes])
            AC_DEFINE([HAVE_VMVNQ_U64], [1],
                [Define if vmvnq_u64 is available])],
            [AC_MSG_RESULT([no])])
    ],
    [loongarch64*],
    [
        AC_MSG_CHECKING([for __lsx_vfscaleb_s intrinsic])
        AC_LINK_IFELSE([AC_LANG_PROGRAM(
            [[#include <lsxintrin.h>]],
            [[__m128 x = {0}; __m128i e = {0};
              __m128 r = __lsx_vfscaleb_s (x, e);
              return (int) r[0];]])],
            [AC_MSG_RESULT([yes])
            AC_DEFINE([HAVE_LSX_VFSCALEB], [1],
                [Define if __lsx_vfscaleb_s is available])],
            [AC_MSG_RESULT([no])])
        AC_MSG_CHECKING([for __lasx_xvfscaleb_s intrinsic])
        AC_LINK_IFELSE([AC_LANG_PROGRAM(
            [[#include <lasxintrin.h>]],
            [[__m256 x = {0}; __m256i e = {0};
              __m256 r = __lasx_xvfscaleb_s (x, e);
              return (int) r[0];]])],
            [AC_MSG_RESULT([yes])
            AC_DEFINE([HAVE_LASX_XVFSCALEB], [1],
                [Define if __lasx_xvfscaleb_s is available])],
            [AC_MSG_RESULT([no])])
    ]
)

# Check for font
if test "x$gtk" = "x1"; then
    AC_MSG_NOTICE([Searching font in $font_path...])
    font=`find -L "$font_path" -type f -name "LiberationMono-Regular.[ot]tf" 2>/dev/null | head -n 1`
    if test "x$font" = "x"; then
        font=`find -L "$font_path" -type f -name "DejaVuSansMono.ttf" 2>/dev/null | head -n 1`
        if test "x$font" = "x"; then
            AC_MSG_ERROR([LiberationMono or DejaVuSansMono font not found in $font_path])
        fi
    fi
    AC_MSG_NOTICE([Font: $font])
    AC_SUBST([FONT], ["-DFONT=\\\"$font\\\""])
fi

# Set precision
AC_ARG_WITH([precision], AS_HELP_STRING([--with-precision],
    [Build with precision degree (1-5), default=2]))
if test "x$with_precision" = "x1"; then
    AC_SUBST(PRECISION, "-DJBM_PRECISION=1")
    AC_SUBST(SUFFIX, [-1])
elif test "x$with_precision" = "x3"; then
    AC_SUBST(PRECISION, "-DJBM_PRECISION=3")
    AC_SUBST(SUFFIX, [-3])
elif test "x$with_precision" = "x4"; then
    AC_SUBST(PRECISION, "-DJBM_PRECISION=4")
    AC_SUBST(SUFFIX, [-4])
elif test "x$with_precision" = "x5"; then
    AC_SUBST(PRECISION, "-DJBM_PRECISION=5")
    AC_SUBST(SUFFIX, [-5])
elif test "x$with_precision" = "x6"; then
    AC_SUBST(PRECISION, "-DJBM_PRECISION=6")
    AC_SUBST(SUFFIX, [-6])
    AC_SUBST(QUADMATH_CFLAGS, [])
    AC_SUBST(QUADMATH_LIBS, [-lquadmath])
elif test "x$with_precision" = "x7"; then
    AC_SUBST(PRECISION, "-DJBM_PRECISION=7")
    AC_SUBST(SUFFIX, [-7])
    AC_SUBST(QUADMATH_CFLAGS, [])
    AC_SUBST(QUADMATH_LIBS, [-lquadmath])
else
    AC_SUBST(PRECISION, "-DJBM_PRECISION=2")
    AC_SUBST(SUFFIX, [-2])
fi

# Detect Doxygen and CPU
AS_CASE([$host_cpu],
    [x86_64*|amd64*],
    [
        JBM_HEADERS="\$(SRC)math_sse.h \$(SRC)math_avx.h \$(SRC)math_avx512.h" 
        DOXYGEN_PREDEFINED="__FMA__=1 __SSE4_2__=1 __AVX2__=1 JBM_AVX512=1"
        DOXYGEN_EXCLUDE="src/math_neon.h src/math_sve.h src/math_riscv.h src/math_loong.h"
    ],
    [aarch64*|arm64*],
    [
        JBM_HEADERS="\$(SRC)math_neon.h \$(SRC)math_sve.h" 
        DOXYGEN_PREDEFINED="__ARM_NEON=1"
        DOXYGEN_EXCLUDE="src/math_sse.h src/math_avx.h src/math_avx512.h src/math_sve.h src/math_riscv.h src/math_loong.h"
    ],
    [riscv64*],
    [
        JBM_HEADERS="\$(SRC)math_riscv.h" 
        DOXYGEN_PREDEFINED="__riscv_vector=1"
        DOXYGEN_EXCLUDE="src/math_sse.h src/math_avx.h src/math_avx512.h src/math_neon.h src/math_sve.h src/math_loong.h"
    ],
    [loongarch64*],
    [
        JBM_HEADERS="\$(SRC)math_loong.h" 
        DOXYGEN_PREDEFINED="__loongarch_sx=1 __loongarch_asx=1"
        DOXYGEN_EXCLUDE="src/math_sse.h src/math_avx.h src/math_avx512.h src/math_neon.h src/math_sve.h src/math_riscv.h"
    ],
    [AC_MSG_ERROR([Unsupported architecture: $host_cpu])]
)
AC_SUBST([JBM_HEADERS])
AC_SUBST([DOXYGEN])
AC_SUBST([DOXYGEN_PREDEFINED])
AC_SUBST([DOXYGEN_EXCLUDE])

# Final output
AC_CONFIG_HEADERS([src/config.h])
AC_CONFIG_FILES([Makefile Doxyfile])
AC_OUTPUT
