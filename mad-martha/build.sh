#!/bin/sh
# Recompila o MAD MARTHA ZX81 MC-1000 nas tres variantes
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
    zcc +mc1000 "$@" -create-app -m -O3 -Cz--audio -Cz--fast -o "$out" src/mad-martha.c
    cp "$out" "$out.bin"
    bss=$(grep -E '^__BSS_END_head' "$out.map" | sed -E 's/.*\$([0-9A-Fa-f]+).*/\1/')
    echo "$out.bin $(wc -c < "$out.bin") bytes BSS_END=\$$bss"
    python3 -c "import sys; sys.exit(0 if int('$bss',16) < 0x4000 else 1)" || {
        echo "ERRO: BSS de $out >= \$4000"; exit 1; }
}
build_one mad-martha -subtype=gaming
build_one mad-martha-basic
build_one mad-martha-mono -subtype=gaming -DMONO
build_one mad-martha-mono-basic -DMONO
build_one mad-martha-sg6 -subtype=gaming -DSG6
build_one mad-martha-sg6-basic -DSG6
ls -lh mad-martha.bin mad-martha.cas mad-martha.wav \
       mad-martha-basic.bin mad-martha-basic.cas mad-martha-basic.wav \
       mad-martha-mono.bin mad-martha-mono.cas mad-martha-mono.wav \
       mad-martha-mono-basic.bin mad-martha-mono-basic.cas \
       mad-martha-mono-basic.wav \
       mad-martha-sg6.bin mad-martha-sg6.cas mad-martha-sg6.wav \
       mad-martha-sg6-basic.bin mad-martha-sg6-basic.cas \
       mad-martha-sg6-basic.wav
