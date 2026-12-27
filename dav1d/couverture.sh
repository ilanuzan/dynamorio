#!/bin/bash
# mesure la couverture (lignes/fonctions) d'un repertoire de corpus avec le build b_cov
D=${1:-/home/claude/fuzzdav1d/seeds}; B=/home/claude/dav1d_src/dav1d/b_cov/tests/libfuzzer/dav1d_fuzzer
rm -rf /tmp/prof; mkdir -p /tmp/prof
LLVM_PROFILE_FILE=/tmp/prof/%p.profraw $B -runs=0 "$D" >/dev/null 2>&1
llvm-profdata-18 merge -sparse /tmp/prof/*.profraw -o /tmp/prof/all.profdata 2>/dev/null || llvm-profdata merge -sparse /tmp/prof/*.profraw -o /tmp/prof/all.profdata
LP=$(which llvm-cov-18 || which llvm-cov)
$LP report $B -instr-profile=/tmp/prof/all.profdata /home/claude/dav1d_src/dav1d/src/*.c /home/claude/dav1d_src/dav1d/src/*_tmpl.c 2>/dev/null | grep -E "^TOTAL|obu.c|decode.c|recon_tmpl|lf_mask|refmvs|cdef_tmpl|looprestoration|ipred_tmpl|mc_tmpl|itx_tmpl|fg_apply|lib.c|picture.c|thread_task|msac|cdf|wedge|film_grain"
