#!/bin/bash
pass=0; fail=0
for f in tests/*.c; do
    cc -w "$f" -o /tmp/real && /tmp/real; want=$?
    rm -f /tmp/mine
    ./mycc "$f" > /tmp/out.s && cc /tmp/out.s -o /tmp/mine 2>/dev/null
    if [ -x /tmp/mine ]; then /tmp/mine; got=$?; else got="build-failed"; fi
    if [ "$got" = "$want" ]; then
        echo "PASS $f"; pass=$((pass+1))
    else
        echo "FAIL $f (want $want, got $got)"; fail=$((fail+1))
    fi
done
echo "$pass passed, $fail failed"
