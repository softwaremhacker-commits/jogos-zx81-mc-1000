#!/bin/sh
# Recompila o Ping Pong ZX81 MC-1000 nas tres variantes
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
    zcc +mc1000 "$@" -create-app -m -O3 -Cz--audio -Cz--fast -o "$out" src/ping-pong.c
    cp "$out" "$out.bin"
    bss=$(grep -E '^__BSS_END_head' "$out.map" | sed -E 's/.*\$([0-9A-Fa-f]+).*/\1/')
    echo "$out.bin $(wc -c < "$out.bin") bytes BSS_END=\$$bss"
    python3 -c "import sys; sys.exit(0 if int('$bss',16) < 0x4000 else 1)" || {
        echo "ERRO: BSS de $out >= \$4000"; exit 1; }
}
build_one ping-pong -subtype=gaming
build_one ping-pong-basic
build_one ping-pong-mono -subtype=gaming -DMONO
build_one ping-pong-mono-basic -DMONO
build_one ping-pong-sg6 -subtype=gaming -DSG6
build_one ping-pong-sg6-basic -DSG6
ls -lh ping-pong.bin ping-pong.cas ping-pong.wav \
       ping-pong-basic.bin ping-pong-basic.cas ping-pong-basic.wav \
       ping-pong-mono.bin ping-pong-mono.cas ping-pong-mono.wav \
       ping-pong-mono-basic.bin ping-pong-mono-basic.cas \
       ping-pong-mono-basic.wav \
       ping-pong-sg6.bin ping-pong-sg6.cas ping-pong-sg6.wav \
       ping-pong-sg6-basic.bin ping-pong-sg6-basic.cas \
       ping-pong-sg6-basic.wav
