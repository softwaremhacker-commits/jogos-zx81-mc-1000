#!/bin/sh
# Recompila o educational-programs ZX81 MC-1000 nas tres variantes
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
    zcc +mc1000 "$@" -create-app -m -O3 -Cz--audio -Cz--fast -o "$out" src/educational-programs.c
    cp "$out" "$out.bin"
    bss=$(grep -E '^__BSS_END_head' "$out.map" | sed -E 's/.*\$([0-9A-Fa-f]+).*/\1/')
    echo "$out.bin $(wc -c < "$out.bin") bytes BSS_END=\$$bss"
    python3 -c "import sys; sys.exit(0 if int('$bss',16) < 0x4000 else 1)" || {
        echo "ERRO: BSS de $out >= \$4000"; exit 1; }
}
build_one educational-programs -subtype=gaming
build_one educational-programs-basic
build_one educational-programs-mono -subtype=gaming -DMONO
build_one educational-programs-mono-basic -DMONO
build_one educational-programs-sg6 -subtype=gaming -DSG6
build_one educational-programs-sg6-basic -DSG6
ls -lh educational-programs.bin educational-programs.cas educational-programs.wav \
       educational-programs-basic.bin educational-programs-basic.cas educational-programs-basic.wav \
       educational-programs-mono.bin educational-programs-mono.cas educational-programs-mono.wav \
       educational-programs-mono-basic.bin educational-programs-mono-basic.cas \
       educational-programs-mono-basic.wav \
       educational-programs-sg6.bin educational-programs-sg6.cas educational-programs-sg6.wav \
       educational-programs-sg6-basic.bin educational-programs-sg6-basic.cas \
       educational-programs-sg6-basic.wav
