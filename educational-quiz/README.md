# Educational Quiz — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 118 do conjunto **ZX 81 - MC 1000**.

## Troca declarada: Blockbusters não é ZX81

O título pedido era **Blockbusters** (o quiz
de letras em grade hexagonal), mas **não há
edição ZX81 dele**: as edições confirmadas são
ZX Spectrum 48K (Macsen Software, 1984; TV
Games/Domark, 1987), Commodore 64, Amstrad CPC
e BBC Micro (Sinclair Library/ZXDB; Wikipedia
do programa de TV). O slug `blockbusters`
também não constava do `CATALOGO-ZX81.md` nem
do `repo/`, mas sem edição ZX81 ele não entra
neste conjunto.

Substituto, no mesmo espírito de quiz:
**Educational Quiz**, da **Rose Cassettes**,
para **ZX81 16K** — consta do índice MIA do
zx81stuff (n. 311, referência Sinclair User 3)
e das listas do Timex/Sinclair Computers
(educação, 16K, "para toda a família"). A
descrição pública (Using Your Computer,
mai/jun 1983) diz: 4 programas de quiz —
conhecimentos gerais, raciocínio, inglês e
matemática — com perguntas sorteadas (função
RND), contra o relógio e **penalidade de
pontos por demora**. O slug `educational-quiz`
foi conferido no `CATALOGO-ZX81.md` e no
`repo/` e não constava de nenhum dos dois. A
pasta reservada `blockbusters/` foi renomeada
para `educational-quiz/`.

Recriação original a partir da descrição
pública, sem ROM, código ou arte copiados.
Todas as perguntas são novas, em pt-BR sem
acentos (charset da máquina).

**Adaptações declaradas:** a matéria "inglês"
vira **português**; as respostas são de
**múltipla escolha** (4 opções, cursor A/Z ou
joystick, M/fogo confirma) em vez de digitadas;
matéria **mista** opcional além das 4 do
original; banco de 8 perguntas por matéria de
texto, sorteadas sem repetir até esgotar, e
**matemática gerada por sorteio** (soma,
subtração e multiplicação, no espírito do RND
do original); ordem das opções girada por
sorteio; partidas de **5/10/15 perguntas**;
tempo por pergunta de **30/20/12 s**; acerto
vale **100 + bônus de tempo** (2 por segundo
restante) **+ 25 de sequência** a partir de 3
acertos seguidos; **erro ou tempo esgotado
tira 25 pontos** (a penalidade do original,
com piso em zero); nota final de A a E.

## O jogo

No título: **A** escolhe a matéria (GERAL,
RACIOCINIO, PORTUGUES, MATEMATICA ou MISTO),
**Z** o tempo por pergunta (30/20/12 s), **2**
a quantidade de perguntas (5/10/15), **H**
abre a ajuda e **M** começa. Na pergunta, a
barra vermelha mostra o tempo restante; ao
responder, a opção certa aparece marcada com
`*` (verde na CG6) e a errada escolhida com
`X` (vermelha na CG6), com a mensagem de
pontos ou da resposta certa. **M**/fogo avança
antes do tempo de leitura, **T** pausa (ENTER
volta, T de novo sai para o título). No fim:
nota, acertos, erros, maior sequência, pontos
e recorde da sessão.

## Controles

Quem começa escolhe o controle — não misture
no meio do jogo:

- **Teclado:** comece com **M** (ou espaço/
  ENTER). **A/Z** move o cursor entre as
  opções, **M**/espaço/ENTER confirma, **T**
  pausa. A tecla **Q** não é usada no teclado:
  ela é o "baixo" do joystick 1 na mesma linha
  da matriz.
- **Joystick 1:** comece com o **fogo** (ou
  qualquer direção). Cima/baixo move o cursor,
  fogo confirma e avança. No MAME4droid, a
  opção de mapeamento JOYSTICK A precisa estar
  ligada nas configurações da máquina para o
  joystick entrar na matriz.

A leitura é direta da matriz pelo AY-3-8910,
com o registrador de direção (reg 7) reescrito
a cada varredura.

## Versões e fitas

Três versões, cada uma com a fita principal
(modo de jogo, `TLOAD`) e a reserva BASIC
(`LOAD` + `RUN`) — 6 builds, 12 fitas WAV/CAS,
tudo em 16 KB:

| Versão | Fita principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `educational-quiz.wav/.cas` | `educational-quiz-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `educational-quiz-mono.wav/.cas` | `educational-quiz-mono-basic.wav/.cas` |
| SG6 em blocos | `educational-quiz-sg6.wav/.cas` | `educational-quiz-sg6-basic.wav/.cas` |

Na SG6 a tela toda é de blocos (o A/S do
MC-1000 é global, pela porta $80 — não há
mistura de texto e blocos célula a célula):
pergunta, opções e placar vão em letras de
bloco, com a barra de tempo em blocos.

Para carregar: copie o WAV para a pasta
`roms` ao lado do `mc1000.zip`, ligue a máquina
até o prompt do BASIC, monte e rebobine a fita
(File Manager → Cassette), digite `TLOAD`,
depois Play no Tape Control e aguarde — a tela
parada depois do `TLOAD`, antes do Play, é o
esperado. Reserva: monte o WAV `-basic`,
digite `LOAD`, Play, depois `RUN`; rebobine
antes de qualquer nova tentativa.

## Construção e teste

`./build.sh` recompila os 6 builds com o
z88dk local (`+mc1000`, `-subtype=gaming` na
fita principal, `-DMONO`/`-DSG6` nas variantes)
e confere `BSS_END < $4000` em todos:
CG6 `$2E6D`, CG6-basic `$304B`, mono `$2EAF`,
mono-basic `$308D`, SG6 `$2F95`, SG6-basic
`$3173`.

Smoke test Z80 sem pokes (só leitura de
variáveis), mesmo roteiro nas 3 versões —
`tests/smoke_z80.py <binário>` com o venv
`~/workspace/zacman-smoke-venv`: **41/41 na
CG6, 41/41 na RG6 e 41/41 na SG6**. O roteiro
confere modo de vídeo, título e opções
(matéria/tempo/quantidade), ajuda, início por
teclado, cursor (inclusive Q inerte no teclado
e giro nas pontas), acerto lendo a posição da
resposta certa das variáveis, erro com
penalidade de 25, pausa e volta, tempo
esgotado contando erro, partida completa de 5
perguntas até a tela final e o recorde, retorno
ao título e início por joystick com Q como
baixo e fogo confirmando — além de BSS e da
ausência de violação do reg 7 do AY. Os 6
previews (`preview`, `preview-mono`,
`preview-sg6` e os três de título) saem do
próprio smoke e foram conferidos visualmente,
inclusive o preto sobre branco da RG6.

O que o smoke **não** prova: carga de fita
(WAV/CAS no MAME4droid ou hardware), cores
exatas, ritmo real do relógio e leitura de
teclado/joystick no aparelho — isso é teste de
Marcelo no MAME4droid/hardware. A SG6 não tem
teste em hardware e o EMU1000 não renderiza
SG6.
