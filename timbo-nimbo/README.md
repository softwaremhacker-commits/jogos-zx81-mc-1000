# Timbo Nimbo — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 308 da frente ZX 81 - MC 1000. Uma bandeja de
bolinhos, você e o computador tirando de 1 a 3 por vez — e
quem tirar o último perde a rodada. Deixe resto 1, 5, 9 ou
13 e veja o computador tropeçar.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Lamb and the
Wolf”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido. O primeiro substituto
cogitado, Several Times Knightly, já estava com outro
conversor da sequência e foi abandonado; entrou:

- **Timbo Nimbo**, listagem **ZX81 1K** de **Tim Hartnell**;
- livro ***Getting Acquainted With Your ZX81*** (Creative
  Computing Press, **1982**; copyright UK 1981), página **46**;
- o corpo do livro confere a mecânica: é a versão simples,
  de 1K, do Bun Fight das páginas anteriores — pilha ímpar de
  bolinhos (15 a 23), cada um tira de 1 a 3 por vez (máximo
  fixo em 3), quem tira o último perde, e o computador é
  falível de propósito, para não vencer sempre.

Anti-duplicado: slug `timbo-nimbo`, título e fonte
livro+página foram conferidos no catálogo, em `repo/` e em
todas as pastas `sequencia-*/`, incluindo variantes de grafia
com e sem hífen — livres, e distinto do Nim de pilhas da
sequência 71 (aqui é uma pilha só, misère: o último perde).
A pasta reservada `the-lamb-and-the-wolf/` foi renomeada para
`timbo-nimbo/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir da descrição do livro, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 vitórias), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P** escolhe tirar **1, 2 ou 3** bolinhos (os que vão
  sair ficam destacados em vermelho na bandeja) e **M** (ou
  fogo) tira. O computador tira em seguida; os bolinhos que
  ele tirou viram pontinhos azuis por uma jogada.
- **Quem tira o último bolinho perde a rodada** e custa uma
  vida. A dica clássica: deixe resto **1, 5, 9 ou 13** para o
  computador.
- **Níveis:** fácil — pilha de 15/19 e computador aleatório;
  normal — pilha de 19/23 e computador falível (metade das
  vezes joga ao acaso); difícil — pilha de 19/23 e computador
  ótimo. A pilha cresce de 4 em 4 a cada duas rodadas.
- **Pontos:** 10 por bolinho tirado, 25 por deixar resto
  seguro (1/5/9/13) e 300 mais 5 por jogada restante do teto
  ao vencer a rodada. São 3 vidas; na metade da cota
  ganha-se uma vida extra. Cumprir a cota de 2 ou 3 vitórias
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, vitórias/cota e vidas; as linhas de
  informação mostram quantos restam, a escolha e a última
  jogada do computador.

## Adaptações declaradas

- Do original vêm a pilha ímpar de bolinhos, tirar de 1 a 3
  com máximo fixo, o último perde e o computador falível.
- Acréscimos do padrão da frente para partida solo curta:
  bandeja desenhada com destaque dos bolinhos que vão sair e
  fantasma da jogada do computador, níveis com pilha e
  habilidade do computador (no difícil ele é ótimo, sem a
  falibilidade do original), cota de 2/3 vitórias, vidas,
  pontos e bônus.
- Controles do MC-1000 (O/P, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/timbo-nimbo.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `timbo-nimbo.wav` / `timbo-nimbo.cas` | `timbo-nimbo-basic.wav` / `timbo-nimbo-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `timbo-nimbo-mono.wav` / `timbo-nimbo-mono.cas` | `timbo-nimbo-mono-basic.wav` / `timbo-nimbo-mono-basic.cas` |
| SG6 em blocos | `timbo-nimbo-sg6.wav` / `timbo-nimbo-sg6.cas` | `timbo-nimbo-sg6-basic.wav` / `timbo-nimbo-sg6-basic.cas` |

Na CG6, fundo azul, bandeja verde, bolinhos amarelos com
cereja vermelha, destacados vermelhos e fantasmas azuis. Na
RG6, bolinhos pretos sobre fundo branco e destacados brancos
com moldura. Na SG6, os mesmos elementos em blocos sobre
fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as casas da bandeja que mudam são
  redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `timbo-nimbo` | `$2D8E` |
| `timbo-nimbo-basic` | `$2F6C` |
| `timbo-nimbo-mono` | `$2E59` |
| `timbo-nimbo-mono-basic` | `$3037` |
| `timbo-nimbo-sg6` | `$2DF2` |
| `timbo-nimbo-sg6-basic` | `$2FD0` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto ótimo que
  deixa resto 1/5/9/13 — fecha a cota de 2 vitórias pelo
  teclado e uma rodada pelo joystick 1, além de escolha
  inválida, pausa, cota 3 e derrota tirando sempre 1 contra o
  computador ótimo do difícil:
  - CG6: **90/90**;
  - RG6: **91/91** (checagem extra preto sobre branco);
  - SG6: **90/90**.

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
