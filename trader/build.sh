#!/bin/sh
# Recompila o TRADER MC-1000 nas duas versoes (CG6 colorida
# principal e fiel monocromatica RG6/HGR), cada uma TLOAD
# (-subtype=gaming) e BASIC (LOAD+RUN). Usa o z88dk local do
# projeto do Freeway se existir, senao o do PATH. Confere
# BSS < $4000 (maquina de 16 KB).
set -e
cd "$(dirname "$0")"
if [ -x "$HOME/workspace/projects/freeway-mc1000/tools/z88dk/bin/zcc" ]; then
    Z88DK_HOME="$HOME/workspace/projects/freeway-mc1000/tools/z88dk"
    PATH="$Z88DK_HOME/bin:$PATH"
    ZCCCFG="$Z88DK_HOME/lib/config"
    export Z88DK_HOME PATH ZCCCFG
fi
for modo in cg6 rg6; do
    if [ "$modo" = rg6 ]; then DEF=-DVIDEO_RG6=1; else DEF=-DVIDEO_RG6=0; fi
    zcc +mc1000 -subtype=gaming -create-app -m -O3 $DEF -pragma-define:CRT_ENABLE_STDIO=0 -Cz--audio -Cz--fast -o trader-$modo src/trader.c
    cp trader-$modo trader-$modo.bin
    zcc +mc1000 -create-app -m -O3 $DEF -pragma-define:CRT_ENABLE_STDIO=0 -Cz--audio -Cz--fast -o trader-$modo-basic src/trader.c
    cp trader-$modo-basic trader-$modo-basic.bin
done
python3 - <<'PY'
import re, sys
for name in ("trader-cg6", "trader-cg6-basic",
             "trader-rg6", "trader-rg6-basic"):
    end = None
    for line in open(name + ".map"):
        m = re.match(r"__BSS_END_tail\s+=\s+\$([0-9A-Fa-f]+)", line)
        if m:
            end = int(m.group(1), 16)
    print("%s: BSS termina em $%04X" % (name, end))
    if end is None or end >= 0x4000:
        sys.exit("ERRO: %s nao cabe em 16 KB" % name)
PY
ls -lh trader-cg6.bin trader-cg6.cas trader-cg6.wav \
       trader-cg6-basic.bin trader-cg6-basic.cas trader-cg6-basic.wav \
       trader-rg6.bin trader-rg6.cas trader-rg6.wav \
       trader-rg6-basic.bin trader-rg6-basic.cas trader-rg6-basic.wav
