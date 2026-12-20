#!/bin/sh
# Recompila o Equations of Motion ZX81 MC-1000 nas tres variantes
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
    zcc +mc1000 "$@" -create-app -m -O3 -Cz--audio -Cz--fast -o "$out" src/equations-of-motion.c
    cp "$out" "$out.bin"
    bss=$(grep -E '^__BSS_END_head' "$out.map" | sed -E 's/.*\$([0-9A-Fa-f]+).*/\1/')
    echo "$out.bin $(wc -c < "$out.bin") bytes BSS_END=\$$bss"
    python3 -c "import sys; sys.exit(0 if int('$bss',16) < 0x4000 else 1)" || {
        echo "ERRO: BSS de $out >= \$4000"; exit 1; }
}
build_one equations-of-motion -subtype=gaming
build_one equations-of-motion-basic
build_one equations-of-motion-mono -subtype=gaming -DMONO
build_one equations-of-motion-mono-basic -DMONO
build_one equations-of-motion-sg6 -subtype=gaming -DSG6
build_one equations-of-motion-sg6-basic -DSG6
ls -lh equations-of-motion.bin equations-of-motion.cas equations-of-motion.wav \
       equations-of-motion-basic.bin equations-of-motion-basic.cas equations-of-motion-basic.wav \
       equations-of-motion-mono.bin equations-of-motion-mono.cas equations-of-motion-mono.wav \
       equations-of-motion-mono-basic.bin equations-of-motion-mono-basic.cas \
       equations-of-motion-mono-basic.wav \
       equations-of-motion-sg6.bin equations-of-motion-sg6.cas equations-of-motion-sg6.wav \
       equations-of-motion-sg6-basic.bin equations-of-motion-sg6-basic.cas \
       equations-of-motion-sg6-basic.wav
