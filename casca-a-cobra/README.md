# Casca a Cobra — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 87 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Elden Ring Nightreign**
(FromSoftware, 2025, PS4/PS5, Xbox One/Series X|S e PC) —
não há edição ZX81 dele. O substituto é **Casca a Cobra**
(Ciberne Software, 1984), clássico brasileiro confirmado
para o **ZX81**: jogo de estratégia em que se persegue a
cobra e se come o corpo dela até a cabeça. Slug
`casca-a-cobra` ausente dos 344 títulos do repositório e
reservado nesta sequência. Recriação original do gênero
público, sem ROM, código ou arte copiados.

## O jogo

Na **clareira** entre **pedras**, coma a **cobra** da cauda
à cabeça: alinhe-se com ela, encare a direção certa e jogue
o **laço** — cada acerto tira um **gomo** (50 pontos).
Acertada, ela **recua e fica atordoada** por alguns
segundos; zerados os gomos, a cobra seguinte é maior
(200 pontos mais o tempo restante). Ela **persegue** o
caçador e morde se encostar ou ficar colada por tempo
demais; **filhotes** nascem nas bordas e também mordem
(30 pontos se o laço os pegar), a **fruta** devolve tempo
(20 pontos) e, a cada cerca de 20 segundos, o **vento na
mata** empurra o caçador uma célula na direção do vento,
se a célula estiver livre. Adaptações declaradas: clareira,
pedras, laço na direção encarada, gomos crescentes por
nível e habilidade, filhotes, fruta, vento, tempo por vida,
morto o caçador os gomos restantes permanecem, 3 vidas por
jogador, recorde, três níveis de habilidade (tecla **A** no
título gira 1–3) e **dois jogadores** alternando a cada vida
perdida (tecla **2** no título alterna 1/2 jogadores), cada
um com seu nível e seus gomos.

## Controles

Quem começa escolhe o controle — não misture no meio do jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa;
  **O**/**P**/**A**/**Z** andam (e encaram a direção) e
  **M** joga o laço.
- **Joystick 1**: o **fogo** começa e joga o laço;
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
| Colorida | CG6 128×192 (`$80=$98`) | `casca-a-cobra.wav/.cas` | `casca-a-cobra-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `casca-a-cobra-mono.wav/.cas` | `casca-a-cobra-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `casca-a-cobra-sg6.wav/.cas` | `casca-a-cobra-sg6-basic.wav/.cas` |

Na colorida, a mata é verde, o caçador amarelo, a cobra
vermelha e as pedras azuis; na fiel mono, entidades pretas
sobre fundo branco, como no ZX81. Na SG6 o A/S é global na
porta `$80` (sem mistura de texto com blocos), o placar vai
em letras de bloco numa linha só e o **EMU1000 não
renderiza SG6** — use o MAME4droid ou hardware real para
essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`, Play
e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk `+mc1000`
(modo de jogo, IRQ própria sem encadear a da ROM, matriz de
teclado via AY com reg7 reescrito a cada varredura, desenho
incremental, cobra, filhotes, vento e tempo pelo relógio de
ticks para o ritmo ser o mesmo nas três versões) e confere
**BSS < $4000** (limite de 16 KB) nos seis: CG6
`$3CBB`/`$3E99`, RG6 `$3CE4`/`$3EC2`, SG6 `$3D7C`/`$3F5A`
(gaming/BASIC). `tests/smoke_z80.py <binário>` roda o mesmo
roteiro em emulador Z80 genérico nas três versões (nível e
jogadores no título, ajuda, anda nas quatro direções e joga
o laço, come a cobra alinhando o laço até o nível 2 pelo
teclado, vento na mata, fim das 3 vidas sem pokes, e caçada
completa pelo joystick, com Q=baixo) e gera os previews PNG:
**23/23 verificações nas três versões**.
Precisa dos módulos Python `z80` e `pillow` (venv em
`~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso fica
para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
