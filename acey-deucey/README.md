# Acey Deucey — ZX81 → CCE MC-1000

Sequência 125 do conjunto ZX 81 - MC 1000.
Preparado por Marcelo Coelho Silva.

## Confirmação da edição ZX81

**Acey Deucey** (também "Acey Ducey",
"In Between") tem edição confirmada na
família ZX81: **Acey Ducey** da
**SyncMaster** para **TS 1000** (clone do
ZX81), descrito no Timex/Sinclair
Computers como jogo gráfico de cartas —
"Ante, get two cards, bet whether or not
the next card falls between the first
two". Também há o type-in de **David
Lubar** na revista **SYNC** de
janeiro/fevereiro de 1981 (para ZX80,
adaptado do clássico da Creative
Computing) e o **Acey Ducey** de Charlie
Day em *The Plotter*, janeiro de 1985.
O slug `acey-deucey` não constava do
catálogo nem do repositório do conjunto
(grep por acey/deucey/between sem
resultado). Recriação original pelas
regras públicas, sem ROM, código ou arte
copiados, textos em pt-BR sem acentos
pelo charset da máquina.

## O jogo e as adaptações

Dois **postes** saem abertos; aposte que
a terceira carta cai **estritamente
entre** eles (o "D" no placar é quantos
valores cabem entre os postes). Acerto
paga **1:1**; fora perde a aposta;
**poste** — terceira igual a um dos
postes — perde **o dobro** (a parte extra
é limitada ao saldo). Aposta **0** passa
a rodada sem risco.

- Ás no primeiro poste pode ser chamado
  **baixo (1)** ou **alto (14)** antes de
  apostar; a terceira carta ás vale
  sempre alto.
- Par de postes ou postes colados (sem
  espaço entre eles) redistribuem sem
  aposta.
- Fichas de passo 10, 25, 50, 100 e 250;
  a aposta ajusta de 0 até o saldo.
- Sapato de 1, 2 ou 4 baralhos
  embaralhado, sem repetição dentro de
  cada baralho; reembaralha quando restam
  menos de 10 cartas.
- Bater a meta de fichas vence; ficar com
  menos de 10 fichas encerra a partida.

No título: **A** fichas iniciais (100,
500 ou 1000), **B** baralhos no sapato
(1, 2 ou 4), **2** meta de fichas (500,
2000 ou 5000), **H** ajuda. Naipes nas
cartas: **E** espadas, **C** copas, **O**
ouros, **P** paus.

Adaptações declaradas: sem pote comum nem
vários jogadores (aposta contra a banca,
como nas versões de computador), sem
ante, meta/falência como fim de partida e
naipes por letra, pelo charset.

## Controles

- Teclado: **O/P** ajusta a aposta (e
  escolhe ás baixo/alto), **A/Z** muda a
  ficha de passo, **M** (ou espaço/ENTER)
  confirma a aposta, **T** pausa (ENTER
  volta, T de novo sai).
- Joystick 1: esquerda/direita ajusta a
  aposta (e o ás), cima/baixo muda a ficha
  e o fogo confirma. O baixo do joystick 1
  é a linha do **Q**, que por isso não é
  usada no teclado.
- Quem começa escolhe: começar pelo **M**
  é teclado, começar pelo fogo/direção do
  joystick é joystick. Não misture os dois
  no meio da partida.

## Versões e fitas

Três versões, cada uma com a fita
principal de modo de jogo (`TLOAD`) e a
reserva BASIC (`LOAD` + `RUN`): 6 builds,
12 fitas WAV/CAS, tudo em 16 KB.

- **CG6 colorida** (`acey-deucey`,
  `acey-deucey-basic`): feltro verde,
  cartas amarelas com naipe vermelho ou
  azul.
- **RG6 fiel monocromática**
  (`acey-deucey-mono`,
  `acey-deucey-mono-basic`): desenho preto
  sobre fundo branco, como no ZX81
  (conferido no preview).
- **SG6 em blocos** (`acey-deucey-sg6`,
  `acey-deucey-sg6-basic`): tela toda em
  blocos semigráficos, placar em letras
  de bloco. No MC-1000 o SG4/SG6 é global
  (porta $80), sem mistura de texto e
  blocos célula a célula.

Para carregar: copie o WAV para a pasta
das ROMs, inicie a máquina até o prompt
do BASIC, monte e rebobine a fita, digite
`TLOAD` e dê Play. Se não carregar, use a
fita `-basic` com `LOAD`, Play e depois
`RUN` (rebobine antes de tentar de novo).

Previews: `preview.png`, `preview-mono.png`,
`preview-sg6.png` e os de título
`preview-title*.png`, conferidos
visualmente.

## Construção e teste

`./build.sh` recompila os 6 builds com o
z88dk local (`+mc1000`) e confere
BSS_END < $4000 em todos: CG6 $2B1E /
basic $2CFC; mono $2B08 / basic $2CE6;
SG6 $2CA8 / basic $2E86.

Smoke test Z80 sem pokes (só leitura de
variáveis), mesmo roteiro nas três
versões — opções do título, ajuda, postes
distribuídos, Q inerte no teclado, ajuste
de aposta e ficha, pausa, passe com
aposta 0 sem mexer no saldo e 60 rodadas
validadas uma a uma: sapato como
permutação sem repetição além das cópias
dos baralhos, postes e spread conforme as
cartas (com a escolha do ás), terceira
carta conforme a ordem do sapato e sem
repetir os postes, resultado
entre/fora/poste conforme a terceira,
penalidade do poste em dobro e
conservação das fichas (saldo = antes −
aposta + prêmio); e o joystick 1 ajustando
aposta/ficha pelas direções (Q = baixo) e
apostando no fogo: **43/43 verificações
em cada versão** (CG6, RG6 e SG6), via
`tests/smoke_z80.py`. Nas rodadas do
smoke a penalidade do poste foi exercitada
nas três versões (10, 11 e 5 postes).

O que o smoke não prova: a carga de fita,
as cores exatas, o ritmo e o
teclado/joystick no MAME4droid e no
hardware são teste de Marcelo. A SG6 não
tem teste em hardware e o EMU1000 não
renderiza SG6.
