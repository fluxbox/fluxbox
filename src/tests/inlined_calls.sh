#!/bin/sh
# Count the calls left into functions matching a pattern, per callee and per
# calling function, to see what the compiler inlined; e.g. a build with
# link-time optimization (configure --enable-lto) against one without.
#
#   src/tests/inlined_calls.sh [binary] [pattern]
#   src/tests/inlined_calls.sh -c binary_a binary_b [pattern]
#
#   binary   default ./fluxbox
#   pattern  extended regex on the demangled callee, default "FbTk::Geometry::"
#   -c       compare two builds: calls left per callee, side by side
#
# No calls left for a callee means every call to it was inlined. Needs
# objdump (binutils) and a binary with symbols (not stripped). Counts direct
# calls and tail jumps (x86 call/jmp, arm bl/b).

usage() {
    sed -n '2,15p' "$0" | sed 's/^# \{0,1\}//'
    exit 2
}

check_binary() {
    if [ ! -f "$1" ]; then
        echo "no such binary: $1" >&2
        exit 1
    fi
    if [ -z "$(nm "$1" 2>/dev/null | head -n 1)" ]; then
        echo "$1 has no symbols (stripped?)" >&2
        exit 1
    fi
}

# prints one line per call site: callee <tab> caller
calls() {
    objdump -d --no-show-raw-insn -C "$1" | awk -v pat="$2" '
        /^[0-9a-f]+ <.*>:$/ {
            caller = $0
            sub(/^[0-9a-f]+ </, "", caller)
            sub(/>:$/, "", caller)
            next
        }
        /\t(call|callq|jmp|jmpq|bl|b)[ \t]+[0-9a-f]+ </ {
            # the target follows the first "<hex> <"
            if (!match($0, /[ \t][0-9a-f]+ </)) {
                next
            }
            callee = substr($0, RSTART + RLENGTH)
            sub(/>$/, "", callee)
            sub(/\+0x[0-9a-f]+$/, "", callee)
            sub(/@plt$/, "", callee)
            if (callee ~ pat) {
                print callee "\t" caller
            }
        }'
}

if [ "$1" = "-h" ] || [ "$1" = "--help" ]; then
    usage
fi

if [ "$1" = "-c" ]; then
    [ $# -ge 3 ] || usage
    a=$2
    b=$3
    pat=${4:-FbTk::Geometry::}
    check_binary "$a"
    check_binary "$b"
    tmp=${TMPDIR:-/tmp}/inlined_calls.$$
    trap 'rm -f "$tmp".a "$tmp".b' EXIT
    calls "$a" "$pat" | cut -f1 | sort | uniq -c | awk '{ n = $1; $1 = ""; sub(/^ /, ""); print $0 "\t" n }' | sort > "$tmp".a || exit 1
    calls "$b" "$pat" | cut -f1 | sort | uniq -c | awk '{ n = $1; $1 = ""; sub(/^ /, ""); print $0 "\t" n }' | sort > "$tmp".b || exit 1
    printf '%8s %8s  %s\n' "A" "B" "callee"
    join -t "$(printf '\t')" -a 1 -a 2 -e 0 -o 0,1.2,2.2 "$tmp".a "$tmp".b |
        awk -F '\t' '{ printf "%8d %8d  %s\n", $2, $3, $1; ta += $2; tb += $3 }
                     END { printf "%8d %8d  total\n", ta, tb }'
    echo "A: $a"
    echo "B: $b"
    exit 0
fi

bin=${1:-./fluxbox}
pat=${2:-FbTk::Geometry::}
check_binary "$bin"
out=$(calls "$bin" "$pat")

if [ -z "$out" ]; then
    echo "no calls left into /$pat/ in $bin: all inlined (or never called)"
    exit 0
fi

echo "calls left per callee:"
echo "$out" | cut -f1 | sort | uniq -c | sort -rn
echo
echo "calls left per caller:"
echo "$out" | cut -f2 | sort | uniq -c | sort -rn
echo
echo "total: $(echo "$out" | wc -l)"
