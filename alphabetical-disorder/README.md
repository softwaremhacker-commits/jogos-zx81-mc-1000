# Alphabetical Disorder — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 302 da frente ZX 81 - MC 1000. As letras de A a X
foram embaralhadas numa grade 5×5 com um espaço vazio:
deslize as letras vizinhas para o vazio até repor a ordem
alfabética por colunas, antes que os movimentos acabem.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Dolphin and
the Monkey”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula, a mesma
de “The Monkey and the Dolphin”, já substituída antes nesta
frente. Pela regra de troca, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Alphabetical Disorder**, programa 2 do livro
  ***Computer Puzzles for Spectrum & ZX81***, de
  **Ian Stewart e Robin Jones**, Shiva Publishing, **1982**,
  página **10**;
- o corpo do livro confere a mecânica: o alfabeto sem Y e Z
  começa arranjado por colunas na grade 5×5
  (A F K P U / B G L Q V / C H M R W / D I N S X /
  E J O T e o vazio), o programa embaralha tudo e o jogador
  repõe a ordem movendo para o espaço vazio qualquer letra
  vizinha, com as teclas de seta 5/6/7/8; a versão do livro
  é para ZX81 com pelo menos 4K de RAM (a do Spectrum é
  modificação dela).

Anti-duplicado: slug `alphabetical-disorder`, título e fonte
livro+ano+página foram conferidos no catálogo, em `repo/` e
em todas as pastas `sequencia-*/`, incluindo variantes de
grafia com e sem hífen — livres (o capítulo 1 do mesmo
livro, The Wolf, the Goat and the Cabbage, já foi convertido
de outra página; Alphabet Game, Alphabet Timer, Alphabet
Chart e Alphabet Invaders são outros jogos, de outras
fontes). A pasta reservada `the-dolphin-and-the-monkey/` foi
renomeada para `alphabetical-disorder/` só após confirmar
que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo do livro, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 quadros), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P** move o vazio para a esquerda/direita e **A/Z**
  para cima/baixo — a letra vizinha desliza para o vazio,
  como as setas do original. No joystick 1, as direções
  fazem o mesmo. **M** (ou fogo) mostra quantas letras já
  estão no lugar.
- A ordem certa é **por colunas**: A–E na primeira coluna,
  F–J na segunda, K–O na terceira, P–T na quarta e U–X com
  o vazio no canto inferior direito. Letra no lugar fica
  verde (branca na RG6); as linhas de informação mostram
  as certas (`CERTAS 21/24`) e os movimentos
  (`MOV 4/60 T1`).
- **Nível:** o embaralho é feito com 12/24/40 movimentos do
  vazio e o limite para resolver é de 60/100/150
  movimentos (fácil/normal/difícil). Estourar o limite
  custa uma vida e embaralha um quadro novo.
- **Pontos:** cada letra que entra no lugar pela primeira
  vez vale 10; fechar o quadro vale 300 mais 5 por
  movimento restante.
- **Cota:** 2 quadros (padrão) ou 3. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, quadros/cota e vidas.

## Adaptações declaradas

- O embaralho do original virou um número de movimentos do
  vazio conforme o nível (12/24/40), o que garante quadro
  sempre solucionável; limite de movimentos, níveis, cota
  de quadros, vidas, pontos, bônus e a tecla de mostrar as
  certas são acréscimos do padrão da frente para partida
  solo curta. Do original vêm a grade 5×5, as letras A–X
  sem Y/Z, a ordem por colunas, o vazio e o deslize da
  letra vizinha.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1) no lugar
  das setas 5/6/7/8 do ZX81.
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/alphabetical-disorder.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `alphabetical-disorder.wav` / `.cas` | `alphabetical-disorder-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `alphabetical-disorder-mono.wav` / `.cas` | `alphabetical-disorder-mono-basic.wav` / `.cas` |
| SG6 em blocos | `alphabetical-disorder-sg6.wav` / `.cas` | `alphabetical-disorder-sg6-basic.wav` / `.cas` |

Na CG6, fundo azul, letras fora do lugar em peças amarelas
com letra azul, letras certas em peças verdes com letra
amarela e vazio emoldurado. Na RG6, peças pretas com letra
branca, certas brancas com letra preta, sobre fundo branco.
Na SG6, os mesmos elementos em blocos sobre fundo preto,
com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as duas células do deslize são
  redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `alphabetical-disorder` | `$2BE7` |
| `alphabetical-disorder-basic` | `$2DC5` |
| `alphabetical-disorder-mono` | `$2C09` |
| `alphabetical-disorder-mono-basic` | `$2DE7` |
| `alphabetical-disorder-sg6` | `$2CFD` |
| `alphabetical-disorder-sg6-basic` | `$2EDB` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  o quadro e resolve o quebra-cabeça por busca A* até a
  ordem por colunas — fecha a cota de 2 quadros pelo
  teclado, um quadro normal e um fácil pelo joystick 1,
  além de dica das certas, Q inerte, pausa, cota 3 e
  derrota por limite de movimentos:
  - CG6: **89/89**;
  - RG6: **90/90** (checagem extra preto sobre branco);
  - SG6: **89/89**.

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
