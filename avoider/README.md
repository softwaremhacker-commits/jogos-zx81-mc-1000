# Avoider — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 112 do conjunto **ZX 81 - MC 1000**.

## Confirmação

Edição ZX81 confirmada em descrições públicas:
a lista NVG/World of Spectrum dos snaps ZX81
registra `avoider1.p` (Avoider v1), `avoider2.p`
(v2, em BASIC) e `avoider3.p` (v3, mais difícil
e com final), e o INDEX da biblioteca TSLIB no
NVG descreve o jogo como **"avoid rubble and
get home"** — desvie do entulho e chegue em
casa — com a v2 mais difícil. Editora e ano não
constam dessas descrições (as datas de 1994 são
dos arquivos do acervo, não do lançamento).
Título e slug `avoider` conferidos com `grep -i`
contra o `CATALOGO-ZX81.md` e contra o `repo/`
(442 títulos): ausentes dos dois. Recriação
original a partir da descrição pública, sem ROM,
código ou arte copiados. Adaptações declaradas:
casa no topo da tela, entulho que cai (um a cada
três surge mirando a posição do jogador), valores,
vidas, opções e ritmo são desta conversão.

## O jogo

Você parte de baixo e precisa **chegar em casa**,
no topo, desviando do **entulho que cai** (com
leve deriva lateral). Entulho que sai por baixo
vale **5 pontos**; chegar à porta vale bônus de
**100 + 20 por nível** e abre o nível seguinte,
com mais entulho e queda mais rápida. Ser
atingido custa uma vida e volta ao ponto de
partida, com breve invulnerabilidade. No título
escolhem-se as opções: **A** dificuldade
**FACIL/NORMAL/DIFICIL** (quantidade e velocidade
do entulho), **Z** vidas **3/5** e **2** velocidade
rápida **SIM/NAO** (jogador e entulho mais ágeis).

## Controles

Quem começa escolhe o controle — não misture no
meio do jogo:

- **Teclado**: **O/P** esquerda/direita, **A/Z**
  sobe/desce e **M** corre (segurado). Começa com
  **M**, espaço ou ENTER; **ENTER** pausa durante
  a partida (na pausa, ENTER volta e **T** sai
  para o título) e **M** segue para o próximo
  nível. O **Q** não é usado no teclado: é o
  baixo do joystick 1.
- **Joystick 1**: direções movem e o **fogo**
  corre; fogo também segue para o próximo nível.
  Começa com fogo ou uma direção.
- No título, **H** mostra a ajuda e **A/Z/2**
  ajustam as opções.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS,
com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `avoider.wav/.cas` | `avoider-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `avoider-mono.wav/.cas` | `avoider-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `avoider-sg6.wav/.cas` | `avoider-sg6-basic.wav/.cas` |

Na colorida, fundo azul, casa verde de telhado
vermelho, jogador amarelo e entulho vermelho; na
fiel mono, entidades pretas sobre fundo branco,
como no ZX81 (conferido no `preview-mono.png`);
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
`$266E`/`$284C`, RG6 `$26A9`/`$2887`, SG6
`$2873`/`$2A51` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo roteiro em
emulador Z80 genérico nas três versões, sem pokes
(opções A/Z/2 valendo no jogo, ajuda, teclado
O/P/A/Z movendo, entulho surgindo, caindo e
pontuando ao sair, pausa, corrida até a casa com
bônus, nível 2, mortes pelo entulho até o fim do
jogo e o mesmo pelo joystick 1, com Q=baixo e
fogo correndo) e gera os previews PNG:
**37/37 verificações em cada uma das três
versões** (CG6, RG6 fiel e SG6), com os 6
previews conferidos visualmente. Precisa dos
módulos Python `z80` e `pillow` (venv em
`~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso
fica para o teste no MAME4droid ou em hardware real,
e a versão SG6 não teve teste em hardware. Também
não foram conferidos os detalhes finos do original
além da descrição pública ("avoid rubble and get
home"); casa no topo, entulho mirado, valores e
ritmo aqui são adaptação declarada.

Preparado por Marcelo Coelho Silva.
