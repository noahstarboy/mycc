#!/bin/bash
pass=0; fail=0
for f in tests/*.c; do
    cc -w "$f" -o /tmp/real
    want_out=$(/tmp/real); want=$?
    rm -f /tmp/mine
    ./mycc "$f" > /tmp/out.s && cc /tmp/out.s -o /tmp/mine 2>/dev/null
    if [ -x /tmp/mine ]; then got_out=$(/tmp/mine); got=$?; else got="build-failed"; fi
    if [ "$got" = "$want" ] && [ "$got_out" = "$want_out" ]; then
        echo "PASS $f"; pass=$((pass+1))
    else
        echo "FAIL $f (want $want, got $got)"; fail=$((fail+1))
    fi
done
echo "$pass passed, $fail failed"
