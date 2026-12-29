#!/bin/sh
# Each test makes a small package file and checks the device's answer.
T=$(mktemp -d)
trap 'rm -rf "$T"' EXIT
fails=0

check() {	# name, expected start of the answer, file
	got=$(./device-sim "$3" 2>&1 | head -n 1)
	case "$got" in
	"$2"*)	echo "pass: $1" ;;
	*)	echo "FAIL: $1 (got: $got)"; fails=$((fails + 1)) ;;
	esac
}

sig() { head -c 64 /dev/zero; }

# header: magic, format 1, version 2, then the payload length
{ printf 'SUPD\001\000\000\000\002\000\000\000\005\000\000\000hello'; sig; } > "$T/good"
{ printf 'NOPE\001\000\000\000\002\000\000\000\005\000\000\000hello'; sig; } > "$T/magic"
{ printf 'SUPD\001\000\000\000\002\000\000\000\377\377\377\377hello'; sig; } > "$T/huge"
{ printf 'SUPD\001\000\000\000\002\000\000\000\004\000\000\000hello'; sig; } > "$T/extra"
{ printf 'SUPD\001\000\000\000\000\000\000\000\005\000\000\000hello'; sig; } > "$T/zero"
printf 'SUPD' > "$T/short"
: > "$T/empty"
head -c 16 "$T/good" > "$T/header"
head -c 84 "$T/good" > "$T/cut"

check "good package"          "OK: version 2, 5 byte payload"	"$T/good"
check "wrong magic value"     "REJECTED: not an update package"	"$T/magic"
check "empty file"            "REJECTED: file is too short"	"$T/empty"
check "4-byte file"           "REJECTED: file is too short"	"$T/short"
check "header only"           "REJECTED: file is too short"	"$T/header"
check "huge payload length"   "REJECTED: wrong payload length"	"$T/huge"
check "payload length too small" "REJECTED: wrong payload length" "$T/extra"
check "last byte missing"     "REJECTED: wrong payload length"	"$T/cut"
check "version zero"          "REJECTED: bad version number"	"$T/zero"

# packages made by our own tool
printf 'hello' > "$T/in"
head -c 1000 /dev/zero > "$T/in1000"
./pack "$T/in" 2 "$T/p1" > /dev/null
./pack "$T/in1000" 70000 "$T/p2" > /dev/null
check "pack: small file"      "OK: version 2, 5 byte payload"	"$T/p1"
check "pack: bigger numbers"  "OK: version 70000, 1000 byte payload" "$T/p2"
if cmp -s "$T/p1" "$T/good"; then
	echo "pass: pack: exact bytes"
else
	echo "FAIL: pack: exact bytes"; fails=$((fails + 1))
fi

echo "$fails failed"
[ "$fails" -eq 0 ]
