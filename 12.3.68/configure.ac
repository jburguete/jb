# Header
AC_PREREQ([2.69])
AC_INIT([jb],[12.3.28],[https://github.com/jburguete/jb])

# Checks for operative systems
AC_CANONICAL_HOST
AM_INIT_AUTOMAKE
AC_MSG_NOTICE([Build: $build])
AC_MSG_NOTICE([Host: $host])
AC_MSG_NOTICE([CPU: $host_cpu])
win=0
win32=0
mac=0
haiku=0
if test $host = "x86_64-w64-mingw32"; then
    AC_MSG_NOTICE([Microsoft Windows 64 bits + MinGW])
    win=1
elif test $host = "i686-w64-mingw32"; then
    AC_MSG_NOTICE([Microsoft Windows 32 bits + MinGW])
    win=1
    win32=1
elif test $host = "x86_64-pc-cygwin"; then
    AC_MSG_NOTICE([Microsoft Windows 64 bits + Cygwin])
    win=1
elif test $host = "i686-pc-cygwin"; then
    AC_MSG_NOTICE([Microsoft Windows 32 bits + Cygwin])
    win=1
    win32=1
elif test `uname -s` = "Darwin"; then
    AC_MSG_NOTICE([MacOS])
    AC_MSG_NOTICE([Remember:])
    AC_MSG_NOTICE("echo 'export PATH=''/usr/local/opt/llvm/bin:$PATH''' >> ./zshrc")
    LDFLAGS="$LDFLAGS -L/usr/local/opt/llvm/lib -L/System/Library/Frameworks -framework OpenGL"
    CPPFLAGS="$CPPFLAGS -I/usr/local/opt/llvm/include"
    mac=1
elif test `uname -s` = "FreeBSD"; then
    AC_MSG_NOTICE([FreeBSD])
    LDFLAGS="$LDFLAGS -L/usr/local/lib"
elif test `uname -s` = "NetBSD"; then
    AC_MSG_NOTICE([NetBSD])
    LDFLAGS="$LDFLAGS -L/usr/pkg/lib -L/usr/X11R7/lib"
    CPPFLAGS="$CPPFLAGS -I/usr/X11R7/include"
elif test `uname -s` = "OpenBSD"; then
    AC_MSG_NOTICE([OpenBSD])
    LDFLAGS="$LDFLAGS -L/usr/X11R6/lib"
    CPPFLAGS="$CPPFLAGS -I/usr/X11R6/include"
elif test `uname -s` = "DragonFly"; then
    AC_MSG_NOTICE([DragonFly BSD])
    LDFLAGS="$LDFLAGS -L/usr/local/lib"
    CPPFLAGS="$CPPFLAGS -I/usr/local/include"
elif test `uname -s` = "SunOS"; then
    AC_MSG_NOTICE([SunOS])
    AC_SUBST(gnu, [/usr/gnu/bin/])
elif test `uname -s` = "Haiku"; then
    AC_MSG_NOTICE([Haiku])
    haiku=1
fi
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
PKG_CHECK_MODULES([GTOP], [libgtop-2.0], AC_DEFINE([HAVE_GTOP], [1]),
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
            AC_DEFINE([HAVE_VULKAN], [1])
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
AC_CHECK_HEADER([sys/sysinfo.h], AC_DEFINE([HAVE_SYSINFO], [1]))
AC_CHECK_HEADER([quadmath.h], AC_DEFINE([HAVE_QUADMATH], [1]))

# Checks for typedefs, structures, and compiler characteristics.
AC_C_INLINE
AC_TYPE_SIZE_T

# Checks for library functions
AC_CHECK_FUNC([exp10], AC_DEFINE([HAVE_EXP10], [1]))
AC_CHECK_FUNC([fmemopen], AC_DEFINE([HAVE_FMEMOPEN], [1]))
AC_CHECK_FUNC([get_nprocs], AC_DEFINE([HAVE_GET_NPROCS], [1]))
AC_CHECK_FUNC([aligned_alloc], AC_DEFINE([HAVE_ALIGNED_ALLOC], [1]))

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
            AC_DEFINE([HAVE_VMVNQ_U64], [1])],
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
            AC_DEFINE([HAVE_LSX_VFSCALEB], [1])],
            [AC_MSG_RESULT([no])])
        AC_MSG_CHECKING([for __lasx_xvfscaleb_s intrinsic])
        AC_LINK_IFELSE([AC_LANG_PROGRAM(
            [[#include <lasxintrin.h>]],
            [[__m256 x = {0}; __m256i e = {0};
              __m256 r = __lasx_xvfscaleb_s (x, e);
              return (int) r[0];]])],
            [AC_MSG_RESULT([yes])
            AC_DEFINE([HAVE_LASX_XVFSCALEB], [1])],
            [AC_MSG_RESULT([no])])
    ]
)

