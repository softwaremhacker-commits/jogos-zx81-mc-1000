# Jeopardy — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 123 do conjunto **ZX 81 - MC 1000**.

## Confirmação da edição ZX81

Existe edição para a família ZX81: **Jeopardy**, da
**Intercomputer Inc.**, para o **TS1000** (o ZX81
americano), 16K, vendido também no **Combo Pak II**
junto com Vegas. Fonte: timexsinclair.com (página da
Intercomputer e o Shoppers Guide de software, que lista
"Jeopardy (16K) — Choose your score, then get it by
matching pairs of cards out of 45"). O slug `jeopardy`
não constava do catálogo nem do repo do conjunto.

**Atenção:** não é o quiz de perguntas e respostas da
TV. Pela descrição pública, é um **jogo de memória**:
você recebe 45 cartas viradas para cima, incluindo um
coringa; antes de ver as cartas, escolhe quantos pares
precisa casar para vencer; tem alguns segundos para
memorizar os pares antes de as cartas virarem para
baixo. É essa mecânica que esta conversão recria, com
código, cartas e arte novos — nada copiado do original.

## Como jogar

- No título: **A** escolhe a meta de pares
  (6/10/14/18/22), **Z** o tempo de memorização
  (6/10/15/25 s), **2** o limite de erros (4/8/12/20),
  **H** ajuda.
- Comece com **M** (teclado) ou fogo/direção do
  joystick — quem começa escolhe o controle; não
  misture teclado e joystick na mesma partida.
- As 45 cartas (22 pares de letras A–V + 1 coringa
  "!") aparecem viradas para cima pelo tempo escolhido.
  **M**/fogo encerra a memorização antes e vira tudo
  para baixo.
- Mova o cursor e vire duas cartas por vez. Par certo
  fica aberto (+100); erro vira de volta (−25). O
  coringa casa com qualquer carta.
- Vence ao atingir a meta de pares (bônus de 500);
  perde ao estourar o limite de erros. **T** pausa
  (teclado), ENTER volta, **T** de novo volta ao título.

Controles: teclado **O/P** esquerda/direita, **A/Z**
cima/baixo, **M** vira carta. Joystick 1: direções
movem o cursor (**Q** é só o baixo do joystick, inerte
no teclado), fogo vira carta.

## Adaptações declaradas

- Pares identificados por letras A–V com cor alternada
  (o original não descreve as faces das cartas).
- Coringa casa com qualquer carta (a descrição só diz
  que ele existe).
- Meta, tempo de memorização e limite de erros como
  opções no título; encerrar a memorização com M/fogo.
- Pontuação 100/par, −25/erro, bônus de vitória 500.
- Textos em pt-BR sem acentos (charset da máquina).

## Versões e fitas

Três versões, cada uma com fita principal
(gaming/`TLOAD`) e reserva BASIC (`LOAD` + `RUN`):
6 builds, 12 fitas WAV/CAS, tudo em 16 KB
(BSS_END conferido no `build.sh`):

| Versão | TLOAD | BASIC | BSS_END |
|---|---|---|---|
| CG6 colorida | `jeopardy.wav` | `jeopardy-basic.wav` | $2567 / $2745 |
| RG6 monocromática fiel (preto sobre branco) | `jeopardy-mono.wav` | `jeopardy-mono-basic.wav` | $2581 / $275F |
| SG6 em blocos | `jeopardy-sg6.wav` | `jeopardy-sg6-basic.wav` | $25D5 / $27B3 |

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
`tests/smoke_z80.py <binário>` — **38/38 na CG6,
38/38 na RG6 e 38/38 na SG6**. O roteiro confere
título/opções/ajuda, as 45 cartas (22 pares + coringa),
memorização, erro deliberado com penalidade, recusa de
revirar carta aberta, vitória na meta lendo o
tabuleiro das variáveis (pontos 1075 = 600−25+500),
derrota por estourar erros, coringa casando pelo
joystick, pausa e AY sem violação de direção. Os 6
previews (`preview*.png`) saem do próprio smoke e
foram conferidos visualmente (RG6 preta sobre branco).

O que o smoke **não** prova: carga de fita, cores
exatas, ritmo e teclado/joystick no MAME4droid/hardware
são teste de Marcelo. A SG6 não tem teste em hardware
e o EMU1000 não renderiza SG6.

## Arquivos

- `src/jeopardy.c` — fonte C original (z88dk `+mc1000`)
- `build.sh` — recompila os 6 builds e confere BSS < $4000
- `tests/smoke_z80.py` — smoke test Z80
- `jeopardy*` — binários `.bin`/`.map` e fitas `.wav`/`.cas`
- `preview*.png` — 6 previews (jogo e título × 3 versões)
