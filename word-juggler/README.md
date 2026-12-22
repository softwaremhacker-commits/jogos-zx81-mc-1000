# Word Juggler — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 349 da frente ZX 81 - MC 1000. No editor de
texto, a palavra do parágrafo vem com as letras trocadas
— malabarismo de letras — e você precisa achar a palavra
certa entre quatro cartões, usando a pista da frase,
antes de a impressora imprimir.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Hen and the
Egg”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
clássico ZX81 confirmado ainda não convertido:

- **Word Juggler**, de **Randle Hurley**, programa ZX81
  16K do capítulo 4 (**p. 39**) de ***The Sinclair ZX81 —
  Programming for Real Applications***, **Macmillan,
  1981**;
- o capítulo apresenta o processador de texto de
  parágrafos do ZX81 (32 caracteres por linha, cursor,
  apagar/inserir/corrigir) com a calculadora de idade de
  leitura como acessório; resenhas da época confirmam os
  programas do livro para ZX81 com 16K — não é Spectrum
  nem ZX80.

Anti-duplicado: slug `word-juggler`, título e fonte
(livro+ano+página) foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. **VAT** e
**Calculating VAT** são outros títulos e não foram
usados. A pasta reservada `cogitado-hen-egg/` foi
renomeada para `word-juggler/` só após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública do programa, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 acertos), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- Cada rodada mostra a **pista da frase** (“NADA NA
  LAGOA”), a **palavra embaralhada** grande no centro
  (“PAOT”), a **idade de leitura** da palavra e **quatro
  cartões**: a palavra certa e três com outras trocas de
  letras. **O/P** e **A/Z** movem o cursor entre os
  cartões e **M** (ou fogo) confirma. No joystick 1, as
  direções e o fogo fazem o mesmo.
- **Nível fácil:** palavras de 4 letras, 30 s por
  palavra. **Normal:** 5 letras, 25 s. **Difícil:** 6
  letras, 20 s. A idade de leitura sobe com o tamanho da
  palavra e o nível.
- Acertar vale **50 + 25 por nível + segundos restantes**;
  errar ou deixar o tempo acabar custa uma vida e mostra
  a palavra certa (“ERA …”).
- O **cabeçote da impressora** cruza o topo de tempos em
  tempos (aviso “CABECOTE VEM!”); se chegar à impressora
  antes da sua resposta, rouba **5 s** do relógio.
- **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas, a pista
  da frase e o tempo com a idade de leitura (`TEMPO 25
  IDADE 10`).

## Adaptações declaradas

- Do original vêm o título, o editor de parágrafos com
  cursor e a idade de leitura. O processador de texto
  virou jogo de revisão: a palavra com letras trocadas, a
  pista da frase, os quatro cartões (erradas são outras
  trocas de letras da palavra certa), os três níveis por
  tamanho de palavra, o cabeçote que rouba tempo, o
  relógio por palavra, pontos, vidas, cota e bônus são
  acréscimos do padrão da frente. As palavras e pistas
  são novas, em português.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/word-juggler.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `word-juggler.wav` / `word-juggler.cas` | `word-juggler-basic.wav` / `word-juggler-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `word-juggler-mono.wav` / `word-juggler-mono.cas` | `word-juggler-mono-basic.wav` / `word-juggler-mono-basic.cas` |
| SG6 em blocos | `word-juggler-sg6.wav` / `word-juggler-sg6.cas` | `word-juggler-sg6-basic.wav` / `word-juggler-sg6-basic.cas` |

Na CG6, sala azul, estante de livros colorida, impressora
e textos amarelos, cursor e destaques vermelhos, mesa
verde. Na RG6, desenhos pretos sobre fundo branco. Na
SG6, os mesmos elementos em blocos sobre fundo preto, com
o placar também em blocos e os cartões em fonte de blocos
3×5; na SG6 a pista, o tempo e a idade vão nas linhas de
informação em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena
  20×10 são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `word-juggler` | `$3904` |
| `word-juggler-basic` | `$3AE2` |
| `word-juggler-mono` | `$3896` |
| `word-juggler-mono-basic` | `$3A74` |
| `word-juggler-sg6` | `$380E` |
| `word-juggler-sg6-basic` | `$39EC` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor/cartão certo, espera o cabeçote cruzar e roubar
  tempo, acerta e erra de propósito, fecha a cota de 6
  acertos pelo teclado, deixa o tempo esgotar, além de
  pausa, cota 10, nível difícil e derrota pelo joystick
  1:
  - CG6: **101/101**;
  - RG6: **102/102** (checagem extra preto sobre branco);
  - SG6: **101/101**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos
  nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e
  blocos célula a célula, e o placar vai em blocos. O
  EMU1000 não renderiza SG6; para essa versão, use o
  MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
