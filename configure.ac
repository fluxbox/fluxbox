dnl Initialize autoconf and automake
AC_PREREQ([2.52])
AC_INIT([fluxbox],
	[1.3.7],
	[fluxbox-devel@lists.sourceforge.net], [],
	[http://fluxbox.org/])
AC_CONFIG_SRCDIR([src/fluxbox.cc])
AC_CONFIG_AUX_DIR([build-aux])
AC_CONFIG_MACRO_DIR([m4])
AC_USE_SYSTEM_EXTENSIONS
AM_INIT_AUTOMAKE([foreign 1.10 tar-pax dist-bzip2 subdir-objects])

dnl Determine default prefix
AS_IF([test "x$prefix" = "xNONE"], [prefix="$ac_default_prefix"])

AC_LANG([C++])
AX_CXX_COMPILE_STDCXX([14], [ext], [mandatory])

dnl Locate required external software
AC_PROG_CC
AC_PROG_CXX
AC_PROG_INSTALL
dnl the archiver goes through $(AR), so --enable-lto can swap in an LTO-aware
dnl one; automake < 1.11.2 lacks AM_PROG_AR and keeps a fixed "ar" instead
m4_ifdef([AM_PROG_AR], [AM_PROG_AR])
AC_PROG_RANLIB

AC_C_CONST
AC_C_INLINE

AC_TYPE_PID_T
AC_TYPE_SIZE_T
AC_STRUCT_TM

dnl Require pkg-config
m4_ifndef([PKG_PROG_PKG_CONFIG],
	[m4_fatal([Could not locate the pkg-config autoconf macros.  These are usually
located in /usr/share/aclocal/pkg.m4.  If your macros are in a different
location, try setting the environment variable
export ACLOCAL_PATH="/other/macro/dir"
before running ./autogen.sh or autoreconf again.])
])
PKG_PROG_PKG_CONFIG

dnl Check for sed
AC_CHECK_PROGS([regex_cmd], [sed])
AS_IF([test "x$regex_cmd" = "x"], [
	AC_MSG_ERROR([error. sed is required to build the data files.])
])

dnl Check for system header files
AC_HEADER_STDBOOL
AC_CHECK_HEADERS([ \
	ctype.h \
	dirent.h \
	errno.h \
	fcntl.h \
	langinfo.h \
	libgen.h \
	locale.h \
	math.h \
	nl_types.h \
	process.h \
	signal.h \
	stdarg.h \
	stdint.h \
	stdio.h \
	sys/param.h \
	sys/select.h \
	sys/signal.h \
	sys/stat.h \
	sys/time.h \
	sys/types.h \
	sys/wait.h \
	time.h \
	unistd.h \
])
AC_CHECK_HEADERS([ \
	cassert \
	cctype \
	cerrno \
	cmath \
	cstdarg \
	cstdint \
	cstdio \
	cstdlib \
	cstring \
	ctime \
])
AC_CHECK_HEADERS([sstream], [], [
	AC_CHECK_HEADERS([strstream], [], [
		AC_MSG_ERROR([Your libstdc++ doesn't have the sstream or strstream classes])
	])
])

dnl Check for existance of basename(), setlocale() and strftime()
AC_FUNC_CLOSEDIR_VOID
AC_FUNC_ERROR_AT_LINE
AC_FUNC_FORK
AC_FUNC_MALLOC
AC_FUNC_REALLOC
AC_FUNC_SELECT_ARGTYPES
AC_FUNC_STAT

AC_CHECK_FUNCS([basename], [], [
	AC_CHECK_LIB([gen], [basename], [LIBS="-lgen $LIBS"])
])
AC_CHECK_FUNCS([ \
	alarm \
	catclose \
	catgets \
	catopen \
	getpid \
	memset \
	mkdir \
	nl_langinfo \
	putenv \
	regcomp \
	select \
	setenv \
	setlocale \
	sigaction \
	snprintf \
	sqrt \
	strcasecmp \
	strcasestr \
	strchr \
	strstr \
	strtol \
	strtoul \
	sync \
	vsnprintf \
])

AC_SEARCH_LIBS([cos], [m])

dnl Windows requires the mingw-catgets library for the catgets function.
AC_SEARCH_LIBS([catgets], [catgets], [], [])

dnl The autoconf test for strftime is broken now (due to gcc 3.3 bug?):
dnl Gcc 3.3 testprog = ``extern "C" char strftime;'', build with g++ test.cc
dnl breaks with:
dnl   test.cc:1: error: nonnull argument with out-of-range operand number
dnl   (arg 1, operand 3)
AC_MSG_CHECKING([for strftime])

AC_COMPILE_IFELSE([
	AC_LANG_PROGRAM([#include <time.h>], [[
		char * s;
		time_t t = time(NULL);
		size_t x = strftime(s, 5, "%a", localtime(&t));
	]])
], [
	AC_DEFINE([HAVE_STRFTIME], [1], [Define to 1 if you have the 'strftime' function.])
	AC_MSG_RESULT([yes])
], [
	AC_MSG_RESULT([no])
])

AC_MSG_CHECKING([for clock_gettime])
AC_COMPILE_IFELSE([
	AC_LANG_PROGRAM([#include <time.h>], [[
		clock_gettime(CLOCK_MONOTONIC, 0);
		return 0;
	]])
], [
	AC_DEFINE([HAVE_CLOCK_GETTIME], [1], [Define to 1 if you have the 'clock_gettime' function.])
	AC_MSG_RESULT([yes])
	# *bsd has clock_gettime() in libc
	AC_CHECK_LIB([rt], [clock_gettime], [LIBS="-lrt $LIBS"])
], [
	AC_MSG_RESULT([no])
])

AC_MSG_CHECKING([for mach_absolute_time])
AC_COMPILE_IFELSE([
	AC_LANG_PROGRAM([#include <mach/mach_time.h>], [[
		mach_absolute_time();
		return 0;
	]])
], [
	AC_DEFINE([HAVE_MACH_ABSOLUTE_TIME], [1], [Define to 1 if you have the 'mach_absolute_time' function.])
	AC_MSG_RESULT([yes])
	#AC_CHECK_LIB([], [clock_gettime], [LIBS="-lrt $LIBS"])
], [
	AC_MSG_RESULT([no])
])

dnl iconv() is in libc on glibc and musl, in GNU libiconv elsewhere. libiconv's
dnl header renames the symbols, so the check has to include it.
AC_MSG_CHECKING([for library containing iconv_open])
fb_save_LIBS=$LIBS
fb_iconv=no
for fb_lib in "" -liconv; do
	LIBS="$fb_lib $fb_save_LIBS"
	AC_LINK_IFELSE([
		AC_LANG_PROGRAM([#include <iconv.h>], [[
			iconv_close(iconv_open("UTF-8", "ISO8859-1"));
		]])
	], [fb_iconv=${fb_lib:-none required}])
	AS_IF([test "x$fb_iconv" != xno], [break])
