# Football — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 93 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **EA Sports FC 26** (EA Sports, 2025,
PlayStation 4/5, Xbox One/Series X|S, Nintendo Switch/2 e
Windows) — não há edição ZX81 dele. O substituto é
**Football** (1982), clássico ZX81 da Tyrant, futebol de
cassete da era 16K. Slug `football-zx81` ausente dos 368
títulos do repositório e reservado nesta sequência.
Recriação original, sem ROM, código ou arte copiados.

## O jogo

Futebol arcade em campo de 16×13 células: você dribla da
esquerda para o gol da direita e **chuta com M/fogo** (o
chute sai sempre para a frente, na altura em que você
estiver). Três zagueiros perseguem você — ser desarmado
vale **gol do CPU** — e o goleiro acompanha a altura do
ataque para defender o canto. **Vence quem fizer 3 gols**
ou estiver na frente quando o tempo acabar; cada gol seu
acelera a defesa. Adaptações declaradas: recorde, três
níveis de habilidade (tecla **A** no título gira 1–3; muda
velocidade da defesa e do goleiro e o tempo) e **dois
jogadores** alternando a partida inteira (tecla **2** no
título alterna 1/2 jogadores).

## Controles

Quem começa escolhe o controle — não misture no meio do jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa; **O/P** driblam
  para esquerda/direita, **A/Z** sobem/descem e **M** chuta.
- **Joystick 1**: o **fogo** começa e chuta; as **direções**
  driblam (baixo é o **Q** da matriz).
- No título, **H** mostra a ajuda, **A** gira o nível e **2**
  alterna 1/2 jogadores. **T** volta ao título durante a
  partida.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS, com
`-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `football-zx81.wav/.cas` | `football-zx81-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `football-zx81-mono.wav/.cas` | `football-zx81-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `football-zx81-sg6.wav/.cas` | `football-zx81-sg6-basic.wav/.cas` |

Na colorida, o campo é verde com linhas amarelas, você de
amarelo, zagueiros vermelhos e goleiro azul; na fiel mono,
entidades pretas sobre fundo branco, como no ZX81
(conferido no `preview-mono.png`); na SG6 o campo é preto
com linhas e moldura verdes e jogadores em blocos. Na SG6
o A/S é global na porta `$80` (sem mistura de texto com
blocos), o placar vai em letras de bloco numa linha só e o
**EMU1000 não renderiza SG6** — use o MAME4droid ou
hardware real para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`, Play
e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk `+mc1000`
(modo de jogo, IRQ própria sem encadear a da ROM, matriz de
teclado via AY com reg7 reescrito a cada varredura e desenho
incremental — só jogadores e bola são redesenhados) e confere
**BSS < $4000** (limite de 16 KB) nos seis: CG6
`$3152`/`$3330`, RG6 `$3193`/`$3371`, SG6 `$3250`/`$342E`
(gaming/BASIC). `tests/smoke_z80.py <binário>` roda o mesmo
roteiro em emulador Z80 genérico nas três versões (nível e
jogadores no título, ajuda, dribla nas quatro direções,
chuta, marca 3 gols e vence pelo teclado sem pokes, fim de
jogo, e gol pelo joystick, com Q=baixo descendo) e gera os
previews PNG: **24/24 verificações nas três versões**.
Precisa dos módulos Python `z80` e `pillow` (venv em
`~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas, ritmo
e leitura de teclado/joystick no aparelho — isso fica para o
teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
