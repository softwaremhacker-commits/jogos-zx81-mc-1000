# ZXagon — CCE MC-1000

**Troca declarada:** o título pedido para esta vaga,
**Knot in 3D** (Malcolm Evans / New Generation Software,
1983), **não teve edição para ZX81** — as descrições
públicas o confirmam como jogo de **ZX Spectrum 48K**
(£5.95, fita, código de máquina), sem versão ZX81. No
lugar entrou o **ZXagon** (Bob Smith / Bob's Stuff,
**ZX81 16K, 2014**), demake de Super Hexagon confirmado
em descrições públicas: um pequeno triângulo preso a um
polígono no centro da tela, girado com duas teclas para
fugir das formas que fecham continuamente sobre ele, em
arame (wireframe) por limitação do hardware, numa única
fase infinita que só termina na colisão, com mudanças de
forma (hexágono, pentágono, quadrado) e teto de 1000
segundos. Esta conversão é uma implementação original a
partir dessas descrições públicas. Nenhuma ROM foi baixada
e nenhum código, desenho ou som do original foi copiado;
desenhos e sons foram criados para o MC-1000.

Preparado por Marcelo Coelho Silva.

Sequência 29 do conjunto ZX 81 - MC 1000. Não publicado no
GitHub.

## O jogo

Você é o **triângulo amarelo** em órbita ao redor do
polígono central. **Anéis poligonais fecham de fora para
dentro**, cada um com **um lado aberto — a brecha**: gire
para estar na brecha quando o anel alcançar a sua órbita.
**Um toque numa parede encerra a partida.** O placar é o
**tempo de sobrevivência** (décimos de segundo, formato
segundos:décimos), com recorde da sessão e contagem de
anéis vencidos. A **forma cicla hexágono → pentágono →
quadrado**, o mundo gira e inverte o sentido do giro, a
velocidade sobe com o tempo e sobreviver **1000 segundos**
encerra como vitória, como no original.

Adaptações declaradas: a brecha é sempre um lado inteiro
do polígono e anda no máximo um lado por anel; valores
exatos de velocidade, giro, intervalos e o ritmo de troca
de forma são desta conversão. O desenho é em arame
pontilhado (de 2 em 2 pixels) e redesenhado a cada 3
quadros de lógica — redesenhar os anéis todo quadro
derrubava o ritmo para ~3 fps no emulador; o ZXagon de
ZX81 roda a ~10 fps. O tempo do placar é aproximado,
contado dos quadros de lógica. Suporte a joystick e pausa
são acréscimos desta conversão. Na colorida, paredes
vermelhas, centro verde e triângulo amarelo sobre azul
(paleta CSS=0 do MC6847, sem preto); na SG6 o fundo é
preto de verdade e o raio horizontal é reduzido para o
anel sair redondo nos blocos.

## As três versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `zxagon.wav/.cas`, `zxagon-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Fiel monocromática** | RG6/HGR 256×192, preto sobre branco, porta `$80=$9E` | `zxagon-mono.wav/.cas`, `zxagon-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |
| **Blocos SG6** | Semigráfico 6, 64×48 blocos, 4 cores (CSS=0) + preto, porta `$80=$60` | `zxagon-sg6.wav/.cas`, `zxagon-sg6-basic.wav/.cas` | `preview-sg6.png`, `preview-title-sg6.png` |

A **CG6** é a paralela colorida; a **monocromática RG6** é
a fiel ao ZX81, preto sobre branco em arame; a **SG6**
desenha tudo em blocos semigráficos, inclusive o placar em
letras de bloco — no MC-1000 de fábrica o pino A/S é
global, sem mistura de texto com blocos célula a célula.
O EMU1000 não renderiza SG6; essa versão é para o
aparelho/MAME. As três saem do mesmo fonte
(`src/zxagon.c`), em modo de jogo do MC-1000, com IRQ
própria, desenho incremental e leitura direta da matriz de
teclado pelo AY-3-8910. BSS abaixo de `$4000` nas seis
compilações (limite de 16 KB), conferido no `build.sh`:
CG6 9450 bytes (BSS `$25EA`) / BASIC 9203 (`$27C8`); RG6
9520 (`$2630`) / BASIC 9273 (`$280E`); SG6 9736 (`$2708`) /
BASIC 9489 (`$28E6`).

## Como carregar

Principal (modo de jogo): monte o `.wav`, digite `TLOAD`,
aperte Play e espere. Alternativa: monte o `-basic.wav`,
digite `LOAD`, Play, depois `RUN`. As fitas foram geradas
com `-Cz--fast` (carga rápida, pensada para emulador).

## Controles

Quem começa escolhe o controle — não misture os dois
durante a partida (o joystick 1 divide linhas com o
teclado; **Q é o baixo do joystick 1**).

- **Teclado:** comece com **M** ou **Espaço**. **5/8** ou
  **O/P** giram o triângulo nos dois sentidos.
- **Joystick 1:** comece pelo **fogo**. **Esquerda/direita**
  giram; cima/baixo/fogo não têm função durante a partida.
- **H** ajuda no título, **Enter** pausa/retoma, **T**
  abandona a partida e volta ao título.

## Testes e limites

`tests/smoke_z80.py` roda o mesmo roteiro nas três versões
num emulador Z80 com a matriz simulada (**27/27 em cada
versão**): título, ajuda, início pelo teclado, tempo
correndo, giro nos dois sentidos por O/P e 5/8, passagem
pela brecha, morte na parede, recorde, volta ao título,
mudança de forma para pentágono, velocidade subindo,
pausa, abandono, teto de 1000 segundos como vitória e, em
máquina fresca, início pelo fogo com giro, brecha e morte
pelo joystick. Os previews foram gerados do framebuffer
nesse teste e conferidos visualmente.

Não provado: carga por fita, cores, ritmo e leitura de
teclado/joystick no aparelho ou no MAME4droid, e a SG6 no
MAME (o EMU1000 não a renderiza).
