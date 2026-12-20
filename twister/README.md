# Twister — ZX81/TS1000 → CCE MC-1000

Sequência 128 do conjunto ZX 81 - MC 1000.
Preparado por Marcelo Coelho Silva.

## Confirmação (com distinção declarada)

O cogitado era o Twister de jogo de festa, mas esse não
tem edição ZX81/TS1000 confirmada; no ZX Spectrum há
Twister (System 3, 1986) e um puzzle Twister 16K. O
título ZX81/TS1000 confirmado é o **TWISTER.P da TSLIB
v1.01**, no INDEX do NVG
(`ftp.nvg.org/pub/sinclair/zx81/snaps/INDEX`): "stay on
the track and keep driving" — jogo de dirigir, ficar na
pista. É esse que foi convertido, sem troca de título;
slug `twister` conferido livre no catálogo, no `repo/` e
na sequência 128 antes de escrever. Mecânica recriada
dessa descrição pública, código e arte próprios, sem
ROM, listagem ou arte copiados. Textos em pt-BR sem
acentos.

## Como jogar

A pista serpenteia e rola para baixo; dirija o carro
embaixo sem sair do asfalto até a distância-meta. Sair
da pista conta uma saída e recoloca o carro no centro;
3 saídas encerram. Pontos = distância × 10 − saídas ×
30 (mínimo 0); maior é melhor, com recorde na sessão.

- Teclado: **O/P** dirige, **M** começa, **T** pausa
  (ENTER volta, T no pause vai ao título), **H** ajuda.
- Joystick 1: **Y/1** dirige, **fogo** começa. Q é o
  baixo só do joystick e é inerte no teclado; não
  misture teclado e joystick na mesma partida — quem
  começa define o modo.
- Opções no título: **A** velocidade (lento/normal/
  rápido/veloz), **Z** largura da pista (13/11/9/7),
  **2** meta de distância (50/90/140/200).

## Adaptações declaradas

A descrição da TSLIB só diz ficar na pista e seguir
dirigindo; o resto é desenho desta conversão: pista
vertical de 18 linhas que serpenteia aos poucos, carro
fixo embaixo, opções de velocidade/largura/meta, limite
de 3 saídas com recolocação no centro e pontuação por
distância. Nenhum dado do programa original foi usado.

## Versões e fitas

3 versões × 2 cargas = 6 builds, 12 fitas WAV/CAS:

- CG6 colorida (grama verde, pista azul, carro
  vermelho): `twister` (gaming/`TLOAD`) e
  `twister-basic` (reserva BASIC `LOAD`+`RUN`).
- RG6 fiel monocromática (preta sobre branco):
  `twister-mono` e `twister-mono-basic`.
- SG6 em blocos (tela toda em blocos, placar em letras
  de bloco): `twister-sg6` e `twister-sg6-basic`.

Cada build tem `.bin`/`.map` ao lado das fitas. BSS_END
abaixo de $4000 (cabe em 16 KB) nos 6: CG6 $22FA,
CG6-basic $24D8, RG6 $231A, RG6-basic $24F8, SG6 $23FF,
SG6-basic $25DD. `./build.sh` recompila tudo e confere.

Carga: copie o WAV para a pasta das ROMs, inicie no
BASIC, monte e rebobine a fita, digite `TLOAD` e dê
Play. Na reserva `-basic`: `LOAD`, Play, depois `RUN`
(rebobine antes de repetir).

Modo de jogo com IRQ própria, desenho incremental sem
flicker, teclado direto da matriz AY (reg7 reescrito a
cada varredura). Na SG6 a tela toda é em blocos (A/S
global na porta $80, sem mistura texto+blocos célula a
célula); placar e mensagens vão em letras de bloco.

## Testes

Smoke test Z80 sem pokes (só leitura de variáveis),
mesmo roteiro nas 3 versões, com o venv
`~/workspace/.venvs/life-smoke`:
`tests/smoke_z80.py <binário>` — **33/33 na CG6,
33/33 na RG6 e 33/33 na SG6**. O roteiro confere
título/opções/ajuda, início por teclado e joystick,
Q inerte no teclado e O inerte no joystick, dirigir
para os dois lados, pista rolando e distância andando,
direção guiada só por teclas até a meta (vitória e
recorde = pontos), nova partida, pausa e AY sem
violação de direção. Os 6 previews (`preview*.png`)
saem do próprio smoke e foram conferidos visualmente
(RG6 preta sobre branco).

O que o smoke **não** prova: carga de fita, cores
exatas, ritmo e teclado/joystick no MAME4droid real são
teste de Marcelo. A SG6 não tem teste em hardware e o
EMU1000 não renderiza SG6.

## Arquivos

- `src/twister.c` — fonte C original (z88dk `+mc1000`)
- `build.sh` — recompila os 6 builds e confere BSS < $4000
- `tests/smoke_z80.py` — smoke test Z80
- `twister*` — binários `.bin`/`.map` e fitas `.wav`/`.cas`
- `preview*.png` — 6 previews (jogo e título × 3 versões)
