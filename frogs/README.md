# Frogs — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 80 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Granblue Fantasy: Relink**, jogo de
2024 para PlayStation 4, PlayStation 5 e Windows — não há
edição ZX81 dele. O substituto é **Frogs**, o jogo do lado B
da fita **Super Glooper** (Psion/Sinclair Research, 1982),
confirmado para o **ZX81 com 16K** e ainda não convertido
neste conjunto (slug `frogs` ausente dos 316 títulos do
repositório e das demais pastas da sequência 80). A descrição
pública da fita diz que Frogs é baseado na segunda fase do
Frogger: levar o sapo pela travessia do rio pulando de tronco
em tronco, entre as duas margens, com nove níveis de jogo.
Recriação original dessas regras públicas, sem ROM, código ou
arte copiados.

## O jogo

Só o rio, sem a estrada: pule de **tronco em tronco** (e sobre
tartarugas) nas seis faixas de correnteza alternada, que
carregam o sapo para os lados. Cair na água, ser levado para
fora da tela, bater na margem fora de uma toca ou deixar o
tempo acabar custa uma vida. Adaptações declaradas: **cinco
tocas** na margem de cima para encher por nível (100 pontos
mais o tempo restante cada uma, 10 por pulo para cima), tempo
por sapo, **mosca** de bônus (+50) sobre um tronco, 3 vidas
por jogador, recorde, três níveis de habilidade (tecla **A**
no título gira 1–3) e **dois jogadores** alternando a cada
vida perdida (tecla **2** no título alterna 1/2 jogadores).
São **nove níveis**, cada um com troncos mais curtos e rio
mais rápido; depois do nono, o rio recomeça no ritmo máximo.

## Controles

Quem começa escolhe o controle — não misture no meio do jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa; **O** esquerda,
  **P** direita, **A** pula para cima, **Z** para baixo e **M**
  também pula para cima.
- **Joystick 1**: o **fogo** começa e pula para cima;
  **esquerda/direita/sobe/desce** pulam (baixo é o **Q** da
  matriz).
- No título, **H** mostra a ajuda, **A** gira o nível e **2**
  alterna 1/2 jogadores. **T** volta ao título durante a
  partida.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS, com
`-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `frogs.wav/.cas` | `frogs-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `frogs-mono.wav/.cas` | `frogs-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `frogs-sg6.wav/.cas` | `frogs-sg6-basic.wav/.cas` |

Na SG6 o A/S é global na porta `$80` (sem mistura de texto
com blocos), o placar vai em letras de bloco numa linha só, o
rio é preto e o **EMU1000 não renderiza SG6** — use o
MAME4droid ou hardware real para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`, Play
e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk `+mc1000`
(modo de jogo, IRQ própria sem encadear a da ROM, matriz de
teclado via AY com reg7 reescrito a cada varredura, desenho
incremental, rio e tempo pelo relógio de ticks para o ritmo
ser o mesmo nas três versões) e confere **BSS < $4000**
(limite de 16 KB) nos seis. `tests/smoke_z80.py <binário>`
roda o mesmo roteiro em emulador Z80 genérico nas três
versões (nível e jogadores no título, ajuda, move nos dois
eixos, atravessa o rio de tronco em tronco até uma toca pelo
teclado, fim das 3 vidas por tempo sem pokes, e atravessa e
move pelo joystick, com Q=baixo) e gera os previews PNG.
Precisa dos módulos Python `z80` e `pillow`
(venv em `~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso fica
para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
