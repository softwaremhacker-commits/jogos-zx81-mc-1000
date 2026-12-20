# Star Warrior — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 83 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **S.T.A.L.K.E.R. 2: Heart of
Chornobyl** (GSC Game World, 2024) — não há edição ZX81
dele. O substituto é **Star Warrior** (Currys, 1983, de
John Edwards), confirmado para o **ZX81** e ainda não
convertido neste conjunto (slug `star-warrior` ausente
dos 328 títulos do repositório e reservado nesta
sequência). Recriação original do gênero público (tiro
espacial seguido de labirinto), sem ROM, código ou arte
copiados.

## O jogo

Duas fases por missão, como no original: no **espaço**,
destrua a **cota de naves hostis** que descem em sua
direção (20 pontos cada uma, 50 pelo pouso); cumprida a
cota, a nave **pousa sozinha** no planeta e você atravessa
o **labirinto** até o **tesouro** (50 pontos) e volta com
ele à nave pousada (100 pontos mais o tempo restante) para
a missão seguinte, mais exigente. Adaptações declaradas:
cota crescente por nível e habilidade, **guardas**
patrulhando o labirinto (o fogo os **atordoa** por alguns
segundos), tempo por fase, invasão ou tempo esgotado custa
uma vida, morto no espaço as naves já destruídas contam e
morto no labirinto o tesouro volta ao lugar, 3 vidas por
jogador, recorde, três níveis de habilidade (tecla **A** no
título gira 1–3) e **dois jogadores** alternando a cada vida
perdida (tecla **2** no título alterna 1/2 jogadores), cada
um com seu nível, fase e cota.

## Controles

Quem começa escolhe o controle — não misture no meio do jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa; no espaço,
  **O**/**P** movem a nave e **M** atira; no labirinto,
  **O**/**P**/**A**/**Z** andam e **M** atordoa os guardas.
- **Joystick 1**: o **fogo** começa, atira e atordoa;
  **esquerda/direita** movem a nave e, no labirinto,
  **esquerda/direita/sobe/desce** andam (baixo é o **Q**
  da matriz).
- No título, **H** mostra a ajuda, **A** gira o nível e
  **2** alterna 1/2 jogadores. **T** volta ao título
  durante a partida.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS, com
`-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `star-warrior.wav/.cas` | `star-warrior-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `star-warrior-mono.wav/.cas` | `star-warrior-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `star-warrior-sg6.wav/.cas` | `star-warrior-sg6-basic.wav/.cas` |

Na SG6 o A/S é global na porta `$80` (sem mistura de texto
com blocos), o placar vai em letras de bloco numa linha só
e o **EMU1000 não renderiza SG6** — use o MAME4droid ou
hardware real para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`, Play
e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk `+mc1000`
(modo de jogo, IRQ própria sem encadear a da ROM, matriz de
teclado via AY com reg7 reescrito a cada varredura, desenho
incremental, naves, guardas e tempo pelo relógio de ticks
para o ritmo ser o mesmo nas três versões) e confere **BSS <
$4000** (limite de 16 KB) nos seis: CG6 `$3323`/`$3501`,
RG6 `$334A`/`$3528`, SG6 `$3407`/`$35E5` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo roteiro em
emulador Z80 genérico nas três versões (nível e jogadores
no título, ajuda, move e atira, destrói a cota e pousa,
sobe/desce no labirinto, pega o tesouro e volta à nave pelo
teclado, fim das 3 vidas sem pokes, e missão completa pelo
joystick, com Q=baixo) e gera os previews PNG: **22/22
verificações nas três versões**. Precisa dos módulos Python
`z80` e `pillow` (venv em `~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso fica
para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
