# Mancala — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 116 do conjunto **ZX 81 - MC 1000**.

## Confirmação e troca de título

O pedido era **Klondike** (paciência), mas
não se confirmou edição ZX81 distinta dele:
a Sinclair Library (zx-spectrum-archive.uk)
registra "Klondike" só para **ZX Spectrum
48K**; o "Patience" da Haven Hardware é de
ZX Spectrum 16K (a resenha no Spectrum
Computing anuncia "ZX81 due next month",
sem prova de que a edição ZX81 tenha
saído); o índice NVG de snaps ZX81 não traz
klondike nem patience; e o **Solitaire** já
convertido (sequência 22) já é a paciência
Klondike. `grep -iE "klondike|patience"`
contra o `CATALOGO-ZX81.md` e contra o
`repo/` também não encontrou nada.

Entrou, no lugar, **Mancala**: edição ZX81
confirmada na página de software ZX81 da
RWAP (rwapsoftware.co.uk), que lista
"Mancala" entre os programas de exemplo do
pacote **Toddy Forth** (kmurta, janeiro de
2011) para o ZX81. É distinto do **Awari**
já convertido: este é o **Kalah**, com
armazéns, vez extra e captura da cova
oposta. Slug `mancala` conferido contra o
`CATALOGO-ZX81.md` e o `repo/`: ausente
dos dois. A pasta reservada `klondike/` foi
renomeada para `mancala/`.

Recriação original das regras clássicas do
Kalah a partir de descrições públicas, sem
ROM, código ou arte copiados. Adaptações
declaradas: oponente do computador em três
níveis, opções de sementes/nível/desfazer,
desfazer a última jogada (incluindo a
resposta da CPU), contadores e pontos são
desta conversão. Textos do jogo em pt-BR
sem acentos.

## O jogo

Seis covas por lado e um armazém por
jogador (o seu à direita, o da CPU à
esquerda). Na sua vez, pegue todas as
sementes de uma cova sua e semeie uma a
uma nas covas seguintes, passando pelo seu
armazém e pulando o da CPU. Última semente
no seu armazém: **joga de novo**. Última
semente em cova sua vazia com a oposta
cheia: **captura** as duas para o seu
armazém. Quando um lado esvazia, as
sementes restantes vão para o armazém do
dono do lado e vence quem tiver mais no
armazém. Pontos: 10 por semente no seu
armazém, 5 por captura e 100 pela vitória
(50 no empate). No título escolhem-se as
opções: **A** sementes por cova **3 a 6**
(começa em 4), **Z** nível da CPU
**FÁCIL/NORMAL/DIFÍCIL** (começa em NORMAL;
no difícil ela desconta a sua melhor
resposta) e **2** desfazer **SIM/NAO**. A
ajuda (**H**) resume as regras.

## Controles

Quem começa escolhe o controle — não misture
no meio do jogo:

- **Teclado**: **O/P** move o cursor entre
  as suas covas, **1 a 6** vai direto à cova
  e **M** (ou espaço) semeia a cova do
  cursor. **U** desfaz a última jogada (com
  a resposta da CPU), **R** reinicia o
  tabuleiro e **ENTER** pausa (na pausa,
  ENTER volta e **T** sai para o título).
  Começa com **M**, espaço ou ENTER. O **Q**
  não é usado no teclado: é o baixo do
  joystick 1.
- **Joystick 1**: esquerda/direita move o
  cursor, o **fogo** semeia e o **baixo
  (Q)** desfaz a última jogada. Começa com
  fogo ou uma direção.
- No título, **H** mostra a ajuda e **A/Z/2**
  ajustam as opções.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas
WAV+CAS, com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `mancala.wav/.cas` | `mancala-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `mancala-mono.wav/.cas` | `mancala-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `mancala-sg6.wav/.cas` | `mancala-sg6-basic.wav/.cas` |

Na colorida, feltro verde, covas amarelas,
sementes verdes suas e vermelhas da CPU; na
fiel mono, covas e sementes pretas sobre
fundo branco, como no ZX81 (conferido no
`preview-mono.png`); na SG6 o fundo é preto
e tabuleiro, covas e placar vão em blocos
coloridos, com o placar em letras de bloco.
Na SG6 o A/S é global na porta `$80` (sem
mistura de texto com blocos) e o **EMU1000
não renderiza SG6** — use o MAME4droid ou
hardware real para essa versão.

Carregar: monte o WAV, rebobine, digite
`TLOAD` (fitas gaming) e aperte Play; ou,
nas fitas `-basic`, `LOAD`, Play e depois
`RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com
z88dk `+mc1000` (modo de jogo, IRQ própria
sem encadear a da ROM, matriz de teclado
via AY com reg7 reescrito a cada varredura
e desenho incremental — só a cova afetada e
o cursor redesenham; a semeadura anima cova
a cova) e confere **BSS < $4000** (limite
de 16 KB) nos seis: CG6 `$3712`/`$38F0`,
RG6 `$3726`/`$3904`, SG6 `$38F7`/`$3AD5`
(gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo
roteiro em emulador Z80 genérico nas três
versões, sem pokes, só leitura de variáveis
(opções A/Z/2 valendo no jogo, ajuda,
distribuição inicial de 4 por cova com
armazéns vazios e 48 sementes no total,
cursor O/P e direto 1–6, vez extra ao cair
no armazém sem a CPU jogar, cova vazia
recusada sem mudar o tabuleiro, jogada com
resposta da CPU, desfazer restaurando o
tabuleiro exato, **partida completa** contra
a CPU fácil com a conservação das 48
sementes conferida a cada jogada, captura,
varredura final, vencedor e pontos
conferindo com os armazéns, novo jogo,
pausa, reiniciar e o mesmo pelo joystick 1,
com Q desfazendo e fogo semeando, jogando
também até o fim) e gera os previews PNG:
**44/44 verificações em cada uma das três
versões** (CG6, RG6 fiel e SG6), com os 6
previews conferidos visualmente. Precisa
dos módulos Python `z80` e `pillow` (venv
em `~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita,
cores exatas, ritmo e leitura de
teclado/joystick no aparelho — isso fica
para o teste no MAME4droid ou em hardware
real, e a versão SG6 não teve teste em
hardware (o EMU1000 não a renderiza).
Também não foram conferidos os detalhes
finos do original além das descrições
públicas; níveis da CPU, opções, desfazer,
contadores e pontos aqui são adaptação
declarada. Na SG6 as letras de bloco e os
números das covas são menos legíveis que
nas outras versões.

Preparado por Marcelo Coelho Silva.
