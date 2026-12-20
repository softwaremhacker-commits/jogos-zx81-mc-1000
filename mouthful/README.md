# Mouthful — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 287 da frente ZX 81 - MC 1000. A boca abre palavra
a palavra enquanto você monta a frase da categoria pedida —
manchete, ordem, frase, sabedoria ou bobagem — e o editor
cruza o topo para roubar seu tempo.

## Origem e troca declarada

O cogitado reservado da sequência era **"The Frog and the
Rat"** (fábula clássica). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um clássico ZX81
confirmado ainda não convertido:

- **A Mouthful for Every Occasion** (**Mouthful**), de
  **Don Day**, type-in para **ZX80/ZX81/TS1000**;
- publicado em ***SYNC***, vol. 2 nº 5, **setembro/outubro
  de 1982**, pp. **85-87**;
- a descrição pública confere a mecânica: programa simples
  de manipulação de texto, baseado no jogo antigo de sortear
  palavras de listas, para chamar ao toque de uma tecla
  manchetes sensacionais, ordens enérgicas, frases
  caprichosas, sabedoria antiga e bobagens irrelevantes.

Anti-duplicado: slug `mouthful`, título e fonte foram
conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes com e sem hífen — livres.
Candidatos descartados: **Climber** (Sinclair Programs, maio
de 1983, p. 29) já convertido como `climber-zx81`, e
**BOLEX** (SYNC, vol. 2 nº 5), de lei de Ohm, já coberta por
**Physics**. A pasta reservada `the-frog-and-the-rat/` foi
renomeada para `mouthful/` só após confirmar que o destino
não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir da descrição pública, com as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 frases), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1 também
  é possível — quem começa escolhe o controle, sem misturar.
- Cada rodada pede uma **categoria** (MANCHETE, ORDEM, FRASE,
  SABEDORIA ou BOBAGEM) e mostra a frase montada até aqui com
  um **?** na próxima palavra, além de **quatro cartões de
  palavra** embaixo: uma certa e três tiradas de outras frases
  na mesma posição. **O/P** e **A/Z** movem o cursor entre os
  cartões e **M** (ou fogo) confirma. No joystick 1, as
  direções e o fogo fazem o mesmo. A boca no centro abre um
  pouco mais a cada palavra certa, entre a pilha de jornais e
  o lápis do editor, com o balão de fala passeando no topo.
- **Nível fácil:** a primeira palavra já vem dada, 30 s por
  frase. **Normal:** categoria visível e frase inteira para
  montar, 25 s. **Difícil:** categoria oculta ("CATEGORIA ?"),
  20 s.
- Palavra certa vale **20**; fechar a frase vale **50 + 25
  por nível + segundos restantes**. Errar ou deixar o tempo
  acabar custa uma vida e mostra a palavra certa ("ERA …").
- O **editor** cruza o topo de tempos em tempos (aviso
  "EDITOR VEM!"); se chegar ao outro lado antes da frase
  fechar, rouba **5 s** do relógio.
- **Cota:** 6 frases (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o "baixo"
  do joystick 1.
- O placar mostra pontos, frases/cota e vidas, a categoria e
  o tempo restante, e a frase em construção.

## Adaptações declaradas

- As 18 frases e palavras são próprias, em pt-BR sem acentos
  (3 palavras por frase, nas cinco categorias do original);
  os cartões errados são palavras de outras frases na mesma
  posição. Do original vêm as cinco categorias e a ideia de
  sortear palavras de listas para montar o texto — aqui,
  virada em escolha da próxima palavra, com a boca abrindo a
  cada acerto.
- O editor que rouba tempo, o relógio por frase, pontos,
  vidas, cota e bônus são acréscimos do padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/mouthful.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `mouthful.wav` / `mouthful.cas` | `mouthful-basic.wav` / `mouthful-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `mouthful-mono.wav` / `mouthful-mono.cas` | `mouthful-mono-basic.wav` / `mouthful-mono-basic.cas` |
| SG6 em blocos | `mouthful-sg6.wav` / `mouthful-sg6.cas` | `mouthful-sg6-basic.wav` / `mouthful-sg6-basic.cas` |

Na CG6, fundo azul, boca e editor vermelhos, jornais e
cartões amarelos, mesa verde. Na RG6, desenhos pretos sobre
fundo branco. Na SG6, os mesmos elementos em blocos sobre
fundo preto, com o placar também em blocos e os cartões em
fonte de blocos 3×5.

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
| `mouthful` | `$373B` |
| `mouthful-basic` | `$3919` |
| `mouthful-mono` | `$36CA` |
| `mouthful-mono-basic` | `$38A8` |
| `mouthful-sg6` | `$36CE` |
| `mouthful-sg6-basic` | `$38AC` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor/cartão certo, monta as frases palavra a palavra,
  espera o editor cruzar e roubar tempo, acerta e erra de
  propósito, fecha a cota de 6 frases pelo teclado, deixa o
  tempo esgotar, além de pausa, cota 10, nível difícil e
  derrota pelo joystick 1:
  - CG6: **100/100**;
  - RG6: **101/101** (checagem extra preto sobre branco);
  - SG6: **100/100**.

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
