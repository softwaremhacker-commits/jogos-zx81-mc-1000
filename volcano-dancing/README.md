# Volcano Dancing — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 119 do conjunto **ZX 81 - MC 1000**.

## Confirmação e troca de título

O pedido era **Tyrannosaurus Rex**, mas não se
confirmou título ZX81 com esse nome: as
descrições públicas mostram o Tyrannosaurus Rex
como o monstro do **3D Monster Maze** (J.K.
Greye Software, 1981, ZX81 16K; Sinclair
Library, Timex/Sinclair Computers e MobyGames),
já convertido na sequência 01 deste conjunto, e
a edição francesa dele saiu como "Tyrannosaure
Rex labyrinthe en trois dimensions". O tema
Dinosaurs da Sinclair Library só lista, no
ZX81, o 3D Monster Maze e sua edição Chroma de
2015. O `grep -i tyrann` no `CATALOGO-ZX81.md`
e no `repo/` não encontrou nada.

Entrou, no lugar, **Volcano Dancing**, com
edição ZX81 confirmada: **Sinclair Library,
1983, ZX81 16K, editora não registrada**. A
mecânica do original não consta das descrições
públicas localizadas. Slug `volcano-dancing`
conferido contra o `CATALOGO-ZX81.md` e o
`repo/`: ausente dos dois. A pasta reservada
`tyrannosaurus-rex/` foi renomeada para
`volcano-dancing/`.

Recriação original a partir do título e das
descrições públicas, sem ROM, código ou arte
copiados. Adaptações declaradas (a mecânica
aqui é desta conversão): dançarino nas bordas e
plataformas da cratera coletando a cota de
gemas, gema pega no tempo da batida valendo o
dobro, bombas de lava miradas no dançarino
(sem mira no fácil), queda na lava perdendo
vida, opções de dificuldade/vidas/velocidade,
vida extra a 1500 pontos e ritmo/valores são
desta conversão. Textos do jogo em pt-BR sem
acentos.

## O jogo

O dançarino dança nas **7 plataformas** ao
redor da cratera. Uma **gema** aparece numa
plataforma; colete a **cota** do nível (3/6/9
conforme a dificuldade) para fechar o nível. A
**lâmpada da batida** acende em ciclo: gema
pega com ela acesa vale **100**, fora dela
**50**. O vulcão cospe **bombas de lava** em
arco mirado no dançarino (no fácil, sem mira);
bomba ou queda na **lava da cratera** perde uma
vida. Fechar o nível dá bônus e o seguinte
cospe bombas mais seguido. No título: **A**
dificuldade **FÁCIL/NORMAL/DIFÍCIL** (cota
3/6/9, erupções mais frequentes), **Z** vidas
**3/5** e **2** velocidade **1 a 4**. **H**
mostra a ajuda.

## Controles

Quem começa escolhe o controle — não misture
no meio do jogo:

- **Teclado**: **O/P** move o dançarino, **M**
  pula, **ENTER** pausa (ENTER retoma) e **T**
  volta ao título. Começa com **M**. O **Q** não
  é usado no teclado: é o baixo do joystick 1.
- **Joystick 1**: esquerda/direita move, o
  **fogo** ou cima pula, baixo (**Q**) acelera
  a queda. Começa com fogo ou uma direção.
- No título, **H** mostra a ajuda e **A/Z/2**
  ajustam as opções.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas
WAV+CAS, com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `volcano-dancing.wav/.cas` | `volcano-dancing-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `volcano-dancing-mono.wav/.cas` | `volcano-dancing-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `volcano-dancing-sg6.wav/.cas` | `volcano-dancing-sg6-basic.wav/.cas` |

Na colorida, céu azul, plataformas verdes com
friso de lava vermelha, dançarino e gemas
amarelos; na fiel mono, dançarino, plataformas,
lava e placar pretos sobre fundo branco, como
no ZX81 (conferido no `preview-mono.png`); na
SG6 o fundo é preto e plataformas, lava,
dançarino, gemas e placar vão em blocos
coloridos, com letras e dígitos em blocos. Na
SG6 o A/S é global na porta `$80` (sem mistura
de texto com blocos célula a célula) e o
**EMU1000 não renderiza SG6** — use o
MAME4droid ou hardware real para essa versão.

Carregar: monte o WAV, rebobine, digite
`TLOAD` (fitas gaming) e aperte Play; ou, nas
fitas `-basic`, `LOAD`, Play e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com
z88dk `+mc1000` (modo de jogo, IRQ própria sem
encadear a da ROM, matriz de teclado via AY
com reg7 reescrito a cada varredura e desenho
incremental — só entidades na posição anterior,
com rocha/lava repintadas onde o apagão pode
cortar) e confere **BSS < $4000** (limite de
16 KB) nos seis: CG6 `$2ECB`/`$30A9`, RG6
`$2EEE`/`$30CC`, SG6 `$30FD`/`$32DB`
(gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo
roteiro em emulador Z80 genérico nas três
versões, sem pokes, só leitura de variáveis
(opções A/Z/2 valendo no jogo — cota 6 no
normal e 3 no fácil, 3/5 vidas —, ajuda,
teclado O/P e M pulando, erupção lançada, bot
com rota entre plataformas coletando gema e
pontuando, pausa e volta, **cota completa**
fechando o nível no fácil com 5 vidas, parado
sob as bombas de lava perdendo as 3 vidas até o
fim, e o mesmo pelo joystick 1, com Q=baixo sem
mover no chão e fogo pulando e coletando) e
gera os previews PNG: **29/29 verificações em
cada uma das três versões** (CG6, RG6 fiel e
SG6), com os 6 previews conferidos visualmente.
Precisa dos módulos Python `z80` e `pillow`
(venv em `~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita,
cores exatas, ritmo e leitura de
teclado/joystick no aparelho — isso fica para
o teste no MAME4droid ou em hardware real, e
a versão SG6 não teve teste em hardware (o
EMU1000 não a renderiza). Também não foram
conferidos os detalhes do original além do
registro da Sinclair Library; a mecânica aqui
(plataformas, gemas, batida, bombas miradas,
opções e vida extra) é adaptação declarada,
pois a do original não consta das descrições
públicas localizadas. Na SG6 as letras de bloco
são menos legíveis que nas outras versões.

Preparado por Marcelo Coelho Silva.
