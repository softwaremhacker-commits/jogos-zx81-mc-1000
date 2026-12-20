# Vault of the Centaurs — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 94 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Pokémon Legends: Z-A** (2025, Nintendo
Switch e Switch 2) — não há edição ZX81 dele. O substituto é
**Vault of the Centaurs** (Orbyte Software, 1983), clássico
ZX81/TS1000 de 16K: voar até o cofre dos centauros, pegar o
combustível Zykon e voltar para casa desviando de meteoros e
mísseis. Slug `vault-of-the-centaurs` ausente dos 372 títulos
do repositório e reservado nesta sequência. Recriação
original, sem ROM, código ou arte copiados.

## O jogo

Campo espacial de 16×13 células: a **base fica à esquerda** e
o **cofre à direita**. Entre no cofre para pegar o **Zykon**
(+50) e entregue na base (+100); **5 entregas vencem** e cada
missão acelera os centauros. Três centauros perseguem a nave
e um guarda patrulha o cofre; meteoros destroem a nave.
**M/fogo dispara o laser** na direção do voo — derruba
centauro (+25, ele renasce na borda) e meteoro (+10). Você
tem **3 naves** e tempo por tentativa. Adaptações declaradas:
recorde, três níveis de habilidade (tecla **A** no título gira
1–3; muda velocidade dos centauros e o tempo) e **dois
jogadores** alternando a partida inteira (tecla **2** no
título alterna 1/2 jogadores).

## Controles

Quem começa escolhe o controle — não misture no meio do jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa; **O/P** voam
  para esquerda/direita, **A/Z** sobem/descem e **M** atira.
- **Joystick 1**: o **fogo** começa e atira; as **direções**
  voam (baixo é o **Q** da matriz).
- No título, **H** mostra a ajuda, **A** gira o nível e **2**
  alterna 1/2 jogadores. **T** volta ao título durante a
  missão.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS, com
`-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `vault-of-the-centaurs.wav/.cas` | `vault-of-the-centaurs-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `vault-of-the-centaurs-mono.wav/.cas` | `vault-of-the-centaurs-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `vault-of-the-centaurs-sg6.wav/.cas` | `vault-of-the-centaurs-sg6-basic.wav/.cas` |

Na colorida, o espaço é azul, a nave amarela, centauros
vermelhos e o cofre verde; na fiel mono, entidades pretas
sobre fundo branco, como no ZX81 (conferido no
`preview-mono.png`); na SG6 o espaço é preto com moldura azul
e entidades em blocos. Na SG6 o A/S é global na porta `$80`
(sem mistura de texto com blocos), o placar vai em letras de
bloco numa linha só e o **EMU1000 não renderiza SG6** — use o
MAME4droid ou hardware real para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`, Play
e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk `+mc1000`
(modo de jogo, IRQ própria sem encadear a da ROM, matriz de
teclado via AY com reg7 reescrito a cada varredura e desenho
incremental — só entidades são redesenhadas) e confere
**BSS < $4000** (limite de 16 KB) nos seis: CG6
`$34C4`/`$36A2`, RG6 `$34E9`/`$36C7`, SG6 `$35AC`/`$378A`
(gaming/BASIC). `tests/smoke_z80.py <binário>` roda o mesmo
roteiro em emulador Z80 genérico nas três versões (nível e
jogadores no título, ajuda, laser derruba meteoro, voa nas
quatro direções, bot pega o Zykon no cofre e entrega na base
5 vezes e vence pelo teclado sem pokes, fim de jogo, e
entrega pelo joystick, com Q=baixo descendo) e gera os
previews PNG: **24/24 verificações nas três versões**.
Precisa dos módulos Python `z80` e `pillow` (venv em
`~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas, ritmo
e leitura de teclado/joystick no aparelho — isso fica para o
teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
