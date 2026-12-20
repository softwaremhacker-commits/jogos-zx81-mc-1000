# Escape from Shazzar — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 77 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Hogwarts Legacy**, mas **não há edição
ZX81** dele. O substituto anterior, **Gobbleman**, já estava
convertido neste conjunto (conferido na lista do repositório,
onde também já consta Sniper) e foi descartado. O substituto
final é **Escape from Shazzar** (1982/83), aventura confirmada
para o **ZX81** 16K e ainda não convertida neste conjunto.
As descrições públicas da versão ZX81 dizem: o propulsor da
nave foi levado ao Templo de Shazzar; é preciso um valor de
tesouro de pelo menos **500** para entrar no templo, carregar
no máximo **6 itens**, lutar com monstros usando
CHUTE/FACA/PAU/SOCO contra a defesa certa, em 6 níveis de
habilidade, e escapar vivo. Recriação original dessas regras
públicas, sem ROM, código ou arte copiados.

## O jogo

Explore a floresta a partir da nave, junte tesouro (100 por
peça), pegue a **chave**, entre no templo com 500 ou mais,
abra o cofre, recupere o **propulsor** e volte à nave para
fugir. Monstros perseguem você; na luta, o monstro anuncia o
ataque e você defende na direção certa — **CHUTE: esquerda,
FACA: direita, PAU: cima, SOCO: baixo** — ou bate com M/fogo
levando dano de volta. Força inicial 100; defesa errada e
poços ferem, comida restaura 25. Adaptações declaradas:
exploração em grade por toques e lutas por turnos no lugar do
parser de texto e do tempo real do original; tesouro vale 100
por peça, a chave abre a porta do cofre e é consumida, e
M/fogo fora da luta larga uma peça de tesouro. No título, **A**
gira o nível 1–6 (monstros mais resistentes e dano maior).

## Controles

Quem começa escolhe o controle — não misture no meio do jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa; **A/Z/O/P**
  anda e defende, **M** bate na luta ou larga tesouro.
- **Joystick 1**: o **fogo** começa, bate e larga; as
  **direções** andam e defendem (baixo é o **Q** da matriz).
- No título, **H** mostra a ajuda. **T** volta ao título
  durante a partida.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS, com
`-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `escape-from-shazzar.wav/.cas` | `escape-from-shazzar-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `escape-from-shazzar-mono.wav/.cas` | `escape-from-shazzar-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `escape-from-shazzar-sg6.wav/.cas` | `escape-from-shazzar-sg6-basic.wav/.cas` |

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
emulador Z80 genérico nas três versões (pelo teclado: junta
500 de tesouro e a chave, luta defendendo certo, entra no
templo, pega o propulsor e foge até a nave; pelo joystick:
anda nas quatro direções e larga tesouro com o fogo, sem
pokes) e gera os previews PNG. Precisa dos módulos Python
`z80` e `pillow` (venv em `~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso fica
para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
