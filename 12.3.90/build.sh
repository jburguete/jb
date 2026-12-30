#!/bin/sh
if [ "$(uname -s)" = "OpenBSD" ]; then
	export AUTOCONF_VERSION=2.71
	export AUTOMAKE_VERSION=1.16
fi
if [ "$#" -ne 6 ]; then
	echo "The syntax is: ./build.sh A B C D E F"
	echo "A: 1 on native"
	echo "B: 1 on PGO"
	echo "C: JB precision (1-7)"
	echo "D: 3 on GTK3, 4 on GTK4, 0 without GUI"
	echo "E: 1 on GLFW, 2 on SDL, 3 on GtkGLArea"
	echo "F: 1 on strip"
	exit 1
fi
if [ "$1" = "1" ]; then
	a1="--with-native"
fi
if [ "$2" = "1" ]; then
	a2="--with-pgo"
fi
case "$3" in
	1|2|3|4|5|6|7)
		a3="--with-precision=$3"
		;;
	*)
		echo "Unknown option"
		exit 2
		;;
esac
case "$4" in
	3|4)
		a4="--with-gtk=$4"
		case "$5" in
			1) a5="--with-glfw" ;;
			2) a5="--with-sdl" ;;
			3) a5="--with-gtkglarea" ;;
			*)
				echo "Unknown option"
				exit 2
				;;
		esac
		;;
	0)
		;;
	*)
		echo "Unknown option"
		exit 2
		;;
esac
if [ "$6" = "1" ]; then
	a6="strip"
fi
aclocal
autoheader
autoconf
automake --add-missing
set -e
./configure $a1 $a2 $a3 $a4 $a5
if command -v gmake >/dev/null 2>&1; then
	gmake $a6
else
	make $a6
fi
