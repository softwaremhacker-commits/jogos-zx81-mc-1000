#!/bin/sh
# Recompila o sine-cos ZX81 MC-1000 nas tres variantes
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
    zcc +mc1000 "$@" -create-app -m -O3 -Cz--audio -Cz--fast -o "$out" src/sine-cos.c
    cp "$out" "$out.bin"
    bss=$(grep -E '^__BSS_END_head' "$out.map" | sed -E 's/.*\$([0-9A-Fa-f]+).*/\1/')
    echo "$out.bin $(wc -c < "$out.bin") bytes BSS_END=\$$bss"
    python3 -c "import sys; sys.exit(0 if int('$bss',16) < 0x4000 else 1)" || {
        echo "ERRO: BSS de $out >= \$4000"; exit 1; }
}
build_one sine-cos -subtype=gaming
build_one sine-cos-basic
build_one sine-cos-mono -subtype=gaming -DMONO
build_one sine-cos-mono-basic -DMONO
build_one sine-cos-sg6 -subtype=gaming -DSG6
build_one sine-cos-sg6-basic -DSG6
ls -lh sine-cos.bin sine-cos.cas sine-cos.wav \
       sine-cos-basic.bin sine-cos-basic.cas sine-cos-basic.wav \
       sine-cos-mono.bin sine-cos-mono.cas sine-cos-mono.wav \
       sine-cos-mono-basic.bin sine-cos-mono-basic.cas \
       sine-cos-mono-basic.wav \
       sine-cos-sg6.bin sine-cos-sg6.cas sine-cos-sg6.wav \
       sine-cos-sg6-basic.bin sine-cos-sg6-basic.cas \
       sine-cos-sg6-basic.wav
