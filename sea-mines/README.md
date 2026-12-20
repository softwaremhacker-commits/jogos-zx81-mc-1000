# Sea Mines — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 111 do conjunto **ZX 81 - MC 1000**.
A pasta reservada da sequência é `mad-mine/`;
o jogo convertido nela é o substituto declarado
abaixo, com slug `sea-mines`.

## Troca declarada

O título da fila era **Mad Mine**, citado apenas
numa lista de coletânea ZX81 ("4 ZX81 games -
Eliza, Luna Lander, Mad Mine, RocPilot", catálogo
de snapshots do World of Spectrum), sem editora,
ano ou mecânica nas descrições públicas; sem essa
confirmação, ele não foi convertido. O substituto
é **Sea Mines**, com edição ZX81 confirmada em
descrições públicas: type-in de **Grant Passmore**
na revista **Your Computer, setembro de 1983,
ZX81 16K hi-res** — guiar o submarino através do
campo minado até a segurança ("navigate your
submarine through a deadly minefield"). Título e
slug `sea-mines` conferidos com `grep -i` contra
as pastas do repositório (439 pastas) e contra o
`CATALOGO-ZX81.md`: ausentes dos dois (`mad-mine`
também ausente dos dois). Recriação original a
partir da descrição pública, sem ROM, código ou
arte copiados; passagens livres, torpedos,
cápsula de resgate, oxigênio, valores e ritmo
são adaptação declarada.

## O jogo

Guie o **submarino** da esquerda até a doca de
segurança, à direita, cruzando **5 colunas de
minas ancoradas** que balançam nas correntes;
cada coluna tem uma passagem livre. Mina tocada
explode e custa uma das **3 vidas**, e o
**oxigênio** acaba com o tempo — sem oxigênio,
também perde a vida. O **torpedo** destrói uma
mina por 50 pontos, mas o estoque é limitado
(3 ou 6, reposto a cada tentativa). A **cápsula
de resgate** no meio do campo vale 100 pontos e
oxigênio extra. Cruzar o campo vale 200 mais o
oxigênio restante e abre o nível seguinte, com
outro desenho de passagens, mais minas, menos
oxigênio e, do nível 3 em diante, **corrente**
empurrando o submarino no meio do campo. No
título escolhem-se as opções: **A** dificuldade
**FACIL/NORMAL/DIFICIL** (quantidade de minas e
oxigênio), **Z** estoque de torpedos **3 ou 6** e
**2** velocidade do submarino de **1 a 4**.

## Controles

Quem começa escolhe o controle — não misture no
meio do jogo:

- **Teclado**: **O/P** vão para a esquerda e a
  direita, **I/Q** sobem e descem, **M** dispara
  o torpedo. Começa com **M**, espaço ou ENTER.
- **Joystick 1**: direções movem o submarino (o
  **Q** da matriz é o baixo do joystick 1) e o
  **fogo** dispara o torpedo. Começa com fogo ou
  uma direção.
- No título, **H** mostra a ajuda e **A/Z/2**
  ajustam as opções. **ENTER** pausa durante a
  partida e **T** volta ao título.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS,
com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `sea-mines.wav/.cas` | `sea-mines-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `sea-mines-mono.wav/.cas` | `sea-mines-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `sea-mines-sg6.wav/.cas` | `sea-mines-sg6-basic.wav/.cas` |

Na colorida, mar azul, minas vermelhas com
correntes verdes e submarino amarelo; na fiel
mono, entidades pretas sobre fundo branco, como
no ZX81 (conferido no `preview-mono.png`); na
SG6 o fundo é preto e a cena vai em blocos
coloridos, com o placar em letras de bloco. Na
SG6 o A/S é global na porta `$80` (sem mistura de
texto com blocos) e o **EMU1000 não renderiza
SG6** — use o MAME4droid ou hardware real para
essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`,
Play e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk
`+mc1000` (modo de jogo, IRQ própria sem encadear a da
ROM e matriz de teclado via AY com reg7 reescrito a
cada varredura) e confere **BSS < $4000** (limite de
16 KB) nos seis: CG6 `$29EA`/`$2BC8`, RG6
`$2A56`/`$2C34`, SG6 `$2B6D`/`$2D4B` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo roteiro em
emulador Z80 genérico nas três versões, sem pokes
(opções A/Z/2 valendo no jogo, ajuda, teclado
O/P/I/Q movendo o submarino nos quatro sentidos,
torpedo destruindo mina, bot seguindo as
passagens livres e pegando a cápsula, pausa,
travessia completa subindo de nível, três minas
encerrando o jogo até o fim e o mesmo pelo
joystick 1, com Q=baixo descendo o submarino,
fogo disparando o torpedo e travessia completa)
e gera os previews PNG: **32/32 verificações em
cada uma das três versões** (CG6, RG6 fiel e
SG6), com os 6 previews conferidos visualmente.
Precisa dos módulos Python `z80` e `pillow`
(venv em `~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso
fica para o teste no MAME4droid ou em hardware real,
e a versão SG6 não teve teste em hardware. Também
não foram conferidos os detalhes finos do original
além da descrição pública (passagens, torpedos,
cápsula, oxigênio, valores e ritmo aqui são
adaptação), nem editora, ano ou mecânica do
Mad Mine da fila, que por isso foi substituído.

Preparado por Marcelo Coelho Silva.
