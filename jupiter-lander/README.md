# Jupiter Lander — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 384 da frente ZX 81 - MC 1000. A nave desce sob a
gravidade forte de Júpiter: frear com o propulsor, corrigir a
deriva e pousar devagar na plataforma, sem gastar todo o
combustível.

## Origem e troca declarada

O cogitado reservado da sequência era **"The Porter and the
Rat"** (conto/fábula). Não foi localizada edição ZX81/TS1000
confirmada desse título — só o conto. Pela regra de troca da
frente, ele foi substituído por um type-in ZX81 confirmado
ainda não convertido:

- **Jupiter Lander**, type-in **ZX81**;
- publicado em ***49 Explosive Games for the ZX81***, edição
  de **Tim Hartnell** (**Interface, 1981**), **p. 60**;
- o corpo da edição traz o programa entre Russian Roulette
  (p. 59) e Minivaders (p. 61), descrevendo o pouso da nave
  em Júpiter com altura, velocidade e combustível, e
  sugerindo reduzir o combustível inicial ou aumentar a
  velocidade inicial para dificultar — ou seja, há edição
  ZX81 confirmada.

Anti-duplicado: título, slug `jupiter-lander` e variantes
`jupiter lander`/`jupiterlander`, e fonte (livro + edição +
página) foram conferidos no catálogo, em `repo/` e em todas
as pastas `sequencia-*/` — livres (outros "lander" do
catálogo são títulos distintos, de outras fontes). A pasta
reservada `cogitado-porter-rat/` foi renomeada para
`jupiter-lander/` só após confirmar que o destino não
existia; nenhum outro conversor da sequência 384
reivindicou o substituto.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir da descrição pública do
programa, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (3 ou 5 pousos), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- A nave cai com velocidade crescente. **M** (ou fogo, ou
  **A**/cima) liga o propulsor e freia a queda, gastando
  combustível; **O/P** (ou esquerda/direita do joystick)
  corrige a deriva.
- Pouse na **plataforma de 3 casas** no solo, **devagar** e
  **sem deriva** no toque. Fora da plataforma, rápido
  demais ou derivando, a nave bate e perde uma vida; o
  relógio da rodada esgotado também custa vida.
- Pouso seguro vale **100 + combustível restante + 10 por
  ponto de velocidade abaixo do limite**. A **rajada de
  vento** que cruza o alto empurra a nave para o lado, mas
  pousar durante a rajada **dobra** os pontos.
- **Nível A:** fácil tem combustível 90 e pouso seguro até
  velocidade 3; normal, combustível 70 e velocidade 2;
  difícil, combustível 55, velocidade 1 e rajada mais cedo.
  A plataforma e o ponto de partida mudam a cada rodada.
- **Cota:** 3 pousos (padrão) ou 5. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  "baixo" do joystick 1.
- O placar mostra pontos, pousos/cota e vidas; a linha de
  informação mostra altitude, velocidade, combustível e
  tempo, e as barras COMB e VEL acompanham a descida.

## Adaptações declaradas

- Do original vêm o pouso em Júpiter (não na Lua), altura,
  velocidade e combustível como grandezas do jogo, e a
  dificuldade por menos combustível e maior velocidade
  inicial.
- Acréscimos do padrão da frente para partida solo curta:
  plataforma marcada de 3 casas, deriva lateral com O/P,
  limite de velocidade segura por nível, rajada de vento
  que empurra e dobra os pontos, relógio da rodada, vidas,
  pontos, cota e bônus.
- Controles do MC-1000 (O/P, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/jupiter-lander.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `jupiter-lander.wav` / `jupiter-lander.cas` | `jupiter-lander-basic.wav` / `jupiter-lander-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `jupiter-lander-mono.wav` / `jupiter-lander-mono.cas` | `jupiter-lander-mono-basic.wav` / `jupiter-lander-mono-basic.cas` |
| SG6 em blocos | `jupiter-lander-sg6.wav` / `jupiter-lander-sg6.cas` | `jupiter-lander-sg6-basic.wav` / `jupiter-lander-sg6-basic.cas` |

Na CG6, céu azul, nave e plataforma amarelas, solo verde e
informações vermelhas. Na RG6, desenhos pretos sobre fundo
branco. Na SG6, os mesmos elementos em blocos sobre fundo
preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as células alteradas da grade
  (nave, rajada, plataforma) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `jupiter-lander` | `$3286` |
| `jupiter-lander-basic` | `$3464` |
| `jupiter-lander-mono` | `$324A` |
| `jupiter-lander-mono-basic` | `$3428` |
| `jupiter-lander-sg6` | `$3009` |
| `jupiter-lander-sg6-basic` | `$31E7` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto
  automático que lê nave, plataforma, velocidade e altitude
  e comanda propulsor e deriva — completa os 3 pousos da
  cota pelo teclado e pousa pelo joystick 1, além de
  plataforma de 3 casas, queda sem propulsor batendo, pausa,
  cota 5, difícil e derrota completa:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre branco);
  - SG6: **93/93**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80; não
  prova carga de fita, som, teclado/joystick físicos nem
  temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid ou
  hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.

Preparado por Marcelo Coelho Silva.
