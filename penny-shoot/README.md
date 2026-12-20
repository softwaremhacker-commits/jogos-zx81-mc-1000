# Penny Shoot — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 124 do conjunto **ZX 81 - MC 1000**.

## Troca declarada: Snap → Penny Shoot

**Snap não tem edição ZX81 confirmada.** Nas buscas
públicas (Sinclair Library, lista NVG/WOS de snaps
ZX81, Timex/Sinclair Computers, Spectrum Computing),
Snap só consta para **ZX Spectrum 16K** (editora não
registrada, Sinclair Library). Sem confirmação ZX81,
troquei pelo clássico confirmado abaixo e renomeei a
pasta reservada `snap/` para `penny-shoot/`.

## Confirmação da edição ZX81

**Penny Shoot**, da **Cassette Two de Michael Orwin**
(1982): dez jogos em BASIC para ZX81 16K, anunciada na
Sinclair User de novembro de 1982 (Reversi, Awari,
Laser Bases, Word Mastermind, Rectangles, Crash,
Roulette, Pontoon, Penny Shoot e Gun Command). A
resenha da Cassette Two no Spectrum Computing descreve:
você faz um robô atirar em moedas (pennies) que chovem
do céu. O slug `penny-shoot` não constava do catálogo,
do repo nem das pastas da sequência 124. É essa
mecânica que esta conversão recria, com código e arte
novos — nada copiado do original.

## Como jogar

- No título: **A** velocidade da chuva
  (lenta/normal/rápida/turbo), **Z** meta de acertos
  (5/10/15/20), **2** vidas (3/5/8/12), **H** ajuda.
- Comece com **M** (teclado) ou fogo/direção do
  joystick — quem começa escolhe o controle; não
  misture teclado e joystick na mesma partida.
- O robô anda no chão e atira para cima nas moedas
  que caem. Moeda vale 1, 2 ou 5 (pontos = valor × 10).
- Moeda que chega ao chão custa uma vida. Vence ao
  atingir a meta de acertos (bônus de 200); perde ao
  acabar as vidas. O nível sobe a cada 10 acertos
  (moedas mais rápidas e frequentes).
- **T** pausa (teclado), ENTER volta, **T** de novo
  volta ao título.

Controles: teclado **O/P** esquerda/direita, **M**
atira. Joystick 1: **Y/1** move (**Q** é só o baixo do
joystick, inerte neste jogo e no teclado), fogo atira.

## Adaptações declaradas

- Valores 1/2/5 nas moedas, pontos ×10 e bônus de
  vitória de 200 (a resenha não detalha pontuação).
- Meta de acertos, velocidade e vidas como opções no
  título; moeda no chão custa vida; nível a cada 10
  acertos. Um tiro por vez.
- Na SG6 o algarismo da moeda vira bloco vermelho
  sobre a moeda amarela (célula de cor única).
- Textos em pt-BR sem acentos (charset da máquina).

## Versões e fitas

Três versões, cada uma com fita principal
(gaming/`TLOAD`) e reserva BASIC (`LOAD` + `RUN`):
6 builds, 12 fitas WAV/CAS, tudo em 16 KB
(BSS_END conferido no `build.sh`):

| Versão | TLOAD | BASIC | BSS_END |
|---|---|---|---|
| CG6 colorida | `penny-shoot.wav` | `penny-shoot-basic.wav` | $2853 / $2A31 |
| RG6 monocromática fiel (preto sobre branco) | `penny-shoot-mono.wav` | `penny-shoot-mono-basic.wav` | $28AE / $2A8C |
| SG6 em blocos | `penny-shoot-sg6.wav` | `penny-shoot-sg6-basic.wav` | $2A15 / $2BF3 |

Carregar: copie o WAV para a pasta das ROMs, inicie a
máquina até o prompt BASIC, monte e rebobine a fita no
gerenciador de arquivos, digite `TLOAD` e dê Play no
controle da fita. Reserva: monte o `-basic.wav`, digite
`LOAD`, Play, depois `RUN` (rebobine antes de repetir).

Modo de jogo com IRQ própria, desenho incremental sem
flicker, teclado direto da matriz AY (reg7 reescrito a
cada varredura). Na SG6 a tela toda é em blocos (A/S
global na porta $80, sem mistura texto+blocos célula a
célula); placar e mensagens vão em letras de bloco.

## Testes

Smoke test Z80 sem pokes (só leitura de variáveis),
mesmo roteiro nas 3 versões, com o venv
`~/workspace/.venvs/life-smoke`:
`tests/smoke_z80.py <binário>` — **36/36 na CG6,
36/36 na RG6 e 36/36 na SG6**. O roteiro confere
título/opções/ajuda, moedas ativas com valores em
1/2/5 dentro da tela, conservação das moedas
(geradas = acertos + perdas + ativas) no início, na
vitória, na derrota e no joystick, Q inerte no
teclado, movimento O/P e Y, vitória na meta de 5
mirando nas moedas lidas das variáveis, derrota por
moedas no chão no turbo, acerto pelo joystick, pausa
e AY sem violação de direção. Os 6 previews
(`preview*.png`) saem do próprio smoke e foram
conferidos visualmente (RG6 preta sobre branco).

O que o smoke **não** prova: carga de fita, cores
exatas, ritmo e teclado/joystick no MAME4droid/hardware
são teste de Marcelo. A SG6 não tem teste em hardware
e o EMU1000 não renderiza SG6.

## Arquivos

- `src/penny-shoot.c` — fonte C original (z88dk `+mc1000`)
- `build.sh` — recompila os 6 builds e confere BSS < $4000
- `tests/smoke_z80.py` — smoke test Z80
- `penny-shoot*` — binários `.bin`/`.map` e fitas `.wav`/`.cas`
- `preview*.png` — 6 previews (jogo e título × 3 versões)
