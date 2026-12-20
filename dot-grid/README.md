# Dot Grid — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 113 do conjunto **ZX 81 - MC 1000**.

## Confirmação

Edição ZX81 confirmada em descrições públicas:
a lista NVG/World of Spectrum dos snaps ZX81
registra **"Dot Grid. Plot grid of dots. ZX81"**
no arquivo `dotgame.p`, e o INDEX da biblioteca
TSLIB no NVG descreve `DOTGAME.P` como
*"'just for kicks' piece of programming"*.
Editora e ano não constam dessas descrições
(a data de 1994 é do arquivo do acervo, não do
lançamento). Título e slug `dot-grid` conferidos
com `grep -i` contra o `CATALOGO-ZX81.md` e
contra o `repo/` (446 títulos): ausentes dos
dois. Recriação original a partir da descrição
pública, sem ROM, código ou arte copiados.
Adaptação declarada: a grade de pontos vira o
jogo clássico de **pontos e caixas** — ligar
dois pontos vizinhos com um segmento, fechar
a caixa vale ponto e joga de novo — contra o
computador ou a dois, com opções, valores e
ritmo desta conversão.

## O jogo

O cursor anda pela grade de pontos, segmentos
e centros das caixas. Com o cursor sobre um
segmento livre, ligue-o: quem fechar o quarto
lado de uma caixa fica com ela (vale **10
pontos** no placar) e **joga de novo**; fechar
duas caixas com um segmento só também vale.
No fim, vence quem tiver mais caixas. No título
escolhem-se as opções: **A** dificuldade do
computador **FACIL/NORMAL/DIFICIL** (no fácil
ele liga ao acaso; no normal fecha caixas e
evita entregar; no difícil, quando não há
saída, entrega o mínimo), **Z** adversário
**CONTRA CPU/2 JOGADORES** (a dois, alternam
no mesmo controle) e **2** grade **4X4/5X5**
caixas.

## Controles

Quem começa escolhe o controle — não misture no
meio do jogo:

- **Teclado**: **O/P** esquerda/direita, **A/Z**
  sobe/desce o cursor e **M** ou espaço liga o
  segmento. Começa com **M** ou espaço;
  **ENTER** pausa durante a partida (na pausa,
  ENTER volta e **T** sai para o título) e, no
  fim do jogo, **ENTER** volta ao título. O
  **Q** não é usado no teclado: é o baixo do
  joystick 1.
- **Joystick 1**: direções movem o cursor e o
  **fogo** liga o segmento; no fim do jogo, o
  fogo volta ao título. Começa com fogo ou uma
  direção.
- No título, **H** mostra a ajuda e **A/Z/2**
  ajustam as opções.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS,
com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `dot-grid.wav/.cas` | `dot-grid-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `dot-grid-mono.wav/.cas` | `dot-grid-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `dot-grid-sg6.wav/.cas` | `dot-grid-sg6-basic.wav/.cas` |

Na colorida, fundo azul, pontos amarelos,
segmentos e caixas do jogador 1 em verde e do
jogador 2/CPU em vermelho, cursor amarelo
piscando; na fiel mono, entidades pretas sobre
fundo branco, como no ZX81 (caixa do jogador 1
preta com "1" branco, a do jogador 2 branca com
"2" preto; conferido no `preview-mono.png`);
na SG6 o fundo é preto e a cena vai em blocos
coloridos, com o placar em letras de bloco. Na
SG6 o A/S é global na porta `$80` (sem mistura
de texto com blocos) e o **EMU1000 não
renderiza SG6** — use o MAME4droid ou hardware
real para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`,
Play e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk
`+mc1000` (modo de jogo, IRQ própria sem encadear a da
ROM, matriz de teclado via AY com reg7 reescrito a
cada varredura e desenho incremental) e confere
**BSS < $4000** (limite de 16 KB) nos seis: CG6
`$364E`/`$382C`, RG6 `$36BB`/`$3899`, SG6
`$376E`/`$394C` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo roteiro em
emulador Z80 genérico nas três versões, sem pokes
(opções A/Z/2 valendo no jogo, ajuda, teclado
O/P/A/Z movendo o cursor, ponto não ligando,
pausa, partida completa 4X4 contra a CPU até o
fim com as 16 caixas repartidas e volta ao
título com ENTER, e o mesmo pelo joystick 1 a
2 jogadores fechando a caixa do canto, com
Q=baixo, fogo ligando, quem fecha jogando de
novo e segmento ocupado não religando) e gera
os previews PNG: **39/39 verificações em cada
uma das três versões** (CG6, RG6 fiel e SG6),
com os 6 previews conferidos visualmente.
Precisa dos módulos Python `z80` e `pillow`
(venv em `~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso
fica para o teste no MAME4droid ou em hardware real,
e a versão SG6 não teve teste em hardware. Também
não foram conferidos os detalhes finos do original
além da descrição pública ("plot grid of dots");
pontos e caixas, adversário, opções e ritmo aqui
são adaptação declarada.

Preparado por Marcelo Coelho Silva.
