# Battleship Solitaire — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 310 da frente ZX 81 - MC 1000. Batalha naval
solitária: quatro navios escondidos no oceano 10×10 e
só você atira, em salvas. Os acertos de cada navio só
são revelados no fim da salva — e salva sem acerto
custa um tiro das próximas.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Lion and
the Shepherd”** (fábula de Esopo). Não foi localizada
edição ZX81/TS1000 confirmada desse título — só a
fábula. Pela regra de troca da frente, ele foi
substituído por um type-in confirmado ainda não
convertido:

- **Battleship Solitaire**, de **Bob Dusenberry**,
  type-in de 1K;
- revista ***SYNC***, **vol. 2, nº 1, janeiro/fevereiro
  de 1982**, página **34** (revista do ZX80/ZX81; o
  sumário e o corpo da edição conferem título, autor e
  página).

Anti-duplicado: slug `battleship-solitaire`, título e
fonte revista+edição+página foram conferidos no
catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes
`battleshipsolitaire` e `battle-ship-solitaire` —
livres. O **Battleships** já convertido é outro jogo
(dois lados). A pasta reservada
`the-lion-and-the-shepherd/` foi renomeada para
`battleship-solitaire/` só após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (2 ou 3 frotas), **H**
  abre a ajuda e **ENTER** começa no teclado. Começar
  pelo joystick 1 também é possível — quem começa
  escolhe o controle, sem misturar.
- **O/P** e **A/Z** movem o cursor pelo oceano (no
  joystick 1, as quatro direções). **M** (ou fogo)
  atira na casa do cursor. O tiro fica pendente (**?**)
  até a salva fechar.
- São **4 navios de 4 casas**, na horizontal, vertical
  ou em qualquer diagonal. Como no original de 1K,
  eles podem **encostar, cruzar e até sobrepor** casas
  — um tiro numa casa compartilhada acerta os dois
  navios.
- A salva tem **6 tiros no fácil, 5 no normal** (o
  tamanho do original) **e 4 no difícil**. Só no fim
  da salva os tiros são revelados (**X** acerto, **-**
  erro) e a linha **A/B/C/D** mostra os acertos
  acumulados de cada navio (4/4 = afundado).
- **Salva sem nenhum acerto reduz a salva em 1 tiro**,
  para o resto da frota. Se a salva zerar antes de
  afundar os quatro navios, perde-se uma vida e a
  frota é revelada (**N** nas casas não acertadas).
- Tiro em casa já atirada é **recusado sem gastar**
  (“JA ATIROU AI!”) — o original não detectava a
  repetição e contava o acerto de novo.
- Cada segmento acertado vale **50 pontos** e cada
  navio afundado, **200**. Afundar a frota vale **300**,
  mais **25 por tiro** que a salva ainda tinha.
- **Cota:** 2 frotas (padrão) ou 3. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a
  cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado,
  pois é o “baixo” do joystick 1.
- O placar mostra pontos, frotas/cota e vidas; as
  linhas de informação mostram acertos A–D, tiros da
  salva e navios afundados.

## Adaptações declaradas

- Do original vêm o oceano 10×10, os 4 navios de 4
  casas com diagonais e sobreposição, o jogador
  atirando sozinho em salvas de 5, os acertos por
  navio revelados só no fim da salva, a penalidade de
  um tiro por salva sem acerto e a revelação da frota
  no fim.
- O original era jogado com papel e lápis ao lado para
  anotar os tiros; aqui o oceano na tela marca tiros
  pendentes, acertos e erros, e o tiro repetido é
  recusado sem gastar em vez de contar acerto falso.
- Níveis com salva de 6/5/4 (o original sugeria mudar
  o tamanho da salva para mudar a dificuldade), cota
  de frotas, vidas, pontos e bônus são acréscimos do
  padrão da frente para partida solo curta.
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/battleship-solitaire.c`) gera
três versões, cada uma com fita gaming/TLOAD e reserva
BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com
`.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `battleship-solitaire.wav` / `battleship-solitaire.cas` | `battleship-solitaire-basic.wav` / `battleship-solitaire-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `battleship-solitaire-mono.wav` / `battleship-solitaire-mono.cas` | `battleship-solitaire-mono-basic.wav` / `battleship-solitaire-mono-basic.cas` |
| SG6 em blocos | `battleship-solitaire-sg6.wav` / `battleship-solitaire-sg6.cas` | `battleship-solitaire-sg6-basic.wav` / `battleship-solitaire-sg6-basic.cas` |

Na CG6, oceano azul com pontos verdes, acerto em
vermelho, tiro pendente verde e cursor amarelo. Na
RG6, desenhos pretos sobre fundo branco, com acertos
e cursor invertidos. Na SG6, oceano em blocos azuis
sobre fundo preto, acertos em vermelho, pendente em
amarelo e cursor em verde, com o placar também em
blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: mover o cursor e atirar
  redesenham só as casas envolvidas; o oceano inteiro
  só é redesenhado no fim da salva e na revelação.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `battleship-solitaire` | `$3313` |
| `battleship-solitaire-basic` | `$34F1` |
| `battleship-solitaire-mono` | `$3333` |
| `battleship-solitaire-mono-basic` | `$3511` |
| `battleship-solitaire-sg6` | `$34F7` |
| `battleship-solitaire-sg6-basic` | `$36D5` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  lê a posição dos navios e atira salva a salva — fecha
  a cota de 2 frotas pelo teclado no fácil e uma frota
  pelo joystick 1 no normal, além de tiro pendente sem
  revelar acerto, tiro repetido recusado, salva sem
  acerto perdendo um tiro, cursor inválido na borda,
  pausa, cota 3, salva 4 do difícil e derrota atirando
  só na água até zerar as vidas:
  - CG6: **98/98**;
  - RG6: **99/99** (checagem extra preto sobre branco);
  - SG6: **98/98**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação
  Z80; não prova carga de fita, som, teclado/joystick
  físicos nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e
  blocos célula a célula, e o placar vai em blocos. O
  EMU1000 não renderiza SG6; para essa versão, use o
  MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
