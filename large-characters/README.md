# Large Characters — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 365 da frente ZX 81 - MC 1000. A gráfica recebe
pedidos de letreiro: uma palavra, um número de colunas e uma
altura. Ajuste o formato da impressora ZX — larga, alta, as
duas ou nenhuma — e imprima antes que o borrão de tinta
cruze a folha e roube seu tempo.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Dog and the
Rat”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Large Characters**, de **David Kelsall** (St. Albans),
  type-in ZX81 na seção **ZX81 Software** da revista
  ***ZX Computing***, edição de **verão de 1982** (nº 1),
  **página 107**;
- o corpo da edição confere a mecânica original: programas
  para imprimir caracteres **largos** e de **altura dupla**
  na impressora ZX, combináveis para produzir **16 letras
  grandes por linha**.

Anti-duplicado: slug `large-characters`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. **Character
Enlarger** (Sinclair Programs, julho de 1983, p. 36), já
convertido, é outro título, de outra fonte e outra mecânica
(ampliar um caractere na tela). Candidatos descartados:
Tourist Trap (o corpo do mesmo número prova que é programa
ZX80 4K, apesar do sumário), Four in a Row (colide com
Connect Four, já convertido), Micromouse (variante de Micro
Mouse, já convertido) e Shift (ZX80 no corpo da edição). A
pasta reservada `cogitado-dog-rat/` foi renomeada para
`large-characters/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do corpo da edição, com as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- Cada pedido mostra a **palavra** do letreiro e a ordem
  (ex.: `10 COL ALTA`): o letreiro deve ocupar aquele número
  de **colunas**, com a **altura** pedida. Colunas = letras
  × largura, então palavra de 5 letras em 10 colunas pede
  largura dupla. **O/P** e **A/Z** movem o cursor entre os
  quatro formatos — **NORMAL** (1X1), **LARGA** (2X1),
  **ALTA** (1X2) e **AMBAS** (2X2) — e **M** (ou fogo) imprime. No
  joystick 1, as direções e o fogo fazem o mesmo.
- A **prévia da letra A** no centro da cena muda com o
  formato sob o cursor: estreita ou larga, baixa ou alta,
  mostrando o efeito antes de imprimir. O rolo de papel fica
  à esquerda, a impressora à direita e a cabeça corre no
  topo da folha.
- **Nível fácil:** palavras de 4–5 letras, altura pedida por
  extenso (NORMAL/ALTA), 30 s por pedido. **Normal:**
  palavras de 6–7 letras, altura como ALT X1/X2, 25 s.
  **Difícil:** palavras de 7–9 letras, 20 s, e o centro da
  prévia pisca.
- Acertar vale **50 + 25 por nível + segundos restantes**;
  errar ou deixar o tempo acabar custa uma vida e mostra o
  formato certo (“ERA …”).
- O **borrão de tinta** cruza o topo de tempos em tempos
  (aviso “BORRAO VEM!”); se chegar à impressora antes da sua
  resposta, borra a folha e rouba **5 s** do relógio.
- **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; as linhas de
  informação mostram a palavra e a ordem do pedido.

## Adaptações declaradas

- O utilitário original virou jogo de pedidos de letreiro:
  palavras, colunas-alvo, relógio, borrão, pontos, vidas,
  cota e bônus são próprios, em pt-BR sem acentos. Do
  original vêm o tema — caracteres largos e de altura dupla
  na impressora ZX, combináveis, com o limite de 16 letras
  grandes por linha citado na ajuda — e o título.
- A prévia da letra A em quatro formatos é desenho próprio
  do conjunto, para mostrar larga/alta sem copiar arte.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/large-characters.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `large-characters.wav` / `large-characters.cas` | `large-characters-basic.wav` / `large-characters-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `large-characters-mono.wav` / `large-characters-mono.cas` | `large-characters-mono-basic.wav` / `large-characters-mono-basic.cas` |
| SG6 em blocos | `large-characters-sg6.wav` / `large-characters-sg6.cas` | `large-characters-sg6-basic.wav` / `large-characters-sg6-basic.cas` |

Na CG6, fundo azul, prévia e textos amarelos, borrão e cursor
vermelhos, rolo verde. Na RG6, desenhos pretos sobre fundo
branco. Na SG6, os mesmos elementos em blocos sobre fundo
preto, com o placar também em blocos e os cartões em fonte
de blocos 3×5.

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
| `large-characters` | `$3400` |
| `large-characters-basic` | `$35DE` |
| `large-characters-mono` | `$338F` |
| `large-characters-mono-basic` | `$356D` |
| `large-characters-sg6` | `$3393` |
| `large-characters-sg6-basic` | `$3571` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê o
  formato certo, move o cursor entre os cartões e imprime —
  fecha a cota de 6 acertos pelo teclado (com erro, metade
  com vida extra, borrão roubando tempo, tempo esgotado,
  pausa, cota 10 e nível difícil) e joga pelo joystick 1 até
  a derrota:
  - CG6: **103/103**;
  - RG6: **104/104** (checagem extra preto sobre branco);
  - SG6: **103/103**.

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
