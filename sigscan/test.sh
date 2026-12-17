#!/bin/bash
set -euo pipefail
bin=$(realpath "$1")
base=$(dirname "$(realpath "$0")")
tmp=$(mktemp -d)
trap 'rm -rf -- "$tmp"' EXIT
cd "$tmp"
sh "$base/make_testdata.sh" "$2"
actual=$("$bin" testdata)
echo "$actual"
check(){ grep -Fxq "$1" <<<"$actual" || { echo "Missing: $1"; exit 1; }; }
for file in clean.txt random.bin empty.bin partial.bin; do check "[clean] testdata/$file"; done
check '[DETECTED] testdata/exact.bin (offset 0x0)'
check '[DETECTED] testdata/infected.bin (offset 0x1388)'
check '[DETECTED] testdata/tricky.bin (offset 0x4)'
if (( EUID )); then
    check '[error] testdata/noaccess.bin'
    check 'Infected files: 3'
else
    check '[DETECTED] testdata/noaccess.bin (offset 0x0)'
    check 'Infected files: 4'
fi
[[ $(wc -l <<<"$actual") == 9 ]]
"$bin" testdata/sub/hidden.bin | grep -Fx '[DETECTED] testdata/sub/hidden.bin (offset 0x0)'
"$bin" extra/edge.bin | grep -Fx '[DETECTED] extra/edge.bin (offset 0xfffe)'
"$bin" extra/large.bin | grep -Fx '[DETECTED] extra/large.bin (offset 0x500000)'
"$bin" extra/prefix.bin | grep -Fx '[DETECTED] extra/prefix.bin (offset 0x1)'
for pair in extra/multi.bin:3 extra/overlap.bin:2 extra/edge.bin:1 testdata/partial.bin:0; do
    echo "$pair"
    "$bin" --count "${pair%:*}" | grep -Fx "Occurrences: ${pair#*:}"
done
if "$bin" missing 2>/dev/null; then exit 1; fi
mkdir many
for i in {1..400}; do ln testdata/exact.bin many/"$i"; done
"$bin" many | tail -1 | grep -Fx 'Infected files: 400'
echo "PASS variant $2"
