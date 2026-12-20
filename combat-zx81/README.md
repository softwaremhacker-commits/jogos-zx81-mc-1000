# Combat — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 84 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Assassin's Creed Shadows**
(Ubisoft, lançado em 2025 para PS5, Xbox Series X|S e
PC) — não há edição ZX81 dele. O substituto é
**Combat** (Sinclair, 1981, da Cassette 4 / Games 4),
confirmado para o **ZX81** de 16K e ainda não convertido
neste conjunto (slug `combat-zx81` ausente dos 332
títulos do repositório e reservado nesta sequência).
Recriação original, sem ROM, código ou arte copiados.

## O jogo

Como no original: sua nave está sozinha no espaço com
**12 mísseis manobráveis**. Um **alienígena** aparece,
**persegue a nave** e suas armas de curto alcance são
letais a **até duas casas** de distância. Destruído ele,
outro surge, **mais mau e mais rápido**; não dá para
vencer — o melhor é destruir **doze alienígenas**.
Adaptações declaradas: arena em casas com paredes,
a nave fica parada enquanto você **pilota o míssil**
lançado, 100 pontos por alienígena e bônus de 50 por
míssil restante ao completar os doze, a missão termina
ao ficar sem mísseis, recorde, três níveis de habilidade
(tecla **A** no título gira 1–3, velocidade do
alienígena) e **dois jogadores**, um de cada vez
(tecla **2** no título alterna 1/2 jogadores).

## Controles

Quem começa escolhe o controle — não misture no meio do jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa;
  **O**/**P**/**A**/**Z** movem a nave e **M** lança o
  míssil; lançado, **O**/**P**/**A**/**Z** pilotam o míssil.
- **Joystick 1**: o **fogo** começa e lança;
  **esquerda/direita/sobe/desce** movem a nave e pilotam
  o míssil (baixo é o **Q** da matriz).
- No título, **H** mostra a ajuda, **A** gira o nível e
  **2** alterna 1/2 jogadores. **T** volta ao título
  durante a partida.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS, com
`-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `combat-zx81.wav/.cas` | `combat-zx81-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `combat-zx81-mono.wav/.cas` | `combat-zx81-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `combat-zx81-sg6.wav/.cas` | `combat-zx81-sg6-basic.wav/.cas` |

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
incremental, alienígena e míssil pelo relógio de ticks
para o ritmo ser o mesmo nas três versões) e confere
**BSS < $4000** (limite de 16 KB) nos seis: CG6
`$2933`/`$2B11`, RG6 `$2956`/`$2B34`, SG6 `$29FD`/`$2BDB`
(gaming/BASIC). `tests/smoke_z80.py <binário>` roda o
mesmo roteiro em emulador Z80 genérico nas três versões
(nível e jogadores no título, ajuda, move O/P/A/Z, lança
e pilota o míssil, missão completa guiada pela tela sem
pokes — 12/12 abates na CG6 e na SG6, 7 na RG6 antes de
o alienígena alcançar a nave — e abates pelo joystick,
com Q=baixo) e gera os previews PNG: **21/21
verificações nas três versões**. Precisa dos módulos
Python `z80` e `pillow` (venv em `~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso fica
para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
