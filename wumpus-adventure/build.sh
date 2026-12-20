#!/bin/sh
# Recompila o WUMPUS ADVENTURE MC-1000 nas tres variantes (colorida
# CG6, monocromatica fiel RG6/HGR -DMONO e semigrafica de
# blocos SG6 -DSG6), cada uma com a fita
# principal (TLOAD/gaming) e a alternativa (BASIC LOAD+RUN).
# Usa o z88dk local do projeto do Freeway se existir, senao o do PATH.
set -e
cd "$(dirname "$0")"
if [ -x "$HOME/workspace/projects/freeway-mc1000/tools/z88dk/bin/zcc" ]; then
    Z88DK_HOME="$HOME/workspace/projects/freeway-mc1000/tools/z88dk"
    PATH="$Z88DK_HOME/bin:$PATH"
    ZCCCFG="$Z88DK_HOME/lib/config"
    export Z88DK_HOME PATH ZCCCFG
fi
zcc +mc1000 -subtype=gaming -create-app -m -O3 -Cz--audio -Cz--fast -o wumpus-adventure src/wumpus-adventure.c
cp wumpus-adventure wumpus-adventure.bin
zcc +mc1000 -create-app -m -O3 -Cz--audio -Cz--fast -o wumpus-adventure-basic src/wumpus-adventure.c
cp wumpus-adventure-basic wumpus-adventure-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o wumpus-adventure-mono src/wumpus-adventure.c
cp wumpus-adventure-mono wumpus-adventure-mono.bin
zcc +mc1000 -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o wumpus-adventure-mono-basic src/wumpus-adventure.c
cp wumpus-adventure-mono-basic wumpus-adventure-mono-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o wumpus-adventure-sg6 src/wumpus-adventure.c
cp wumpus-adventure-sg6 wumpus-adventure-sg6.bin
zcc +mc1000 -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o wumpus-adventure-sg6-basic src/wumpus-adventure.c
cp wumpus-adventure-sg6-basic wumpus-adventure-sg6-basic.bin
python3 - <<'PYEOF'
import re, sys
for name in ("wumpus-adventure", "wumpus-adventure-basic", "wumpus-adventure-mono",
             "wumpus-adventure-mono-basic", "wumpus-adventure-sg6",
             "wumpus-adventure-sg6-basic"):
    end = None
    for line in open(name + ".map"):
        m = re.match(r"__BSS_END_tail\s+=\s+\$([0-9A-Fa-f]+)", line)
        if m:
            end = int(m.group(1), 16)
    print("%s: BSS termina em $%04X" % (name, end))
    if end is None or end >= 0x4000:
        sys.exit("ERRO: %s nao cabe em 16 KB" % name)
PYEOF
ls -lh wumpus-adventure.bin wumpus-adventure.cas wumpus-adventure.wav \
       wumpus-adventure-basic.bin wumpus-adventure-basic.cas wumpus-adventure-basic.wav \
       wumpus-adventure-mono.bin wumpus-adventure-mono.cas wumpus-adventure-mono.wav \
       wumpus-adventure-mono-basic.bin wumpus-adventure-mono-basic.cas \
       wumpus-adventure-mono-basic.wav \
       wumpus-adventure-sg6.bin wumpus-adventure-sg6.cas wumpus-adventure-sg6.wav \
       wumpus-adventure-sg6-basic.bin wumpus-adventure-sg6-basic.cas \
       wumpus-adventure-sg6-basic.wav
