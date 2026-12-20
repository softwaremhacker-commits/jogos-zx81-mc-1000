# Bar-Dice — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 125 do conjunto **ZX 81 - MC 1000**.

## Troca declarada: Kismet → Bar-Dice

**Kismet não tem edição ZX81 confirmada.** Nas buscas
públicas (Sinclair Library, Timex/Sinclair Computers,
lista NVG/WOS de snaps ZX81, zx81stuff), Kismet só
consta como o jogo de dados de mesa de 1964 (dados com
pips coloridos, tipo Yahtzee) — nenhum título ZX81/
TS 1000 com esse nome, e o Yahtzee de ZX81 já foi
convertido neste conjunto (`yahtzee-zx81`). Sem
confirmação de edição ZX81 distinta, troquei pelo
clássico confirmado abaixo e renomeei a pasta
reservada `kismet/` para `bar-dice/`.

## Confirmação da edição ZX81

**Bar-Dice**, da **Biocal Software**, consta do índice
de jogos do Timex/Sinclair Computers para o **TS 1000**
(família ZX81), descrito como "variation of Yahtzee"
(variação de Yahtzee). O slug `bar-dice` não constava
do catálogo, do repo nem das pastas da sequência 125
(renju, acey-deucey, shut-the-box). Como o índice não
detalha as regras do original, a mecânica recria as
regras públicas dos dados de bar/poker (a família do
Yahtzee sem a folha de categorias): cinco dados com
faces 9, 10, J, Q, K e A, até três rolagens por turno
guardando os dados que quiser, e a mão de poker mais
forte vence a rodada. Código e arte novos — nada
copiado do original.

## Como jogar

- No título: **A** nível da CPU
  (fácil/normal/forte/mestre), **Z** meta de rodadas
  vencidas (2/3/5/7), **2** quem abre a rodada
  (você/CPU/alterna/sorteio), **H** ajuda.
- Comece com **M** (teclado) ou fogo/direção do
  joystick — quem começa escolhe o controle; não
  misture teclado e joystick na mesma partida.
- A primeira rolagem é automática. Guarde os dados
  bons (marcados **SEG**), role de novo até acabar as
  rolagens ou pare quando a mão estiver boa. Depois a
  CPU joga o turno dela à vista e as mãos se comparam:
  carta alta < um par < dois pares < trinca <
  sequência < full house < quadra < cinco iguais, com
  desempate pelos dados da combinação e depois pelos
  restantes. Empate repete a rodada.
- Rodada vencida vale 10 + 10 × força da mão, com
  bônus de 50 nos cinco iguais; vencer a partida soma
  bônus de 100. Quem atingir a meta de rodadas vence.
- **T** pausa (teclado), ENTER volta, **T** de novo
  volta ao título. No fim da rodada, **M** (ou fogo)
  começa a próxima.

Controles: teclado **O/P** move o cursor, **M**
guarda/solta o dado, **A** rola, **Z** para. Joystick
1: **Y/1** move o cursor, fogo guarda/solta, cima
rola, **Q** é só o baixo do joystick e para a vez
(no teclado o Q é inerte).

## Adaptações declaradas

- O índice só descreve o original como variação de
  Yahtzee; as regras seguem os dados de bar/poker
  públicos (faces 9–A, três rolagens, mão mais forte
  vence a rodada), sem folha de categorias.
- Meta de rodadas, nível da CPU (a CPU guarda o maior
  grupo; no forte/mestre também busca sequência e o
  mestre para quando já está vencendo) e quem abre
  como opções no título; pontos por rodada, bônus de
  50 nos cinco iguais e de 100 na partida são desta
  conversão.
- Na SG6 a face do dado vai como furos pretos sobre o
  dado colorido (a cor da célula SG6 é única).
- Textos em pt-BR sem acentos (charset da máquina).

## Versões e fitas

Três versões, cada uma com fita principal
(gaming/`TLOAD`) e reserva BASIC (`LOAD` + `RUN`):
6 builds, 12 fitas WAV/CAS, tudo em 16 KB
(BSS_END conferido no `build.sh`):

| Versão | TLOAD | BASIC | BSS_END |
|---|---|---|---|
| CG6 colorida | `bar-dice.wav` | `bar-dice-basic.wav` | $34A7 / $3685 |
| RG6 monocromática fiel (preto sobre branco) | `bar-dice-mono.wav` | `bar-dice-mono-basic.wav` | $3503 / $36E1 |
| SG6 em blocos | `bar-dice-sg6.wav` | `bar-dice-sg6-basic.wav` | $363D / $381B |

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
`tests/smoke_z80.py <binário>` — **48/48 na CG6,
48/48 na RG6 e 48/48 na SG6**. O roteiro confere
título/opções/ajuda, dados sempre em 1–6, mão e
pontos recalculados a partir dos dados lidos,
guardar/soltar sem mudar o dado guardado ao rolar,
Q inerte no teclado e O inerte no joystick, rodada
completa com vencedor e pontos (incluindo o bônus de
cinco iguais quando sai) recalculados, partida até a
meta somando rodadas e bônus, rodada aberta pela CPU,
pausa, joystick (cursor, fogo guarda, cima rola, Q
para) e AY sem violação de direção. Os 6 previews
(`preview*.png`) saem do próprio smoke e foram
conferidos visualmente (RG6 preta sobre branco).

O que o smoke **não** prova: carga de fita, cores
exatas, ritmo e teclado/joystick no MAME4droid/hardware
são teste de Marcelo. A SG6 não tem teste em hardware
e o EMU1000 não renderiza SG6.

## Arquivos

- `src/bar-dice.c` — fonte C original (z88dk `+mc1000`)
- `build.sh` — recompila os 6 builds e confere BSS < $4000
- `tests/smoke_z80.py` — smoke test Z80
- `bar-dice*` — binários `.bin`/`.map` e fitas `.wav`/`.cas`
- `preview*.png` — 6 previews (jogo e título × 3 versões)
