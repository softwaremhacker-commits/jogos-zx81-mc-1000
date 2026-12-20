# Galaxy Conflict — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 79 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Like a Dragon: Infinite Wealth**, mas as
descrições públicas **não confirmam edição ZX81**: é um jogo de
2024 da Sega para plataformas modernas. O substituto anterior,
War of the Worlds, duplicou o da vaga Tekken e foi descartado.
O substituto é **Galaxy Conflict**, da Martech (1983),
confirmado para o **ZX81** 16K e ainda não convertido neste
conjunto (slug `galaxy-conflict` ausente do repositório de 312
jogos e das demais pastas da sequência 79). A descrição pública
da época da versão ZX81 diz: jogo de tabuleiro moderado pelo
computador, com tabuleiro, contadores, marcadores e programa;
dois jogadores constroem e mantêm frotas de batalha de
"Eoncruisers" e lutam pela supremacia da galáxia. Recriação
original dessas regras públicas, sem ROM, código ou arte
copiados.

## O jogo

Adaptações declaradas: o tabuleiro vira o **mapa de 12 planetas**
na tela e a frota rival é controlada pelo computador. Você move
sua frota de Eoncruisers pelo mapa; os planetas que você domina
geram **créditos**, e o fogo sobre a sua base (ou planeta seu)
**constrói um cruzador** por 10 créditos, aumentando a frota e a
guarnição. O fogo sobre planeta neutro ou rival **ataca**: se a
frota superar a guarnição, o planeta é tomado (50 pontos); se
não, a frota sofre perdas e pode ser destruída. A frota rival
avança tomando planetas rumo à sua base — se ela tomar a base,
perde-se uma das 3 vidas (campanhas). Vence a galáxia quem tomar
**9 planetas** ou a **base rival** (bônus de 200), subindo de
galáxia com rival mais forte; três níveis de habilidade (tecla
**A** no título gira 1–3) e **dois jogadores** alternando
campanhas (tecla **2** no título alterna 1/2 jogadores).

## Controles

Quem começa escolhe o controle — não misture no meio do jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa; **O** esquerda,
  **P** direita, **A** cima, **Z** baixo e **M** ataca/constrói.
- **Joystick 1**: o **fogo** começa e ataca/constrói;
  **esquerda/direita/cima/baixo** movem a frota (baixo é o **Q**
  da matriz).
- No título, **H** mostra a ajuda, **A** gira o nível e **2**
  alterna 1/2 jogadores. **T** volta ao título durante a
  partida.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS, com
`-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `galaxy-conflict.wav/.cas` | `galaxy-conflict-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `galaxy-conflict-mono.wav/.cas` | `galaxy-conflict-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `galaxy-conflict-sg6.wav/.cas` | `galaxy-conflict-sg6-basic.wav/.cas` |

Na SG6 o A/S é global na porta `$80` (sem mistura de texto
com blocos), o placar vai em letras de bloco e o **EMU1000
não renderiza SG6** — use o MAME4droid ou hardware real para
essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`, Play
e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk `+mc1000`
(modo de jogo, IRQ própria sem encadear a da ROM, matriz de
teclado via AY com reg7 reescrito a cada varredura, desenho
incremental) e confere **BSS < $4000** (limite de 16 KB) nos
seis. `tests/smoke_z80.py <binário>` roda o mesmo roteiro em
emulador Z80 genérico nas três versões (nível e jogadores no
título, ajuda, toma planeta e move a frota nas quatro direções
pelo teclado até o fim das 3 campanhas, e toma e move pelo
joystick, sem pokes) e gera os previews PNG. Precisa dos
módulos Python `z80` e `pillow` (venv em
`~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso fica
para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
