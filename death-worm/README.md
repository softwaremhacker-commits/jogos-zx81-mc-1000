# Death Worm — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 119 do conjunto **ZX 81 - MC 1000**.

## Confirmação e troca declarada

**Worm não se confirmou como jogo ZX81
distinto**: nas buscas (listas NVG/WOS,
Sinclair Library, Timex/Sinclair Computers,
zx81stuff), o *Worm* de comer números da
Chromasoft (1982) é do **ZX Spectrum 16K**, e
o *WORM* da revista *T-S Horizons* (1984) é um
**processador de texto** para TS1000/ZX81, não
um jogo; `snake` e `snakebite` já existem no
conjunto. Por isso houve troca, declarada aqui
e no código, e a pasta foi renomeada de `worm`
para o slug final.

Substituto confirmado: **"Death Worm"**, para
**ZX81 16K** (editora não registrada), na
Sinclair Library (zx-spectrum-archive.uk);
também consta como type-in de **K. R.
Littlefield** na *Your Computer* v3 nº 9,
set/1983. Slug `death-worm` conferido com
`grep -i worm` contra o `CATALOGO-ZX81.md` e
contra o `repo/`: ausente dos dois.

Recriação original, sem ROM, código ou arte
copiados. A descrição pública do original é
escassa; adaptações declaradas: a minhoca come
**dígitos de 1 a 9**, cresce o valor do dígito
e marca **dígito × 10** pontos; a cada **5
dígitos** sobe o nível, com mais obstáculos e
mais velocidade; a primeira comida nasce à
frente da cabeça; opções de velocidade, vidas
e obstáculos no título. Textos em pt-BR sem
acentos. Na SG6 a comida é um bloco vermelho
(o dígito vai no placar, `COMIDA n`), pois não
cabe algarismo na célula de blocos.

## O jogo

Guie a minhoca pelo cercado e coma os dígitos
sem bater na parede, nos obstáculos ou no
próprio corpo — bater custa uma vida e a
minhoca renasce no centro; sem vidas, fim de
jogo com pontos, recorde, dígitos comidos,
nível e tamanho. **M** joga de novo, **T**
volta ao título. No título: **A** velocidade
**1/2/3**, **Z** vidas **1/3/5**, **2**
obstáculos **sim/não**, **H** ajuda. Não há
reversão direta de direção.

## Controles

Quem começa escolhe o controle — não misture
no meio do jogo:

- **Teclado**: **O** esquerda, **P** direita,
  **A** sobe, **Z** desce, **:** pausa (na
  pausa, **:** volta e **T** sai para o
  título). Começa com **M**, espaço ou ENTER.
- **Joystick 1**: as **direções** guiam a
  minhoca e o **fogo** pausa/volta. Começa com
  fogo ou uma direção. O **Q** é o baixo do
  joystick 1.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas
WAV+CAS, com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `death-worm.wav/.cas` | `death-worm-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `death-worm-mono.wav/.cas` | `death-worm-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `death-worm-sg6.wav/.cas` | `death-worm-sg6-basic.wav/.cas` |

Na colorida, fundo azul, minhoca verde de
cabeça amarela, comida vermelha com o dígito
e parede/obstáculos amarelos; na fiel mono,
tudo preto sobre fundo branco, como no ZX81
(conferido no `preview-mono.png`); na SG6 o
fundo é preto, a minhoca é verde de cabeça
amarela em blocos, a comida é bloco vermelho,
parede e obstáculos azuis e o placar vai em
letras de bloco. Na SG6 o A/S é global na
porta `$80` (tela toda em blocos, sem mistura
de texto com blocos) e o **EMU1000 não
renderiza SG6** — use o MAME4droid ou hardware
real para essa versão.

Carregar: monte o WAV, rebobine, digite
`TLOAD` (fitas gaming) e aperte Play; ou, nas
fitas `-basic`, `LOAD`, Play e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com
z88dk `+mc1000` (modo de jogo, IRQ própria sem
encadear a da ROM, matriz de teclado via AY
com reg7 reescrito a cada varredura e desenho
incremental — só cabeça, segmento seguinte e
cauda são redesenhados a cada passo) e confere
**BSS < $4000** (limite de 16 KB) nos seis:
CG6 `$2743`/`$2921`, RG6 `$2755`/`$2933`, SG6
`$2838`/`$2A16` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo
roteiro em emulador Z80 genérico nas três
versões, sem pokes (só leitura de variáveis:
opções A/Z/2, ajuda, pausa congelando a
minhoca, comer o primeiro dígito marcando 30
pontos e crescendo 3 segmentos, as quatro
direções, reversão direta recusada, parede
matando e encerrando com 1 vida, recorde,
volta ao título e o mesmo pelo joystick 1 —
comer, quatro direções com Q=baixo, fogo
pausando/voltando e parede custando uma das 3
vidas com renascimento) e gera os previews
PNG: **41/41 verificações em cada uma das três
versões** (CG6, RG6 fiel e SG6), com os 6
previews conferidos visualmente. Precisa dos
módulos Python `z80` e `pillow` (venv em
`~/workspace/.venvs/life-smoke`).

O que **não** foi provado: carga de fita,
cores exatas, ritmo e leitura de
teclado/joystick no aparelho — isso fica para
o teste de Marcelo no MAME4droid ou em
hardware real, e a versão SG6 não teve teste
em hardware (e o EMU1000 não renderiza SG6).
Também não foram conferidos os detalhes finos
do original além das descrições públicas
(Sinclair Library e o índice da *Your
Computer*); dígitos, crescimento, pontos,
níveis, obstáculos e opções aqui são adaptação
declarada.

Preparado por Marcelo Coelho Silva.
