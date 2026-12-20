# Gomoku — ZX81 → CCE MC-1000

Sequência 121 do conjunto ZX 81 - MC 1000.
Preparado por Marcelo Coelho Silva.

## Confirmação da edição ZX81

**Gomoku** (cinco em linha) tem edição ZX81
confirmada: o artigo "Gomoku on the ZX81", de
Timothy Swenson, na **ZXzine nº 11 (janeiro de
2025)**, registrado no Timex/Sinclair Computers
(https://www.timexsinclair.com/issue/zxzine-issue-11/index.html;
texto em https://archive.org/stream/zxzine/ZXzine11_djvu.txt).
Segundo o artigo, a versão em BASIC adaptada ao
ZX81 usa tabuleiro **10×10** (o Gomoku clássico é
15×15 ou 19×19), permite sair primeiro ou segundo,
a entrada é por letra da coluna e número da linha,
e tem a limitação de não reconhecer quando o
jogador vence; o artigo cita ainda outra versão
para ZX81, de Jarislav Beram (2016). Editora/ano
comercial não constam. O slug `gomoku` não constava
do catálogo nem do repositório do conjunto
(conferido antes, também por "five"). Recriação
original das regras clássicas a partir das
descrições públicas, sem ROM, código ou arte
copiados.

## O jogo e as adaptações

Ponha pedras alternando com a CPU; quem alinhar
**cinco** na horizontal, vertical ou diagonal
vence. Você é a pedra vermelha (preta na RG6), a
CPU a azul (branca de contorno na RG6), com um
ponto marcando a última jogada dela. O placar
guarda vitórias, empates e pontos (100 + casas
livres ao vencer, 25 no empate).

No título: **A** escolhe o nível da CPU (1 fácil,
2 médio, 3 forte), **B** o tabuleiro (10, 13 ou
15 — o 10 é o da edição ZX81) e **2** quem sai
(você ou a CPU, como na edição ZX81); **H** ajuda.

Adaptações declaradas: cursor nas casas em vez da
entrada por letra/número; tabuleiros 13 e 15 além
do 10 original; CPU em três níveis (o fácil joga
perto das pedras ao acaso, sem bloquear de
propósito; médio e forte avaliam as janelas de
cinco no ataque e na defesa, o forte pesando mais
o ataque); detecção de vitória e empate com a
linha vencedora destacada (a edição ZX81 citada
não detectava a vitória); placar e pontos.

## Controles

- Teclado: **O/P** esquerda/direita, **A/Z**
  cima/baixo movem o cursor (no título, A é o
  nível), **M**, espaço ou ENTER põe a pedra,
  **T** pausa (ENTER volta, T de novo sai).
- Joystick 1: direções movem o cursor, fogo põe a
  pedra. O baixo do joystick 1 é a linha do **Q**,
  que por isso não é usada no teclado.
- Quem começa escolhe: começar pelo **M** é
  teclado, começar pelo fogo/direção do joystick
  é joystick. Não misture os dois no meio da
  partida.

## Versões e fitas

Três versões, cada uma com a fita principal de
modo de jogo (`TLOAD`) e a reserva BASIC
(`LOAD` + `RUN`): 6 builds, 12 fitas WAV/CAS,
tudo em 16 KB.

- **CG6 colorida** (`gomoku`, `gomoku-basic`):
  tabuleiro verde sobre azul, grade amarela,
  pedras vermelhas e azuis.
- **RG6 fiel monocromática** (`gomoku-mono`,
  `gomoku-mono-basic`): desenho preto sobre fundo
  branco, como no ZX81 (conferido no preview);
  sua pedra é preta, a da CPU branca de contorno.
- **SG6 em blocos** (`gomoku-sg6`,
  `gomoku-sg6-basic`): tela toda em blocos
  semigráficos, placar em letras de bloco. No
  MC-1000 o SG4/SG6 é global (porta $80), sem
  mistura de texto e blocos célula a célula.

Para carregar: copie o WAV para a pasta das ROMs,
inicie a máquina até o prompt do BASIC, monte e
rebobine a fita, digite `TLOAD` e dê Play. Se não
carregar, use a fita `-basic` com `LOAD`, Play e
depois `RUN` (rebobine antes de tentar de novo).

Previews: `preview.png`, `preview-mono.png`,
`preview-sg6.png` e os de título
`preview-title*.png`, conferidos visualmente.

## Construção e teste

`./build.sh` recompila os 6 builds com o z88dk
local (`+mc1000`) e confere BSS_END < $4000 em
todos: CG6 $31D4 / basic $33B2; mono $328B /
basic $3469; SG6 $31E0 / basic $33BE.

Smoke test Z80 sem pokes (só leitura de
variáveis), mesmo roteiro nas três versões —
opções (nível, tabuleiro, quem sai), ajuda,
cursor nas quatro direções, Q inerte no teclado,
pedra posta com resposta da CPU, casa ocupada
recusada, pausa, linha de cinco jogada contra a
CPU fácil lendo o tabuleiro (replanejando se ela
bloquear e bloqueando um quatro dela se surgir),
vitória detectada com placar consistente e
joystick 1 com Q = baixo e fogo pondo pedra:
**38/38 verificações em cada versão** (CG6, RG6
e SG6), via `tests/smoke_z80.py`.

O que o smoke não prova: a carga de fita, as
cores exatas, o ritmo e o teclado/joystick no
MAME4droid e no hardware são teste de Marcelo.
A SG6 não tem teste em hardware e o EMU1000 não
renderiza SG6.
