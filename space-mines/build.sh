#!/bin/sh
# Recompila o space-mines ZX81 MC-1000 nas tres variantes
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
    zcc +mc1000 "$@" -create-app -m -O3 -Cz--audio -Cz--fast -o "$out" src/space-mines.c
    cp "$out" "$out.bin"
    bss=$(grep -E '^__BSS_END_head' "$out.map" | sed -E 's/.*\$([0-9A-Fa-f]+).*/\1/')
    echo "$out.bin $(wc -c < "$out.bin") bytes BSS_END=\$$bss"
    python3 -c "import sys; sys.exit(0 if int('$bss',16) < 0x4000 else 1)" || {
        echo "ERRO: BSS de $out >= \$4000"; exit 1; }
}
build_one space-mines -subtype=gaming
build_one space-mines-basic
build_one space-mines-mono -subtype=gaming -DMONO
build_one space-mines-mono-basic -DMONO
build_one space-mines-sg6 -subtype=gaming -DSG6
build_one space-mines-sg6-basic -DSG6
ls -lh space-mines.bin space-mines.cas space-mines.wav \
       space-mines-basic.bin space-mines-basic.cas space-mines-basic.wav \
       space-mines-mono.bin space-mines-mono.cas space-mines-mono.wav \
       space-mines-mono-basic.bin space-mines-mono-basic.cas \
       space-mines-mono-basic.wav \
       space-mines-sg6.bin space-mines-sg6.cas space-mines-sg6.wav \
       space-mines-sg6-basic.bin space-mines-sg6-basic.cas \
       space-mines-sg6-basic.wav
