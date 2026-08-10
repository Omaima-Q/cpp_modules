#!/bin/sh
# Test suite for the `replace` program (ex04).
# Builds the project, then runs a series of cases checking both
# exit status and output content/file behavior.

cd "$(dirname "$0")" || exit 1

PASS=0
FAIL=0

check() {
	label="$1"
	expected="$2"
	actual="$3"
	if [ "$expected" = "$actual" ]; then
		echo "PASS: $label"
		PASS=$((PASS + 1))
	else
		echo "FAIL: $label (expected [$expected], got [$actual])"
		FAIL=$((FAIL + 1))
	fi
}

echo "== Building =="
make re > /dev/null 2>&1 || { echo "Build failed"; exit 1; }

echo
echo "== Test 1: normal replace =="
rm -f test.txt.replace
./replace test.txt zombie GHOST > /dev/null
check "exit code is 0" "0" "$?"
check "output has no more 'zombie'" "0" "$(grep -c zombie test.txt.replace)"
check "output contains 'GHOST'" "7" "$(grep -o GHOST test.txt.replace | wc -l | tr -d ' ')"
rm -f test.txt.replace

echo
echo "== Test 2: back-to-back occurrences (zombiezombiezombie) =="
./replace test.txt zombie X > /dev/null
check "back-to-back block fully replaced" "XXX" "$(sed -n '3p' test.txt.replace)"
rm -f test.txt.replace

echo
echo "== Test 3: s1 not present in file (no matches) =="
./replace test.txt vampire GHOST > /dev/null
code=$?
check "exit code is 0 (not an error)" "0" "$code"
check "output is identical to input" "identical" "$(diff -q test.txt test.txt.replace > /dev/null 2>&1 && echo identical || echo different)"
rm -f test.txt.replace

echo
echo "== Test 4: empty s1 (invalid input) =="
./replace test.txt "" GHOST > /dev/null 2>/tmp/err_empty.txt
code=$?
check "exit code is 1" "1" "$code"
check "no output file created" "absent" "$( [ -f test.txt.replace ] && echo present || echo absent )"
check "error message printed" "yes" "$( [ -s /tmp/err_empty.txt ] && echo yes || echo no )"
rm -f /tmp/err_empty.txt test.txt.replace

echo
echo "== Test 5: missing input file =="
./replace does_not_exist.txt zombie GHOST > /dev/null 2>/tmp/err_missing.txt
code=$?
check "exit code is 1" "1" "$code"
check "error message printed" "yes" "$( [ -s /tmp/err_missing.txt ] && echo yes || echo no )"
rm -f /tmp/err_missing.txt

echo
echo "== Test 6: wrong number of arguments =="
./replace test.txt zombie > /dev/null 2>/tmp/err_argc.txt
code=$?
check "exit code is 1" "1" "$code"
check "usage message printed" "yes" "$( [ -s /tmp/err_argc.txt ] && echo yes || echo no )"
rm -f /tmp/err_argc.txt

echo
echo "== Test 7: replacing with an empty s2 (deletion) =="
./replace test.txt zombie "" > /dev/null
check "exit code is 0" "0" "$?"
check "no more 'zombie' left" "0" "$(grep -c zombie test.txt.replace)"
rm -f test.txt.replace

echo
echo "== Summary =="
echo "$PASS passed, $FAIL failed"
[ "$FAIL" -eq 0 ]
