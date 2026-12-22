#!/bin/sh
# Recompila o where-to-start ZX81 MC-1000 nas tres variantes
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
    zcc +mc1000 "$@" -create-app -m -O3 -Cz--audio -Cz--fast -o "$out" src/where-to-start.c
    cp "$out" "$out.bin"
    bss=$(grep -E '^__BSS_END_head' "$out.map" | sed -E 's/.*\$([0-9A-Fa-f]+).*/\1/')
    echo "$out.bin $(wc -c < "$out.bin") bytes BSS_END=\$$bss"
    python3 -c "import sys; sys.exit(0 if int('$bss',16) < 0x4000 else 1)" || {
        echo "ERRO: BSS de $out >= \$4000"; exit 1; }
}
build_one where-to-start -subtype=gaming
build_one where-to-start-basic
build_one where-to-start-mono -subtype=gaming -DMONO
build_one where-to-start-mono-basic -DMONO
build_one where-to-start-sg6 -subtype=gaming -DSG6
build_one where-to-start-sg6-basic -DSG6
ls -lh where-to-start.bin where-to-start.cas where-to-start.wav \
       where-to-start-basic.bin where-to-start-basic.cas where-to-start-basic.wav \
       where-to-start-mono.bin where-to-start-mono.cas where-to-start-mono.wav \
       where-to-start-mono-basic.bin where-to-start-mono-basic.cas \
       where-to-start-mono-basic.wav \
       where-to-start-sg6.bin where-to-start-sg6.cas where-to-start-sg6.wav \
       where-to-start-sg6-basic.bin where-to-start-sg6-basic.cas \
       where-to-start-sg6-basic.wav
