#!/bin/sh
# Recompila o FUN PARK MC-1000 nas tres variantes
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
    zcc +mc1000 "$@" -create-app -m -O3 -Cz--audio -Cz--fast -o "$out" src/fun-park.c
    cp "$out" "$out.bin"
    bss=$(grep -E '^__BSS_END_head' "$out.map" | sed -E 's/.*\$([0-9A-Fa-f]+).*/\1/')
    echo "$out.bin $(wc -c < "$out.bin") bytes BSS_END=\$$bss"
    python3 -c "import sys; sys.exit(0 if int('$bss',16) < 0x4000 else 1)" || {
        echo "ERRO: BSS de $out >= \$4000"; exit 1; }
}
build_one fun-park -subtype=gaming
build_one fun-park-basic
build_one fun-park-mono -subtype=gaming -DMONO
build_one fun-park-mono-basic -DMONO
build_one fun-park-sg6 -subtype=gaming -DSG6
build_one fun-park-sg6-basic -DSG6
ls -lh fun-park.bin fun-park.cas fun-park.wav \
       fun-park-basic.bin fun-park-basic.cas fun-park-basic.wav \
       fun-park-mono.bin fun-park-mono.cas fun-park-mono.wav \
       fun-park-mono-basic.bin fun-park-mono-basic.cas \
       fun-park-mono-basic.wav \
       fun-park-sg6.bin fun-park-sg6.cas fun-park-sg6.wav \
       fun-park-sg6-basic.bin fun-park-sg6-basic.cas \
       fun-park-sg6-basic.wav
