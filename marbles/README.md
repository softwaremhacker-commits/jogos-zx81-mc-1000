# Marbles — ZX81 → CCE MC-1000

Sequência 131 do conjunto ZX 81 - MC 1000.
Preparado por Marcelo Coelho Silva.

## Original confirmado (sem troca)

O cogitado **Marbles** tem edição ZX81/TS1000
confirmada: é o programa de Jim Rodlin publicado na
coluna *T/S 1000 Corner* do boletim do Sinclair Timex
User Group (março de 1988), catalogado no
Timex/Sinclair Computers como jogo para TS1000 ou
ZX81; a Sinclair Library também lista um *Marbles*
para ZX81 16K (editora não registrada). Slug
`marbles` conferido livre no catálogo, no `repo/` e na
sequência 131 antes de escrever. Mecânica recriada da
descrição pública; código, arte e valores das casas
próprios, sem ROM, listagem ou arte copiados. Textos
em pt-BR sem acentos.

Na descrição original: jogo tipo pinball em que a
bolinha desce por um campo triangular de pinos,
rebatendo para a esquerda ou para a direita a cada
pino, e cai numa casa de pontos no fundo; casa com
asterisco vale -5 e casa com dígito vale o dígito.
Pergunta-se o número de jogadores (0 faz o computador
jogar sozinho) e os nomes; cada turno tem cinco
bolinhas, são cinco turnos, e o computador lança as
bolinhas dele automaticamente. Vence o maior placar.

## Como jogar

Mova a calha no topo, lance a bolinha e torça: ela
bate em 6 fileiras de pinos em triângulo, desviando
para um lado ou outro a cada pino, e cai numa das 9
casas do fundo, que valem, da esquerda para a direita:
**5, 2, 1, 0, -5, 0, 1, 2, 5**. A casa do meio tira 5
pontos — lançar do meio costuma cair nela; mire nas
pontas. Os jogadores alternam as bolinhas e vence o
maior placar no fim (empate é possível).

- Teclado: **O/P** move a calha, **M** ou **ENTER**
  lança, **T** pausa (ENTER volta, T no pause vai ao
  título), **H** ajuda no título. No fim: **M** joga de
  novo, **T** título.
- Joystick 1: **Y/1** move a calha, **fogo** lança e
  joga de novo no fim (Q é o baixo só do joystick e não
  tem uso aqui; é inerte no teclado). Não misture
  teclado e joystick na mesma partida — quem começa
  define o modo.
- Opções no título: **A** jogadores (1 = você contra o
  computador, 2 = dois jogadores, 0 = demonstração
  computador contra computador, como o 0 do original),
  **Z** bolinhas por jogador (5/10/25), **2** queda
  rápida sim/não.

## Adaptações declaradas

A calha móvel de lançamento em 5 posições é acréscimo
desta conversão (no original bastava apertar uma tecla
para lançar); o campo tem 6 fileiras de pinos em
triângulo e 9 casas com valores próprios (5 2 1 0 -5
0 1 2 5), mantendo a casa -5 da descrição. Não se
digitam nomes: os lados são VOCE/COMP, J1/J2 ou
COMP1/COMP2 conforme o modo. Em vez dos 5 turnos de
5 bolinhas fixos do original, o total por jogador é
opção no título (5/10/25, padrão 10), com alternância
bolinha a bolinha. Na SG6 o tabuleiro inteiro vai em
blocos, com placar e mensagens em letras de bloco.
Nenhum dado do programa original foi usado.

## Versões e fitas

3 versões × 2 cargas = 6 builds, 12 fitas WAV/CAS:

- CG6 colorida (fundo azul, pinos e texto amarelos,
  bolinha e casa -5 vermelhas, calha verde):
  `marbles` (gaming/`TLOAD`) e `marbles-basic`
  (reserva BASIC `LOAD`+`RUN`).
- RG6 fiel monocromática (preta sobre branco):
  `marbles-mono` e `marbles-mono-basic`.
- SG6 em blocos (tela toda em blocos, placar em
  letras de bloco): `marbles-sg6` e
  `marbles-sg6-basic`.

Cada build tem `.bin`/`.map` ao lado das fitas.
BSS_END abaixo de $4000 (cabe em 16 KB) nos 6: CG6
$2728, CG6-basic $2906, RG6 $277C, RG6-basic $295A,
SG6 $28D4, SG6-basic $2AB2. `./build.sh` recompila
tudo e confere.

Carga: copie o WAV para a pasta das ROMs, inicie no
BASIC, monte e rebobine a fita, digite `TLOAD` e dê
Play. Na reserva `-basic`: `LOAD`, Play, depois `RUN`
(rebobine antes de repetir).

Modo de jogo com IRQ própria, desenho incremental sem
flicker, teclado direto da matriz AY (reg7 reescrito a
cada varredura). Na SG6 a tela toda é em blocos (A/S
global na porta $80, sem mistura texto+blocos célula
a célula); placar e mensagens vão em letras de bloco.

## Testes

Smoke test Z80 sem pokes (só leitura de variáveis),
mesmo roteiro nas 3 versões, com o venv
`~/workspace/.venvs/life-smoke`:
`tests/smoke_z80.py <binário>` — **42/42 na CG6,
42/42 na RG6 e 42/42 na SG6**. O roteiro confere
título/opções/ajuda, início por teclado e joystick,
Q inerte no teclado e O/Q inertes no joystick, calha
nos dois sentidos e travada na ponta, pausa, lançamento
caindo numa casa com pontos conferidos contra a tabela,
partida completa de 5 bolinhas por jogador com o
computador lançando sozinho (60 rebotes em pinos),
vencedor coerente com o placar, jogar de novo, volta
ao título e AY sem violação de direção. Os 6 previews
(`preview*.png`) saem do próprio smoke e foram
conferidos visualmente (RG6 preta sobre branco).

O que o smoke **não** prova: carga de fita, cores
exatas, ritmo e teclado/joystick no MAME4droid real
são teste de Marcelo. A SG6 não tem teste em hardware
e o EMU1000 não renderiza SG6.

## Arquivos

- `src/marbles.c` — fonte C original (z88dk `+mc1000`)
- `build.sh` — recompila os 6 builds e confere
  BSS < $4000
- `tests/smoke_z80.py` — smoke test Z80
- `marbles*` — binários `.bin`/`.map` e fitas
  `.wav`/`.cas`
- `preview*.png` — 6 previews (jogo e título ×
  3 versões)
