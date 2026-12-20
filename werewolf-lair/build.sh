#!/bin/sh
# Recompila o Werewolf Lair ZX81 MC-1000 nas tres variantes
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
    zcc +mc1000 "$@" -create-app -m -O3 -Cz--audio -Cz--fast -o "$out" src/werewolf-lair.c
    cp "$out" "$out.bin"
    bss=$(grep -E '^__BSS_END_head' "$out.map" | sed -E 's/.*\$([0-9A-Fa-f]+).*/\1/')
    echo "$out.bin $(wc -c < "$out.bin") bytes BSS_END=\$$bss"
    python3 -c "import sys; sys.exit(0 if int('$bss',16) < 0x4000 else 1)" || {
        echo "ERRO: BSS de $out >= \$4000"; exit 1; }
}
build_one werewolf-lair -subtype=gaming
build_one werewolf-lair-basic
build_one werewolf-lair-mono -subtype=gaming -DMONO
build_one werewolf-lair-mono-basic -DMONO
build_one werewolf-lair-sg6 -subtype=gaming -DSG6
build_one werewolf-lair-sg6-basic -DSG6
ls -lh werewolf-lair.bin werewolf-lair.cas werewolf-lair.wav \
       werewolf-lair-basic.bin werewolf-lair-basic.cas werewolf-lair-basic.wav \
       werewolf-lair-mono.bin werewolf-lair-mono.cas werewolf-lair-mono.wav \
       werewolf-lair-mono-basic.bin werewolf-lair-mono-basic.cas \
       werewolf-lair-mono-basic.wav \
       werewolf-lair-sg6.bin werewolf-lair-sg6.cas werewolf-lair-sg6.wav \
       werewolf-lair-sg6-basic.bin werewolf-lair-sg6-basic.cas \
       werewolf-lair-sg6-basic.wav
