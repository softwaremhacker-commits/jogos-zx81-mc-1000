# Stacks & Queues — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 373 da frente ZX 81 - MC 1000. A torre da pilha à
esquerda, a fila do caixa à direita e o item viajando entre
os dois: os itens entram numa pilha ou numa fila na ordem
mostrada no topo, e cabe a você dizer, pop a pop, qual item
sai agora — e o vírus cruza o topo para roubar seu tempo.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Hunter and the
Rat”** (conto/fábula clássica). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Stacks & Queues**, de **Frazer Melton**, type-in ZX81 na
  ***ZX Computing***, **junho/julho de 1985**, **p. 110**,
  seção *ZX81 Programming / Basic Hybrid*;
- o corpo da edição confere: o artigo explica a pilha LIFO
  (“last in, first out”) e a fila FIFO (“first in, first
  out”) e lista sub-rotinas BASIC de PUSH/POP para o ZX81
  (não é coluna Spectrum/ZX80).

Anti-duplicado: slug `stacks-and-queues`, título e variantes
(`stacks & queues`, `stacks and queues`, `stacks-queues`,
`stacksqueues`) e a fonte revista+edição+página foram
conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/` — livres. A pasta reservada
`cogitado-hunter-rat/` foi renomeada para
`stacks-and-queues/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da descrição pública, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 estruturas), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo joystick
  1 também é possível — quem começa escolhe o controle, sem
  misturar.
- Cada estrutura mostra no topo o tipo e a ordem de entrada
  dos itens (ex.: `PILHA A D G B`, `FILA C F A D G`), o
  diagrama no centro entre a torre da pilha e a fila do
  caixa, com o item indo e voltando, e **quatro cartões de
  letra** embaixo: um certo e três vizinhos. **O/P** e **A/Z**
  movem o cursor entre os cartões e **M** (ou fogo) confirma
  o pop. No joystick 1, as direções e o fogo fazem o mesmo.
- **Pilha (LIFO):** o último item que entrou é o primeiro a
  sair, e assim por diante, em ordem inversa. **Fila
  (FIFO):** o primeiro que entrou é o primeiro a sair, na
  mesma ordem da entrada. Esvazie a estrutura pop a pop.
- **Nível fácil:** só pilha, 4 itens, 30 s por estrutura.
  **Normal:** pilha ou fila, 5 itens, 25 s. **Difícil:**
  pilha ou fila, 6 itens, 20 s.
- Cada pop certo vale **20 + 10 por nível**; errar ou deixar
  o tempo acabar custa uma vida e mostra quem saía
  (“SAIA X!”).
- O **vírus** cruza o topo de tempos em tempos (aviso “VIRUS
  VEM!”); se chegar à fila antes de você esvaziar a
  estrutura, rouba **5 s** do relógio.
- **Cota:** 6 estruturas esvaziadas (padrão) ou 10. São 3
  vidas; na metade da cota ganha-se uma vida extra. Cumprir
  a cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, estruturas/cota e vidas, a ordem
  de entrada e o tempo com os pops (`TEMPO 25 POP 2/5`).

## Adaptações declaradas

- O utilitário original (sub-rotinas PUSH/POP de pilha e fila
  para programas BASIC) vira jogo de prever a ordem de saída:
  itens, desenhos e textos são próprios, em pt-BR sem
  acentos; as letras erradas dos cartões são geradas como
  vizinhas da certa. Do original vêm o tema e as regras LIFO
  da pilha e FIFO da fila.
- O vírus que rouba tempo, o relógio por estrutura, pontos,
  vidas, cota e bônus são acréscimos do padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/stacks-and-queues.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de
cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `stacks-and-queues.wav` / `stacks-and-queues.cas` | `stacks-and-queues-basic.wav` / `stacks-and-queues-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `stacks-and-queues-mono.wav` / `stacks-and-queues-mono.cas` | `stacks-and-queues-mono-basic.wav` / `stacks-and-queues-mono-basic.cas` |
| SG6 em blocos | `stacks-and-queues-sg6.wav` / `stacks-and-queues-sg6.cas` | `stacks-and-queues-sg6-basic.wav` / `stacks-and-queues-sg6-basic.cas` |

Na CG6, céu azul, torre e chão verdes, diagrama e fila
amarelos com detalhes vermelhos, vírus e cursor vermelhos.
Na RG6, desenhos pretos sobre fundo branco. Na SG6, os
mesmos elementos em blocos sobre fundo preto, com o placar
também em blocos e os cartões em fonte de blocos 3×5.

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
| `stacks-and-queues` | `$364B` |
| `stacks-and-queues-basic` | `$3829` |
| `stacks-and-queues-mono` | `$35DA` |
| `stacks-and-queues-mono-basic` | `$37B8` |
| `stacks-and-queues-sg6` | `$35DE` |
| `stacks-and-queues-sg6-basic` | `$37BC` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor/cartão certo, espera o vírus cruzar e roubar tempo,
  acerta pops e erra de propósito, esvazia estruturas até a
  cota de 6 pelo teclado, deixa o tempo esgotar, além de
  pausa, cota 10, nível difícil e derrota pelo joystick 1:
  - CG6: **99/99**;
  - RG6: **100/100** (checagem extra preto sobre branco);
  - SG6: **99/99**.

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
