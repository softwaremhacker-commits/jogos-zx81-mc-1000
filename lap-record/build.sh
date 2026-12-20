#!/bin/sh
# Recompila o LAP RECORD ZX81 MC-1000 nas tres variantes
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
    zcc +mc1000 "$@" -create-app -m -O3 -Cz--audio -Cz--fast -o "$out" src/lap-record.c
    cp "$out" "$out.bin"
    bss=$(grep -E '^__BSS_END_head' "$out.map" | sed -E 's/.*\$([0-9A-Fa-f]+).*/\1/')
    echo "$out.bin $(wc -c < "$out.bin") bytes BSS_END=\$$bss"
    python3 -c "import sys; sys.exit(0 if int('$bss',16) < 0x4000 else 1)" || {
        echo "ERRO: BSS de $out >= \$4000"; exit 1; }
}
build_one lap-record -subtype=gaming
build_one lap-record-basic
build_one lap-record-mono -subtype=gaming -DMONO
build_one lap-record-mono-basic -DMONO
build_one lap-record-sg6 -subtype=gaming -DSG6
build_one lap-record-sg6-basic -DSG6
ls -lh lap-record.bin lap-record.cas lap-record.wav \
       lap-record-basic.bin lap-record-basic.cas lap-record-basic.wav \
       lap-record-mono.bin lap-record-mono.cas lap-record-mono.wav \
       lap-record-mono-basic.bin lap-record-mono-basic.cas \
       lap-record-mono-basic.wav \
       lap-record-sg6.bin lap-record-sg6.cas lap-record-sg6.wav \
       lap-record-sg6-basic.bin lap-record-sg6-basic.cas \
       lap-record-sg6-basic.wav
