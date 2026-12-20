# Hole in One — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 105 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **The Expanse: Osiris Reborn** — RPG de
ação da Owlcat Games para PlayStation 5, Windows e Xbox
Series X|S, com lançamento em 2027, sem edição ZX81 nas
descrições públicas. O substituto é **Hole in One**, edição
ZX81 da Novus Software (1983) confirmada em descrições
públicas (lista de jogos do ZX81). Título e slug
`hole-in-one` foram conferidos com `grep -i` contra todas as
pastas do repositório do conjunto (414 títulos) e contra o
`CATALOGO-ZX81.md`: ausentes dos dois (só consta Black
Holes, outro jogo). A pasta foi reservada com `mkdir` na
sequência 105, sem colidir com as outras pastas da
sequência. Recriação original — campo, desenho e código
próprios, sem ROM, código ou arte copiados.

## O jogo

Golfe visto de cima, em **9 ou 18 buracos** (tecla **2** no
título gira; os 18 repetem o campo com o vento do nível).
Cada buraco tem tee, fairway, green com bandeira, par
(3 a 5), um banco de **areia** que freia a bola, um lago de
**água** que pune com **+1 tacada** e devolve a bola à
posição anterior, e **árvores** que param a bola. Fora do
fairway o mato também freia. A mira gira em **16 direções**
e a **força vai de 1 a 20**, com barra no rodapé; o **vento**
desvia a bola conforme o nível (tecla **A** no título gira
0–3). A bola só entra no buraco se chegar perto e sem
pressa — tacada forte demais passa por cima. Limite de
**10 tacadas** por buraco; ao fim de cada um, o cartão
mostra tacadas × par e o total, e no fim do jogo o total
contra o par, as quedas na água e os birdies. No buraco 1,
mira reta e força 15 fazem o hole in one que dá nome ao
jogo.

## Controles

Quem começa escolhe o controle — não misture no meio do
jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa e dá a tacada;
  **O/P** giram a mira, **A/Z** sobem e descem a força;
  **0** volta ao título.
- **Joystick 1**: o **fogo** começa e dá a tacada;
  **esquerda/direita** giram a mira, **cima/baixo** ajustam
  a força (baixo é o **Q** da matriz).
- No título, **H** mostra a ajuda, **A** gira o nível do
  vento e **2** gira 9/18 buracos. No cartão do buraco,
  **M** ou fogo segue para o próximo.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS,
com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `hole-in-one.wav/.cas` | `hole-in-one-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `hole-in-one-mono.wav/.cas` | `hole-in-one-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `hole-in-one-sg6.wav/.cas` | `hole-in-one-sg6-basic.wav/.cas` |

Na colorida, fairway verde sobre fundo azul, green e areia
amarelos, bandeira e árvores vermelhas e lago azul
contornado; na fiel mono, entidades pretas sobre fundo
branco, como no ZX81 (conferido visualmente no
`preview-mono.png` e no `preview-title-mono.png`); na SG6 o
campo vai em blocos coloridos. Na SG6 o A/S é global na
porta `$80` (sem mistura de texto com blocos), o painel vai
em letras de bloco e o **EMU1000 não renderiza SG6** — use o
MAME4droid ou hardware real para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`,
Play e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk `+mc1000`
(modo de jogo, IRQ própria sem encadear a da ROM e matriz
de teclado via AY com reg7 reescrito a cada varredura) e
confere **BSS < $4000** (limite de 16 KB) nos seis: CG6
`$2C35`/`$2E13`, RG6 `$2D7B`/`$2F59`, SG6 `$2D73`/`$2F51`
(gaming/BASIC). `tests/smoke_z80.py <binário>` roda o mesmo
roteiro, sem pokes, em emulador Z80 genérico nas três
versões (vento 0–3 e 9/18 buracos no título, ajuda, teclado
O/P mira e A/Z força até 15 com hole in one no buraco 1,
tacada no buraco 2 e 0 de volta; o mesmo pelo joystick,
com Y/1 mira, Q=baixo baixando a força, I subindo e fogo
fazendo o hole in one) e gera os previews PNG: **27/27
verificações nas três versões**. Precisa dos módulos Python
`z80` e `pillow` (venv em `~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso fica
para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
