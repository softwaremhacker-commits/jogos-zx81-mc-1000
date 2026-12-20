# Flipper — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 92 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Hollow Knight: Silksong** (Team
Cherry, 2025, para plataformas modernas) — não há edição
ZX81 dele. O substituto é **Flipper** (1983), pinball
ZX81 da TMX Portugal Ltda. Slug `flipper` ausente dos
364 títulos do repositório e reservado nesta sequência.
Recriação original, sem ROM, código ou arte copiados;
mesa e regras são adaptação declarada.

## O jogo

Mesa de pinball com lançador à direita: segure para
carregar a força (barra vermelha no lançador) e solte
para lançar. **Bumpers** valem +100, **alvos** +250
(derrubar os 3 vale +1000 e sobe a mesa) e as letras
**F-L-I-P** no topo +100 cada (completar vale +1000).
São **3 bolas**; empurrar a mesa ajuda, mas três
empurrões na mesma bola dão **tilt** e os flippers
param. Há recorde, três níveis de habilidade (tecla
**A** no título gira 1–3; muda a gravidade) e **dois
jogadores** alternando a cada bola perdida (tecla **2**
no título alterna 1/2 jogadores).

## Controles

Quem começa escolhe o controle — não misture no meio do jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa; segure
  **M** ou **Z** para carregar o lançador e solte para
  lançar; **O** é o flipper esquerdo, **P** o direito
  e **A** empurra a mesa.
- **Joystick 1**: o **fogo** começa e carrega/lança
  (segure e solte); **esquerda/direita** são os
  flippers, **baixo** (o **Q** da matriz) também carrega
  o lançador e **cima** empurra a mesa.
- No título, **H** mostra a ajuda, **A** gira o nível e
  **2** alterna 1/2 jogadores. **T** volta ao título
  durante a partida.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS, com
`-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `flipper.wav/.cas` | `flipper-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `flipper-mono.wav/.cas` | `flipper-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `flipper-sg6.wav/.cas` | `flipper-sg6-basic.wav/.cas` |

Na colorida, a mesa é verde, as paredes amarelas, os
bumpers vermelhos e os flippers vermelhos; na fiel mono,
entidades pretas sobre fundo branco, como no ZX81
(conferido no `preview-mono.png`); na SG6 a mesa é preta
e paredes, bumpers e flippers vão em blocos. Na SG6 o
A/S é global na porta `$80` (sem mistura de texto com
blocos), o placar vai em letras de bloco numa linha só e
o **EMU1000 não renderiza SG6** — use o MAME4droid ou
hardware real para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`, Play
e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk `+mc1000`
(modo de jogo, IRQ própria sem encadear a da ROM, matriz de
teclado via AY com reg7 reescrito a cada varredura e desenho
incremental — só a bola e o que ela toca são redesenhados) e
confere **BSS < $4000** (limite de 16 KB) nos seis: CG6
`$377B`/`$3959`, RG6 `$37A2`/`$3980`, SG6
`$3879`/`$3A57` (gaming/BASIC). `tests/smoke_z80.py
<binário>` roda o mesmo roteiro em emulador Z80 genérico
nas três versões (nível e jogadores no título, ajuda,
lançador com Z/Q=baixo, flippers O/P e do joystick,
empurrão, pontuação em bumpers/alvos pelo teclado e pelo
joystick e fim das 3 bolas sem pokes) e gera os previews
PNG: **22/22 verificações nas três versões**. Precisa dos
módulos Python `z80` e `pillow` (venv em
`~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso fica
para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
