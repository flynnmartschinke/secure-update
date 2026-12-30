#!/bin/sh
# Each test makes a small package file and checks the device's answer.
T=$(mktemp -d)
trap 'rm -rf "$T"' EXIT
fails=0

check() {	# name, expected start of the answer, file
	got=$(./device-sim check "$3" "$T/pub" 2>&1 | head -n 1)
	case "$got" in
	"$2"*)	echo "pass: $1" ;;
	*)	echo "FAIL: $1 (got: $got)"; fails=$((fails + 1)) ;;
	esac
}

sig() { head -c 64 /dev/zero; }

./keygen "$T/key" "$T/pub" > /dev/null
./keygen "$T/other.key" "$T/other.pub" > /dev/null

# header: magic, format 1, version 2, then the payload length
{ printf 'SUPD\001\000\000\000\002\000\000\000\005\000\000\000hello'; sig; } > "$T/unsigned"
{ printf 'NOPE\001\000\000\000\002\000\000\000\005\000\000\000hello'; sig; } > "$T/magic"
{ printf 'SUPD\001\000\000\000\002\000\000\000\377\377\377\377hello'; sig; } > "$T/huge"
{ printf 'SUPD\001\000\000\000\002\000\000\000\004\000\000\000hello'; sig; } > "$T/extra"
{ printf 'SUPD\001\000\000\000\000\000\000\000\005\000\000\000hello'; sig; } > "$T/zero"
printf 'SUPD' > "$T/short"
: > "$T/empty"
head -c 16 "$T/unsigned" > "$T/header"
head -c 84 "$T/unsigned" > "$T/cut"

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
./pack "$T/in" 2 "$T/p1" "$T/key" > /dev/null
./pack "$T/in1000" 70000 "$T/p2" "$T/key" > /dev/null
check "pack: small file"      "OK: version 2, 5 byte payload"	"$T/p1"
check "pack: bigger numbers"  "OK: version 70000, 1000 byte payload" "$T/p2"
if cmp -s -n 21 "$T/p1" "$T/unsigned"; then
	echo "pass: pack: exact bytes"
else
	echo "FAIL: pack: exact bytes"; fails=$((fails + 1))
fi

# attacks on the signature
./pack "$T/in" 2 "$T/wrongkey" "$T/other.key" > /dev/null
{ head -c 16 "$T/p1"; printf 'evil!'; tail -c 64 "$T/p1"; } > "$T/evil"
{ head -c 8 "$T/p1"; printf '\003'; tail -c +10 "$T/p1"; } > "$T/newversion"
{ head -c 21 "$T/p1"; sig; } > "$T/zerosig"
# cut the signature off p2, then shrink the length to match (1000 - 64 = 936)
{ head -c 12 "$T/p2"; printf '\250\003\000\000'
  tail -c +17 "$T/p2" | head -c 1000; } > "$T/stripped"

check "never signed"          "REJECTED: bad signature"	"$T/unsigned"
check "payload swapped for evil!" "REJECTED: bad signature" "$T/evil"
check "version changed after signing" "REJECTED: bad signature" "$T/newversion"
check "signature set to zeros" "REJECTED: bad signature"	"$T/zerosig"
check "signed with another key" "REJECTED: bad signature"	"$T/wrongkey"
check "signature cut off"     "REJECTED: bad signature"	"$T/stripped"

# installing
D="$T/dev"
mkdir "$D"
printf 'world' > "$T/in3"
./pack "$T/in3" 3 "$T/p3" "$T/key" > /dev/null

run() {	# name, expected answer, command and arguments
	name=$1 want=$2; shift 2
	got=$("$@" 2>&1 | head -n 1)
	if [ "$got" = "$want" ]; then
		echo "pass: $name"
	else
		echo "FAIL: $name (got: $got)"; fails=$((fails + 1))
	fi
}

run "new device is empty"     "nothing installed yet"	./device-sim status "$D"
run "install version 2"       "INSTALLED: version 2" \
    ./device-sim install "$D" "$T/p1" "$T/pub"
run "now using slot b"        "slot b, version 2"	./device-sim status "$D"
run "slot b holds version 2"  "hello"			cat "$D/slot_b"
run "install version 3"       "INSTALLED: version 3" \
    ./device-sim install "$D" "$T/p3" "$T/pub"
run "now using slot a"        "slot a, version 3"	./device-sim status "$D"
run "slot a holds version 3"  "world"			cat "$D/slot_a"
run "old version still in slot b" "hello"		cat "$D/slot_b"
run "forged update refused"   "REJECTED: bad signature" \
    ./device-sim install "$D" "$T/evil" "$T/pub"
run "device unchanged after forgery" "slot a, version 3" \
    ./device-sim status "$D"

# make writing to slot b fail, by putting a folder in its place
rm -f "$D/slot_b"; mkdir "$D/slot_b"
run "slot write fails"        "FAILED: could not write the slot" \
    ./device-sim install "$D" "$T/p2" "$T/pub"
run "still on the working slot" "slot a, version 3"	./device-sim status "$D"
rmdir "$D/slot_b"

printf 'x 3\n' > "$D/state"
run "damaged state refused"   "FAILED: could not read the device state" \
    ./device-sim install "$D" "$T/p1" "$T/pub"

echo "$fails failed"
[ "$fails" -eq 0 ]
