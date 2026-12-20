# Starship Trojan — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 82 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Warhammer 40,000: Space Marine 2**,
de 2024 para PlayStation 5, Xbox Series X/S e Windows —
não há edição ZX81 dele. O substituto é **Starship
Trojan** (Michael Orwin, Cassette Three, 1982),
confirmado para o **ZX81 com 16K** e ainda não convertido
neste conjunto (slug `starship-trojan` ausente dos 324
títulos do repositório e das demais pastas da sequência
82). As regras públicas da época (Sinclair User, 1982):
único sobrevivente de uma nave danificada por tempestade
de meteoros; consertar a nave antes que o ar caia abaixo
de 3.000 unidades, em 70 horas até o próximo salto
interestelar, com perigos de asfixia, radiação, espécimes
biológicos fugidos e supernova, armado com lasers e
granadas de atordoamento. Recriação original dessas
regras públicas, sem ROM, código ou arte copiados.

## O jogo

Você é o único sobrevivente no convés 8×6 da nave.
Conserte os **6 sistemas** (50 pontos cada, e cada reparo
devolve um pouco de ar) antes que o **ar caia abaixo de
3.000** ou as **70 horas** até o salto acabem. Os
**espécimes fugidos** perseguem você pelo convés — fuja
ou atire o **laser** na direção para onde está olhando
(25 pontos, o espécime renasce num canto afastado). As
células de **radiação** custam uma vida. Com os 6
reparos a nave **salta** (100 pontos mais as horas
restantes) e o nível sobe: espécimes mais rápidos e
radiação deslocada. Adaptações declaradas: convés em
grade, 6 reparos, laser direcional, 3 vidas por jogador,
recorde, três níveis de habilidade (tecla **A** no título
gira 1–3; afeta velocidade dos espécimes e consumo de
ar) e **dois jogadores** alternando a cada vida perdida
(tecla **2** no título alterna 1/2 jogadores), cada um
com seu nível e seus reparos. Espécime, radiação, ar ou
tempo custam uma vida; os reparos já feitos ficam.

## Controles

Quem começa escolhe o controle — não misture no meio do jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa; **O**
  esquerda, **P** direita, **A** cima, **Z** baixo e
  **M** atira o laser na direção olhada.
- **Joystick 1**: o **fogo** começa e atira;
  **esquerda/direita/cima/baixo** andam pelo convés
  (baixo é o **Q** da matriz).
- No título, **H** mostra a ajuda, **A** gira o nível e
  **2** alterna 1/2 jogadores. **T** volta ao título
  durante a partida.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS, com
`-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `starship-trojan.wav/.cas` | `starship-trojan-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `starship-trojan-mono.wav/.cas` | `starship-trojan-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `starship-trojan-sg6.wav/.cas` | `starship-trojan-sg6-basic.wav/.cas` |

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
incremental, espécimes e relógio de horas/ar por ticks para
o ritmo ser o mesmo nas três versões) e confere **BSS <
$4000** (limite de 16 KB) nos seis: CG6 `$3223`/`$3401`,
RG6 `$324E`/`$342C`, SG6 `$32EA`/`$34C8` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo roteiro em
emulador Z80 genérico nas três versões (nível e jogadores
no título, ajuda, anda nos dois eixos, laser, conserta os
6 sistemas até o salto pelo teclado desviando de radiação
e espécimes, fim das 3 vidas sem pokes, e conserta pelo
joystick, com Q=baixo) e gera os previews PNG: **21/21
verificações nas três versões**. Precisa dos módulos Python
`z80` e `pillow` (venv em `~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso fica
para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
