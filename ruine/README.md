# Ruine — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 99 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Tomb Raider: Legacy of
Atlantis** — releitura moderna do clássico de 1996,
anunciada para 12 de fevereiro de 2027 para PS5, Xbox
Series X/S, Nintendo Switch 2 e PC (Unreal Engine 5),
sem edição ZX81 nas descrições públicas. O substituto,
no tema das ruínas e relíquias, é **Ruine**
(Loriciels, 1984), jogo de arcade com edição ZX81 16K
confirmada nas listas públicas de jogos do ZX81. As
regras detalhadas do original não constam das
descrições públicas, por isso o núcleo abaixo é
recriação declarada. Título e slug `ruine` conferidos
com `grep -i` contra as 390 pastas do repositório e
contra o catálogo: ausentes. Pasta reservada nesta
sequência, sem colisão com as demais pastas da
sequência 99. Recriação original, sem ROM, código,
arte ou texto copiados.

## O jogo

Mapa **10×7** da ruína. Recolha as três relíquias —
**ídolo dourado, máscara antiga e cristal azul** —,
pegue a **chave de pedra**, abra a **porta selada**
(pisar nela com a chave a abre; sem a chave, ela
bloqueia a passagem) e saia pela **escada**. A moldura
marca o objetivo atual. Dois **escorpiões** patrulham
os corredores: tocar num deles custa 1 de **3 vidas**
e devolve a exploradora à entrada. Pontos: relíquia
100, chave 50, porta 200, escada 300 (850 por ruína),
com recorde acumulado entre ruínas e escorpiões mais
rápidos nas seguintes. Três níveis de habilidade
(tecla **A** no título gira 1–3; nível maior,
escorpiões mais rápidos) e tecla **2** no título
alterna **1 ou 2 escorpiões**.

## Controles

Quem começa escolhe o controle — não misture no meio do
jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa e usa a
  **corda** — volta à entrada da ruína; **A/Z**
  sobem/descem e **O/P** movem para esquerda/direita
  (segurar repete).
- **Joystick 1**: o **fogo** começa e usa a corda;
  **esquerda/direita** e **cima/baixo** movem a
  exploradora (baixo é o **Q** da matriz).
- No título, **H** mostra a ajuda, **A** gira o nível e
  **2** alterna 1/2 escorpiões. **T** volta ao título;
  no fim da ruína, **M**/fogo abre a próxima.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS,
com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `ruine.wav/.cas` | `ruine-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `ruine-mono.wav/.cas` | `ruine-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `ruine-sg6.wav/.cas` | `ruine-sg6-basic.wav/.cas` |

Na colorida, chão azul, paredes verdes, exploradora
amarela e relíquias/escorpiões vermelhos; na fiel
mono, entidades pretas sobre fundo branco, como no
ZX81 (conferido no `preview-mono.png`); na SG6 o fundo
é preto com a cena em blocos coloridos. Na SG6 o A/S é
global na porta `$80` (sem mistura de texto com
blocos), o painel vai em letras de bloco e o
**EMU1000 não renderiza SG6** — use o MAME4droid ou
hardware real para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`,
Play e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk
`+mc1000` (modo de jogo, IRQ própria sem encadear a da
ROM e matriz de teclado via AY com reg7 reescrito a
cada varredura) e confere **BSS < $4000** (limite de
16 KB) nos seis: CG6 `$34EE`/`$36CC`, RG6
`$350A`/`$36E8`, SG6 `$3620`/`$37FE` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo roteiro em
emulador Z80 genérico nas três versões (nível e
escorpiões no título, ajuda, movimento pelo teclado,
corda na entrada, ruína completa por BFS lendo o mapa
e os escorpiões da memória, sem pokes — ídolo,
máscara, cristal, chave, porta, corda e escada, 850
pontos —, próxima ruína completa, e o mesmo pelo
joystick, com Q=baixo descendo a exploradora) e gera
os previews PNG: **22/22 verificações nas três
versões**. Precisa dos módulos Python `z80` e `pillow`
(venv em `~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso
fica para o teste no MAME4droid ou em hardware real.
Nada foi publicado no GitHub.

Preparado por Marcelo Coelho Silva.
