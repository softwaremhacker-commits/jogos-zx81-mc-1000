# Labyrinth — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 89 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Schedule I** (TVGS, Windows em
2025 e Xbox em 2026) — não há edição ZX81 dele. O
substituto é **Labyrinth** (Axis, 1982), confirmado
para o **ZX81**: labirinto em primeira pessoa, com
vista geral breve antes de jogar, ajuda se o jogador
se perder, tamanho/dificuldade selecionável e
recorde. Slug `labyrinth` ausente dos 352 títulos do
repositório e reservado nesta sequência. Recriação
original, sem ROM, código ou arte copiados.

## O jogo

O **explorador** atravessa o labirinto atrás de
**tesouros** (50 pontos cada): juntada a cota do
nível, a **saída** abre e entrar nela fecha a
travessia (200 pontos mais o tempo restante), com o
labirinto seguinte espelhado e pedindo mais
tesouros. Como no original, o mapa inteiro aparece
por alguns segundos no início; depois a **névoa**
esconde tudo além de perto do explorador, ficando só
o **rastro** das células já visitadas. O **lampião**
(tecla de fogo, 3 por labirinto) revela o mapa de
novo por instantes e congela o **guardião**, que
nasce numa borda e persegue pelo caminho mais curto
— se encostar, é uma vida a menos, e os tesouros já
pegos permanecem. Adaptações declaradas: vista de
cima com névoa em vez da primeira pessoa, vista
geral breve, lampião limitado, rastro, tesouros que
abrem a saída, guardião perseguidor (dois nos níveis
mais altos), tempo por vida, 3 vidas por jogador,
recorde, três níveis de habilidade (tecla **A** no
título gira 1–3; muda névoa, tempo, cota e velocidade
do guardião) e **dois jogadores** alternando a cada
vida perdida (tecla **2** no título alterna
1/2 jogadores), cada um com seu nível e seus
tesouros.

## Controles

Quem começa escolhe o controle — não misture no meio do jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa;
  **O**/**P**/**A**/**Z** andam e **M** acende o
  lampião.
- **Joystick 1**: o **fogo** começa e acende o
  lampião; **esquerda/direita/sobe/desce** andam
  (baixo é o **Q** da matriz).
- No título, **H** mostra a ajuda, **A** gira o nível e
  **2** alterna 1/2 jogadores. **T** volta ao título
  durante a partida.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS, com
`-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `labyrinth.wav/.cas` | `labyrinth-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `labyrinth-mono.wav/.cas` | `labyrinth-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `labyrinth-sg6.wav/.cas` | `labyrinth-sg6-basic.wav/.cas` |

Na colorida, o chão é amarelo, as paredes verdes, o
explorador e os tesouros vermelhos e a névoa azul; na
fiel mono, entidades pretas sobre fundo branco, como
no ZX81 (conferido no `preview-mono.png`); na SG6 o
chão é amarelo, as paredes azuis e a névoa preta. Na
SG6 o A/S é global na porta `$80` (sem mistura de
texto com blocos), o placar vai em letras de bloco
numa linha só e o **EMU1000 não renderiza SG6** — use
o MAME4droid ou hardware real para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`, Play
e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk `+mc1000`
(modo de jogo, IRQ própria sem encadear a da ROM, matriz de
teclado via AY com reg7 reescrito a cada varredura, desenho
incremental — névoa redesenhada em fatias para não comer
tecla — e guardião, lampião e tempo pelo relógio de ticks
para o ritmo ser o mesmo nas três versões) e confere
**BSS < $4000** (limite de 16 KB) nos seis: CG6
`$3C98`/`$3E76`, RG6 `$3CE6`/`$3EC4`, SG6
`$3CA6`/`$3E84` (gaming/BASIC). `tests/smoke_z80.py
<binário>` roda o mesmo roteiro em emulador Z80 genérico
nas três versões (nível e jogadores no título, ajuda, anda
nas quatro direções e bate na parede, acende o lampião,
pega os tesouros e sai guiado por BFS — evitando o
guardião — até o nível 2 pelo teclado, fim das 3 vidas sem
pokes, e travessia completa pelo joystick, com Q=baixo) e
gera os previews PNG: **23/23 verificações nas três
versões**. Precisa dos módulos Python `z80` e `pillow`
(venv em `~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso fica
para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
