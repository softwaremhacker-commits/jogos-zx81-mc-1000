# Phantom Aliens — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 99 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Halo: Campaign Evolved** (remake de
Halo: Combat Evolved em Unreal Engine 5, para PlayStation 5,
Windows e Xbox Series X/S, 2026) — não há edição ZX81 dele.
O substituto é **Phantom Aliens**, clássico com edição ZX81
na Cassette 1 de Michael Orwin (1982, programas de 1K em
código de máquina, anunciado na Sinclair User). Slug
`phantom-aliens` ausente dos 390 títulos do repositório e do
catálogo (conferido com `grep -i` no título e no slug;
"phantom" só aparece como pedido sem ZX81 de outra
sequência) e reservado nesta sequência, sem colisão com os
demais títulos dela. Recriação original a partir de
descrições públicas, sem ROM, código ou arte copiados.

## O jogo

As descrições públicas confirmam título, plataforma, 1K e
código de máquina, mas não detalham a jogabilidade; a
mecânica abaixo é **adaptação declarada a partir do título**.

Os alienígenas são **fantasmas**: alternam entre **sólidos**
(corpo inteiro — alvo dos tiros, bombardeiam e mergulham na
base) e **fantasmas** (só os olhos no escuro — os tiros
atravessam e eles não atacam). Você comanda a **base** no
chão, que anda para os lados e atira. O **pulso revelador**
torna todos sólidos enquanto houver carga (começa cheia,
drena ao usar e recarrega um pouco a cada nível, até o
máximo) — é a hora de varrer a tela. A **energia começa em
512** e cai com bomba na base, colisão de mergulho e o
**relógio de 500** de cada nível zerado; se zerar, a caçada
acaba.

São **7 níveis**: três de fantasmas, três de **blindados**
(o primeiro tiro racha o casco, o segundo derruba) e no
sétimo a **mãe-fantasma**, um manto largo escoltado por
fantasmas; destruí-la devolve energia e recomeça o ciclo
mais rápido. Quanto maior o nível e a habilidade, mais
curta a fase sólida de cada fantasma. No título, **A** gira
a **habilidade de 0 a 6** e **2** alterna o tiro **simples**
(um toque, um tiro) e o **rápido** (segurar e varrer).

Adaptações declaradas: toda a mecânica acima, recorde,
cotas de abates por nível (6/8/10, 6/8/10 e a mãe-fantasma),
pulso revelador em **Z** no teclado ou no **baixo do
joystick**, relógio e o ciclo após a mãe-fantasma.

## Controles

Quem começa escolhe o controle — não misture no meio do
jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa; **O/P** movem
  a base, **M** atira e **Z** segura o pulso revelador.
- **Joystick 1**: o **fogo** começa e atira;
  **esquerda/direita** movem a base e **baixo** (o **Q** da
  matriz) segura o pulso revelador.
- No título, **H** mostra a ajuda, **A** gira a habilidade
  0–6 e **2** alterna tiro simples/rápido. **T** volta ao
  título durante a partida.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS,
com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `phantom-aliens.wav/.cas` | `phantom-aliens-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `phantom-aliens-mono.wav/.cas` | `phantom-aliens-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `phantom-aliens-sg6.wav/.cas` | `phantom-aliens-sg6-basic.wav/.cas` |

Na colorida, céu azul, fantasmas amarelos (só os olhos na
fase fantasma), blindados e base verdes e tiros vermelhos;
na fiel mono, entidades pretas sobre fundo branco, como no
ZX81 (conferido no `preview-mono.png`); na SG6 o fundo é
preto com a cena em blocos coloridos. Na SG6 o A/S é global
na porta `$80` (sem mistura de texto com blocos), o painel
vai em letras de bloco e o **EMU1000 não renderiza SG6** —
use o MAME4droid ou hardware real para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`,
Play e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk `+mc1000`
(modo de jogo, IRQ própria sem encadear a da ROM e matriz
de teclado via AY com reg7 reescrito a cada varredura) e
confere **BSS < $4000** (limite de 16 KB) nos seis: CG6
`$395E`/`$3B3C`, RG6 `$3983`/`$3B61`, SG6
`$3A81`/`$3C5F` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo roteiro em
emulador Z80 genérico nas três versões, sem pokes
(habilidade 0–6 e tiro simples/rápido no título, ajuda, base
O/P pelo teclado, pulso Z revelando todos e drenando, bot
mirando nos sólidos e limpando o nível 1 com 6 fantasmas,
fim de jogo parado, e o mesmo pelo joystick, com Q=baixo
revelando) e gera os previews PNG: **22/22 verificações nas
três versões**.
Precisa dos módulos Python `z80` e `pillow` (venv em
`~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso
fica para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
