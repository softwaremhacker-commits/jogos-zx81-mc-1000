#!/bin/sh
# Recompila o doodle-pad ZX81 MC-1000 nas tres variantes
# (colorida CG6, monocromatica fiel RG6/HGR -DMONO e
# semigrafica de blocos SG6 -DSG6), cada uma com a fita
# principal (TLOAD/gaming) e a alternativa (BASIC LOAD+RUN).
# Usa o z88dk local do projeto do Freeway se existir, senao o do PATH.
# Confere BSS < $4000 (limite 16 KB) nos seis builds.
set -e
cd "$(dirname "$0")"
if [ -x "$HOME/workspace/projects/freeway-mc1000/tools/z88dk/bin/zcc" ]; then
    Z88DK_HOME="$HOME/workspace/projects/freeway-mc1000/tools/z88dk"
    PATH="$Z88DK_HOME/bin:$PATH"
    ZCCCFG="$Z88DK_HOME/lib/config"
    export Z88DK_HOME PATH ZCCCFG
fi
build_one() {
    out="$1"; shift
    zcc +mc1000 "$@" -create-app -m -O3 -Cz--audio -Cz--fast -o "$out" src/doodle-pad.c
    cp "$out" "$out.bin"
    bss=$(grep -E '^__BSS_END_head' "$out.map" | sed -E 's/.*\$([0-9A-Fa-f]+).*/\1/')
    echo "$out.bin $(wc -c < "$out.bin") bytes BSS_END=\$$bss"
    python3 -c "import sys; sys.exit(0 if int('$bss',16) < 0x4000 else 1)" || {
        echo "ERRO: BSS de $out >= \$4000"; exit 1; }
}
build_one doodle-pad -subtype=gaming
build_one doodle-pad-basic
build_one doodle-pad-mono -subtype=gaming -DMONO
build_one doodle-pad-mono-basic -DMONO
build_one doodle-pad-sg6 -subtype=gaming -DSG6
build_one doodle-pad-sg6-basic -DSG6
ls -lh doodle-pad.bin doodle-pad.cas doodle-pad.wav \
       doodle-pad-basic.bin doodle-pad-basic.cas doodle-pad-basic.wav \
       doodle-pad-mono.bin doodle-pad-mono.cas doodle-pad-mono.wav \
       doodle-pad-mono-basic.bin doodle-pad-mono-basic.cas \
       doodle-pad-mono-basic.wav \
       doodle-pad-sg6.bin doodle-pad-sg6.cas doodle-pad-sg6.wav \
       doodle-pad-sg6-basic.bin doodle-pad-sg6-basic.cas \
       doodle-pad-sg6-basic.wav
