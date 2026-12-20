# The Wizard of Akyrz — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 98 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Fable (2026)** — é o RPG da
Playground Games para PS5, Windows e Xbox Series X/S
(adiado de 2026 para fevereiro de 2027), sem edição
ZX81. O substituto, no tema da fantasia, é **The
Wizard of Akyrz**, a Mysterious Adventure nº 8 de Brian
Howarth e Cliff J. Ogden (1983), com edição ZX81
confirmada: a Software Farm, editora de software para
ZX81, anunciou em 1985 os twin packs das aventuras de
Howarth para o ZX81, incluindo *Perseus and Andromeda*
com *Wizard Akyrz* (Sinclair Programs, setembro de
1985). Slug `wizard-of-akyrz` ausente dos 387 títulos
do repositório e do catálogo (`grep -i akyrz/wizard`)
e reservado nesta sequência, sem colisão com as demais
pastas da sequência 98. Recriação original, sem ROM,
código, arte ou texto copiados.

## O jogo

A aventura de texto vira um **mapa 10×7** jogável
(adaptação declarada). O rei pede: recolha os três
tesouros da coroa — **orbe, cetro e coroa** —, pegue o
**livro antigo** e entregue-o ao mago **Akyrz**
(pisar nele com o livro o expulsa; sem o livro, ele
bloqueia a passagem), **resgate a princesa** e leve
tudo ao **cofre**. A moldura marca o objetivo atual.
Um **goblin** e um **troll** patrulham os corredores:
tocar num guarda custa 1 de **3 vidas** e devolve o
herói à entrada. Pontos: tesouro 100, livro 50, mago
expulso 200, princesa 250, cofre 300 (1.100 por
missão), com recorde acumulado entre missões e guardas
mais rápidos nas seguintes. Três níveis de habilidade
(tecla **A** no título gira 1–3; nível maior, guardas
mais rápidos) e tecla **2** no título alterna **1 ou 2
guardas**.

## Controles

Quem começa escolhe o controle — não misture no meio do
jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa e diz
  **RAVEN** — depois do resgate, o corvo leva o herói à
  porta do cofre; **A/Z** sobem/descem e **O/P** movem
  para esquerda/direita (segurar repete).
- **Joystick 1**: o **fogo** começa e diz RAVEN;
  **esquerda/direita** e **cima/baixo** movem o herói
  (baixo é o **Q** da matriz).
- No título, **H** mostra a ajuda, **A** gira o nível e
  **2** alterna 1/2 guardas. **T** volta ao título;
  no fim da missão, **M**/fogo abre a próxima.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS,
com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `wizard-of-akyrz.wav/.cas` | `wizard-of-akyrz-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `wizard-of-akyrz-mono.wav/.cas` | `wizard-of-akyrz-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `wizard-of-akyrz-sg6.wav/.cas` | `wizard-of-akyrz-sg6-basic.wav/.cas` |

Na colorida, chão azul, paredes verdes, herói amarelo
e tesouros/princesa vermelhos; na fiel mono, entidades
pretas sobre fundo branco, como no ZX81 (conferido no
`preview-mono.png`); na SG6 o fundo é preto com a cena
em blocos coloridos. Na SG6 o A/S é global na porta
`$80` (sem mistura de texto com blocos), o painel vai
em letras de bloco e o **EMU1000 não renderiza SG6** —
use o MAME4droid ou hardware real para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`,
Play e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk
`+mc1000` (modo de jogo, IRQ própria sem encadear a da
ROM e matriz de teclado via AY com reg7 reescrito a
cada varredura) e confere **BSS < $4000** (limite de
16 KB) nos seis: CG6 `$34F9`/`$36D7`, RG6
`$351F`/`$36FD`, SG6 `$362F`/`$380D` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo roteiro em
emulador Z80 genérico nas três versões (nível e guardas
no título, ajuda, movimento pelo teclado, RAVEN sem a
princesa, missão completa por BFS lendo o mapa e os
guardas da memória, sem pokes — orbe, coroa, cetro,
livro, mago, princesa, RAVEN e cofre, 1.100 pontos —,
próxima missão completa, e o mesmo pelo joystick, com
Q=baixo descendo o herói) e gera os previews PNG:
**22/22 verificações nas três versões**. Precisa dos
módulos Python `z80` e `pillow` (venv em
`~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso
fica para o teste no MAME4droid ou em hardware real.
Nada foi publicado no GitHub.

Preparado por Marcelo Coelho Silva.
