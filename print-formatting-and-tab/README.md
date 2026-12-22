# Print Formatting and Tab — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 445 da frente ZX 81 - MC 1000.
O TAB e a formatação do PRINT: coluna do
TAB, próxima coluna após o texto, início
pelo fim, distância entre colunas, colunas
inclusivas, total de palavras e pulo duplo.
O jogador escolhe a resposta certa entre
quatro cartões, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The
Amateurs Apprentice and the Rat”** (grafia sem
apóstrofo). Não foi localizada edição
ZX81/TS1000 confirmada desse título nas
buscas — é conto/fábula clássica. Pela regra
de troca da frente, ele foi substituído por
um título ZX81 confirmado ainda não
convertido:

- **Print Formatting and Tab**, seção da
  página **11** de **Mastering Your Timex
  Sinclair 1000 Personal Computer**, de **Tim
  Hartnell e Dilwyn Jones** (Bantam Books,
  **1983**), entre o capítulo 1 (“The Print
  Statement”, p. 7) e o capítulo 2 (“The Use
  of TAB”, p. 13);
- é a seção que apresenta a formatação do
  PRINT e o TAB do ZX81/TS1000 — não type-in
  só de Spectrum nem de ZX80.

Anti-duplicado: slug `print-formatting-and-tab`,
título e fonte livro+ano+página foram
conferidos no catálogo, em `repo/` e em todas
as pastas `sequencia-*/`, incluindo variantes
com e sem hífen — livres (`the-print-statement`
e `the-use-of-tab` são outros títulos e
páginas do mesmo livro).

Nenhuma ROM, código, arte ou listagem foi
copiada: a mecânica foi recriada a partir do
título e da descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (6 ou 10
  acertos), **H** abre a ajuda e **ENTER** começa
  no teclado. Começar pelo joystick 1 também é
  possível — quem começa escolhe o controle, sem
  misturar.
- Cada rodada gira por uma das **7 perguntas**,
  em ciclo, com valores sorteados e o enunciado
  no quadro (linhas 10–40): a coluna de
  `PRINT TAB A` (A); a próxima coluna após
  texto de B letras a partir de TAB A (A+B); a
  coluna inicial de texto de B letras que
  termina em A (A−B); a distância da coluna A
  até a B (B−A); as colunas de A até B
  inclusive (B−A+1); o total de A palavras de
  B letras (A×B); e a coluna após dois pulos
  de B a partir de TAB A (A+2B).
- **O/P/A/Z** (ou as direções do joystick 1)
  move o cursor `>` entre os **4 cartões** A–D
  em 2×2, com as respostas embaralhadas e
  distratores vizinhos (mais/menos 1, 2, 5 ou
  10); **M** (ou fogo) confirma. Erro ou tempo
  esgotado custa uma vida e mostra a resposta
  certa.
- **Nível:** fácil dá 20 s por rodada, normal
  15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50
  extras nas perguntas “colunas” e “pulo”.
  **Cota:** 6 acertos (padrão) ou 10. São 3
  vidas; na metade da cota ganha-se uma vida
  extra. Cumprir a cota dá bônus de 300 mais
  100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R**
  recomeça, **T** volta ao título. **Q** é inerte
  no teclado, pois é o “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas;
  a linha de informação mostra rodada, tempo e
  sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- A seção original ensina a formatação do
  PRINT e o TAB; virou partida solo curta: quiz
  de 4 cartões sobre coluna do TAB, próxima
  coluna, início pelo fim, distância, colunas
  inclusivas, total de palavras e pulo duplo, 7
  perguntas girando com valores sorteados,
  distratores, níveis, tempo, vidas, cota,
  pontos e bônus são acréscimos do padrão da
  frente. Da seção vêm o tema e as colunas da
  linha de 32 caracteres.
- Controles do MC-1000 (O/P/A/Z e M, ou
  joystick 1).
- Textos em português, sem acentos, como no
  padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/print-formatting-and-tab.c`)
gera três versões, cada uma com fita
gaming/TLOAD e reserva BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS, com `.bin`/`.map` de
cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `print-formatting-and-tab.wav` / `.cas` | `print-formatting-and-tab-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `print-formatting-and-tab-mono.wav` / `.cas` | `print-formatting-and-tab-mono-basic.wav` / `.cas` |
| SG6 em blocos | `print-formatting-and-tab-sg6.wav` / `.cas` | `print-formatting-and-tab-sg6-basic.wav` / `.cas` |

Na CG6, fundo azul, textos amarelos e destaques
vermelhos. Na RG6, desenhos pretos sobre fundo
branco. Na SG6, os mesmos elementos em blocos
sobre fundo preto, com o placar também em
blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway,
  `-Cz--audio -Cz--fast`; modo de jogo (gaming
  mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas
  (quadro, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no
  `build.sh`:

| Build | BSS_END |
|---|---|
| `print-formatting-and-tab` | `$3434` |
| `print-formatting-and-tab-basic` | `$3612` |
| `print-formatting-and-tab-mono` | `$3457` |
| `print-formatting-and-tab-mono-basic` | `$3635` |
| `print-formatting-and-tab-sg6` | `$35D8` |
| `print-formatting-and-tab-sg6-basic` | `$37B6` |

## Previews e testes

- 6 previews conferidos visualmente:
  `preview.png`, `preview-mono.png`,
  `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com
  piloto que lê a forma e os valores A e B,
  recalcula a resposta certa, confere distratores
  distintos e na faixa, move o cursor 2×2 nos
  quatro sentidos, confirma o certo até fechar a
  cota de 6 pelo teclado e um acerto pelo
  joystick 1, além de Q inerte, pausa, cota 10 e
  derrota por erros:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre
    branco);
  - SG6: **93/93**.

## Ressalvas

- O smoke prova comportamento e desenho em
  simulação Z80; não prova carga de fita, som,
  teclado/joystick físicos nem temporização em
  hardware real.
- A SG6 é tela cheia em blocos: não mistura
  texto e blocos célula a célula, e o placar vai
  em blocos. O EMU1000 não renderiza SG6; para
  essa versão, use o MAME/MAME4droid ou hardware
  compatível.
- As fitas usam `-Cz--fast`; em hardware real
  pode ser necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
