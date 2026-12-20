# Hammurabi — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 95 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Anno 117: Pax Romana** (2025, PC,
PlayStation 5 e Xbox Series X|S) — não há edição ZX81
dele. O substituto, no mesmo tema de governar uma cidade
antiga, é **Hammurabi**, clássico de gestão com edição
ZX81 16K (Creative Computing; também em pacote de jogos
ZX81 da era). Slug `hammurabi` ausente dos 376 títulos do
repositório e reservado nesta sequência. Recriação
original, sem ROM, código ou arte copiados.

## O jogo

Governe a cidade por **10 anos**, começando com **100
pessoas, 1.000 acres e 3.000 grãos**. A cada ano o preço
da terra muda (**17–26 grãos por acre**) e você decide no
menu: **comprar/vender terra**, quanta **comida** dar ao
povo (20 grãos alimentam uma pessoa) e quantos acres
**plantar** (1 grão de semente por acre; uma pessoa cuida
de 10 acres). Depois vêm a **colheita**, os **ratos** no
celeiro, a **fome**, a **imigração** e a **peste**. Se mais
de **45%** do povo passar fome num ano, o rei é derrubado.
No fim, a pontuação mistura povo, terra e grãos, com
veredito de rei sábio a treine mais. Adaptações
declaradas: menu com cursor em vez de digitar números,
valores iniciais de cada ano reservando um terço do grão
para semente, recorde, três níveis de habilidade (tecla
**A** no título gira 1–3; muda colheita, ratos e peste) e
**dois jogadores** alternando o reinado inteiro (tecla
**2** no título).

## Controles

Quem começa escolhe o controle — não misture no meio do
jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa; **A/Z**
  movem o cursor, **O/P** ajustam o valor e **M** desce o
  cursor ou confirma o ano na última linha.
- **Joystick 1**: o **fogo** começa, desce o cursor e
  confirma; **esquerda/direita** ajustam e **cima/baixo**
  movem o cursor (baixo é o **Q** da matriz).
- No título, **H** mostra a ajuda, **A** gira o nível e
  **2** alterna 1/2 jogadores. **T** volta ao título
  durante a partida.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS,
com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `hammurabi.wav/.cas` | `hammurabi-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `hammurabi-mono.wav/.cas` | `hammurabi-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `hammurabi-sg6.wav/.cas` | `hammurabi-sg6-basic.wav/.cas` |

Na colorida, céu azul, zigurate e casas vermelhos, sol e
texto amarelos e campo verde; na fiel mono, entidades
pretas sobre fundo branco, como no ZX81 (conferido no
`preview-mono.png`); na SG6 o fundo é preto com a cena em
blocos coloridos. Na SG6 o A/S é global na porta `$80`
(sem mistura de texto com blocos), o painel vai em letras
de bloco e o **EMU1000 não renderiza SG6** — use o
MAME4droid ou hardware real para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`,
Play e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk `+mc1000`
(modo de jogo, IRQ própria sem encadear a da ROM e matriz
de teclado via AY com reg7 reescrito a cada varredura) e
confere **BSS < $4000** (limite de 16 KB) nos seis: CG6
`$2A59`/`$2C37`, RG6 `$2A7C`/`$2C5A`, SG6
`$2B82`/`$2D60` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo roteiro em
emulador Z80 genérico nas três versões (nível e jogadores
no título, ajuda, cursor e ajustes pelo teclado, reinado
completo de 10 anos sem pokes, e o mesmo reinado pelo
joystick, com Q=baixo descendo o cursor) e gera os
previews PNG: **21/21 verificações nas três versões**.
Precisa dos módulos Python `z80` e `pillow` (venv em
`~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso
fica para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
