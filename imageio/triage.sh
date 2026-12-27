#!/bin/bash
# Rejoue chaque plantage/blocage avec Guard Malloc et garde le journal de plantage macOS (.ips).
cd "$(dirname "$0")"; mkdir -p rapport
for f in afl_out/*/crashes/id:* afl_out/*/hangs/id:*; do [ -f "$f" ] || continue; n=$(basename "$f"); cp "$f" rapport/
  ( DYLD_INSERT_LIBRARIES=/usr/lib/libgmalloc.dylib MallocScribble=1 timeout 60 ./harnais "$f" ) > "rapport/$n.txt" 2>&1; echo "rc=$?" >> "rapport/$n.txt"
  sleep 2; ls -t ~/Library/Logs/DiagnosticReports/harnais* 2>/dev/null | head -1 | xargs -I{} cp {} "rapport/$n.ips"
done
for i in afl_out/*/fuzzer_stats; do [ -f "$i" ] && cp "$i" "rapport/stats_$(basename $(dirname $i)).txt"; done
ls rapport | wc -l