done
AC_MSG_RESULT([$fb_iconv])

AS_IF([test "x$fb_iconv" = xno], [
	LIBS=$fb_save_LIBS
], [
	AC_DEFINE([HAVE_ICONV], [1], [Define to 1 if you have the 'iconv' function.])

	dnl C++, because C only warns about the mismatching pointer type
	AC_LANG_PUSH([C++])
	AC_MSG_CHECKING([whether iconv takes a const input buffer])
	AC_COMPILE_IFELSE([
		AC_LANG_PROGRAM([#include <iconv.h>], [[
			size_t (*f)(iconv_t, const char **, size_t *, char **, size_t *) = iconv;
			(void)f;
		]])
	], [
		AC_DEFINE([HAVE_CONST_ICONV], [1], [Is second argument of iconv() is of type 'const char **' or 'char **'])
		AC_MSG_RESULT([yes])
	], [
		AC_MSG_RESULT([no])
	])
	AC_LANG_POP([C++])
])

dnl Check for networking libraries
AC_CHECK_LIB([nsl], [t_open], [LIBS="-lnsl $LIBS"])
AC_CHECK_LIB([socket], [socket], [LIBS="-lsocket $LIBS"])

#dnl Check for X headers and libraries
#AC_PATH_X
#AC_PATH_XTRA
#AS_IF([test x$no_x = "xyes"], [
#	AC_MSG_ERROR([Fluxbox requires the X Window System libraries and headers.])
#])

dnl Check for X11
PKG_CHECK_MODULES([X11], [ x11 ],
	[AC_DEFINE([HAVE_X11], [1], [Define if x11 is available]) have_x11=yes],
	[have_x11=no])
AM_CONDITIONAL([X11], [test "$have_x11" = "yes"], AC_MSG_ERROR([Could not find XOpenDisplay in -lX11.]))
AS_IF([test x$have_x11 = "xno"], [
	AC_MSG_ERROR([Fluxbox requires the X Window System libraries and headers.])
])

CXXFLAGS="$X11_CFLAGS $CXXFLAGS"
LIBS="$X11_LIBS $LIBS"

dnl Check for xpg4
AC_CHECK_LIB([xpg4], [setlocale], [LIBS="-lxpg4 $LIBS"])
AC_CHECK_PROGS([gencat_cmd], [gencat])
AS_IF([test "x$gencat_cmd" = "x"], [NLS=""], [])

dnl Check for Remember options
AC_MSG_CHECKING([whether to include remember functionality])
AC_ARG_ENABLE([remember],
	AS_HELP_STRING([--enable-remember],
		[include Remembering attributes (default=yes)]),
	[], [enable_remember=yes]
)
AC_MSG_RESULT([$enable_remember])
AS_IF([test "x$enable_remember" = "xyes"], [
	AC_DEFINE([REMEMBER], [1], [compile with remember])
])
AM_CONDITIONAL([REMEMBER_SRC], [test "x$enable_remember" = "xyes"])

dnl Check for regular expressions
AC_MSG_CHECKING([whether to have (POSIX) regular expression support])
AC_ARG_ENABLE([regexp],
	AS_HELP_STRING([--enable-regexp],
		[regular expression support (default=yes)]),
	[], [enable_regexp=yes]
)
AS_IF([test "x$enable_regexp" = "xyes"], [
	AC_EGREP_HEADER([regex_t], [regex.h], [
		AC_DEFINE([USE_REGEXP], [1], [Regular Expression support])
		AC_MSG_RESULT([yes])
		REGEXP_SRC=true
	], [
		AC_MSG_RESULT([no])
		REGEXP_SRC=false
	])
])
AM_CONDITIONAL([REGEXP_SRC], [test x$REGEXP_SRC = xtrue])

