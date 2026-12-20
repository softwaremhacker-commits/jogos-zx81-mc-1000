# Serra Pelada — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 116 do conjunto **ZX 81 - MC 1000**.

## Confirmação e troca declarada

**Gold Rush não tem edição ZX81 confirmada.**
As edições achadas são de **ZX Spectrum**:
*Gold Rush* da **Thorn EMI Video, 1983**
(autor Martin Harris, minas do planeta
Oron) e o programa *Gold Rush* do livro
*49 Explosive Games for the ZX Spectrum*,
**Interface Publications, 1983** — a lista
de software da editora no World of Spectrum
traz o título sem máquina ZX81, e a
Sinclair Library só lista edições Spectrum
16K/48K. O catálogo do conjunto já
registrava Gold Rush como só Spectrum.
*Golden Apple* e *Gold*, já convertidos,
são títulos distintos.

Substituto clássico ZX81 de garimpo de
ouro, ainda não convertido (slug
`serra-pelada` conferido no
`CATALOGO-ZX81.md` e no `repo/`: ausente
dos dois): **Aventuras em Serra Pelada**,
de **Renato Degiovani**, publicado na
revista **Micro Sistemas nº 28, janeiro de
1984**, para a linha ZX81 — aventura de
texto em que o jogador é um garimpeiro
incansável em busca do ouro e da fortuna
no garimpo de Serra Pelada, dependendo de
sorte e inteligência. Recriação original a
partir da descrição pública, sem ROM,
código ou arte copiados.

**Adaptação declarada:** a aventura de
texto vira um **arcade de garimpo em tela
única** — catar pepitas no barranco, usar
a bateia, fugir dos fiscais e bater a cota
antes de o tempo acabar. Nenhum texto,
mapa ou enigma do original foi reproduzido.

## O jogo

Grade de 16×11 no barranco. Andar sobre
uma pepita vale **10 pontos**; a **bateia**
(fogo) cata de uma vez as pepitas das 8
células vizinhas, valendo **15** cada.
Pedras bloqueiam a passagem. Os **fiscais**
perseguem o garimpeiro e tiram uma vida ao
encostar (com breve invencibilidade ao
renascer); o relógio é de **60 segundos**
por nível e também tira vida ao zerar.
Bater a **cota** do nível (5 pepitas no
nível 1, subindo com o nível e com o
número de fiscais) rende bônus pelo tempo
restante e avança de nível, com mais
pedras e fiscais mais rápidos. No título
escolhem-se as opções: **A** fiscais
**1/2/3**, **Z** vidas **3/5/7** e **2**
ritmo rápido **SIM/NAO**.

## Controles

Quem começa escolhe o controle — não misture no
meio do jogo:

- **Teclado**: **O/P** esquerda/direita,
  **A** sobe, **Z** desce, **M**, espaço ou
  **ENTER** usa a bateia e **T** pausa (na
  pausa, ENTER volta e **T** sai para o
  título). Começa com M, espaço ou ENTER.
  O **Q** não é usado no teclado: é o baixo
  do joystick 1.
- **Joystick 1**: direções movem (baixo é a
  linha do **Q**) e **fogo** usa a bateia.
  Começa com fogo ou uma direção.
- No título, **H** mostra a ajuda e **A/Z/2**
  ajustam as opções.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS,
com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `serra-pelada.wav/.cas` | `serra-pelada-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `serra-pelada-mono.wav/.cas` | `serra-pelada-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `serra-pelada-sg6.wav/.cas` | `serra-pelada-sg6-basic.wav/.cas` |

Na colorida, barranco verde sobre fundo
azul, garimpeiro vermelho, fiscais e pedras
azuis e pepitas amarelas; na fiel mono,
desenho preto sobre fundo branco, como no
ZX81 (conferido no `preview-mono.png`); na
SG6 a grade vai em blocos sobre fundo preto
(células 4×3 alinhadas ao byte, para a cor
não vazar ao vizinho), com o placar em
letras de bloco. Na SG6 o A/S é global na
porta `$80` (sem mistura de texto com
blocos) e o **EMU1000 não renderiza SG6** —
use o MAME4droid ou hardware real para essa
versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`,
Play e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk
`+mc1000` (modo de jogo, IRQ própria sem encadear a da
ROM, matriz de teclado via AY com reg7 reescrito a
cada varredura e desenho incremental) e confere
**BSS < $4000** (limite de 16 KB) nos seis: CG6
`$2C97`/`$2E75`, RG6 `$2D3B`/`$2F19`, SG6
`$2D5E`/`$2F3C` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo roteiro em
emulador Z80 genérico nas três versões, sem pokes
(opções A/Z/2 valendo no jogo, ajuda, movimento
O/P/A/Z, Q inerte no teclado, bateia, pausa,
coleta de pepita guiada por busca na grade lida
da memória, consistência das pepitas restantes,
relógio, fiscais perseguindo o jogador parado
até o fim do jogo, e o mesmo pelo joystick 1,
com direções, Q como baixo e fogo na bateia) e
gera os previews PNG: **39/39 verificações em
cada uma das três versões** (CG6, RG6 fiel e
SG6), com os 6 previews conferidos visualmente.
Precisa dos módulos Python `z80` e `pillow`
(venv em `~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso
fica para o teste no MAME4droid ou em hardware real,
e a versão SG6 não teve teste em hardware. Também
não foram conferidos os detalhes finos do original
além da descrição pública da revista; a mecânica
arcade, a cota, os fiscais e as opções são
adaptações declaradas desta conversão.

Preparado por Marcelo Coelho Silva.
