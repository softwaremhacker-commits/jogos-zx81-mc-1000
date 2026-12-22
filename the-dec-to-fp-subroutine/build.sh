#!/bin/sh
# Recompila o the-dec-to-fp-subroutine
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
    zcc +mc1000 "$@" -create-app -m -O3 -Cz--audio -Cz--fast -o "$out" src/the-dec-to-fp-subroutine.c
    cp "$out" "$out.bin"
    bss=$(grep -E '^__BSS_END_head' "$out.map" | sed -E 's/.*\$([0-9A-Fa-f]+).*/\1/')
    echo "$out.bin $(wc -c < "$out.bin") bytes BSS_END=\$$bss"
    python3 -c "import sys; sys.exit(0 if int('$bss',16) < 0x4000 else 1)" || {
        echo "ERRO: BSS de $out >= \$4000"; exit 1; }
}
build_one the-dec-to-fp-subroutine -subtype=gaming
build_one the-dec-to-fp-subroutine-basic
build_one the-dec-to-fp-subroutine-mono -subtype=gaming -DMONO
build_one the-dec-to-fp-subroutine-mono-basic -DMONO
build_one the-dec-to-fp-subroutine-sg6 -subtype=gaming -DSG6
build_one the-dec-to-fp-subroutine-sg6-basic -DSG6
ls -lh the-dec-to-fp-subroutine.bin the-dec-to-fp-subroutine.cas the-dec-to-fp-subroutine.wav \
       the-dec-to-fp-subroutine-basic.bin the-dec-to-fp-subroutine-basic.cas the-dec-to-fp-subroutine-basic.wav \
       the-dec-to-fp-subroutine-mono.bin the-dec-to-fp-subroutine-mono.cas the-dec-to-fp-subroutine-mono.wav \
       the-dec-to-fp-subroutine-mono-basic.bin the-dec-to-fp-subroutine-mono-basic.cas \
       the-dec-to-fp-subroutine-mono-basic.wav \
       the-dec-to-fp-subroutine-sg6.bin the-dec-to-fp-subroutine-sg6.cas the-dec-to-fp-subroutine-sg6.wav \
       the-dec-to-fp-subroutine-sg6-basic.bin the-dec-to-fp-subroutine-sg6-basic.cas \
       the-dec-to-fp-subroutine-sg6-basic.wav
