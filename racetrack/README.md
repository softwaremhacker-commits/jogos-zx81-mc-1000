# Racetrack — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 85 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Mario Kart World** (Nintendo,
2025, para Nintendo Switch 2) — não há edição ZX81
dele. O substituto é **Racetrack** (ICL/Sinclair,
1982), da fita **Super Programs 7**, confirmado para
o **ZX81** e ainda não convertido neste conjunto
(slug `racetrack` ausente das 337 entradas do
repositório e reservado nesta sequência). Recriação
original do gênero público (corrida de carros em
pista), sem ROM, código ou arte copiados.

## O jogo

Na **pista que rola e curva**, pilote o kart amarelo:
**ultrapasse os rivais** sem bater (50 pontos cada),
pegue a **estrela** para ganhar tempo e carga de
**turbo**, desvie do **óleo** (faz o kart girar e
perder velocidade) e não saia da pista — fora dela o
kart reduz e acumula dano até sair de vez. Completar
a **distância da volta** dá 200 pontos mais o tempo
restante e mais tempo para a volta seguinte, mais
longa. Adaptações declaradas: pista curva com
rolagem na VRAM, rivais que mudam de faixa, estrela,
óleo, turbo, dano fora da pista, tempo por vida
(morto, a distância da volta permanece), 3 vidas por
jogador, recorde, três níveis de habilidade (tecla
**A** no título gira 1–3) e **dois jogadores**
alternando a cada vida perdida (tecla **2** no título
alterna 1/2 jogadores), cada um com sua volta e
distância.

## Controles

Quem começa escolhe o controle — não misture no meio do jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa;
  **O**/**P** dão a direção, **A** acelera, **Z**
  freia e **M** usa o turbo.
- **Joystick 1**: o **fogo** começa e usa o turbo;
  **esquerda/direita** dão a direção, **sobe**
  acelera e **desce** freia (baixo é o **Q** da
  matriz).
- No título, **H** mostra a ajuda, **A** gira o nível e
  **2** alterna 1/2 jogadores. **T** volta ao título
  durante a partida.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS, com
`-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `racetrack.wav/.cas` | `racetrack-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `racetrack-mono.wav/.cas` | `racetrack-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `racetrack-sg6.wav/.cas` | `racetrack-sg6-basic.wav/.cas` |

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
teclado via AY com reg7 reescrito a cada varredura, rolagem
da arena na VRAM com desenho incremental das faixas novas,
rivais, itens e tempo pelo relógio de ticks para o ritmo ser
o mesmo nas três versões) e confere **BSS < $4000** (limite
de 16 KB) nos seis: CG6 `$33D6`/`$35B4`, RG6
`$33F9`/`$35D7`, SG6 `$3484`/`$3662` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo roteiro em
emulador Z80 genérico nas três versões (nível e jogadores
no título, ajuda, direção O/P, acelera/freia, turbo, volta
completa pilotando pelo centro da pista e desviando de
rivais e óleo pelo teclado, fim das 3 vidas sem pokes, e
volta completa pelo joystick, com Q=baixo/freio) e gera os
previews PNG: **22/22 verificações nas três versões**.
Precisa dos módulos Python `z80` e `pillow` (venv em
`~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso fica
para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
