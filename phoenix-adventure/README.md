# Phoenix Adventure — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 87 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Blue Prince** (Dogubomb, 2025, PC e
consoles modernos) — não há edição ZX81 dele; o Sinclair
da história é o sobrenome do personagem Herbert S.
Sinclair, não a plataforma. O substituto é **Phoenix
Adventure** (CDS Microsystems, 1982), confirmado para o
**ZX81 16K**: aventura de ação em quatro partes para
achar e matar a Fênix Negra, com energia 100, a sala
hexagonal de oito portas, a Terra dos Goblins vista de
cima e a Terra da Fênix. Ainda não convertido neste
conjunto (slug `phoenix-adventure` ausente dos 344
títulos do repositório — o `phoenix` existente é o tiro
espacial, outro jogo — e reservado nesta sequência).
Recriação original do gênero público (aventura de ação
vista de cima), sem ROM, código ou arte copiados.

## O jogo

Nas **quatro terras** — a **sala hexagonal** de oito
portas, a **Terra dos Goblins**, a terra das cinzas e a
**Terra da Fênix** — cace a **Fênix Negra**: alinhe-se
com o **guardião** de cada terra, encare a direção certa
e arremesse a **espada** (50 pontos por acerto).
Acertado, ele **recua e fica atordoado** por alguns
segundos; zerado o **HP** dele, a terra seguinte é mais
exigente (200 pontos mais a energia restante). Ele
**persegue** o herói e pega se encostar ou ficar colado
por tempo demais; **goblins** nascem nas bordas e também
pegam (30 pontos se a espada os acertar), o **elixir**
devolve energia (20 pontos) e, a cada cerca de 20
segundos, o **vento das cinzas** empurra o herói uma
célula na direção do vento, se a célula estiver livre.
Adaptações declaradas: quatro terras em sequência,
espada na direção encarada, HP crescente por terra e
habilidade, goblins, elixir, vento, energia por vida
(100 menos 10 por nível de habilidade), morto o herói o
HP do guardião permanece, 3 vidas por jogador, recorde,
três níveis de habilidade (tecla **A** no título gira
1–3) e **dois jogadores** alternando a cada vida perdida
(tecla **2** no título alterna 1/2 jogadores), cada um
com sua terra e HP. Vencida a Fênix Negra, começa nova
jornada mais exigente.

## Controles

Quem começa escolhe o controle — não misture no meio do jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa;
  **O**/**P**/**A**/**Z** andam (e encaram a direção) e
  **M** arremessa a espada.
- **Joystick 1**: o **fogo** começa e arremessa;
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
| Colorida | CG6 128×192 (`$80=$98`) | `phoenix-adventure.wav/.cas` | `phoenix-adventure-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `phoenix-adventure-mono.wav/.cas` | `phoenix-adventure-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `phoenix-adventure-sg6.wav/.cas` | `phoenix-adventure-sg6-basic.wav/.cas` |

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
incremental, guardião, goblins, vento e energia pelo
relógio de ticks para o ritmo ser o mesmo nas três versões)
e confere **BSS < $4000** (limite de 16 KB) nos seis: CG6
`$3C4B`/`$3E29`, RG6 `$3C6C`/`$3E4A`, SG6 `$3D08`/`$3EE6`
(gaming/BASIC). `tests/smoke_z80.py <binário>` roda o mesmo
roteiro em emulador Z80 genérico nas três versões (nível e
jogadores no título, ajuda, anda nas quatro direções e
arremessa, vence o guardião alinhando a espada até a terra
2 pelo teclado, vento das cinzas, fim das 3 vidas sem
pokes, e missão completa pelo joystick, com Q=baixo) e gera
os previews PNG: **23/23 verificações nas três versões**.
Precisa dos módulos Python `z80` e `pillow` (venv em
`~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso fica
para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
