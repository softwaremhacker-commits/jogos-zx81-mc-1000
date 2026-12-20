#!/bin/sh
# Recompila o VOLCANIC DUNGEON MC-1000 nas tres variantes (colorida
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
zcc +mc1000 -subtype=gaming -create-app -m -O3 -Cz--audio -Cz--fast -o volcanic-dungeon src/volcanic-dungeon.c
cp volcanic-dungeon volcanic-dungeon.bin
zcc +mc1000 -create-app -m -O3 -Cz--audio -Cz--fast -o volcanic-dungeon-basic src/volcanic-dungeon.c
cp volcanic-dungeon-basic volcanic-dungeon-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o volcanic-dungeon-mono src/volcanic-dungeon.c
cp volcanic-dungeon-mono volcanic-dungeon-mono.bin
zcc +mc1000 -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o volcanic-dungeon-mono-basic src/volcanic-dungeon.c
cp volcanic-dungeon-mono-basic volcanic-dungeon-mono-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o volcanic-dungeon-sg6 src/volcanic-dungeon.c
cp volcanic-dungeon-sg6 volcanic-dungeon-sg6.bin
zcc +mc1000 -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o volcanic-dungeon-sg6-basic src/volcanic-dungeon.c
cp volcanic-dungeon-sg6-basic volcanic-dungeon-sg6-basic.bin
python3 - <<'PYEOF'
import re, sys
for name in ("volcanic-dungeon", "volcanic-dungeon-basic", "volcanic-dungeon-mono",
             "volcanic-dungeon-mono-basic", "volcanic-dungeon-sg6",
             "volcanic-dungeon-sg6-basic"):
    end = None
    for line in open(name + ".map"):
        m = re.match(r"__BSS_END_tail\s+=\s+\$([0-9A-Fa-f]+)", line)
        if m:
            end = int(m.group(1), 16)
    print("%s: BSS termina em $%04X" % (name, end))
    if end is None or end >= 0x4000:
        sys.exit("ERRO: %s nao cabe em 16 KB" % name)
PYEOF
ls -lh volcanic-dungeon.bin volcanic-dungeon.cas volcanic-dungeon.wav \
       volcanic-dungeon-basic.bin volcanic-dungeon-basic.cas volcanic-dungeon-basic.wav \
       volcanic-dungeon-mono.bin volcanic-dungeon-mono.cas volcanic-dungeon-mono.wav \
       volcanic-dungeon-mono-basic.bin volcanic-dungeon-mono-basic.cas \
       volcanic-dungeon-mono-basic.wav \
       volcanic-dungeon-sg6.bin volcanic-dungeon-sg6.cas volcanic-dungeon-sg6.wav \
       volcanic-dungeon-sg6-basic.bin volcanic-dungeon-sg6-basic.cas \
       volcanic-dungeon-sg6-basic.wav
