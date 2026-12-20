# Kingdom of Nam — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 89 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **FBC: Firebreak** (Remedy, 2025, para
PS5, Windows e Xbox Series) — não há edição ZX81 dele. O
substituto é **Kingdom of Nam** (Microgame Simulations,
1981), confirmado para o **ZX81 16K**: como governante de
Nam, controlar a economia alocando mão de obra, construindo
cidades, fábricas e navios, importando e exportando e
enfrentando inflação, greves, fome, superpopulação e
revolução. Slug `kingdom-of-nam` ausente dos 352 títulos do
repositório e reservado nesta sequência. Recriação original,
sem ROM, código ou arte copiados.

## O jogo

O **rei** anda pelo mapa de províncias e constrói onde está,
na cadeia **planície/floresta → fazenda** (20 de ouro) **→
cidade** (50) **→ fábrica** (80) **→ porto** (60), gastando
ouro e a **cota de mão de obra do ano**; a província-alvo
sugerida vem marcada com cantos. Cumprida a cota — ou vencido
o tempo do ano — o ano fecha: **colheita** das fazendas,
**impostos** das cidades e da capital, **indústria** e
**comércio** dos portos, menos **consumo** e **salários** da
população, crescimento limitado pelas fazendas e um evento
(**inflação, greve, fome, boa colheita ou comércio**), além
de eventos de estação durante o ano. **Rebeldes** nascem nas
bordas e marcham para a **capital**: encostar neles os
dispersa (30 pontos), mas rebelde na capital, fome ou dívida
tiram **estabilidade**; sem estabilidade, **revolução** e fim
de jogo — governar **10 anos** é a vitória. Adaptações
declaradas: mapa, cursor, cadeia de construção, cota anual,
contas do ano, eventos, rebeldes, estabilidade, tempo por
ano, recorde, três níveis de habilidade (tecla **A** no
título gira 1–3) e **dois governantes** alternando a cada
ano no mesmo reino (tecla **2** no título alterna 1/2
jogadores), com placares separados.

## Controles

Quem começa escolhe o controle — não misture no meio do jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa;
  **O**/**P**/**A**/**Z** andam e **M** constrói na
  província atual.
- **Joystick 1**: o **fogo** começa e constrói;
  **esquerda/direita/sobe/desce** andam (baixo é o **Q**
  da matriz).
- No título, **H** mostra a ajuda, **A** gira o nível e
  **2** alterna 1/2 jogadores. **T** volta ao título
  durante a partida.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS, com
`-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `kingdom-of-nam.wav/.cas` | `kingdom-of-nam-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `kingdom-of-nam-mono.wav/.cas` | `kingdom-of-nam-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `kingdom-of-nam-sg6.wav/.cas` | `kingdom-of-nam-sg6-basic.wav/.cas` |

Na colorida, o campo é verde, fazendas e texto amarelos, o
rei, os rebeldes e a capital vermelhos e fábricas, portos e
água azuis; na fiel mono, entidades pretas sobre fundo
branco, como no ZX81 (conferido no `preview-mono.png`); na
SG6 o fundo é preto com campo verde. Na SG6 o A/S é global na
porta `$80` (sem mistura de texto com blocos), o placar vai
resumido em letras de bloco numa linha só e o **EMU1000 não
renderiza SG6** — use o MAME4droid ou hardware real para essa
versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`, Play
e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk `+mc1000`
(modo de jogo, IRQ própria sem encadear a da ROM, matriz de
teclado via AY com reg7 reescrito a cada varredura, desenho
incremental, rebeldes, eventos e tempo pelo relógio de ticks
para o ritmo ser o mesmo nas três versões) e confere
**BSS < $4000** (limite de 16 KB) nos seis: CG6
`$3C3D`/`$3E1B`, RG6 `$3CA1`/`$3E7F`, SG6 `$3D15`/`$3EF3`
(gaming/BASIC). `tests/smoke_z80.py <binário>` roda o mesmo
roteiro em emulador Z80 genérico nas três versões (nível e
jogadores no título, ajuda, anda nas quatro direções e
constrói, cumpre a cota guiado por BFS até a província-alvo
— evitando água, montanha e rebeldes — fechando o ano 1 pelo
teclado, evento de estação, fim de jogo sem pokes, e ano
completo pelo joystick, com Q=baixo) e gera os previews PNG:
**23/23 verificações nas três versões**. Precisa dos módulos
Python `z80` e `pillow` (venv em `~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso fica
para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
