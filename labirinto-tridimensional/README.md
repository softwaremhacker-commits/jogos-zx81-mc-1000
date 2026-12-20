# Labirinto Tridimensional — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 99 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **LEGO Batman: Legacy of the Dark
Knight** — jogo de 2026 para PS5, Xbox Series, PC e
Nintendo Switch 2, sem edição ZX81 nas descrições
públicas. O substituto é **Labirinto Tridimensional**,
jogo ZX81 confirmado (Microsoft Ltda, Brasil, 1982,
ZX81 16K, gráfico 3D em perspectiva; consta da lista
pública de jogos do ZX81). Título e slug
`labirinto-tridimensional` foram conferidos com
`grep -i` contra todas as pastas do repositório do
conjunto (390 títulos) e contra o `CATALOGO-ZX81.md`:
ausentes dos dois. A pasta foi reservada com `mkdir`
na sequência 99, sem colidir com as outras pastas da
sequência. Recriação original — labirinto, desenho e
código próprios, sem ROM, código ou arte copiados; as
regras abaixo são a adaptação declarada desta
conversão.

## O jogo

Labirinto em **primeira pessoa** (raycasting por
coluna): vire e ande pelos corredores, junte os
**5 cristais** (200 pontos cada) para abrir a
**saída** no fundo do labirinto e fuja do **guardião**,
que persegue pelo caminho mais curto. A bússola no
painel mostra o rumo (L/O/N/S), o relógio conta o
tempo da fase e o **mapa** (tecla **M** ou fogo)
mostra o labirinto inteiro, pausando o jogo. São
**3 vidas**; sair vale 500 mais bônus de tempo, e a
fase seguinte traz labirinto novo, menos tempo e
guardião mais rápido. Adaptações declaradas: recorde,
três níveis de habilidade (tecla **A** no título gira
1–3; muda o tempo e a velocidade do guardião) e
**dois jogadores** alternando a partida inteira
(tecla **2** no título).

## Controles

Quem começa escolhe o controle — não misture no meio do
jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa; **O/P**
  vira para esquerda/direita, **A** anda para a frente,
  **Z** volta e **M** alterna o mapa.
- **Joystick 1**: o **fogo** começa e alterna o mapa;
  **esquerda/direita** viram, **cima** anda e **baixo**
  volta (baixo é o **Q** da matriz).
- No título, **H** mostra a ajuda, **A** gira o nível e
  **2** alterna 1/2 jogadores. **T** volta ao título
  durante a partida.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS,
com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `labirinto-tridimensional.wav/.cas` | `labirinto-tridimensional-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `labirinto-tridimensional-mono.wav/.cas` | `labirinto-tridimensional-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `labirinto-tridimensional-sg6.wav/.cas` | `labirinto-tridimensional-sg6-basic.wav/.cas` |

Na colorida, teto azul, chão verde e paredes
vermelhas/amarelas conforme o lado; na fiel mono,
entidades pretas sobre fundo branco, como no ZX81
(conferido visualmente no `preview-mono.png` e no
`preview-title-mono.png`); na SG6 os corredores vão em
blocos coloridos. Na SG6 o A/S é global na porta `$80`
(sem mistura de texto com blocos), o painel vai em
letras de bloco e o **EMU1000 não renderiza SG6** —
use o MAME4droid ou hardware real para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`,
Play e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk
`+mc1000` (modo de jogo, IRQ própria sem encadear a da
ROM e matriz de teclado via AY com reg7 reescrito a
cada varredura) e confere **BSS < $4000** (limite de
16 KB) nos seis: CG6 `$3B29`/`$3D07`, RG6
`$3BAD`/`$3D8B`, SG6 `$3C56`/`$3E34` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo roteiro,
sem pokes, em emulador Z80 genérico nas três versões
(nível e jogadores no título, ajuda,
andar/voltar/virar e mapa pelo teclado, piloto BFS
juntando os 5 cristais e saindo do labirinto, fim de
jogo no guardião; o mesmo pelo joystick, com Q=volta)
e gera os previews PNG: **20/20 verificações nas três
versões**. Precisa dos módulos Python `z80` e `pillow`
(venv em `~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso
fica para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
