#!/bin/sh
# Recompila o anatomy-of-a-program-line ZX81 MC-1000 nas tres variantes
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
    zcc +mc1000 "$@" -create-app -m -O3 -Cz--audio -Cz--fast -o "$out" src/anatomy-of-a-program-line.c
    cp "$out" "$out.bin"
    bss=$(grep -E '^__BSS_END_head' "$out.map" | sed -E 's/.*\$([0-9A-Fa-f]+).*/\1/')
    echo "$out.bin $(wc -c < "$out.bin") bytes BSS_END=\$$bss"
    python3 -c "import sys; sys.exit(0 if int('$bss',16) < 0x4000 else 1)" || {
        echo "ERRO: BSS de $out >= \$4000"; exit 1; }
}
build_one anatomy-of-a-program-line -subtype=gaming
build_one anatomy-of-a-program-line-basic
build_one anatomy-of-a-program-line-mono -subtype=gaming -DMONO
build_one anatomy-of-a-program-line-mono-basic -DMONO
build_one anatomy-of-a-program-line-sg6 -subtype=gaming -DSG6
build_one anatomy-of-a-program-line-sg6-basic -DSG6
ls -lh anatomy-of-a-program-line.bin anatomy-of-a-program-line.cas anatomy-of-a-program-line.wav \
       anatomy-of-a-program-line-basic.bin anatomy-of-a-program-line-basic.cas anatomy-of-a-program-line-basic.wav \
       anatomy-of-a-program-line-mono.bin anatomy-of-a-program-line-mono.cas anatomy-of-a-program-line-mono.wav \
       anatomy-of-a-program-line-mono-basic.bin anatomy-of-a-program-line-mono-basic.cas \
       anatomy-of-a-program-line-mono-basic.wav \
       anatomy-of-a-program-line-sg6.bin anatomy-of-a-program-line-sg6.cas anatomy-of-a-program-line-sg6.wav \
       anatomy-of-a-program-line-sg6-basic.bin anatomy-of-a-program-line-sg6-basic.cas \
       anatomy-of-a-program-line-sg6-basic.wav
