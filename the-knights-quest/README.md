# The Knight's Quest — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 78 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Alan Wake 2**, mas as descrições
públicas **não confirmam edição ZX81**: é um jogo de 2023
da Remedy Entertainment para PlayStation 5, Windows e
Xbox Series X/S. O substituto é **The Knight's Quest**, da
Phipps Associates, com versão **ZX81 16K** confirmada nas
descrições públicas (o catálogo público lista a versão
ZX81 16K como porte do título) e ainda não convertido
neste conjunto — slug exato conferido nos 308 jogos do
repositório e nas pastas da sequência 78. A descrição
pública da época diz: procurar os tesouros perdidos,
resgatar a princesa da feiticeira e enfrentar monstros
com magias e armas — escorpiões, elfos, um gigante
impassável e um dragão. Recriação original em ação
dessas regras públicas, sem ROM, código ou arte copiados.

## O jogo

Você é o cavaleiro em **3 níveis** (terras, subterrâneo e
castelo). Em cada nível, pegue os **3 tesouros** (50
pontos cada) para abrir o **portão** da direita (+100 ao
passar); no nível 3, com os 3 tesouros, toque a
**princesa** para resgatá-la (+200 e vitória). Monstros
perseguem você: **escorpião** (25 pontos, 1 golpe de
espada), **elfo** (40, 2 golpes) e **dragão** no castelo
(100, 3 golpes). A **poção** restaura +30 de energia
(+15 pontos); a energia drena devagar e o contato com um
monstro custa uma das **3 vidas**. Recorde e três
velocidades (tecla **A** no título gira 1–3). Salas,
paredes, espada, poção e portão são adaptações
declaradas da aventura original.

## Controles

Quem começa escolhe o controle — não misture no meio do jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa; **Q** sobe,
  **A** desce, **O** esquerda, **P** direita e **M**
  segurado golpeia com a espada na direção do olhar.
- **Joystick 1**: o **fogo** começa e golpeia; as
  **direções** movem o cavaleiro (baixo é o **Q** da matriz).
- No título, **H** mostra a ajuda. **T** volta ao título
  durante a partida.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS, com
`-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `the-knights-quest.wav/.cas` | `the-knights-quest-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `the-knights-quest-mono.wav/.cas` | `the-knights-quest-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `the-knights-quest-sg6.wav/.cas` | `the-knights-quest-sg6-basic.wav/.cas` |

Na SG6 o A/S é global na porta `$80` (sem mistura de texto
com blocos), o placar vai em letras de bloco e o **EMU1000
não renderiza SG6** — use o MAME4droid ou hardware real para
essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`, Play
e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk `+mc1000`
(modo de jogo, IRQ própria sem encadear a da ROM, matriz de
teclado via AY com reg7 reescrito a cada varredura, desenho
incremental) e confere **BSS < $4000** (limite de 16 KB) nos
seis. `tests/smoke_z80.py <binário>` roda o mesmo roteiro em
emulador Z80 genérico nas três versões (pega o tesouro e
mata o escorpião com a espada pelo teclado até o fim das 3
vidas, e pega tesouro, golpeia e move nas quatro direções
pelo joystick, sem pokes) e gera os previews PNG.
Precisa dos módulos Python `z80` e `pillow` (venv em
`~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso fica
para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
