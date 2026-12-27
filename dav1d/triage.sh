#!/bin/bash
# rejoue chaque plantage AFL sur le build ASan+libFuzzer (reglages WhatsApp), dedoublonne par 1ere trame de pile
cd /home/claude/fuzzdav1d; mkdir -p defauts; B=/home/claude/dav1d_src/dav1d/b_asan/tests/libfuzzer/dav1d_fuzzer
for f in afl_out/*/crashes/id:* afl_out/*/hangs/id:*; do [ -f "$f" ] || continue
  h=$(md5sum "$f"|cut -c1-10); [ -e defauts/$h.txt ] && continue
  timeout 60 $B -timeout=30 -rss_limit_mb=4000 "$f" > defauts/$h.txt 2>&1; rc=$?
  cle=$(grep -m1 -oE "#[0-9]+ 0x[0-9a-f]+ in [A-Za-z0-9_]+ .*dav1d/src/[a-z_]+\.c:[0-9]+" defauts/$h.txt | head -1)
  echo "$(date '+%F %T') $f rc=$rc $(grep -m1 -oE 'ERROR: AddressSanitizer: [a-z-]+|timeout|out-of-memory' defauts/$h.txt) $cle" >> defauts/INDEX.txt
  cp "$f" defauts/$h.ivf
done
sort -u -k4 defauts/INDEX.txt 2>/dev/null | wc -l
