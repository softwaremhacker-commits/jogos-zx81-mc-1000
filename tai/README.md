# Tai — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 91 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Killing Floor 3** (Tripwire
Interactive, lançado em 24/07/2025 para PC, PlayStation 5
e Xbox Series X/S) — não há edição ZX81 dele. O substituto
é **Tai** (PSS — Personal Software Services, ZX81 16K),
confirmado na lista de jogos do ZX81 e em catálogo
ZX81 16K: defender o planeta Tai dos invasores
imperiais, maze shooter de duas telas. Slug `tai`
ausente dos 360 títulos do repositório e reservado nesta
sequência. Recriação original, sem ROM, código ou arte
copiados.

## O jogo

Vista de cima em dois setores alternados (as duas telas):
destrua a **cota de invasores** do setor (5 no primeiro,
na habilidade 2) para abrir o **portal** no topo e suba
por ele para limpar o setor (+200 pontos mais o tempo
restante). Invasor destruído a tiro vale 100 pontos, a
bomba 50; o **cristal de energia** dá 25 pontos e +5 de
tempo. Encostar num invasor ou ficar sem tempo custa uma
vida (3 por jogador, progresso do setor mantido).
Adaptações declaradas: tiro na direção andada, **bomba**
limitada (3 por setor, destrói invasores próximos),
cristais, portal após a cota, tempo por setor, recorde,
três níveis de habilidade (tecla **A** no título gira
1–3; muda cota, tempo e velocidade dos invasores) e
**dois jogadores** alternando a cada vida perdida (tecla
**2** no título alterna 1/2 jogadores).

## Controles

Quem começa escolhe o controle — não misture no meio do jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa;
  **O**/**P**/**A**/**Z** movem, **M** atira e **B**
  solta a bomba.
- **Joystick 1**: o **fogo** começa e atira;
  **esquerda/direita/sobe/desce** movem (baixo é o **Q**
  da matriz) e **fogo+baixo** solta a bomba.
- No título, **H** mostra a ajuda, **A** gira o nível e
  **2** alterna 1/2 jogadores. **T** volta ao título
  durante a partida.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS, com
`-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `tai.wav/.cas` | `tai-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `tai-mono.wav/.cas` | `tai-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `tai-sg6.wav/.cas` | `tai-sg6-basic.wav/.cas` |

Na colorida, o fundo é azul, as paredes verdes, o defensor
amarelo e os invasores vermelhos; na fiel mono, entidades
pretas sobre fundo branco, como no ZX81 (conferido no
`preview-mono.png`); na SG6 as paredes são azuis, o
defensor amarelo e os invasores vermelhos em blocos.
Na SG6 o A/S é global na porta `$80` (sem mistura de
texto com blocos), o placar vai em letras de bloco
numa linha só e o **EMU1000 não renderiza SG6** — use
o MAME4droid ou hardware real para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`, Play
e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk `+mc1000`
(modo de jogo, IRQ própria sem encadear a da ROM, matriz de
teclado via AY com reg7 reescrito a cada varredura e desenho
incremental — só entidades e paredes encostadas são
redesenhadas) e confere **BSS < $4000** (limite de 16 KB)
nos seis: CG6 `$3B67`/`$3D45`, RG6 `$3B92`/`$3D70`, SG6
`$3C3E`/`$3E1C` (gaming/BASIC). `tests/smoke_z80.py
<binário>` roda o mesmo roteiro em emulador Z80 genérico
nas três versões (nível e jogadores no título, ajuda,
move nos quatro sentidos, atira, bomba, caça os invasores
até limpar o setor e chegar ao setor 2 pelo teclado, fim
das 3 vidas sem pokes, e setor completo pelo joystick,
com Q=baixo e fogo+Q bomba) e gera os previews
PNG: **26/26 verificações nas três versões**. Precisa dos
módulos Python `z80` e `pillow` (venv em
`~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso fica
para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