dnl Check for the Slit
AC_MSG_CHECKING([whether to include the Slit])
AC_ARG_ENABLE([slit],
	AS_HELP_STRING([--enable-slit],
		[include code for the Slit (default=yes)]),
	[], [enable_slit=yes]
)
AC_MSG_RESULT([$enable_slit])
AS_IF([test "x$enable_slit" = "xyes"], [
	AC_DEFINE([USE_SLIT], [1], [compile with slit])
])
AM_CONDITIONAL([SLIT_SRC], [test "x$enable_slit" = "xyes"])

dnl Check for Systemtray options
AC_MSG_CHECKING([whether to include SystemTray])
AC_ARG_ENABLE([systray],
	AS_HELP_STRING([--enable-systray],
		[include SystemTray (default=yes)]),
	[], [enable_systray=yes]
)
AC_MSG_RESULT([$enable_systray])
AS_IF([test "x$enable_systray" = "xyes"], [
	AC_DEFINE([USE_SYSTRAY], [1], [compile with systemtray])
])
AM_CONDITIONAL([SYSTRAY_SRC], [test "x$enable_systray" = "xyes"])

dnl Check for Toolbar options
AC_MSG_CHECKING([whether to include Toolbar])
AC_ARG_ENABLE([toolbar],
	AS_HELP_STRING([--enable-toolbar],
		[include Toolbar (default=yes)]),
	[], [enable_toolbar=yes]
)
AC_MSG_RESULT([$enable_toolbar])

AS_IF([test "x$enable_systray" = "xyes" -a "x$enable_toolbar" != "xyes"], [
	AC_MSG_RESULT([disabled toolbar, but enabled systray => reenable toolbar])
	AS_VAR_SET([enable_toolbar], [yes])
])
AS_IF([test "x$enable_toolbar" = "xyes"], [
	AC_DEFINE([USE_TOOLBAR], [1], [compile with toolbar])
])
AM_CONDITIONAL([TOOLBAR_SRC], [test "x$enable_toolbar" = "xyes"])

dnl Extended Window Manager Hints
AC_MSG_CHECKING([whether to support Extended Window Manager Hints])
AC_ARG_ENABLE([ewmh],
	AS_HELP_STRING([--enable-ewmh],
		[enable support for Extended Window Manager Hints (default=yes)]),
	[], [enable_ewmh=yes]
)
AC_MSG_RESULT([$enable_ewmh])
AS_IF([test "x$enable_ewmh" = "xyes"], [
	AC_DEFINE([USE_EWMH], [1], [use extened window manager hints])
])
AM_CONDITIONAL([EWMH], [test "x$enable_ewmh" = "xyes"])

dnl Check whether to include debugging code
DEBUG=""
AC_MSG_CHECKING([whether to include verbose debugging code])
AC_ARG_ENABLE([debug],
	AS_HELP_STRING([--enable-debug],
		[include verbose debugging code (default=no)]),
	[], [enable_debug=no]
)
AC_MSG_RESULT([$enable_debug])
AS_IF([test "x$enable_debug" = "xyes"], [DEBUG="-DDEBUG -Wall"])
AC_SUBST([DEBUG])
CXXFLAGS="$CXXFLAGS $DEBUG"

dnl Check whether to build test programs
AC_MSG_CHECKING([whether to build test programs])
AC_ARG_ENABLE([test],
	AS_HELP_STRING([--enable-test],
		[build programs used in testing fluxbox (default=no)]),
	[], [enable_test=no]
)
AC_MSG_RESULT([$enable_test])
AM_CONDITIONAL([TEST], [test "x$enable_test" = "xyes"])

dnl Check whether to precompile the common system headers (src/fbpch.hh).
dnl Opt-in: it saves about a third of a full build's CPU time with GCC, but
dnl needs ~110 MB in the build dir, and ccache only caches such compiles with
dnl sloppiness=pch_defines,time_macros. Written for GCC, which picks the
dnl matching variant from the directory fbpch.hh.gch/ (see Makefile.am).
AC_MSG_CHECKING([whether to use a precompiled header])
AC_ARG_ENABLE([pch],
	AS_HELP_STRING([--enable-pch],
		[precompile the common system headers for a faster build (GCC; default=no)]),
	[], [enable_pch=no]
)
AC_MSG_RESULT([$enable_pch])
AS_IF([test "x$enable_pch" = "xyes"], [
	AC_LANG_PUSH([C++])
	pch_save_CXXFLAGS=$CXXFLAGS
	CXXFLAGS="$CXXFLAGS -fpch-preprocess"
	AC_COMPILE_IFELSE([AC_LANG_PROGRAM([], [])], [],
		[AC_MSG_ERROR([--enable-pch: $CXX does not support -fpch-preprocess])])
	CXXFLAGS=$pch_save_CXXFLAGS
	AC_LANG_POP([C++])
])
AM_CONDITIONAL([ENABLE_PCH], [test "x$enable_pch" = "xyes"])

