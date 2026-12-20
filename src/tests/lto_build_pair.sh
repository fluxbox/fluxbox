#!/bin/sh
# Build the fluxbox binary twice in the current, configured source tree:
# without and with link-time optimization. Keeps both as fluxbox.nolto and
# fluxbox.lto, for src/tests/inlined_calls.sh -c.
#
#   src/tests/lto_build_pair.sh
#
# Run it in a tree where ./configure ran before: the options given then
# (from ./config.status --config) are used for both builds, plus the LTO
# switch for the second. Where configure knows --enable-lto, that's the
# switch; elsewhere (branches without it) the flags and gcc-ar/gcc-ranlib
# are passed directly. Each build starts with "make clean".
#
# The tree stays configured for LTO afterwards; rerun ./configure with your
# usual options to undo that.

set -e

if [ ! -x ./config.status ] || [ ! -x ./configure ]; then
    echo "run ./autogen.sh and ./configure here first" >&2
    exit 1
fi

jobs=$(nproc 2>/dev/null || echo 2)

# the options of the last configure run, minus an earlier LTO switch
eval "set -- $(./config.status --config)"
for arg in "$@"; do
    shift
    case $arg in
        --enable-lto|--disable-lto) ;;
        *) set -- "$@" "$arg" ;;
    esac
done

build() {
    variant=$1
    shift
    echo "=== $variant: ./configure $*"
    ./configure "$@" > "configure.$variant.log"
    make clean > /dev/null
    make -j"$jobs" fluxbox
    cp fluxbox "fluxbox.$variant"
    echo "=== $variant: fluxbox.$variant"
}

build nolto "$@"

if ./configure --help | grep -q -- '--enable-lto'; then
    build lto "$@" --enable-lto
else
    build lto "$@" "CXXFLAGS=-g -O2 -flto=auto" "LDFLAGS=-flto=auto" \
        AR=gcc-ar RANLIB=gcc-ranlib
fi

echo
echo "next: src/tests/inlined_calls.sh -c fluxbox.nolto fluxbox.lto"
