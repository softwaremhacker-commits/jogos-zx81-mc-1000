#!/bin/sh
# Recompila o black-hole-destroyer ZX81 MC-1000 nas tres variantes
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
    zcc +mc1000 "$@" -create-app -m -O3 -Cz--audio -Cz--fast -o "$out" src/black-hole-destroyer.c
    cp "$out" "$out.bin"
    bss=$(grep -E '^__BSS_END_head' "$out.map" | sed -E 's/.*\$([0-9A-Fa-f]+).*/\1/')
    echo "$out.bin $(wc -c < "$out.bin") bytes BSS_END=\$$bss"
    python3 -c "import sys; sys.exit(0 if int('$bss',16) < 0x4000 else 1)" || {
        echo "ERRO: BSS de $out >= \$4000"; exit 1; }
}
build_one black-hole-destroyer -subtype=gaming
build_one black-hole-destroyer-basic
build_one black-hole-destroyer-mono -subtype=gaming -DMONO
build_one black-hole-destroyer-mono-basic -DMONO
build_one black-hole-destroyer-sg6 -subtype=gaming -DSG6
build_one black-hole-destroyer-sg6-basic -DSG6
ls -lh black-hole-destroyer.bin black-hole-destroyer.cas black-hole-destroyer.wav \
       black-hole-destroyer-basic.bin black-hole-destroyer-basic.cas black-hole-destroyer-basic.wav \
       black-hole-destroyer-mono.bin black-hole-destroyer-mono.cas black-hole-destroyer-mono.wav \
       black-hole-destroyer-mono-basic.bin black-hole-destroyer-mono-basic.cas \
       black-hole-destroyer-mono-basic.wav \
       black-hole-destroyer-sg6.bin black-hole-destroyer-sg6.cas black-hole-destroyer-sg6.wav \
       black-hole-destroyer-sg6-basic.bin black-hole-destroyer-sg6-basic.cas \
       black-hole-destroyer-sg6-basic.wav