dnl Opt-in: link-time optimization lets the compiler inline and optimize
dnl across source files, e.g. the small FbTk::Geometry helpers called from
dnl other files. The static libraries then hold LTO objects, which only an
dnl LTO-aware archiver indexes: gcc-ar/gcc-ranlib, llvm-ar/llvm-ranlib, or an
dnl ar that loads the LTO plugin.
AC_MSG_CHECKING([whether to use link-time optimization])
AC_ARG_ENABLE([lto],
	AS_HELP_STRING([--enable-lto],
		[optimize across source files at link time (default=no)]),
	[], [enable_lto=no]
)
AC_MSG_RESULT([$enable_lto])
AS_IF([test "x$enable_lto" = "xyes"], [
	AC_LANG_PUSH([C++])
	lto_save_CXXFLAGS=$CXXFLAGS
	lto_save_LDFLAGS=$LDFLAGS
	lto_flag=""
	for lto_try in -flto=auto -flto; do
		CXXFLAGS="$lto_save_CXXFLAGS $lto_try"
		LDFLAGS="$lto_save_LDFLAGS $lto_try"
		AC_LINK_IFELSE([AC_LANG_PROGRAM([], [])], [lto_flag=$lto_try])
		AS_IF([test -n "$lto_flag"], [break])
	done
	CXXFLAGS=$lto_save_CXXFLAGS
	LDFLAGS=$lto_save_LDFLAGS
	AC_LANG_POP([C++])
	AS_IF([test -z "$lto_flag"],
		[AC_MSG_ERROR([--enable-lto: $CXX accepts neither -flto=auto nor -flto])])
	AC_MSG_NOTICE([link-time optimization flag: $lto_flag])

	dnl Whether an archiver indexes LTO objects can't be told from its name:
	dnl environments preset AR=ar, and a plain ar may load the LTO plugin on
	dnl its own. So archive an LTO object and link against it, first with the
	dnl AR/RANLIB found above, then with the LTO-aware tools.
	AS_IF([$CXX --version 2>/dev/null | grep -i clang >/dev/null],
		[lto_tools="llvm gcc"], [lto_tools="gcc llvm"])
	lto_pairs="$AR:$RANLIB"
	for lto_t in $lto_tools; do
		AS_IF([test -n "$ac_tool_prefix"],
			[lto_pairs="$lto_pairs ${ac_tool_prefix}$lto_t-ar:${ac_tool_prefix}$lto_t-ranlib"])
		lto_pairs="$lto_pairs $lto_t-ar:$lto_t-ranlib"
	done

	dnl from here on the flag stays, for the probe and for the build
	AC_LANG_PUSH([C++])
	CXXFLAGS="$lto_save_CXXFLAGS $lto_flag"
	LDFLAGS="$lto_save_LDFLAGS $lto_flag"
	lto_save_LIBS=$LIBS
	lto_archiver=""
	rm -f conftest_lto.$ac_objext
	AC_COMPILE_IFELSE([AC_LANG_SOURCE([[int fb_lto_probe() { return 0; }]])],
		[mv conftest.$ac_objext conftest_lto.$ac_objext])
	AS_IF([test -f conftest_lto.$ac_objext], [
		for lto_pair in $lto_pairs; do
			lto_try_ar=${lto_pair%%:*}
			lto_try_ranlib=${lto_pair#*:}
			AS_IF([test -z "$lto_try_ar" || test -z "$lto_try_ranlib"], [continue])
			AC_MSG_CHECKING([whether $lto_try_ar and $lto_try_ranlib handle LTO objects])
			lto_ok=no
			rm -f libconftest_lto.a
			AS_IF([$lto_try_ar cr libconftest_lto.a conftest_lto.$ac_objext >&AS_MESSAGE_LOG_FD 2>&1 &&
				$lto_try_ranlib libconftest_lto.a >&AS_MESSAGE_LOG_FD 2>&1], [
				LIBS="libconftest_lto.a $lto_save_LIBS"
				AC_LINK_IFELSE([AC_LANG_PROGRAM([[int fb_lto_probe();]],
					[[return fb_lto_probe();]])], [lto_ok=yes])
				LIBS=$lto_save_LIBS
			])
			AC_MSG_RESULT([$lto_ok])
			AS_IF([test "x$lto_ok" = "xyes"], [
				lto_archiver=$lto_try_ar
				AR=$lto_try_ar
				RANLIB=$lto_try_ranlib
				break
			])
		done
	])
	rm -f conftest_lto.$ac_objext libconftest_lto.a
	LIBS=$lto_save_LIBS
	AC_LANG_POP([C++])
	AS_IF([test -z "$lto_archiver"],
		[AC_MSG_ERROR([--enable-lto: no archiver/ranlib pair links LTO objects (tried $lto_pairs); set AR= and RANLIB= to LTO-aware tools])])
])

dnl Check whether to include native language support (i18n)
AC_MSG_CHECKING([whether to include NLS support])
AC_ARG_ENABLE([nls],
	AS_HELP_STRING([--enable-nls],
		[include native language support (default=yes)]),
	[], [enable_nls=yes]
)
AC_MSG_RESULT([$enable_nls])
AS_IF([test "x$enable_nls" = "xyes"], [
	AC_DEFINE([NLS], [1], [Native language support])
	NLS="-DNLS"
], [])
AC_SUBST([NLS])

dnl Check for new timed pixmap cache
AC_MSG_CHECKING([whether to use a timed pixmap cache])
AC_ARG_ENABLE([timedcache],
	AS_HELP_STRING([--enable-timedcache],
		[use new timed pixmap cache (default=yes)]),
	[], [enable_timedcache=yes]
)
AC_MSG_RESULT([$enable_timedcache])
AS_IF([test "x$enable_timedcache" = "xyes"], [
	AC_DEFINE([TIMEDCACHE], [1], [timed cache])
])

dnl Check for UTF-8 support
AC_MSG_CHECKING([whether to have XMB (multibyte font, utf-8) support])
AC_ARG_ENABLE([xmb],
	AS_HELP_STRING([--enable-xmb],
		[XMB (multibyte font, utf-8) support (default=yes)]),
	[], [enable_xmb=yes]
)
AC_MSG_RESULT([$enable_xmb])
AS_IF([test "x$enable_xmb" = "xyes"], [
	AC_DEFINE([USE_XMB], [1], [multibyte support])
])
AM_CONDITIONAL([MULTIBYTE], [test "x$enable_xmb" = "xyes"])

dnl Check for imlib2
have_imlib2=no
AC_ARG_ENABLE([imlib2], AS_HELP_STRING([--disable-imlib2], [disable imlib2 support]))
AS_IF([test "x$enable_imlib2" != "xno"], [
	PKG_CHECK_MODULES([IMLIB2], [ imlib2 >= 1.0.0 ],
		[AC_DEFINE([HAVE_IMLIB2], [1], [Define if imlib2 is available]) have_imlib2=yes], [have_imlib2=no])
	AS_IF([test "x$have_imlib2" = xno -a "x$enable_imlib2" = xyes], [
		AC_MSG_ERROR([*** imlib2 support requested but libraries not found])
	])
])
AM_CONDITIONAL([IMLIB2], [test "$have_imlib2" = "yes"])

dnl Check for X fonts
have_xft=no
AC_ARG_ENABLE([xft], AS_HELP_STRING([--disable-xft], [disable xft support]))
AS_IF([test "x$enable_xft" != "xno"], [
	PKG_CHECK_MODULES([XFT], [ xft ],
		[AC_DEFINE([USE_XFT], [1], [Define if xft is available]) have_xft=yes], [have_xft=no])
	AS_IF([test "x$have_xft" = xno -a "x$enable_xft" = xyes], [
		AC_MSG_ERROR([*** xft support requested but libraries not found])
	])
])
AM_CONDITIONAL([XFT], [test "$have_xft" = "yes"])
AS_IF([test "$have_xft" = "yes"], [
	AC_CHECK_LIB([Xft], [XftDrawStringUtf8], [have_utf8=yes], [have_utf8=no])
	AS_IF([test "$have_utf8" = yes], [
		AC_DEFINE([HAVE_XFT_UTF8_STRING], [1], [Define if you have XftDrawStringUtf8])
	])
	PKG_CHECK_MODULES([FONTCONFIG], [ fontconfig ], [], AC_MSG_ERROR([Could not find -lfontconfig.]))
])

dnl Check for freetype
have_freetype2=no
AC_ARG_ENABLE([freetype2], AS_HELP_STRING([--disable-freetype2], [disable freetype2 support]))
AS_IF([test "x$enable_freetype2" != "xno"], [
	PKG_CHECK_MODULES([FREETYPE2], [ freetype2 ],
		[AC_DEFINE([HAVE_FREETYPE2], [1], [Define if freetype2 is available]) have_freetype2=yes], [have_freetype2=no])
	AS_IF([test "x$have_freetype2" = xno -a "x$enable_freetype2" = xyes], [
		AC_MSG_ERROR([*** freetype2 support requested but libraries not found])
	])
])
AM_CONDITIONAL([FREETYPE2], [test "$have_freetype2" = "yes"])

dnl Check for xrender
have_xrender=no
AC_ARG_ENABLE([xrender], AS_HELP_STRING([--disable-xrender], [disable xrender support]))
AS_IF([test "x$enable_xrender" != "xno"], [
	PKG_CHECK_MODULES([XRENDER], [ xrender ],
		[AC_DEFINE([HAVE_XRENDER], [1], [Define if xrender is available]) have_xrender=yes], [have_xrender=no])
	AS_IF([test "x$have_xrender" = xno -a "x$enable_xrender" = xyes], [
		AC_MSG_ERROR([*** xrender support requested but libraries not found])
	])
])
AM_CONDITIONAL([XRENDER], [test "$have_xrender" = "yes"])

dnl Check for xpm
have_xpm=no
AC_ARG_ENABLE([xpm], AS_HELP_STRING([--disable-xpm], [disable xpm support]))
AS_IF([test "x$enable_xpm" != "xno"], [
	PKG_CHECK_MODULES([XPM], [ xpm ],
		[AC_DEFINE([HAVE_XPM], [1], [Define if xpm is available]) have_xpm=yes], [have_xpm=no])
	AS_IF([test "x$have_xpm" = xno -a "x$enable_xpm" = xyes], [
		AC_MSG_ERROR([*** xpm support requested but libraries not found])
	])
])
AM_CONDITIONAL([XPM], [test "$have_xpm" = "yes"])

dnl Check for Xinerama support and proper library files.
have_xinerama=no
AC_ARG_ENABLE([xinerama], AS_HELP_STRING([--disable-xinerama], [disable xinerama support]))
AS_IF([test "x$enable_xinerama" != "xno"], [
	PKG_CHECK_MODULES([XINERAMA], [ xinerama ],
		[AC_DEFINE([XINERAMA], [1], [Define if xinerama is available]) have_xinerama=yes], [have_xinerama=no])
	AS_IF([test "x$have_xinerama" = xno -a "x$enable_xinerama" = xyes], [
		AC_MSG_ERROR([*** xinerama support requested but libraries not found])
	])
])
AM_CONDITIONAL([XINERAMA], [test "$have_xinerama" = "yes"])

dnl Check for XShape extension support and proper library files.
have_xext=no
AC_ARG_ENABLE([xext], AS_HELP_STRING([--disable-xext], [disable Misc X Extension Library support]))
AS_IF([test "x$enable_xext" != "xno"], [
	PKG_CHECK_MODULES([XEXT], [ xext ],
		[AC_DEFINE([SHAPE], [1], [Define if xext is available]) have_xext=yes], [have_xext=no])
	AS_IF([test "x$have_xext" = xno -a "x$enable_xext" = xyes], [
		AC_MSG_ERROR([*** xext support requested but libraries not found])
	])
])
AM_CONDITIONAL([XEXT], [test "$have_xext" = "yes"])

dnl Check for RANDR support and proper library files.
have_xrandr=no
have_xrandr_monitors=no
AC_ARG_ENABLE([xrandr], AS_HELP_STRING([--disable-xrandr], [disable xrandr support]))
AS_IF([test "x$enable_xrandr" != "xno"], [
	PKG_CHECK_MODULES([RANDR], [ xrandr >= 1.4.0 ],
		[AC_DEFINE([HAVE_RANDR], [1], [Define if xrandr is available]) have_xrandr=yes], [have_xrandr=no])
	AS_IF([test "x$have_xrandr" = xno -a "x$enable_xrandr" = xyes], [
		AC_MSG_ERROR([*** xrandr support requested but libraries not found])
	])
	dnl libXrandr 1.5: the monitor list names heads one by one, also
	dnl mirrored ones that share a rectangle; without Xinerama, it is
	dnl where the heads come from
	AS_IF([test "x$have_xrandr" = xyes], [
		save_LIBS=$LIBS
		LIBS="$RANDR_LIBS $LIBS"
		AC_CHECK_FUNC([XRRGetMonitors],
			[AC_DEFINE([HAVE_RANDR_MONITORS], [1], [Define if XRRGetMonitors is available])
			 have_xrandr_monitors=yes])
		LIBS=$save_LIBS
	])
])
AM_CONDITIONAL([RANDR], [test "$have_xrandr" = "yes"])

dnl Check for XFixes, used to notice a compositor starting or stopping.
have_xfixes=no
AC_ARG_ENABLE([xfixes], AS_HELP_STRING([--disable-xfixes], [disable xfixes support]))
AS_IF([test "x$enable_xfixes" != "xno"], [
	PKG_CHECK_MODULES([XFIXES], [ xfixes ],
		[AC_DEFINE([HAVE_XFIXES], [1], [Define if xfixes is available]) have_xfixes=yes], [have_xfixes=no])
	AS_IF([test "x$have_xfixes" = xno -a "x$enable_xfixes" = xyes], [
		AC_MSG_ERROR([*** xfixes support requested but libraries not found])
	])
])

dnl Check for fribidi
have_fribidi=no
AC_ARG_ENABLE([fribidi], AS_HELP_STRING([--disable-fribidi], [disable fribidi support]))
AS_IF([test "x$enable_fribidi" != "xno"], [
	PKG_CHECK_MODULES([FRIBIDI], [ fribidi ],
		[AC_DEFINE([HAVE_FRIBIDI], [1], [Define if fribidi is available]) have_fribidi=yes], [have_fribidi=no])
	AS_IF([test "x$have_fribidi" = xno -a "x$enable_fribidi" = xyes], [
		AC_MSG_ERROR([*** fribidi support requested but libraries not found])
	])
])
AM_CONDITIONAL([FRIBIDI], [test "$have_fribidi" = "yes"])

dnl Various resource paths
AC_ARG_WITH([menu],
	AS_HELP_STRING([--with-menu=path], [location menu file (PREFIX/share/fluxbox/menu)]),
	[default_menu="$withval"],
	[default_menu="$prefix/share/fluxbox/menu"]
)
AC_SUBST([DEFAULT_MENU], [$default_menu])

AC_ARG_WITH([windowmenu],
	AS_HELP_STRING([--with-windowmenu=path], [location windowmenu file (PREFIX/share/fluxbox/windowmenu)]),
	[default_windowmenu="$withval"],
	[default_windowmenu="$prefix/share/fluxbox/windowmenu"]
)
AC_SUBST([DEFAULT_WINDOWMENU], [$default_windowmenu])

AC_ARG_WITH([style],
	AS_HELP_STRING([--with-style=path], [style by default (PREFIX/share/fluxbox/styles/sage)]),
	[default_style="$withval"],
	[default_style="$prefix/share/fluxbox/styles/sage"]
)
AC_SUBST([DEFAULT_STYLE], [$default_style])

AC_ARG_WITH([keys],
	AS_HELP_STRING([--with-keys=path], [location keys file (PREFIX/share/fluxbox/keys)]),
	[default_keys="$withval"],
	[default_keys="$prefix/share/fluxbox/keys"]
)
AC_SUBST([DEFAULT_KEYS], [$default_keys])

AC_ARG_WITH([apps],
	AS_HELP_STRING([--with-apps=path], [location apps file (PREFIX/share/fluxbox/apps)]),
	[default_apps="$withval"],
	[default_apps="$prefix/share/fluxbox/apps"]
)
AC_SUBST([DEFAULT_APPS], [$default_apps])

AC_ARG_WITH([overlay],
	AS_HELP_STRING([--with-overlay=path], [location overlay file (PREFIX/share/fluxbox/overlay)]),
	[default_overlay="$withval"],
	[default_overlay="$prefix/share/fluxbox/overlay"]
)
AC_SUBST([DEFAULT_OVERLAY], [$default_overlay])

AC_ARG_WITH([init],
	AS_HELP_STRING([--with-init=path], [location init file (PREFIX/share/fluxbox/init)]),
	[default_init="$withval"],
	[default_init="$prefix/share/fluxbox/init"]
)
AC_SUBST([DEFAULT_INIT], [$default_init])

dnl we have to expand locale_path in the config.h file, but NOT in the
dnl makefiles!
AC_ARG_WITH([locale],
	AS_HELP_STRING([--with-locale=path], [location for nls files (PREFIX/share/fluxbox/nls)]), [
	locale_path="$withval"
	AC_DEFINE_UNQUOTED([LOCALEPATH], ["$locale_path"], [location for nls files])
], [
	locale_path="$prefix/share/fluxbox/nls"
	AC_DEFINE_UNQUOTED([LOCALEPATH], ["$prefix/share/fluxbox/nls"], [location for nls files])
])
AC_SUBST([LOCALE_PATH], [$locale_path])

AC_SUBST([program_prefix])
AC_SUBST([program_suffix])

dnl Output files
AC_CONFIG_HEADERS([config.h])

AC_CONFIG_FILES([
Makefile
version.h
nls/C/Makefile
nls/be_BY/Makefile
nls/bg_BG/Makefile
nls/cs_CZ/Makefile
nls/da_DK/Makefile
nls/de_AT/Makefile
nls/de_CH/Makefile
nls/de_DE/Makefile
nls/el_GR/Makefile
nls/en_GB/Makefile
nls/en_US/Makefile
nls/es_AR/Makefile
nls/es_ES/Makefile
nls/et_EE/Makefile
nls/fi_FI/Makefile
nls/fr_CH/Makefile
nls/fr_FR/Makefile
nls/he_IL/Makefile
nls/it_IT/Makefile
nls/ja_JP/Makefile
nls/ko_KR/Makefile
nls/lv_LV/Makefile
nls/mk_MK/Makefile
nls/nb_NO/Makefile
nls/nl_NL/Makefile
nls/no_NO/Makefile
nls/pl_PL/Makefile
nls/pt_BR/Makefile
nls/pt_PT/Makefile
nls/ru_RU/Makefile
nls/sk_SK/Makefile
nls/sl_SI/Makefile
nls/sv_SE/Makefile
nls/tr_TR/Makefile
nls/uk_UA/Makefile
nls/vi_VN/Makefile
nls/zh_CN/Makefile
nls/zh_TW/Makefile
])
AC_OUTPUT

MSG_RESULT_CXXFLAGS="$FRIBIDI_CFLAGS $RANDR_CFLAGS $XFIXES_CFLAGS $AM_CPPFLAGS $CXXFLAGS"
MSG_RESULT_LIBS="$LDADD $FONTCONFIG_LIBS $FREETYPE2_LIBS $FRIBIDI_LIBS $IMLIB2_LIBS $RANDR_LIBS $XEXT_LIBS $XFIXES_LIBS $XFT_LIBS $XINERAMA_LIBS $XPM_LIBS $XRENDER_LIBS"

dnl Print results
AC_MSG_RESULT([])
AC_MSG_RESULT([	$PACKAGE version $VERSION configured successfully.])
AC_MSG_RESULT([])
AC_MSG_RESULT([Using:])
AC_MSG_RESULT([	'$prefix' for installation.])
AC_MSG_RESULT([	'$default_menu' for location menu file.])
AC_MSG_RESULT([	'$default_windowmenu' for location window menu file.])
AC_MSG_RESULT([	'$default_style' by default style.])
AC_MSG_RESULT([	'$default_keys' for location keys file.])
AC_MSG_RESULT([	'$default_init' for location init file.])
AC_MSG_RESULT([	'$locale_path' for nls files.])
AC_MSG_RESULT([	'$CXX' for C++ compiler.])
AC_MSG_RESULT([])

dnl fb_option NAME VALUE WHAT [ENABLE LIBRARY]: one line of the overview
dnl below, in the style of 'fluxbox -info': NAME, or -NAME when VALUE is not
dnl yes, followed by WHAT the user gets from it. For something that needs a
dnl library, pass the --enable/--disable argument as ENABLE and the name of
dnl the LIBRARY, so a missing one is told from --disable-...
fb_option() {
	fb_name=$1
	fb_what=$3
	AS_IF([test "x$2" != xyes], [
		fb_name="-$1"
		AS_IF([test "x$4" != xno && test $# -ge 5], [
			fb_what="$fb_what ($5 not found)"
		])
	])
	dnl the line is built first: AC_MSG_RESULT escapes the double quotes
	dnl in its argument, which would split it into words
	fb_line=$(printf '%-12s %s' "$fb_name" "$fb_what")
	AC_MSG_RESULT([$fb_line])
}

AS_IF([test "x$REGEXP_SRC" = xtrue], [have_regexp=yes], [have_regexp=no])
AS_IF([test "x$fb_iconv" = xno], [have_iconv=no], [have_iconv=yes])
AS_IF([test "x$have_xft" = xyes], [have_xft_utf8=$have_utf8], [have_xft_utf8=no])

dnl monitors as separate heads come from Xinerama, RandR 1.5 monitors or both
have_multimonitor=no
fb_heads=
AS_IF([test "x$have_xinerama" = xyes], [
	have_multimonitor=yes
	fb_heads="Xinerama"
])
AS_IF([test "x$have_xrandr_monitors" = xyes], [
	have_multimonitor=yes
	fb_heads="${fb_heads:+$fb_heads, }RandR 1.5"
])
AS_IF([test "x$have_multimonitor" = xyes],
	[fb_multimonitor="monitors as separate heads ($fb_heads)"],
	[fb_multimonitor="monitors as separate heads (needs Xinerama or RandR 1.5)"])

dnl same names and order as 'fluxbox -info' (src/cli_info.cc)
AC_MSG_RESULT([Compiled options (- => disabled):])
AC_MSG_RESULT([])
fb_option BIDI "$have_fribidi" "bi-directional text support (right-to-left)" "$enable_fribidi" fribidi
fb_option DEBUG "$enable_debug" "verbose debugging output"
fb_option EWMH "$enable_ewmh" "interoperability with external panels, pagers and applications"
fb_option IMLIB2 "$have_imlib2" "PNG and JPEG images in styles, menus and icons" "$enable_imlib2" imlib2
fb_option LTO "$enable_lto" "link-time optimization across source files"
fb_option MONITORS "$have_xrandr_monitors" "heads from RandR 1.5 monitors, without Xinerama" "$have_xrandr" XRRGetMonitors
fb_option MULTIMONITOR "$have_multimonitor" "$fb_multimonitor"
fb_option NLS "$enable_nls" "native language support (non-english interface)"
fb_option RANDR "$have_xrandr" "follows monitors being added, removed or rearranged" "$enable_xrandr" xrandr
fb_option REMEMBER "$enable_remember" "remembers window settings (apps file)"
fb_option RENDER "$have_xrender" "transparent menus, toolbar and windows" "$enable_xrender" xrender
fb_option SHAPE "$have_xext" "shaped windows and rounded corners" "$enable_xext" xext
fb_option SLIT "$enable_slit" "slit, a dock for dockapps"
fb_option SYSTEMTRAY "$enable_systray" "system tray in the toolbar"
fb_option TOOLBAR "$enable_toolbar" "toolbar with workspaces, window list and clock"
fb_option XFT "$have_xft" "anti-aliased fonts (Xft with FreeType)" "$enable_xft" xft
fb_option XINERAMA "$have_xinerama" "heads from Xinerama" "$enable_xinerama" xinerama
fb_option XMB "$enable_xmb" "multibyte text, e.g. Chinese and Japanese, without xft"
fb_option XPM "$have_xpm" "XPM images in styles, menus and icons" "$enable_xpm" xpm
AC_MSG_RESULT([])
AC_MSG_RESULT([Not shown by 'fluxbox -info':])
fb_option ICONV "$have_iconv" "window titles in other encodings than UTF-8" "" iconv
fb_option REGEXP "$have_regexp" "regular expressions in window patterns" "$enable_regexp" regex.h
fb_option TIMEDCACHE "$enable_timedcache" "frees unused images from time to time"
fb_option XFIXES "$have_xfixes" "notices a compositor starting or stopping" "$enable_xfixes" xfixes
fb_option XFT_UTF8 "$have_xft_utf8" "UTF-8 text with anti-aliased fonts"
AC_MSG_RESULT([])
AC_MSG_RESULT([Building with:])
AC_MSG_RESULT([])
AC_MSG_RESULT([	'$MSG_RESULT_CXXFLAGS' for C++ compiler flags.])
AC_MSG_RESULT([	'$MSG_RESULT_LIBS' for linker flags.])
AC_MSG_RESULT([])
dnl only matters to whoever works on fluxbox itself
AC_MSG_RESULT([Development:])
fb_option PCH "$enable_pch" "faster build, precompiled header"
fb_option TEST "$enable_test" "test programs"
AC_MSG_RESULT([])
AC_MSG_RESULT([Now build $PACKAGE with 'make'])
AC_MSG_RESULT([])
