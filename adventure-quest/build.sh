#!/bin/sh
# Recompila o ADVENTURE QUEST MC-1000 nas tres variantes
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
    zcc +mc1000 "$@" -create-app -m -O3 -Cz--audio -Cz--fast -o "$out" src/adventure-quest.c
    cp "$out" "$out.bin"
    bss=$(grep -E '^__BSS_END_head' "$out.map" | sed -E 's/.*\$([0-9A-Fa-f]+).*/\1/')
    echo "$out.bin $(wc -c < "$out.bin") bytes BSS_END=\$$bss"
    python3 -c "import sys; sys.exit(0 if int('$bss',16) < 0x4000 else 1)" || {
        echo "ERRO: BSS de $out >= \$4000"; exit 1; }
}
build_one adventure-quest -subtype=gaming
build_one adventure-quest-basic
build_one adventure-quest-mono -subtype=gaming -DMONO
build_one adventure-quest-mono-basic -DMONO
build_one adventure-quest-sg6 -subtype=gaming -DSG6
build_one adventure-quest-sg6-basic -DSG6
ls -lh adventure-quest.bin adventure-quest.cas adventure-quest.wav \
       adventure-quest-basic.bin adventure-quest-basic.cas adventure-quest-basic.wav \
       adventure-quest-mono.bin adventure-quest-mono.cas adventure-quest-mono.wav \
       adventure-quest-mono-basic.bin adventure-quest-mono-basic.cas \
       adventure-quest-mono-basic.wav \
       adventure-quest-sg6.bin adventure-quest-sg6.cas adventure-quest-sg6.wav \
       adventure-quest-sg6-basic.bin adventure-quest-sg6-basic.cas \
       adventure-quest-sg6-basic.wav
