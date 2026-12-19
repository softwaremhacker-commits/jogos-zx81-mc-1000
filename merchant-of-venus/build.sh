#!/bin/sh
# Recompila o MERCHANT OF VENUS MC-1000 nas duas versoes (CG6 colorida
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
    zcc +mc1000 -subtype=gaming -create-app -m -O3 $DEF -pragma-define:CRT_ENABLE_STDIO=0 -Cz--audio -Cz--fast -o merchant-of-venus-$modo src/merchant-of-venus.c
    cp merchant-of-venus-$modo merchant-of-venus-$modo.bin
    zcc +mc1000 -create-app -m -O3 $DEF -pragma-define:CRT_ENABLE_STDIO=0 -Cz--audio -Cz--fast -o merchant-of-venus-$modo-basic src/merchant-of-venus.c
    cp merchant-of-venus-$modo-basic merchant-of-venus-$modo-basic.bin
done
python3 - <<'PY'
import re, sys
for name in ("merchant-of-venus-cg6", "merchant-of-venus-cg6-basic",
             "merchant-of-venus-rg6", "merchant-of-venus-rg6-basic"):
    end = None
    for line in open(name + ".map"):
        m = re.match(r"__BSS_END_tail\s+=\s+\$([0-9A-Fa-f]+)", line)
        if m:
            end = int(m.group(1), 16)
    print("%s: BSS termina em $%04X" % (name, end))
    if end is None or end >= 0x4000:
        sys.exit("ERRO: %s nao cabe em 16 KB" % name)
PY
ls -lh merchant-of-venus-cg6.bin merchant-of-venus-cg6.cas merchant-of-venus-cg6.wav \
       merchant-of-venus-cg6-basic.bin merchant-of-venus-cg6-basic.cas merchant-of-venus-cg6-basic.wav \
       merchant-of-venus-rg6.bin merchant-of-venus-rg6.cas merchant-of-venus-rg6.wav \
       merchant-of-venus-rg6-basic.bin merchant-of-venus-rg6-basic.cas merchant-of-venus-rg6-basic.wav
