# Supermaze — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 94 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **The Outer Worlds 2** (Obsidian
Entertainment/Xbox Game Studios, 2025, PlayStation 5,
Windows e Xbox Series X|S) — não há edição ZX81 dele.
O substituto é **Supermaze**, clássico do
Timex/Sinclair 1000 (o ZX81 americano) da série de
cassetes Timex: labirinto 3D em primeira pessoa com
bússola, alçapões e barras de ouro para coletar antes
de escapar. Slug `supermaze` ausente dos 372 itens do
repositório (371 jogos + README) e reservado nesta
sequência. Recriação original, sem ROM, código ou arte
copiados.

## O jogo

Labirinto 16×13 em vista de corredor em primeira
pessoa, com bússola (N/L/S/O) no placar e no canto da
tela. Pegue as **6 barras de ouro** e fuja pela porta
de saída, que só abre com todo o ouro. **Alçapão**
custa uma vida e devolve você ao início (o ouro
coletado fica). Há **limite de movimentos** por nível
— virar, avançar, voltar e consultar a bússola
gastam movimento — e **3 níveis** (normal, espelhado
na horizontal e na vertical) vencem o jogo.
Adaptações declaradas: limite de movimentos, três
níveis espelhados, recorde, três habilidades (tecla
**A** no título gira 1–3; muda o limite de
movimentos: 240/200/160) e **dois jogadores**
alternando a partida inteira (tecla **2** no título
alterna 1/2 jogadores).

## Controles

Quem começa escolhe o controle — não misture no meio do jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa; **A**
  avança, **Z** volta, **O/P** viram à esquerda/direita
  e **M** consulta a bússola, que aponta a direção do
  ouro mais perto (custa 1 movimento).
- **Joystick 1**: o **fogo** começa e consulta a
  bússola; **cima** avança, **baixo** volta (é o **Q**
  da matriz) e **esquerda/direita** viram.
- No título, **H** mostra a ajuda, **A** gira o nível e
  **2** alterna 1/2 jogadores. **T** volta ao título
  durante a partida.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS, com
`-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `supermaze.wav/.cas` | `supermaze-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `supermaze-mono.wav/.cas` | `supermaze-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `supermaze-sg6.wav/.cas` | `supermaze-sg6-basic.wav/.cas` |

Na colorida, paredes vermelhas/azuis, chão verde e
ouro amarelo; na fiel mono, entidades pretas sobre
fundo branco, como no ZX81 (conferido no
`preview-mono.png`); na SG6 o corredor vai em blocos
azuis/verdes sobre preto, com placar em letras de
bloco numa linha só. Na SG6 o A/S é global na porta
`$80` (sem mistura de texto com blocos) e o
**EMU1000 não renderiza SG6** — use o MAME4droid ou
hardware real para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`, Play
e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk `+mc1000`
(modo de jogo, IRQ própria sem encadear a da ROM, matriz de
teclado via AY com reg7 reescrito a cada varredura e desenho
incremental — a vista do corredor é redesenhada a cada
passo/virada) e confere **BSS < $4000** (limite de 16 KB)
nos seis: CG6 `$34BB`/`$3699`, RG6 `$3503`/`$36E1`, SG6
`$352D`/`$370B` (gaming/BASIC). `tests/smoke_z80.py
<binário>` roda o mesmo roteiro em emulador Z80 genérico
nas três versões (nível e jogadores no título, ajuda,
vira O/P, parede bloqueia, avança/volta A/Z, bússola com
M, bot BFS pega as 6 barras e foge nos 3 níveis pelo
teclado sem pokes, fim de jogo, e nível completo pelo
joystick, com Q=baixo voltando) e gera os previews PNG:
**25/25 verificações nas três versões**. Precisa dos
módulos Python `z80` e `pillow` (venv em
`~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas, ritmo
e leitura de teclado/joystick no aparelho — isso fica para o
teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
