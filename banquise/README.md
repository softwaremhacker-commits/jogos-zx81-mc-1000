# Banquise — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 88 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Stellar Blade** (Shift Up, PS5 em
2024 e PC em 2025) — não há edição ZX81 dele. O substituto
é **Banquise** (Soft et Micro, 1984), confirmado para o
**ZX81** na lista de jogos do ZX81. Slug `banquise` ausente
dos 348 títulos do repositório e reservado nesta sequência.
Recriação original, sem ROM, código ou arte copiados.

## O jogo

O **pinguim** atravessa placas de **gelo** entre buracos de
**água** pegando **peixes** (50 pontos): juntada a cota do
nível, o **iglu** abre e entrar nele fecha a travessia
(200 pontos mais o tempo restante), com a banquisa seguinte
pedindo mais peixes. O gelo pisado **racha** ao sair dele,
**derrete** em 8 segundos e **congela de novo** depois de
25 segundos — não fique parado sobre gelo rachado nem pule
na água. **Focas** nascem nas bordas, perseguem sobre o
gelo e pegam o pinguim se encostarem (30 pontos se a
**bola de neve**, jogada na direção encarada, as atordoar);
a cada cerca de 20 segundos a **correnteza** empurra o
pinguim uma célula, se o gelo aguentar. Adaptações
declaradas: placas, buracos, racha/derrete/congela, cota
de peixes, iglu, focas, bola de neve, correnteza, tempo
por vida, morto o pinguim os peixes já pegos permanecem e
o gelo se refaz, 3 vidas por jogador, recorde, três níveis
de habilidade (tecla **A** no título gira 1–3) e **dois
jogadores** alternando a cada vida perdida (tecla **2** no
título alterna 1/2 jogadores), cada um com seu nível e seus
peixes.

## Controles

Quem começa escolhe o controle — não misture no meio do jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa;
  **O**/**P**/**A**/**Z** andam (e encaram a direção) e
  **M** joga a bola de neve.
- **Joystick 1**: o **fogo** começa e joga a bola de neve;
  **esquerda/direita/sobe/desce** andam (baixo é o **Q**
  da matriz).
- No título, **H** mostra a ajuda, **A** gira o nível e
  **2** alterna 1/2 jogadores. **T** volta ao título
  durante a partida.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS, com
`-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `banquise.wav/.cas` | `banquise-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `banquise-mono.wav/.cas` | `banquise-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `banquise-sg6.wav/.cas` | `banquise-sg6-basic.wav/.cas` |

Na colorida, a água é azul, o gelo amarelo, o pinguim e os
peixes vermelhos e as focas verdes; na fiel mono, entidades
pretas sobre fundo branco, como no ZX81 (conferido no
`preview-mono.png`); na SG6 a água é preta com ondas azuis
e o gelo amarelo. Na SG6 o A/S é global na porta `$80` (sem
mistura de texto com blocos), o placar vai em letras de
bloco numa linha só e o **EMU1000 não renderiza SG6** — use
o MAME4droid ou hardware real para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`, Play
e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk `+mc1000`
(modo de jogo, IRQ própria sem encadear a da ROM, matriz de
teclado via AY com reg7 reescrito a cada varredura, desenho
incremental, gelo, focas, correnteza e tempo pelo relógio
de ticks para o ritmo ser o mesmo nas três versões) e
confere **BSS < $4000** (limite de 16 KB) nos seis: CG6
`$3CAD`/`$3E8B`, RG6 `$3CB2`/`$3E90`, SG6 `$3D58`/`$3F36`
(gaming/BASIC). `tests/smoke_z80.py <binário>` roda o mesmo
roteiro em emulador Z80 genérico nas três versões (nível e
jogadores no título, ajuda, anda nas quatro direções e joga
a bola de neve, pega os peixes e entra no iglu guiado por
BFS — evitando água, gelo rachado/derretido e focas — até
o nível 2 pelo teclado, correnteza, fim das 3 vidas sem
pokes, e travessia completa pelo joystick, com Q=baixo) e
gera os previews PNG: **23/23 verificações nas três
versões**. Precisa dos módulos Python `z80` e `pillow`
(venv em `~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso fica
para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
