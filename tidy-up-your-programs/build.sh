#!/bin/sh
# Recompila o tidy-up-your-programs ZX81 MC-1000 nas tres variantes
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
    zcc +mc1000 "$@" -create-app -m -O3 -Cz--audio -Cz--fast -o "$out" src/tidy-up-your-programs.c
    cp "$out" "$out.bin"
    bss=$(grep -E '^__BSS_END_head' "$out.map" | sed -E 's/.*\$([0-9A-Fa-f]+).*/\1/')
    echo "$out.bin $(wc -c < "$out.bin") bytes BSS_END=\$$bss"
    python3 -c "import sys; sys.exit(0 if int('$bss',16) < 0x4000 else 1)" || {
        echo "ERRO: BSS de $out >= \$4000"; exit 1; }
}
build_one tidy-up-your-programs -subtype=gaming
build_one tidy-up-your-programs-basic
build_one tidy-up-your-programs-mono -subtype=gaming -DMONO
build_one tidy-up-your-programs-mono-basic -DMONO
build_one tidy-up-your-programs-sg6 -subtype=gaming -DSG6
build_one tidy-up-your-programs-sg6-basic -DSG6
ls -lh tidy-up-your-programs.bin tidy-up-your-programs.cas tidy-up-your-programs.wav \
       tidy-up-your-programs-basic.bin tidy-up-your-programs-basic.cas tidy-up-your-programs-basic.wav \
       tidy-up-your-programs-mono.bin tidy-up-your-programs-mono.cas tidy-up-your-programs-mono.wav \
       tidy-up-your-programs-mono-basic.bin tidy-up-your-programs-mono-basic.cas \
       tidy-up-your-programs-mono-basic.wav \
       tidy-up-your-programs-sg6.bin tidy-up-your-programs-sg6.cas tidy-up-your-programs-sg6.wav \
       tidy-up-your-programs-sg6-basic.bin tidy-up-your-programs-sg6-basic.cas \
       tidy-up-your-programs-sg6-basic.wav
