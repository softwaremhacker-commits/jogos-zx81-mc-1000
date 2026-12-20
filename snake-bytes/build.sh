#!/bin/sh
# Recompila o snake-bytes ZX81 MC-1000 nas tres variantes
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
    zcc +mc1000 "$@" -create-app -m -O3 -Cz--audio -Cz--fast -o "$out" src/snake-bytes.c
    cp "$out" "$out.bin"
    bss=$(grep -E '^__BSS_END_head' "$out.map" | sed -E 's/.*\$([0-9A-Fa-f]+).*/\1/')
    echo "$out.bin $(wc -c < "$out.bin") bytes BSS_END=\$$bss"
    python3 -c "import sys; sys.exit(0 if int('$bss',16) < 0x4000 else 1)" || {
        echo "ERRO: BSS de $out >= \$4000"; exit 1; }
}
build_one snake-bytes -subtype=gaming
build_one snake-bytes-basic
build_one snake-bytes-mono -subtype=gaming -DMONO
build_one snake-bytes-mono-basic -DMONO
build_one snake-bytes-sg6 -subtype=gaming -DSG6
build_one snake-bytes-sg6-basic -DSG6
ls -lh snake-bytes.bin snake-bytes.cas snake-bytes.wav \
       snake-bytes-basic.bin snake-bytes-basic.cas snake-bytes-basic.wav \
       snake-bytes-mono.bin snake-bytes-mono.cas snake-bytes-mono.wav \
       snake-bytes-mono-basic.bin snake-bytes-mono-basic.cas \
       snake-bytes-mono-basic.wav \
       snake-bytes-sg6.bin snake-bytes-sg6.cas snake-bytes-sg6.wav \
       snake-bytes-sg6-basic.bin snake-bytes-sg6-basic.cas \
       snake-bytes-sg6-basic.wav
