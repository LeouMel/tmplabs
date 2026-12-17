#!/bin/sh
set -eu
python3 - "${1:-1}" <<'PY'
from pathlib import Path
import random,sys
v=int(sys.argv[1])
if not 1<=v<=8: raise SystemExit("Variant must be 1..8")
s=bytes.fromhex(["cafebabe0001","4d5a9000dec0de","1337c0de1337","baadf00d563152",
                 "0badc0ffee","feedface47525034","5589e5ebfe9090","abababac"][v-1])
r=random.Random(42)
data=r.randbytes(10000)
while s in data: data=r.randbytes(10000)
for name,body in {
    "testdata/clean.txt": b"Hello, world!\n", "testdata/random.bin":data,
    "testdata/empty.bin":b"", "testdata/partial.bin":s[:-1], "testdata/exact.bin":s,
    "testdata/infected.bin":bytes(5000)+s+bytes(100), "testdata/tricky.bin":b"xx"+s[:2]+s,
    "testdata/noaccess.bin":s, "testdata/sub/hidden.bin":s,
    "extra/edge.bin":bytes(65534)+s, "extra/large.bin":bytes(5*1024*1024)+s,
    "extra/multi.bin":s+bytes(65535-len(s))+s+s,
    "extra/prefix.bin":s[:1]+s, "extra/overlap.bin":s+s[2:] if v==3 else s+s,
}.items():
    path=Path(name)
    path.parent.mkdir(parents=True,exist_ok=True)
    if path.exists(): path.chmod(0o644)
    path.write_bytes(body)
    if path.name=="noaccess.bin": path.chmod(0)
print("Variant",v,"signature",s.hex(" ").upper())
PY
