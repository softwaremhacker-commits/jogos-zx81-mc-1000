# ZX-Man — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 312 da frente ZX 81 - MC 1000. O homenzinho
corre pelo labirinto comendo os pontos enquanto os
fantasmas o perseguem: as pílulas grandes assustam os
fantasmas por alguns segundos — aí é a vez de comê-los.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Man and the
Satyr”** (fábula clássica). Não foi localizada edição
ZX81/TS1000 distinta confirmada desse título — só a
fábula. Pela regra de troca da frente, ele foi
substituído por um type-in ZX81 confirmado ainda não
convertido:

- **ZX-Man**, type-in **ZX81** (autor não identificado
  com segurança nas fontes consultadas);
- revista ***Sinclair User***, edição de **agosto de
  1982** (nº 5), página **33** — o sumário da edição
  lista os type-ins como programas para o ZX81, salvo
  aviso em contrário, e traz o ZX-Man na página 33;
- descrições públicas do programa falam de movimento
  num labirinto cercado de paredes, com fantasma e
  contagem regressiva de pontos/tempo.

Anti-duplicado: slug `zx-man`, variantes `zxman`/`zx
man`, título e fonte revista+edição+página foram
conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/` — livres; Pac-Man e Gobble Trap já
convertidos são outros jogos, de outras fontes. A pasta
reservada `the-man-and-the-satyr/` foi renomeada para
`zx-man/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (40 ou 60 pontos), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- **O/P** move para esquerda/direita e **A/Z** para
  cima/baixo (ou as direções do joystick). O homenzinho
  segue na direção escolhida até bater numa parede ou
  receber outra direção; nada se move antes da primeira
  direção. **M** (ou fogo) faz correr rápido por um
  instante, com recarga de 5 segundos.
- O labirinto tem **89 pontos** por tela: o comum vale
  **10 pontos** e a pílula grande dos cantos vale **50**
  e assusta os fantasmas por 8 segundos — fantasma
  assustado foge, anda mais devagar e pode ser comido
  por **200 pontos**. Limpar a tela dá bônus de **100
  mais o tempo que sobrou** e abre uma tela nova.
- O nível muda fantasmas, velocidade e tempo por tela:
  **fácil 1 fantasma meio distraído e 150 segundos**,
  **normal 2 fantasmas e 120 segundos**, **difícil 2
  fantasmas rápidos e certeiros e 90 segundos**.
  Fantasma que pega o homenzinho, ou o tempo que acaba,
  custa uma vida e recoloca todos no centro, com os
  pontos já comidos mantidos.
- **Cota:** 40 pontos comidos (padrão) ou 60. São 3
  vidas; na metade da cota ganha-se uma vida extra.
  Cumprir a cota dá bônus de 300 mais 100 por vida
  restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, pontos comidos/cota e vidas; a
  linha de informação mostra tela, tempo restante e
  pontos que restam (ou o susto em curso).

## Adaptações declaradas

- Do original vêm o homenzinho no labirinto cercado de
  paredes, o fantasma e a contagem regressiva; aqui o
  labirinto vira uma grade de 20×10 com pontos e 4
  pílulas que assustam os fantasmas (comíveis), corrida
  no M/fogo com recarga, tempo por tela, níveis com 1 ou
  2 fantasmas, cota de pontos, vidas, pontos e bônus —
  acréscimos do padrão da frente para partida solo
  curta. O desenho do labirinto é próprio desta
  conversão.
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/zx-man.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada
build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `zx-man.wav` / `zx-man.cas` | `zx-man-basic.wav` / `zx-man-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `zx-man-mono.wav` / `zx-man-mono.cas` | `zx-man-mono-basic.wav` / `zx-man-mono-basic.cas` |
| SG6 em blocos | `zx-man-sg6.wav` / `zx-man-sg6.cas` | `zx-man-sg6-basic.wav` / `zx-man-sg6-basic.cas` |

Na CG6, fundo azul, paredes e fantasma assustado verdes,
homenzinho e pontos amarelos e fantasma e pílulas
vermelhos. Na RG6, desenhos pretos sobre fundo branco.
Na SG6, paredes azuis, pontos e homenzinho amarelos e
fantasma e pílulas vermelhos sobre fundo preto, com o
placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as células do homenzinho e dos
  fantasmas são redesenhadas a cada passo; o labirinto
  inteiro só é desenhado na abertura da tela.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `zx-man` | `$3742` |
| `zx-man-basic` | `$3920` |
| `zx-man-mono` | `$3762` |
| `zx-man-mono-basic` | `$3940` |
| `zx-man-sg6` | `$38B3` |
| `zx-man-sg6-basic` | `$3A91` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  lê o labirinto da memória e traça rotas BFS até os
  pontos desviando do fantasma — come a pílula, caça e
  come o fantasma assustado e fecha a cota de 40 pelo
  teclado, além de corrida, pausa, cota 60, níveis
  normal/difícil com 2 fantasmas, 5 pontos pelo joystick
  1 e derrota sendo pego até zerar as vidas:
  - CG6: **92/92**;
  - RG6: **93/93** (checagem extra preto sobre branco);
  - SG6: **92/92**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos
  nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e
  blocos célula a célula, e o placar vai em blocos. O
  EMU1000 não renderiza SG6; para essa versão, use o
  MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
