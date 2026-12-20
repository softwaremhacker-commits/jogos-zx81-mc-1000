# Flipping a Coin — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 292 da frente ZX 81 - MC 1000. A moeda gira no
centro da mesa: preveja cara ou coroa antes do lance,
seguindo — ou desafiando — a dica do vento, e feche a cota
de acertos antes de perder as três vidas.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Lark Burying
Her Father”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Flipping a Coin**, de **Tim Hartnell**;
- publicado em ***Making the Most of Your ZX81*** (Reston,
  **1981**), **p. 18**: a simulação de jogar uma moeda, cara
  ou coroa, com a contagem dos resultados ao longo dos
  lances.

Anti-duplicado: slug `flipping-a-coin`, título e fonte
livro+ano+página foram conferidos no catálogo, em `repo/` e
em todas as pastas `sequencia-*/`, incluindo variantes de
grafia com e sem hífen — livres, sem jogo de moeda anterior
no conjunto. A pasta reservada
`the-lark-burying-her-father/` foi renomeada para
`flipping-a-coin/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir da descrição pública, com as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- A moeda grande gira no centro, entre as pilhas de moedas,
  com uma lâmpada passeando no topo e a mesa de feltro
  embaixo. **O** escolhe **CARA** (cartão da esquerda) e
  **P** escolhe **COROA** (cartão da direita); **M** (ou
  fogo) lança a moeda. No joystick 1, esquerda/direita e o
  fogo fazem o mesmo. A linha de dica mostra a escolha e o
  lado do vento (“COROA V:CARA”).
- O **vento** dá a dica do lado provável: no **fácil** ele
  acerta **3 em 4** lances e há **45 s** por lance; no
  **normal**, **2 em 3** e **30 s**; no **difícil**, **1 em
  2** — chute puro — e **20 s**. A seta do vento aponta o
  lado da dica na mesa.
- Acertar vale **50 + 25 por nível + 10 por acerto da
  sequência + segundos restantes**; a sequência de acertos
  seguidos (`SEQ` no placar) aumenta o bônus. O histórico
  dos últimos 10 lances fica na mesa, cara e coroa.
- Errar ou deixar o tempo esgotar custa uma vida e zera a
  sequência; a moeda pousa mostrando o resultado.
- **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas, a força do
  vento do nível e o tempo com a sequência (`TEMPO 44 SEQ3`).

## Adaptações declaradas

- Do original vêm o lance cara ou coroa e a contagem dos
  resultados (aqui o histórico dos últimos 10 lances na
  mesa).
- Prever o lado antes do lance, a dica do vento com força
  por nível, a moeda girando, os cartões CARA/COROA com
  moldura da escolha, pilhas de moedas, lâmpada, relógio
  por lance, sequência com bônus, pontos, vidas, cota e
  bônus são acréscimos do padrão da frente.
- Controles do MC-1000 (O/P, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/flipping-a-coin.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de
cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `flipping-a-coin.wav` / `flipping-a-coin.cas` | `flipping-a-coin-basic.wav` / `flipping-a-coin-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `flipping-a-coin-mono.wav` / `flipping-a-coin-mono.cas` | `flipping-a-coin-mono-basic.wav` / `flipping-a-coin-mono-basic.cas` |
| SG6 em blocos | `flipping-a-coin-sg6.wav` / `flipping-a-coin-sg6.cas` | `flipping-a-coin-sg6-basic.wav` / `flipping-a-coin-sg6-basic.cas` |

Na CG6, céu azul, moeda, pilhas e letras amarelas, coroa e
destaques vermelhos, feltro verde. Na RG6, moeda e mesa
pretas sobre fundo branco. Na SG6, os mesmos elementos em
blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena 20×10
  são redesenhadas; escrita na grade por `set_cell()` em
  passos simples, evitando o padrão `grid[y*20+x]` direto,
  que miscompila neste conjunto.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `flipping-a-coin` | `$3638` |
| `flipping-a-coin-basic` | `$3816` |
| `flipping-a-coin-mono` | `$35C4` |
| `flipping-a-coin-mono-basic` | `$37A2` |
| `flipping-a-coin-sg6` | `$31CC` |
| `flipping-a-coin-sg6-basic` | `$33AA` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  resultado e dica, erra um lance conferindo vida e evento,
  fecha a cota de 6 acertos pelo teclado (com vida extra na
  metade e histórico na mesa), deixa o tempo esgotar, além
  de pausa, cota 10, nível difícil e derrota pelo joystick 1:
  - CG6: **102/102**;
  - RG6: **103/103** (checagem extra preto sobre branco);
  - SG6: **102/102**.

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
