# Star Gates — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 303 da frente ZX 81 - MC 1000. O sol vai virar
supernova: guie cada nave da frota, da Terra para cima,
pelos quatro portões estelares, desviando dos asteroides
antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Fly and the
Ant”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Star Gates**, de **D E Healey**, type-in **ZX81 1K**;
- revista ***Sinclair Programs***, edição de
  **maio/junho de 1982**, página **48**;
- o corpo da edição confere a mecânica: o sol está para
  virar supernova, uma frota de naves espera para partir
  da Terra e o objetivo é guiar cada nave pelos portões
  estelares; a nave fica embaixo da tela, a tecla **1**
  move para cima e **Q/P** movem para esquerda/direita.

Anti-duplicado: slug `star-gates`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. Candidatos
descartados: Chasvaders e Wizard Wiz (ZX80 no corpo da
edição), Ol' Faithful (ZX80), Cover the Box (é o Shut the
Box já convertido), Fire Brigade (é o Fire Escape do corpo,
já convertido), Word Puzzler (gerador do Wordsquare já
convertido), Golf e Cribboard (placar do cribbage já
convertido). A pasta reservada `the-fly-and-the-ant/` foi
renomeada para `star-gates/` só após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir da descrição pública, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 naves), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P** move a nave para esquerda/direita e **A/Z** para
  cima/baixo; no joystick 1, as direções fazem o mesmo.
  A nave parte da **Terra**, embaixo, e precisa subir
  pelos **4 portões**: cada barreira vermelha tem uma
  abertura verde de 3 casas, em posição sorteada a cada
  nave. Passar um portão vale **50 pontos** e **+1 de
  energia**; chegar à fileira de estrelas, no topo, faz a
  nave escapar (**500 pontos**, mais 10 por vida).
- Bater na **parede** da barreira ou num **asteroide**
  custa uma vida. São **4 asteroides**, um em cada faixa
  livre entre barreiras, derivando sem parar (mais rápido
  nos níveis altos).
- **M** (ou fogo) liga o **escudo** por 5 segundos,
  gastando **1 de energia** (começa com 2, ganha 1 por
  portão e 1 por nave escapada): com escudo, asteroide
  não mata — parede continua matando.
- O **relógio da supernova** corre por nave: **90/70/50
  segundos** conforme o nível; zerar custa uma vida.
- **Cota:** 2 naves (padrão) ou 3. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, naves/cota e vidas; as linhas
  de informação mostram portão e tempo (`PORTAO 1/4 T72`)
  e a energia do escudo (`M ESCUDO E1`).

## Adaptações declaradas

- As teclas originais (1 sobe, Q/P lados) viraram os
  controles do MC-1000 (O/P/A/Z, M ou joystick 1), com
  movimento também para baixo.
- As 4 barreiras com portão de 3 casas, os asteroides nas
  faixas, o escudo com energia, o relógio da supernova por
  nível, níveis, cota de naves, vidas, pontos e bônus são
  acréscimos do padrão da frente para partida solo curta.
  Do original vêm a supernova, a frota partindo da Terra,
  a nave embaixo da tela e guiar cada nave pelos portões
  estelares.
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/star-gates.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `star-gates.wav` / `star-gates.cas` | `star-gates-basic.wav` / `star-gates-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `star-gates-mono.wav` / `star-gates-mono.cas` | `star-gates-mono-basic.wav` / `star-gates-mono-basic.cas` |
| SG6 em blocos | `star-gates-sg6.wav` / `star-gates-sg6.cas` | `star-gates-sg6-basic.wav` / `star-gates-sg6-basic.cas` |

Na CG6, céu azul, barreiras e textos de informação
vermelhos, portões e Terra verdes, nave, asteroides,
estrelas e textos amarelos. Na RG6, desenhos pretos sobre
fundo branco. Na SG6, os mesmos elementos em blocos sobre
fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena 20×10
  são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `star-gates` | `$3432` |
| `star-gates-basic` | `$3610` |
| `star-gates-mono` | `$33E6` |
| `star-gates-mono-basic` | `$35C4` |
| `star-gates-sg6` | `$34C5` |
| `star-gates-sg6-basic` | `$36A3` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  os centros dos portões e os asteroides e sobe pelos 4
  portões em BFS — fecha a cota de 2 naves pelo teclado e
  uma nave pelo joystick 1, além de escudo gastando
  energia, pausa, cota 3 e derrota batendo na parede:
  - CG6: **91/91**;
  - RG6: **92/92** (checagem extra preto sobre branco);
  - SG6: **91/91**.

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
- Nada foi publicado no GitHub e nada foi tocado em catálogo,
  `repo/` ou anexos — só esta pasta, completa com 40 itens.
