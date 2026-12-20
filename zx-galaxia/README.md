# ZX Galaxia — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 102 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Directive 8020** — drama
interativo de horror da Supermassive Games, lançado
em 12 de maio de 2026 para PlayStation 5, Xbox
Series X/S e PC, sem edição ZX81 nas descrições
públicas. O substituto, no tema da ameaça
alienígena, é **ZX Galaxia**, com edição ZX81 16K
confirmada nas descrições públicas (listagem de
jogos ZX81, 1982, International Publishing &
Software; anúncio da época: atacantes em mergulho,
explosões e ação rápida). Título e slug `zx-galaxia`
conferidos com `grep -i` contra as 402 pastas do
repositório e contra o catálogo: ausentes. Pasta
reservada nesta sequência, sem colisão com as demais
pastas da sequência 102. Recriação original, sem ROM,
código, arte ou texto copiados.

## O jogo

Defenda a Terra. Uma formação de alienígenas ocupa
o topo da tela e, um de cada vez, um deles
**mergulha** rumo ao seu canhão, corrigindo a rota
para a sua coluna. Mova o canhão e dispare na
coluna: **100 pontos** pelo alienígena da formação,
**200** pelo que está mergulhando. Destrua toda a
formação para vencer a onda (bônus de 300; recorde
acumulado); mergulho que acerta o canhão custa 1 de
**3 vidas** — e o alienígena volta à formação. A
moldura marca o alienígena em mergulho. Três níveis
de habilidade (tecla **A** no título gira 1–3; nível
maior, mergulhos mais rápidos e frequentes, e mais
rápidos ainda nas ondas seguintes) e tecla **2** no
título alterna **2 ou 3 fileiras** (10 ou 15
alienígenas).

## Controles

Quem começa escolhe o controle — não misture no meio
do jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa e
  **dispara**; **O/P** movem o canhão e **A/Z**
  trocam entre as duas fileiras (segurar repete).
- **Joystick 1**: o **fogo** começa e dispara;
  **esquerda/direita** movem o canhão e **cima/baixo**
  trocam de fileira (baixo é o **Q** da matriz).
- No título, **H** mostra a ajuda, **A** gira o nível
  e **2** alterna 2/3 fileiras. **T** volta ao
  título; no fim da onda, **M**/fogo abre a próxima.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas
WAV+CAS, com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `zx-galaxia.wav/.cas` | `zx-galaxia-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `zx-galaxia-mono.wav/.cas` | `zx-galaxia-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `zx-galaxia-sg6.wav/.cas` | `zx-galaxia-sg6-basic.wav/.cas` |

Na colorida, espaço azul, alienígenas amarelos e
canhão vermelho; na fiel mono, entidades pretas
sobre fundo branco, como no ZX81 (conferido no
`preview-mono.png`); na SG6 o fundo é preto com a cena
em blocos coloridos. Na SG6 o A/S é global na porta
`$80` (sem mistura de texto com blocos), o painel vai
em letras de bloco e o **EMU1000 não renderiza SG6** —
use o MAME4droid ou hardware real para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD`
(fitas gaming) e aperte Play; ou, nas fitas `-basic`,
`LOAD`, Play e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk
`+mc1000` (modo de jogo, IRQ própria sem encadear a
da ROM e matriz de teclado via AY com reg7 reescrito
a cada varredura) e confere **BSS < $4000** (limite
de 16 KB) nos seis: CG6 `$322D`/`$340B`, RG6
`$324F`/`$342D`, SG6 `$335D`/`$353B` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo roteiro
em emulador Z80 genérico nas três versões (nível e
fileiras no título, ajuda, movimento e fileira pelo
teclado, tiro sem alvo, onda completa alinhando a
coluna com o alienígena mais baixo lido da memória
e disparando — 10 alienígenas, sem pokes —, próxima
onda completa, e o mesmo pelo joystick, com Q=baixo
descendo o canhão) e gera os previews PNG: **22/22
verificações nas três versões**. Precisa dos módulos
Python `z80` e `pillow` (venv em
`~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores
exatas, ritmo e leitura de teclado/joystick no
aparelho — isso fica para o teste no MAME4droid ou em
hardware real. Nada foi publicado no GitHub.

Preparado por Marcelo Coelho Silva.