# Check for font
if test "x$gtk" = "x1"; then
    AC_MSG_NOTICE([Searching fixed-width font...])
    font=""
    if command -v fc-match >/dev/null 2>&1; then
        for family in "Liberation Mono" "DejaVu Sans Mono"; do
            candidate=`fc-match -f '%{file}' "$family" 2>/dev/null`
            case "$candidate" in
                *LiberationMono*|*DejaVuSansMono*)
                    if test -f "$candidate"; then
                        font="$candidate"
                        break
                    fi
                    ;;
            esac
        done
    fi
    if test "x$font" = "x"; then
        if test "x$win" = "x1"; then
            dirs="/ucrt64/share/fonts"
        elif test "x$mac" = "x1"; then
            dirs="/opt/local/share/fonts /Library/Fonts"
        elif test "x$haiku" = "x1"; then
            dirs="/boot/system/data/fonts /boot/home/config/non-packaged/data/fonts"
        else
            dirs="/usr/share/fonts /usr/local/share/fonts /opt/local/share/fonts"
        fi
        for pattern in "LiberationMono-Regular.[ot]tf" "DejaVuSansMono.ttf"; do
            for d in $dirs; do
                if test -d "$d"; then
                    font=`find "$d" -type f -name "$pattern" 2>/dev/null | head -n 1`
                    test "x$font" != "x" && break 2
                fi
            done
        done
    fi
    if test "x$font" = "x"; then
        AC_MSG_ERROR([LiberationMono or DejaVuSansMono font not found])
    fi
    AC_MSG_NOTICE([Font: $font])
    AC_SUBST(FONT, "-DFONT=\\\"$font\\\"")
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
        DOXYGEN_PREDEFINED="__SSE4_2__=1 __AVX2__=1 JBM_AVX512=1"
        DOXYGEN_EXCLUDE="src/math_neon.h src/math_sve.h src/math_riscv.h src/math_loong.h"
    ],
    [aarch64*|arm64*],
    [
        DOXYGEN_PREDEFINED="__ARM_NEON=1"
        DOXYGEN_EXCLUDE="src/math_sse.h src/math_avx.h src/math_avx512.h src/math_sve.h src/math_riscv.h src/math_loong.h"
    ],
    [riscv64*],
    [
        DOXYGEN_PREDEFINED="__riscv_vector=1"
        DOXYGEN_EXCLUDE="src/math_sse.h src/math_avx.h src/math_avx512.h src/math_neon.h src/math_sve.h src/math_loong.h"
    ],
    [loongarch64*],
    [
        DOXYGEN_PREDEFINED="__loongarch_sx=1 __loongarch_asx=1"
        DOXYGEN_EXCLUDE="src/math_sse.h src/math_avx.h src/math_avx512.h src/math_neon.h src/math_sve.h src/math_riscv.h"
    ],
    [AC_MSG_ERROR([Unsupported architecture: $host_cpu])]
)
AC_SUBST([DOXYGEN])
AC_SUBST([DOXYGEN_PREDEFINED])
AC_SUBST([DOXYGEN_EXCLUDE])

# Final output
AC_CONFIG_HEADERS([src/config.h])
AC_CONFIG_FILES([Makefile Doxyfile])
AC_OUTPUT
