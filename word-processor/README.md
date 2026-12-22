# Word Processor — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 323 da frente ZX 81 - MC 1000. A página está na
tela, o cursor anda sobre o texto e a impressora espera ao
lado — complete a frase com a palavra certa antes que o
revisor cruze o topo e roube seu tempo.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Ass and the
Dog”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um clássico ZX81
confirmado ainda não convertido:

- **Word Processor**, de **K. I. Moore**, type-in para
  **ZX81 16K** na revista ***Sinclair Programs***, edição de
  **julho/agosto de 1982**, **pp. 12–13**;
- o corpo da edição confere a plataforma e a mecânica: usar
  o ZX81 16K como processador de texto, digitar o texto
  direto na tela, mover a posição de impressão para qualquer
  ponto com as teclas de cursor, até 10 telas de texto
  guardadas e menu de listagem/impressão das telas.

Anti-duplicado: slug `word-processor`, título e fonte
(revista + edição + página) foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. Candidatos
descartados da mesma edição: Cover the Box (p. 42), por ser
variante do Shut the Box já convertido, e o “Fire Brigade”
do sumário (p. 28), que no corpo da edição é Memory/Fire
Escape, já convertido. A pasta reservada `cogitado-ass-dog/`
foi renomeada para `word-processor/` só após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da descrição pública, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 palavras), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- Cada rodada mostra a **página** no centro, com pilha de
  papel à esquerda, **impressora** à direita e o **cursor**
  andando sobre a página. No painel vai a **frase da tela**
  incompleta e, embaixo, **quatro cartões de palavra**: uma
  certa e três erradas. **O/P** e **A/Z** movem o cursor
  entre os cartões e **M** (ou fogo) confirma. No joystick 1,
  as direções e o fogo fazem o mesmo.
- **Nível fácil:** frases curtas (O PEIXE NADA NO …, A
  ABELHA FAZ …), 30 s por rodada. **Normal:** frases da tela
  um pouco maiores (O TREM ANDA NO …, O LIVRO TEM …), 25 s.
  **Difícil:** a **letra que falta** na palavra do documento
  (DOCU?ENTO, IMPRES?ORA), 20 s.
- Acertar vale **50 + 25 por nível + segundos restantes**;
  errar ou deixar o tempo acabar custa uma vida e mostra a
  palavra certa (“ERA …”).
- O **revisor** cruza o topo de tempos em tempos (aviso
  “REVISOR VEM!”); se chegar à impressora antes da sua
  resposta, rouba **5 s** do relógio.
- **Cota:** 6 palavras (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante — e o texto fica pronto.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o “baixo”
  do joystick 1.
- O placar mostra pontos, palavras/cota e vidas, a frase e o
  tempo com as páginas (`TEMPO 25 PAG 2`).

## Adaptações declaradas

- Frases, palavras e desenhos são próprios, em pt-BR sem
  acentos (6 por nível, 18 no total, cada uma com três
  opções erradas próprias). Do original vêm digitar o texto
  na tela, mover o cursor pela página, guardar várias telas
  (aqui, as páginas da cota) e imprimir no fim.
- Completar a frase escolhendo entre cartões, o revisor que
  rouba tempo, o relógio por rodada, pontos, vidas, cota e
  bônus são acréscimos do padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/word-processor.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `word-processor.wav` / `word-processor.cas` | `word-processor-basic.wav` / `word-processor-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `word-processor-mono.wav` / `word-processor-mono.cas` | `word-processor-mono-basic.wav` / `word-processor-mono-basic.cas` |
| SG6 em blocos | `word-processor-sg6.wav` / `word-processor-sg6.cas` | `word-processor-sg6-basic.wav` / `word-processor-sg6-basic.cas` |

Na CG6, fundo azul, página e impressora amarelas com linhas
de texto vermelhas, pilha de papel e mesa verdes, revisor e
cursor vermelhos. Na RG6, página branca com linhas pretas
sobre fundo branco. Na SG6, os mesmos elementos em blocos
sobre fundo preto, com o placar também em blocos e os cartões
em fonte de blocos 3×5.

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
| `word-processor` | `$3394` |
| `word-processor-basic` | `$3572` |
| `word-processor-mono` | `$3349` |
| `word-processor-mono-basic` | `$3527` |
| `word-processor-sg6` | `$3327` |
| `word-processor-sg6-basic` | `$3505` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor/cartão certo, espera o revisor cruzar e roubar tempo,
  acerta e erra de propósito, fecha a cota de 6 palavras pelo
  teclado, deixa o tempo esgotar, além de pausa, cota 10,
  nível difícil e derrota pelo joystick 1:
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
- Pasta completa com 40 itens.
