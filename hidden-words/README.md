# Hidden Words — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 309 da frente ZX 81 - MC 1000. Caça-palavras de
animais: os nomes da lista estão escondidos na grade de
letras, em linha reta — horizontal, vertical ou diagonal,
nos dois sentidos. Marque o começo e o fim de cada um.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Lion and the
Dolphin”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Hidden Words**, de **Ian Stewart e Robin Jones**,
  type-in **ZX81**;
- livro ***Computer Puzzles for Spectrum & ZX81***
  (**Shiva Publishing, 1982**), capítulo **18**, página
  **54**;
- o sumário da edição confere o capítulo e a página; os
  capítulos 1 a 15 do mesmo livro já foram convertidos em
  sequências anteriores como outros jogos.

Anti-duplicado: slug `hidden-words`, título e fonte
livro+capítulo+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia `hiddenwords` e `hidden words` —
livres. A pasta reservada `the-lion-and-the-dolphin/` foi
renomeada para `hidden-words/` só após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 quadros), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- **O/P** e **A/Z** movem o cursor pela grade (no
  joystick 1, as quatro direções). **M** (ou fogo) marca
  o início da palavra; mova até a última letra e aperte
  **M** de novo para fechar a seleção. Apertar **M** na
  mesma casa cancela a marca.
- A seleção tem de ser uma **linha reta** — horizontal,
  vertical ou diagonal — e vale nos dois sentidos.
  Seleção torta é **recusada sem gastar** (“LINHA RETA!”);
  seleção reta que não é palavra da lista **gasta um
  erro** (“NAO E PALAVRA!”). Palavra achada fica marcada
  na grade e ganha um **+** na lista.
- O nível muda grade, palavras e limite de erros:
  **fácil 12×8, 4 palavras, 8 erros**; **normal 14×9, 5
  palavras, 10 erros**; **difícil 16×10, 6 palavras, 12
  erros**. Estourar o limite de erros custa uma vida e
  recomeça o quadro com palavras novas.
- Cada palavra vale **20 pontos por letra + 50**.
  Completar o quadro vale **300 pontos**, mais **10 por
  erro** que sobrou do limite.
- **Cota:** 2 quadros (padrão) ou 3. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, quadros/cota e vidas; as linhas
  de informação mostram a lista de palavras (com **+**
  nas achadas) e os erros usados/limite.

## Adaptações declaradas

- Cursor com marca de início/fim (M/fogo) é o padrão de
  controle da frente para grade; as palavras são animais
  em português, sorteados de um repertório de 18 nomes de
  4 a 6 letras, escondidos na horizontal, vertical e nas
  duas diagonais descendentes (a seleção aceita qualquer
  reta, nos dois sentidos, inclusive palavra formada por
  acaso nas letras de enchimento).
- Níveis com grade/palavras/limite de erros, cota de
  quadros, vidas, pontos e bônus são acréscimos do padrão
  da frente para partida solo curta. Do original vêm o
  caça-palavras e a lista de palavras escondidas.
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/hidden-words.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `hidden-words.wav` / `hidden-words.cas` | `hidden-words-basic.wav` / `hidden-words-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `hidden-words-mono.wav` / `hidden-words-mono.cas` | `hidden-words-mono-basic.wav` / `hidden-words-mono-basic.cas` |
| SG6 em blocos | `hidden-words-sg6.wav` / `hidden-words-sg6.cas` | `hidden-words-sg6-basic.wav` / `hidden-words-sg6-basic.cas` |

Na CG6, fundo azul, grade verde com letras amarelas,
palavra achada em vermelho, cursor amarelo e marca de
início azul. Na RG6, desenhos pretos sobre fundo branco,
com achadas e cursor invertidos. Na SG6, letras amarelas
em blocos sobre fundo preto, achadas em verde, cursor em
vermelho e marca em azul, com o placar também em blocos;
a lista de palavras vai em letras de bloco empacotadas,
mais apertadas que nas outras versões.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: mover o cursor, marcar e achar
  palavra redesenham só as casas envolvidas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `hidden-words` | `$3775` |
| `hidden-words-basic` | `$3953` |
| `hidden-words-mono` | `$3795` |
| `hidden-words-mono-basic` | `$3973` |
| `hidden-words-sg6` | `$3955` |
| `hidden-words-sg6-basic` | `$3B33` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  a grade e a posição das palavras e marca início/fim de
  cada uma — fecha a cota de 2 quadros pelo teclado no
  fácil e um quadro de 5 palavras pelo joystick 1 no
  normal, além de seleção torta recusada sem gastar,
  cancelar marca, seleção errada gastando erro, cursor
  inválido na borda, pausa, cota 3 e derrota estourando o
  limite de erros:
  - CG6: **96/96**;
  - RG6: **97/97** (checagem extra preto sobre branco);
  - SG6: **96/96**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos
  nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid
  ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
