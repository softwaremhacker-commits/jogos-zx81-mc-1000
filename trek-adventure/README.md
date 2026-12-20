# Trek Adventure — ZX81 → CCE MC-1000

Sequência 119 do conjunto ZX 81 - MC 1000.
Preparado por Marcelo Coelho Silva.

## Troca declarada e confirmação

O título pedido era **Voodoo Castle**, mas não foi
confirmada edição ZX81/TS1000 dele: é aventura de
texto da Adventure International (1979, Alexis e
Scott Adams) e a Sinclair Library
(https://www.zx-spectrum-archive.uk/titles/4934-voodoo-castle)
registra apenas a edição ZX Spectrum 48K de 1984;
as listas de plataformas consultadas (Wikipedia,
IF Archive) também não trazem ZX81. O slug
`voodoo-castle` não constava do catálogo nem do
repositório do conjunto.

Substituto: **Trek Adventure**, da Aardvark,
aventura de texto em BASIC de Bob Retelle. A lista
de aventuras do IF Archive / Adventureland
(https://adventure.if-legends.org/gamelist.txt)
registra edição ZX81 de 16K (além de TRS-80,
VIC-20, C64 etc.). Descrição pública do catálogo
da Aardvark: sozinho a bordo de uma nave familiar
abandonada pela tripulação, o jogador está em
apuros. O slug `trek-adventure` não constava do
catálogo nem do repositório (conferido antes).
Recriação original a partir dessas descrições
públicas, sem ROM, código, texto ou arte copiados.

## O jogo e a adaptação

Adaptação declarada: a aventura de texto vira um
arcade/puzzle jogável em tela única, mapa de salas
da nave em grade 16×11. Recolha a cota de cristais
de energia do nível (encostando neles, 10 pontos,
ou com o sensor nos 8 vizinhos, 15 pontos cada),
desvie das faíscas de plasma que caem dos conduítes
e dos consoles que bloqueiam o caminho, e alcance
a cápsula de fuga na parede direita — ela só abre
com a cota batida — antes de o oxigênio acabar
(60 segundos). Faísca ou tempo esgotado custa uma
vida; cada nível aumenta a cota, os consoles e o
ritmo, com bônus pelo oxigênio que sobrar ao fugir.

No título: **A** escolhe quantas faíscas caem
(1 a 3), **Z** as vidas (3, 5 ou 7), **2** liga o
ritmo rápido e **H** mostra a ajuda.

## Controles

- Teclado: **O/P** esquerda/direita, **A/Z**
  cima/baixo (no jogo; no título, A e Z são as
  opções acima), **M**, espaço ou ENTER usa o
  sensor, **T** pausa.
- Joystick 1: direções movem, fogo usa o sensor.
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

- **CG6 colorida** (`trek-adventure`,
  `trek-adventure-basic`): convés verde sobre
  azul, cristais amarelos, tripulante vermelho,
  faíscas azuis, consoles vermelhos.
- **RG6 fiel monocromática** (`trek-adventure-mono`,
  `trek-adventure-mono-basic`): desenho preto
  sobre fundo branco, como no ZX81 (conferido
  no preview).
- **SG6 em blocos** (`trek-adventure-sg6`,
  `trek-adventure-sg6-basic`): tela toda em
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
todos: CG6 $2DE6 / basic $2FC4; mono $2E84 /
basic $3062; SG6 $2DE5 / basic $2FC3.

Smoke test Z80 sem pokes (só leitura de
variáveis), mesmo roteiro nas três versões —
opções, ajuda, movimento nas quatro direções,
Q inerte no teclado, sensor, pausa, coleta
guiada por BFS lendo a grade, faíscas caindo
até o fim do jogo e joystick 1 com Q = baixo:
**39/39 verificações em cada versão** (CG6, RG6
e SG6), via `tests/smoke_z80.py`.

O que o smoke não prova: a carga de fita, as
cores exatas, o ritmo e o teclado/joystick no
MAME4droid e no hardware são teste de Marcelo.
A SG6 não tem teste em hardware e o EMU1000 não
renderiza SG6.
