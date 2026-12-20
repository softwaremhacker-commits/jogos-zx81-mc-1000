# Em Busca dos Tesouros — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 109 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

Troca dupla, declarada. O título pedido era
**Assassin's Creed Hexe** (Codename Hexe, da
Ubisoft, anunciado em 2022, sem data nem
plataformas oficiais nas descrições públicas) —
não há edição ZX81 dele. O substituto indicado
era **Gold Rush** (Interface Publications, 1983),
mas a edição ZX81 **não se confirmou** nas
descrições públicas: o registro da Interface
Publications é de máquina **48K** (ZX Spectrum,
ligado ao livro *49 Explosive Games for the ZX
Spectrum*, de 1983, cujo sumário traz Gold Rush),
e o outro Gold Rush de 1983, da Thorn EMI, também
é ZX Spectrum (16K). Sem edição ZX81 confirmada,
o substituto final é **Em Busca dos Tesouros**,
clássico brasileiro do ZX81 com edição confirmada
em descrições públicas: revista **Micro Sistemas**,
novembro de 1986, de **Tadeu Curinga da Silva**,
plataforma de selva no estilo Pitfall, com 313
telas e 15 inimigos nas descrições. Título e slug
`em-busca-dos-tesouros` conferidos com `grep -i`
contra as pastas do repositório (430 títulos) e
contra o `CATALOGO-ZX81.md`: ausentes dos dois. A
pasta `gold-rush` foi mantida por ser a reservada
nesta sequência; os arquivos levam o slug do jogo
convertido. Recriação original a partir da
descrição pública da mecânica, sem ROM, código ou
arte copiados; número de telas e de inimigos,
valores e ritmo são adaptação declarada (ver
limites abaixo).

## O jogo

Plataforma de selva em telas laterais: um anel de
**16 telas** (adaptação das 313 do original) com
árvores, três plataformas por tela e fosso com
água em parte delas. Você corre, pula e precisa
pegar os **8 tesouros** (um em cada tela par,
200 pontos) antes de o tempo acabar; nas telas
ímpares há uma **gema** de bônus (50 pontos) sobre
uma plataforma. **Escorpiões** patrulham o chão,
**morcegos** voam e **cobras** guardam plataforma
conforme a dificuldade; **pisar** num inimigo vale
100 pontos e quica, encostar de lado custa uma das
**3 vidas** — como cair no fosso ou zerar o tempo.
No **FACIL**, modo de aprendizado, inimigo e fosso
tiram 10 segundos em vez de uma vida. Completar a
busca vale 500 mais 2 por segundo restante, ganha
uma vida e abre outra busca, com inimigos mais
rápidos e menos tempo. No título escolhem-se as
opções: **A** dificuldade **FACIL/NORMAL/DIFICIL**
(inimigos, velocidade deles e tempo), **Z** vidas
normais (3) ou **extra** (5) e **2** velocidade de
corrida de **1 a 4**.

## Controles

Quem começa escolhe o controle — não misture no
meio do jogo:

- **Teclado**: **O/P** correm, **I** ou **M** pula,
  **Q** cai rápido. Começa com **M**, espaço ou
  ENTER.
- **Joystick 1**: esquerda/direita correm, **cima**
  ou **fogo** pula e **baixo** cai rápido (o **Q**
  da matriz é o baixo do joystick 1). Começa com
  fogo ou uma direção.
- No título, **H** mostra a ajuda e **A/Z/2**
  ajustam as opções. **ENTER** pausa durante a
  partida e **T** volta ao título.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS,
com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `em-busca-dos-tesouros.wav/.cas` | `em-busca-dos-tesouros-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `em-busca-dos-tesouros-mono.wav/.cas` | `em-busca-dos-tesouros-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `em-busca-dos-tesouros-sg6.wav/.cas` | `em-busca-dos-tesouros-sg6-basic.wav/.cas` |

Na colorida, céu azul, chão e copas verdes,
plataformas e tesouro amarelos, inimigos e troncos
vermelhos; na fiel mono, entidades pretas sobre
fundo branco, como no ZX81 (conferido no
`preview-mono.png`); na SG6 o fundo é preto e a
cena vai em blocos coloridos, com o placar em
letras de bloco. Na SG6 o A/S é global na porta
`$80` (sem mistura de texto com blocos) e o
**EMU1000 não renderiza SG6** — use o MAME4droid
ou hardware real para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`,
Play e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk
`+mc1000` (modo de jogo, IRQ própria sem encadear a da
ROM e matriz de teclado via AY com reg7 reescrito a
cada varredura) e confere **BSS < $4000** (limite de
16 KB) nos seis: CG6 `$3646`/`$3824`, RG6
`$3669`/`$3847`, SG6 `$37D4`/`$39B2` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo roteiro em
emulador Z80 genérico nas três versões, sem pokes
(opções A/Z/2 valendo no jogo, ajuda, teclado O/P
correndo e I pulando, tempo correndo, bot que coleta
o primeiro tesouro, troca de tela, gema na tela
ímpar, pausa, busca completa no fácil com vidas
extra coletando os 8 tesouros e subindo de nível,
bot que encosta no inimigo e perde as 3 vidas até o
fim do jogo e o mesmo pelo joystick 1, com Q=baixo
caindo rápido e fogo pulando) e gera os previews PNG:
**34/34 verificações em cada uma das três versões**
(CG6, RG6 fiel e SG6), com os 6 previews conferidos
visualmente. Precisa dos módulos Python `z80` e
`pillow` (venv em `~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso
fica para o teste no MAME4droid ou em hardware real,
inclusive a SG6, sem teste em hardware. Também não
foram conferidos os detalhes finos do original além
da descrição pública: aqui são 16 telas em anel em
vez de 313, 3 tipos de inimigo em vez de 15, pisada
que mata, gema de bônus, tempo por busca e o FACIL
que tira segundos em vez de vida são adaptações
declaradas.

Preparado por Marcelo Coelho Silva.
