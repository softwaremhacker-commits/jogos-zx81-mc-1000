#!/bin/sh
# Recompila o BAR BILLIARDS (ZX81) MC-1000 nas tres variantes (colorida
# CG6, monocromatica fiel RG6/HGR -DMONO e semigrafica de
# blocos SG6 -DSG6), cada uma com a fita principal
# (TLOAD/gaming) e a alternativa (BASIC LOAD+RUN). Usa o
# z88dk local do projeto do Freeway se existir, senao o do
# PATH. Confere BSS < $4000 (maquina de 16 KB).
set -e
cd "$(dirname "$0")"
if [ -x "$HOME/workspace/projects/freeway-mc1000/tools/z88dk/bin/zcc" ]; then
    Z88DK_HOME="$HOME/workspace/projects/freeway-mc1000/tools/z88dk"
    PATH="$Z88DK_HOME/bin:$PATH"
    ZCCCFG="$Z88DK_HOME/lib/config"
    export Z88DK_HOME PATH ZCCCFG
fi
zcc +mc1000 -subtype=gaming -create-app -m -O3 -Cz--audio -Cz--fast -o bar-billiards-zx81 src/bar-billiards-zx81.c
cp bar-billiards-zx81 bar-billiards-zx81.bin
zcc +mc1000 -create-app -m -O3 -Cz--audio -Cz--fast -o bar-billiards-zx81-basic src/bar-billiards-zx81.c
cp bar-billiards-zx81-basic bar-billiards-zx81-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o bar-billiards-zx81-mono src/bar-billiards-zx81.c
cp bar-billiards-zx81-mono bar-billiards-zx81-mono.bin
zcc +mc1000 -create-app -m -O3 -DMONO -Cz--audio -Cz--fast -o bar-billiards-zx81-mono-basic src/bar-billiards-zx81.c
cp bar-billiards-zx81-mono-basic bar-billiards-zx81-mono-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o bar-billiards-zx81-sg6 src/bar-billiards-zx81.c
cp bar-billiards-zx81-sg6 bar-billiards-zx81-sg6.bin
zcc +mc1000 -create-app -m -O3 -DSG6 -Cz--audio -Cz--fast -o bar-billiards-zx81-sg6-basic src/bar-billiards-zx81.c
cp bar-billiards-zx81-sg6-basic bar-billiards-zx81-sg6-basic.bin
python3 - <<'PY'
import re, sys
for name in ("bar-billiards-zx81", "bar-billiards-zx81-basic",
             "bar-billiards-zx81-mono", "bar-billiards-zx81-mono-basic",
             "bar-billiards-zx81-sg6", "bar-billiards-zx81-sg6-basic"):
    end = None
    for line in open(name + ".map"):
        m = re.match(r"__BSS_END_tail\s+=\s+\$([0-9A-Fa-f]+)", line)
        if m:
            end = int(m.group(1), 16)
    print("%s: BSS termina em $%04X" % (name, end))
    if end is None or end >= 0x4000:
        sys.exit("ERRO: %s nao cabe em 16 KB" % name)
PY
ls -lh bar-billiards-zx81.bin bar-billiards-zx81.cas bar-billiards-zx81.wav \
       bar-billiards-zx81-basic.bin bar-billiards-zx81-basic.cas bar-billiards-zx81-basic.wav \
       bar-billiards-zx81-mono.bin bar-billiards-zx81-mono.cas bar-billiards-zx81-mono.wav \
       bar-billiards-zx81-mono-basic.bin bar-billiards-zx81-mono-basic.cas \
       bar-billiards-zx81-mono-basic.wav \
       bar-billiards-zx81-sg6.bin bar-billiards-zx81-sg6.cas bar-billiards-zx81-sg6.wav \
       bar-billiards-zx81-sg6-basic.bin bar-billiards-zx81-sg6-basic.cas \
       bar-billiards-zx81-sg6-basic.wav
