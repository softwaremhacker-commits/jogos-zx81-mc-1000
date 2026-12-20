# Winged Avenger — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 98 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Phantom Blade Zero** (S-GAME, para
PlayStation 5 e PC) — não há edição ZX81 dele. O substituto
é **Winged Avenger**, clássico com edição ZX81 da Work Force
(1982). Slug `winged-avenger` ausente dos 387 títulos do
repositório e do catálogo (conferido com `grep -i` no título
e no slug) e reservado nesta sequência, sem colisão com os
demais títulos dela. Recriação original a partir de
descrições públicas, sem ROM, código ou arte copiados.

## O jogo

Você comanda uma **base laser** no chão que anda para os
lados e atira nos alienígenas que voam, mergulham na sua
direção e atiram de volta. A **energia começa em 512** e cai
quando uma bomba acerta a base, quando um alienígena colide
com ela e quando o **relógio de 500** de cada nível zera;
atirar e manter o escudo também consomem um pouco. Se a
energia zerar, a defesa cai.

São **7 níveis**: três de **drones** redondos, três de
**pássaros** grandes — o primeiro tiro **arranca uma asa**,
o segundo derruba — e no sétimo a **nave-mãe**, um disco
largo escoltado por drones; destruí-la captura a **célula de
combustível**, que restaura energia e relógio e recomeça o
ciclo mais rápido. O **escudo de força** dura enquanto houver
carga (recarrega a cada nível): com ele ligado, bombas e
mergulhos batem no escudo e ainda rendem pontos. No título,
**A** gira a **habilidade de 0 a 6** (velocidade dos
alienígenas e das bombas) e **2** alterna o tiro **simples**
(um toque, um tiro) e o **rápido** (segurar e varrer).

Adaptações declaradas: recorde, cotas de abates por nível
(6/8/10, 6/8/10 e a nave-mãe), escudo em **Z** no teclado ou
no **baixo do joystick**, e o ciclo após a nave-mãe.

## Controles

Quem começa escolhe o controle — não misture no meio do
jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa; **O/P** movem
  a base, **M** atira e **Z** segura o escudo.
- **Joystick 1**: o **fogo** começa e atira;
  **esquerda/direita** movem a base e **baixo** (o **Q** da
  matriz) segura o escudo.
- No título, **H** mostra a ajuda, **A** gira a habilidade
  0–6 e **2** alterna tiro simples/rápido. **T** volta ao
  título durante a partida.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS,
com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `winged-avenger.wav/.cas` | `winged-avenger-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `winged-avenger-mono.wav/.cas` | `winged-avenger-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `winged-avenger-sg6.wav/.cas` | `winged-avenger-sg6-basic.wav/.cas` |

Na colorida, céu azul, base e tiros amarelos, drones
vermelhos e pássaros verdes; na fiel mono, entidades pretas
sobre fundo branco, como no ZX81 (conferido no
`preview-mono.png`); na SG6 o fundo é preto com a cena em
blocos coloridos. Na SG6 o A/S é global na porta `$80` (sem
mistura de texto com blocos), o painel vai em letras de
bloco e o **EMU1000 não renderiza SG6** — use o MAME4droid
ou hardware real para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`,
Play e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk `+mc1000`
(modo de jogo, IRQ própria sem encadear a da ROM e matriz
de teclado via AY com reg7 reescrito a cada varredura) e
confere **BSS < $4000** (limite de 16 KB) nos seis: CG6
`$3815`/`$39F3`, RG6 `$3838`/`$3A16`, SG6
`$3938`/`$3B16` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo roteiro em
emulador Z80 genérico nas três versões, sem pokes
(habilidade 0–6 e tiro simples/rápido no título, ajuda, base
O/P pelo teclado, escudo em Z drenando, bot mirando e
limpando o nível 1 com 6 drones, fim de jogo parado, e o
mesmo pelo joystick, com Q=baixo ligando o escudo) e gera
os previews PNG: **22/22 verificações nas três versões**.
Precisa dos módulos Python `z80` e `pillow` (venv em
`~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso
fica para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
