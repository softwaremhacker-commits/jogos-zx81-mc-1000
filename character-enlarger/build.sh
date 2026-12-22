#!/bin/sh
# Recompila o character-enlarger ZX81 MC-1000 nas tres variantes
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
    zcc +mc1000 "$@" -create-app -m -O3 -Cz--audio -Cz--fast -o "$out" src/character-enlarger.c
    cp "$out" "$out.bin"
    bss=$(grep -E '^__BSS_END_head' "$out.map" | sed -E 's/.*\$([0-9A-Fa-f]+).*/\1/')
    echo "$out.bin $(wc -c < "$out.bin") bytes BSS_END=\$$bss"
    python3 -c "import sys; sys.exit(0 if int('$bss',16) < 0x4000 else 1)" || {
        echo "ERRO: BSS de $out >= \$4000"; exit 1; }
}
build_one character-enlarger -subtype=gaming
build_one character-enlarger-basic
build_one character-enlarger-mono -subtype=gaming -DMONO
build_one character-enlarger-mono-basic -DMONO
build_one character-enlarger-sg6 -subtype=gaming -DSG6
build_one character-enlarger-sg6-basic -DSG6
ls -lh character-enlarger.bin character-enlarger.cas character-enlarger.wav \
       character-enlarger-basic.bin character-enlarger-basic.cas character-enlarger-basic.wav \
       character-enlarger-mono.bin character-enlarger-mono.cas character-enlarger-mono.wav \
       character-enlarger-mono-basic.bin character-enlarger-mono-basic.cas \
       character-enlarger-mono-basic.wav \
       character-enlarger-sg6.bin character-enlarger-sg6.cas character-enlarger-sg6.wav \
       character-enlarger-sg6-basic.bin character-enlarger-sg6-basic.cas \
       character-enlarger-sg6-basic.wav
