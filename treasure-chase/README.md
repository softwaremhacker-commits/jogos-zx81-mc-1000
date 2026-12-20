# Treasure Chase — ZX81 → CCE MC-1000

Sequência 120 do conjunto ZX 81 - MC 1000.
Preparado por Marcelo Coelho Silva.

## Troca declarada e confirmação

O título pedido era **Jewels**, mas não foi
confirmada edição ZX81 dele: buscas nas listas
NVG/World of Spectrum, no zx81stuff, na Sinclair
Library e no Timex/Sinclair Computers não registram
o título; o Jewels conhecido é o clone de Bejeweled
de 2008, de outra plataforma. O slug `jewels` não
constava do catálogo nem do repositório do conjunto.
O primeiro substituto cogitado, Sets, colidiu com a
pasta paralela da mesma sequência (outra conversão
chegou ao mesmo slug), então entrou outro clássico.

Substituto: **Treasure Chase** (1982), programa
TS1000/ZX81 registrado no Timex/Sinclair Computers
(https://www.timexsinclair.com/computer_media/treasure-chase/);
editora e autor não constam da página. Descrição
pública: gato e rato numa grade — o jogador move o
tesouro enquanto um caçador ("hound") se aproxima;
cada célula pode virar parede (5%, vale 10) ou
moeda (10%, vale 1), coletadas ao pisar; a tecla 0
teleporta o tesouro para uma posição aleatória; o
caçador anda uma célula em cada eixo em direção ao
tesouro. O slug `treasure-chase` não constava do
catálogo nem do repositório (conferido antes;
existem treasure-island e treasure-quest, outros
jogos). Recriação original das regras a partir da
descrição pública, sem ROM, código ou arte copiados.

## O jogo e as adaptações

Grade 16×11. Recolha a cota de moedas do nível
(10 pontos cada; pisar numa parede vale 50 e ela
some, como no original), desvie do caçador que
persegue nos dois eixos e alcance a saída na parede
direita — ela só abre com a cota batida — antes de
o tempo acabar (60 segundos). Caçador ou tempo
esgotado custa uma vida; cada nível aumenta a cota,
as paredes e o ritmo do caçador, com bônus pelo
tempo que sobrar ao sair. O teleporte do original
(tecla 0) virou **M**/espaço/ENTER (fogo no
joystick). Adaptações declaradas: pontos ×10
(moeda 10, parede 50), cota e saída por nível,
1 a 3 caçadores como opção, vidas e relógio.

No título: **A** escolhe quantos caçadores perseguem
(1 a 3), **Z** as vidas (3, 5 ou 7), **2** liga o
ritmo rápido e **H** mostra a ajuda.

## Controles

- Teclado: **O/P** esquerda/direita, **A/Z**
  cima/baixo (no jogo; no título, A e Z são as
  opções acima), **M**, espaço ou ENTER teleporta,
  **T** pausa.
- Joystick 1: direções movem, fogo teleporta.
  O baixo do joystick 1 é a linha do **Q**, que
  por isso não é usada no teclado.
- Quem começa escolhe: começar pelo **M** é
  teclado, começar pelo fogo/direção do joystick
  é joystick. Não misture os dois no meio da
  partida.

## Versões e fitas

Três versões, cada uma com a fita principal de
modo de jogo (`TLOAD`) e a reserva BASIC
(`LOAD` + `RUN`): 6 builds, 12 fitas WAV/CAS,
tudo em 16 KB.

- **CG6 colorida** (`treasure-chase`,
  `treasure-chase-basic`): campo verde sobre azul,
  moedas amarelas, tesouro vermelho, caçador azul,
  paredes vermelhas.
- **RG6 fiel monocromática** (`treasure-chase-mono`,
  `treasure-chase-mono-basic`): desenho preto
  sobre fundo branco, como no ZX81 (conferido
  no preview).
- **SG6 em blocos** (`treasure-chase-sg6`,
  `treasure-chase-sg6-basic`): tela toda em
  blocos semigráficos, placar em letras de bloco.
  No MC-1000 o SG4/SG6 é global (porta $80), sem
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
todos: CG6 $2CF0 / basic $2ECE; mono $2D8E /
basic $2F6C; SG6 $2CF8 / basic $2ED6.

Smoke test Z80 sem pokes (só leitura de
variáveis), mesmo roteiro nas três versões —
opções, ajuda, movimento nas quatro direções,
Q inerte no teclado, teleporte, pausa, coleta
guiada por BFS lendo a grade, caçador perseguindo
até o fim do jogo e joystick 1 com Q = baixo:
**39/39 verificações em cada versão** (CG6, RG6
e SG6), via `tests/smoke_z80.py`.

O que o smoke não prova: a carga de fita, as
cores exatas, o ritmo e o teclado/joystick no
MAME4droid e no hardware são teste de Marcelo.
A SG6 não tem teste em hardware e o EMU1000 não
renderiza SG6.
