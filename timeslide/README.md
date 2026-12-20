# Timeslide — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 279 da frente ZX 81 - MC 1000. A máquina do tempo
caiu no passado: explore a floresta, junte as 4 peças de cada
reparo, leve-as à máquina e fuja do cão que persegue você —
antes que o tempo do reparo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Cock and the
Pearl”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Timeslide** (no sumário, grafado “Time Slide”), aventura
  type-in **ZX81 16K**, de **Bevan**, de Stevenage;
- coletânea ***The Best of Sinclair Programs***,
  **primavera/verão de 1984**, página **68** (coletânea de
  reimpressões; a edição original não foi localizada);
- o corpo da edição confere a mecânica: a máquina do tempo
  cai no passado e o jogador explora floresta, lago, caverna
  e torre recolhendo objetos para consertar a máquina, com
  um cão dormindo guardando a escada e um pântano mortal;
  os comandos de texto incluem TAKE/GET, DROP/PUT, OPEN,
  FEED, LOOK, SWIM, LIGHT, READ, UNLOCK, INSERT e QUIT, além
  das direções e de inventário.

Anti-duplicado: slug `timeslide`, título e variantes com e
sem hífen foram conferidos no catálogo, em `repo/` e em todas
as pastas `sequencia-*/` — livres. Candidatos descartados:
Convict e Wolf Attack (o corpo da edição de maio de 1984
prova que são de Spectrum 16K, apesar da leitura inicial do
sumário), Pilot (colide com o Pilot da Hewson já convertido)
e Rolling Stone (é o Rolling Stones já convertido). A pasta
reservada `the-cock-and-the-pearl/` foi renomeada para
`timeslide/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do corpo da edição, com as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 reparos), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P/A/Z** move o jogador pela floresta 20×10 — ou as
  direções do joystick 1. **M** (ou fogo) usa o osso.
- Cada reparo pede **4 peças** (bateria, engrenagem, cristal
  e fusível) espalhadas pela floresta, sempre em células
  alcançáveis sem cruzar o pântano. Pisar numa peça recolhe
  (+50 pontos); pode-se carregar várias de uma vez. Pisar na
  **máquina**, na clareira central, entrega o que estiver na
  mão (+100 por peça). Entregar as 4 fecha o reparo: +500
  mais 2 por segundo restante.
- O **cão** persegue o jogador passo a passo (um passo a cada
  50/40/30 quadros conforme o nível); ser alcançado custa uma
  vida. Há um **osso** espalhado no mapa: pegar vale +20 e
  usar com **M**/fogo a distância de até 2 células distrai o
  cão por 300 quadros (+30).
- **Árvores** e o **lago** bloqueiam a passagem; pisar no
  **pântano** custa uma vida. O tempo de cada reparo é
  240/180/120 segundos conforme o nível; estourar o tempo
  custa uma vida. Perder uma vida recomeça o reparo.
- **Cota:** 2 reparos (padrão) ou 3. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, reparos/cota e vidas; as linhas de
  informação mostram peças entregues e na mão (`PECAS 0/4
  MAO 1`) e tempo restante, com `OSSO` quando o osso está na
  mão (`TEMPO237 OSSO`).

## Adaptações declaradas

- A aventura de texto do original virou **exploração em
  grade 20×10**: floresta com árvores, lago, pântano e a
  máquina na clareira central. Do original vêm a máquina
  caída no passado, recolher objetos para o conserto, o cão
  guardião (aqui perseguidor, distraído com osso, ecoando o
  comando FEED) e o pântano mortal.
- Caverna, torre, escada e os comandos de texto não foram
  reproduzidos; em seu lugar, 4 peças nomeadas por reparo,
  entrega na máquina, tempo por nível, velocidade do cão por
  nível, cota de 2/3 reparos, vidas, pontos e bônus —
  acréscimos do padrão da frente para partida solo curta.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/timeslide.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `timeslide.wav` / `timeslide.cas` | `timeslide-basic.wav` / `timeslide-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `timeslide-mono.wav` / `timeslide-mono.cas` | `timeslide-mono-basic.wav` / `timeslide-mono-basic.cas` |
| SG6 em blocos | `timeslide-sg6.wav` / `timeslide-sg6.cas` | `timeslide-sg6-basic.wav` / `timeslide-sg6-basic.cas` |

Na CG6, fundo azul, árvores verdes, jogador, peças, osso e
lago amarelos, máquina, cão e pântano vermelhos. Na RG6,
desenhos pretos sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar também
em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena 20×10
  são redesenhadas; a base da floresta é pré-computada por
  reparo e as peças e o osso só nascem em células alcançáveis
  (BFS a partir do spawn, sem cruzar o pântano).
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `timeslide` | `$3C3A` |
| `timeslide-basic` | `$3E18` |
| `timeslide-mono` | `$3BD4` |
| `timeslide-mono-basic` | `$3DB2` |
| `timeslide-sg6` | `$3BC8` |
| `timeslide-sg6-basic` | `$3DA6` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto BFS que
  lê a grade, pega o osso, recolhe as peças evitando árvores,
  lago, pântano e o cão, e entrega na máquina — fecha a cota
  de 2 reparos pelo teclado e um reparo pelo joystick 1, além
  de Q inerte, pausa, cota 3 e derrota pisando no pântano:
  - CG6: **85/85**;
  - RG6: **86/86** (checagem extra preto sobre branco);
  - SG6: **85/85**.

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
