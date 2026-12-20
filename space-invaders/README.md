# Space Invaders — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 100 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Control Resonant** (sequência de
Control, da Remedy, lançada em 2026 para PlayStation 5,
Xbox Series X/S e PC) — não há edição ZX81 dele.
O substituto é **Space Invaders**, clássico com edição
ZX81 da DK'Tronics (1981, versão para a Graphics ROM da
casa, anunciada na época como a única versão de verdade
do arcade no ZX81). Slug `space-invaders` e título
"Space Invaders" ausentes dos 394 títulos do repositório
e do catálogo (conferido com `grep -i` no título e no
slug) e reservado nesta sequência, sem colisão com os
demais títulos dela. Recriação original a partir de
descrições públicas, sem ROM, código ou arte copiados.

## O jogo

Uma formação de **40 invasores** (5 fileiras × 8: lula
30 pontos, caranguejo 20, polvo 10) marcha de um lado
para o outro, **desce a cada borda** e **acelera
conforme cai**. Você comanda o **canhão** no chão, atrás
de **4 escudos destrutíveis** que os tiros dos dois lados
vão erodindo. Os invasores da fileira de baixo de cada
coluna soltam **bombas**; acertar o canhão custa uma das
**3 vidas** (vida extra aos 1500 pontos). De vez em
quando a **nave-mãe** cruza o topo valendo bônus de 50
a 300. Limpar a onda começa outra mais baixa e rápida;
se a formação alcançar a linha do canhão, a **invasão
vence**. No título, **A** gira a **habilidade de 0 a 6**
e **2** alterna o tiro **simples** (um tiro por vez, um
toque por tiro) e o **rápido** (segurar e varrer).

Adaptações declaradas: formação 5×8 (o arcade é 5×11),
**abaixar o canhão** com **Z** no teclado ou **baixo**
no joystick (carga limitada que recarrega devagar;
abaixado ele não anda nem atira, mas as bombas passam),
bônus de 100 por onda, recorde e valores da nave-mãe.

## Controles

Quem começa escolhe o controle — não misture no meio do
jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa; **O/P**
  movem o canhão, **M** atira e **Z** abaixa.
- **Joystick 1**: o **fogo** começa e atira;
  **esquerda/direita** movem o canhão e **baixo** (o **Q**
  da matriz) abaixa.
- No título, **H** mostra a ajuda, **A** gira a habilidade
  0–6 e **2** alterna tiro simples/rápido. **T** volta ao
  título durante a partida.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS,
com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `space-invaders.wav/.cas` | `space-invaders-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `space-invaders-mono.wav/.cas` | `space-invaders-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `space-invaders-sg6.wav/.cas` | `space-invaders-sg6-basic.wav/.cas` |

Na colorida, céu azul, lulas e nave-mãe vermelhas,
caranguejos amarelos, polvos, escudos e canhão verdes e
tiros amarelos; na fiel mono, entidades pretas sobre
fundo branco, como no ZX81 (conferido no
`preview-mono.png`); na SG6 o fundo é preto com a cena em
blocos coloridos. Na SG6 o A/S é global na porta `$80`
(sem mistura de texto com blocos), o painel vai em letras
de bloco e o **EMU1000 não renderiza SG6** — use o
MAME4droid ou hardware real para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`,
Play e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk `+mc1000`
(modo de jogo, IRQ própria sem encadear a da ROM e matriz
de teclado via AY com reg7 reescrito a cada varredura) e
confere **BSS < $4000** (limite de 16 KB) nos seis: CG6
`$3CC2`/`$3EA0`, RG6 `$3CEB`/`$3EC9`, SG6
`$3DEF`/`$3FCD` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo roteiro em
emulador Z80 genérico nas três versões, sem pokes
(habilidade 0–6 e tiro simples/rápido no título, ajuda,
canhão O/P pelo teclado, abaixar com Z drenando a carga,
bot mirando na formação com compensação da marcha e
abaixando para desviar de bomba até limpar a onda 1 com
os 40 invasores, fim de jogo parado, e o mesmo pelo
joystick, com Q=baixo abaixando) e gera os previews PNG:
**22/22 verificações nas três versões**.
Precisa dos módulos Python `z80` e `pillow` (venv em
`~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso
fica para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
