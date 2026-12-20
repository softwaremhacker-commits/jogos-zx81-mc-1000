# 3D Highway Race — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 96 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Skate Story** (2025, PC, PlayStation
5 e Switch 2, de Sam Eng/Devolver Digital) — não há edição
ZX81 dele. O substituto é **3D Highway Race**, corrida em
primeira pessoa com edição ZX81 confirmada (Tarusoft,
1983; os catálogos ZX81 registram a fita e a tarefa de
desviar dos obstáculos sem sair da pista). Slug
`3d-highway-race` ausente dos 380 títulos do repositório e
da sequência 96 no momento da reserva, conferido e
reservado com `mkdir`. Recriação original, sem ROM, código
ou arte copiados.

## O jogo

Você dirige numa **rodovia pseudo-3D**: a pista alarga em
direção ao carro, faz **curvas por trechos** e o **tráfego**
vem em quatro faixas, crescendo ao se aproximar. Acelere,
desvie e **ultrapasse** para pontuar; sair da pista freia o
carro e bater custa uma das **3 vidas**. A cada **2.500 de
distância** sobe o nível, com mais tráfego e velocidade.
Adaptações declaradas: turbo limitado (recarrega a cada
nível), recorde, três níveis de habilidade (tecla **A** no
título gira 1–3; muda velocidade e tráfego) e **dois
jogadores** alternando a corrida inteira (tecla **2** no
título).

## Controles

Quem começa escolhe o controle — não misture no meio do
jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa; **O/P**
  direção, **A** acelera, **Z** freia e **M** é o turbo.
- **Joystick 1**: o **fogo** começa e é o turbo;
  **esquerda/direita** dirigem, **cima** acelera e
  **baixo** freia (baixo é o **Q** da matriz).
- No título, **H** mostra a ajuda, **A** gira o nível e
  **2** alterna 1/2 jogadores. **T** volta ao título
  durante a partida.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS,
com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `3d-highway-race.wav/.cas` | `3d-highway-race-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `3d-highway-race-mono.wav/.cas` | `3d-highway-race-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `3d-highway-race-sg6.wav/.cas` | `3d-highway-race-sg6-basic.wav/.cas` |

Na colorida, céu e pista azuis, grama verde, faixas
amarelas/vermelhas e carro vermelho; na fiel mono,
entidades pretas sobre fundo branco, como no ZX81
(conferido no `preview-mono.png`); na SG6 o fundo é preto
com a pista em blocos coloridos, desenhada em frames
alternados para manter o ritmo. Na SG6 o A/S é global na
porta `$80` (sem mistura de texto com blocos), o painel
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
`$299E`/`$2B7C`, RG6 `$29C1`/`$2B9F`, SG6
`$2AD1`/`$2CAF` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo roteiro em
emulador Z80 genérico nas três versões (nível e jogadores
no título, ajuda, acelera/freia e direção pelo teclado,
piloto automático desviando do tráfego — distância,
ultrapassagens e subida de nível — e depois mirando nos
carros até perder as 3 vidas; o mesmo pelo joystick, com
Q=baixo freando) e gera os previews PNG: **22/22
verificações nas três versões**. Precisa dos módulos
Python `z80` e `pillow` (venv em
`~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso
fica para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
