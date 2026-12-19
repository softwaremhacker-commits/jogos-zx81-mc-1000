#!/bin/sh
# Recompila o PLANET OF DEATH MC-1000 nas duas variantes
# (colorida CG6 e fiel monocromatica RG6/HGR -DMONO), cada uma
# com a fita principal (TLOAD/gaming) e a alternativa (BASIC
# LOAD+RUN). Usa o z88dk local do projeto do Freeway se existir,
# senao o do PATH. Confere BSS < $4000 (maquina de 16 KB).
set -e
cd "$(dirname "$0")"
if [ -x "$HOME/workspace/projects/freeway-mc1000/tools/z88dk/bin/zcc" ]; then
    Z88DK_HOME="$HOME/workspace/projects/freeway-mc1000/tools/z88dk"
    PATH="$Z88DK_HOME/bin:$PATH"
    ZCCCFG="$Z88DK_HOME/lib/config"
    export Z88DK_HOME PATH ZCCCFG
fi
zcc +mc1000 -subtype=gaming -create-app -m -O3 -pragma-define:CRT_ENABLE_STDIO=0 -Cz--audio -Cz--fast -o planet-of-death src/planet-of-death.c
cp planet-of-death planet-of-death.bin
zcc +mc1000 -create-app -m -O3 -pragma-define:CRT_ENABLE_STDIO=0 -Cz--audio -Cz--fast -o planet-of-death-basic src/planet-of-death.c
cp planet-of-death-basic planet-of-death-basic.bin
zcc +mc1000 -subtype=gaming -create-app -m -O3 -pragma-define:CRT_ENABLE_STDIO=0 -DMONO -Cz--audio -Cz--fast -o planet-of-death-mono src/planet-of-death.c
cp planet-of-death-mono planet-of-death-mono.bin
zcc +mc1000 -create-app -m -O3 -pragma-define:CRT_ENABLE_STDIO=0 -DMONO -Cz--audio -Cz--fast -o planet-of-death-mono-basic src/planet-of-death.c
cp planet-of-death-mono-basic planet-of-death-mono-basic.bin
python3 - <<'PY'
import re, sys
for name in ("planet-of-death", "planet-of-death-basic",
             "planet-of-death-mono", "planet-of-death-mono-basic"):
    end = None
    for line in open(name + ".map"):
        m = re.match(r"__BSS_END_tail\s+=\s+\$([0-9A-Fa-f]+)", line)
        if m:
            end = int(m.group(1), 16)
    print("%s: BSS termina em $%04X" % (name, end))
    if end is None or end >= 0x4000:
        sys.exit("ERRO: %s nao cabe em 16 KB" % name)
PY
ls -lh planet-of-death.bin planet-of-death.cas planet-of-death.wav \
       planet-of-death-basic.bin planet-of-death-basic.cas \
       planet-of-death-basic.wav planet-of-death-mono.bin \
       planet-of-death-mono.cas planet-of-death-mono.wav \
       planet-of-death-mono-basic.bin \
       planet-of-death-mono-basic.cas planet-of-death-mono-basic.wav
