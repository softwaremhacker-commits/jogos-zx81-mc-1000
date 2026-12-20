# Laser Bases — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 103 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **REPLACED**, plataforma de ação
2.5D da Sad Cat Studios lançada em 2026 para PC, Xbox
Series X/S e Android (descrições públicas: R.E.A.C.H.,
uma IA presa num corpo humano numa América alternativa
dos anos 1980) — não há edição ZX81 dele. O substituto
é **Laser Bases**, jogo de combate com edição ZX81
confirmada em descrições públicas da época (Sinclair
User, 1982: a Cassette Two de Michael Orwin reunia dez
jogos em BASIC para ZX81 16K, entre eles Laser Bases,
citado como jogo de combate). Título e slug
`laser-bases` conferidos com `grep -i` contra as pastas
do repositório (406 títulos) e contra o
`CATALOGO-ZX81.md`: ausentes dos dois. Pasta reservada
com `mkdir` nesta sequência, sem colidir com
mines-of-saturn e run-a-railroad. Recriação original a
partir da descrição pública, sem ROM, código ou arte
copiados.

## O jogo

Três **bases laser** no solo e um **canhão móvel**
entre elas. Naves descem balançando e bombardeiam:
derrube a **cota da fase** (12 + 2×fase +
2×habilidade) antes que destruam as bases. Valores:
**disco 20, dardo rápido 30, nave-mãe 50** (aguenta
dois tiros); **bomba derrubada no ar vale 5**. Cada
base tem **3 de integridade** (os sinais no solo);
nave que pousa ou bomba que acerta tira 1, e base sem
integridade cai — perdidas as três, fim de jogo. A
cada **1.000 pontos** uma base é reparada ou
reconstruída, e limpar a fase dá bônus e repara 1.
Bomba ou nave no canhão o desliga por instantes (e a
bomba ainda tira 50 pontos). O **escudo** sobre as
bases segura naves e bombas, com carga limitada que
recarrega — mas com ele levantado o canhão não anda
nem atira.

Como as descrições públicas só confirmam título, ano,
plataforma e gênero de combate, as regras acima são
**adaptação declarada** desta conversão, assim como
habilidade 0–6 (tecla **A** no título) e laser
simples/duplo (tecla **2**).

## Controles

Quem começa escolhe o controle — não misture no meio
do jogo:

- **Teclado**: **O/P** movem o canhão, **M** (ou
  espaço/ENTER para começar) dispara, **Z** levanta o
  escudo.
- **Joystick 1**: **Y/1** (esquerda/direita) movem, o
  **fogo** dispara e **baixo** (o **Q** da matriz)
  levanta o escudo.
- No título, **H** mostra a ajuda, **A** gira a
  habilidade e **2** alterna o laser simples/duplo.
  **T** volta ao título durante a partida.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS,
com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `laser-bases.wav/.cas` | `laser-bases-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `laser-bases-mono.wav/.cas` | `laser-bases-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `laser-bases-sg6.wav/.cas` | `laser-bases-sg6-basic.wav/.cas` |

Na colorida, céu azul, bases e laser amarelos, canhão
e naves vermelhos e chão verde; na fiel mono,
entidades pretas sobre fundo branco, como no ZX81
(conferido no `preview-mono.png`); na SG6 o fundo é
preto e a cena vai em blocos coloridos. Na SG6 o A/S é
global na porta `$80` (sem mistura de texto com
blocos), o painel vai em letras de bloco e o
**EMU1000 não renderiza SG6** — use o MAME4droid ou
hardware real para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`,
Play e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk
`+mc1000` (modo de jogo, IRQ própria sem encadear a da
ROM e matriz de teclado via AY com reg7 reescrito a
cada varredura) e confere **BSS < $4000** (limite de
16 KB) nos seis: CG6 `$3AE4`/`$3CC2`, RG6
`$3B0B`/`$3CE9`, SG6 `$3C65`/`$3E43` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo roteiro em
emulador Z80 genérico nas três versões (habilidade e
laser no título, ajuda, mover/escudar/disparar, bot
sem pokes derrubando a cota inteira da fase 1 mirando
na nave mais baixa e escudando das bombas pelo
teclado e pelo joystick, com Q=baixo levantando o
escudo, e fim de jogo parado nos dois controles) e
gera os previews PNG: **24/24 verificações na CG6 e na
SG6 e 25/25 na RG6** (a extra confere o preto sobre
branco). Precisa dos módulos Python `z80` e `pillow`
(venv em `~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso
fica para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
