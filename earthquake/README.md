# Earthquake — ZX81 → CCE MC-1000

Sequência 118 do conjunto ZX 81 - MC 1000.
Preparado por Marcelo Coelho Silva.

## Confirmação

Edição ZX81 confirmada pela lista de jogos do
Timex/Sinclair Computers
(https://www.timexsinclair.com/products/software/games/),
que registra dois títulos homônimos de 16K para o
TS1000 (o clone americano do ZX81):

- **Earthquake**, da AARDVARK: aventura infantil de
  texto — preso num shopping durante o terremoto, o
  jogador precisa salvar os outros primeiro para
  conseguir sair.
- **Earthquake**, da E & S Software: preso na cabana
  durante o terremoto, fugir dos blocos que tombam
  (também citado na Sync v3 n5, set/out 1983).

O slug `earthquake` não constava do catálogo nem do
repositório do conjunto (conferido antes da conversão).
Recriação original a partir dessas descrições públicas,
sem ROM, código ou arte copiados.

## O jogo e a adaptação

Adaptação declarada: a aventura de texto e o arcade dos
blocos viram um arcade único de resgate em tela única.
Você é o socorrista no shopping durante o terremoto:
resgate a cota de pessoas do nível (encostando nelas,
10 pontos, ou com o fogo de ajuda nos 8 vizinhos,
15 pontos cada), desvie dos blocos que caem do teto
e dos escombros que bloqueiam o caminho, e alcance a
porta de saída na parede direita — ela só abre com a
cota batida — antes de acabarem os 60 segundos.
Bloco na cabeça ou tempo esgotado custa uma vida;
cada nível aumenta a cota, os escombros e o ritmo,
com bônus pelo tempo que sobrar ao sair.

No título: **A** escolhe quantos blocos caem (1 a 3),
**Z** as vidas (3, 5 ou 7), **2** liga o ritmo rápido
e **H** mostra a ajuda.

## Controles

- Teclado: **O/P** esquerda/direita, **A/Z** cima/baixo
  (no jogo; no título, A e Z são as opções acima),
  **M**, espaço ou ENTER ajuda os vizinhos, **T** pausa.
- Joystick 1: direções movem, fogo ajuda. O baixo do
  joystick 1 é a linha do **Q**, que por isso não é
  usada no teclado.
- Quem começa escolhe: começar pelo **M** é teclado,
  começar pelo fogo/direção do joystick é joystick.
  Não misture os dois no meio da partida.

## Versões e fitas

Três versões, cada uma com a fita principal de modo de
jogo (`TLOAD`) e a reserva BASIC (`LOAD` + `RUN`):
6 builds, 12 fitas WAV/CAS, tudo em 16 KB.

- **CG6 colorida** (`earthquake`, `earthquake-basic`):
  shopping verde sobre azul, pessoas amarelas,
  socorrista vermelho de colete amarelo, blocos azuis.
- **RG6 fiel monocromática** (`earthquake-mono`,
  `earthquake-mono-basic`): desenho preto sobre fundo
  branco, como no ZX81 (conferido no preview).
- **SG6 em blocos** (`earthquake-sg6`,
  `earthquake-sg6-basic`): tela toda em blocos
  semigráficos, placar em letras de bloco. No MC-1000
  o SG4/SG6 é global (porta $80), sem mistura de texto
  e blocos célula a célula.

Para carregar: copie o WAV para a pasta das ROMs,
inicie a máquina até o prompt do BASIC, monte e
rebobine a fita, digite `TLOAD` e dê Play. Se não
carregar, use a fita `-basic` com `LOAD`, Play e
depois `RUN` (rebobine antes de tentar de novo).

Previews: `preview.png`, `preview-mono.png`,
`preview-sg6.png` e os de título `preview-title*.png`,
conferidos visualmente.

## Construção e teste

`./build.sh` recompila os 6 builds com o z88dk local
(`+mc1000`) e confere BSS_END < $4000 em todos:
CG6 $2D79 / basic $2F57; mono $2E15 / basic $2FF3;
SG6 $2DE7 / basic $2FC5.

Smoke test Z80 sem pokes (só leitura de variáveis),
mesmo roteiro nas três versões — opções, ajuda,
movimento nas quatro direções, Q inerte no teclado,
ajuda, pausa, resgate guiado por BFS lendo a grade,
blocos caindo até o fim do jogo e joystick 1 com
Q = baixo: **39/39 verificações em cada versão**
(CG6, RG6 e SG6), via `tests/smoke_z80.py`.

O que o smoke não prova: a carga de fita, as cores
exatas, o ritmo e o teclado/joystick no MAME4droid e
no hardware são teste de Marcelo. A SG6 não tem teste
em hardware e o EMU1000 não renderiza SG6.
