#!/bin/sh
# Recompila o wise-moves
# ZX81 MC-1000 nas tres variantes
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
    zcc +mc1000 "$@" -create-app -m -O3 -Cz--audio -Cz--fast -o "$out" src/wise-moves.c
    cp "$out" "$out.bin"
    bss=$(grep -E '^__BSS_END_head' "$out.map" | sed -E 's/.*\$([0-9A-Fa-f]+).*/\1/')
    echo "$out.bin $(wc -c < "$out.bin") bytes BSS_END=\$$bss"
    python3 -c "import sys; sys.exit(0 if int('$bss',16) < 0x4000 else 1)" || {
        echo "ERRO: BSS de $out >= \$4000"; exit 1; }
}
build_one wise-moves -subtype=gaming
build_one wise-moves-basic
build_one wise-moves-mono -subtype=gaming -DMONO
build_one wise-moves-mono-basic -DMONO
build_one wise-moves-sg6 -subtype=gaming -DSG6
build_one wise-moves-sg6-basic -DSG6
ls -lh wise-moves.bin wise-moves.cas wise-moves.wav \
       wise-moves-basic.bin wise-moves-basic.cas wise-moves-basic.wav \
       wise-moves-mono.bin wise-moves-mono.cas wise-moves-mono.wav \
       wise-moves-mono-basic.bin wise-moves-mono-basic.cas \
       wise-moves-mono-basic.wav \
       wise-moves-sg6.bin wise-moves-sg6.cas wise-moves-sg6.wav \
       wise-moves-sg6-basic.bin wise-moves-sg6-basic.cas \
       wise-moves-sg6-basic.wav
