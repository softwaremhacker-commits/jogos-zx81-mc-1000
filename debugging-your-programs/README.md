# Debugging Your Programs — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 398 da frente ZX 81 - MC 1000. Uma listagem de
quatro linhas, uma delas com o bug — e o jogador lê o
programa, segue a dica do código de erro e aponta a linha
culpada entre quatro cartões antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Shipwright
and the Rat”** (conto/fábula clássica). Não foi localizada
edição ZX81/TS1000 confirmada desse título — só o conto.
Pela regra de troca da frente, ele foi substituído por um
programa ZX81 confirmado ainda não convertido:

- **Debugging Your Programs**, capítulo 30 de **Robin
  Norman**, no livro **ZX81 BASIC Book** (Newnes,
  **1982**), páginas **108–110**;
- o corpo da edição confere a mecânica: erros de sintaxe
  (aspas ou parênteses faltando, mistura de variável de
  texto e número) são barrados pelo cursor S e a linha nem
  entra; erros que param o programa geram código de
  relatório com a linha — **2/n** variável não definida
  (definir com `LET`, `INPUT`, `FOR` ou `DIM`), **4/n**
  sem memória (cortar variáveis, encurtar textos, tirar
  `REM`, usar laços e sub-rotinas, reduzir a tela) e
  **5/n** tela cheia (`CONT` continua; no longo prazo,
  pausa com `CLS` ou `SCROLL`); erros que não param
  imprimem lixo — conferir com dados de resposta
  conhecida, calculadora, pontuação das tabelas,
  condicionais dos dois lados, laços com fluxograma,
  `PRINT` temporários e `STOP` para quebrar o programa.

Anti-duplicado: slug `debugging-your-programs`, título e
fonte livro+páginas foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes sem hífen, com espaço e tudo junto — livres
(*Micro-Mouse Goes Debugging*, de outra fonte, é jogo
distinto já convertido). As irmãs da 398 reivindicaram em
paralelo `graphics-ride-again`, `playing-with-strings` e
`decision-maker-mark-ii`, sem colisão com este; os dois
primeiros foram descartados aqui justamente por já
estarem reivindicados. A pasta reservada
`cogitado-shipwright-rat/` foi renomeada para
`debugging-your-programs/` só após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 bugs), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- Cada rodada gira por um dos **7 temas** do capítulo, em
  ciclo, com a dica no topo e a listagem de 4 linhas
  (10–40), uma delas com o bug em posição sorteada:
  **código 2** (`PRINT C` sem definir C), **sintaxe**
  (`LET A==5`), **código 5** (`PRINT I` no laço sem
  `CLS`), **código 4** (`REM` gastando memória), **lógica**
  (`LET B=A*0` quando B devia somar), **pontuação**
  (`PRINT A B` sem vírgula) e **NEXT errado** (`NEXT J`
  para o `FOR I`).
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor
  `>` entre os **4 cartões** A–D em 2×2, com os números de
  linha 10/20/30/40 embaralhados; **M** (ou fogo) confirma.
  Erro ou tempo esgotado custa uma vida e mostra a linha
  certa.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e
  difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante, 10
  por acerto da sequência e 50 extras nos temas código 5
  e código 4. **Cota:** 6 bugs (padrão) ou 10. São 3
  vidas; na metade da cota ganha-se uma vida extra.
  Cumprir a cota dá bônus de 300 mais 100 por vida
  restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, bugs/cota e vidas; a linha de
  informação mostra rodada, tempo e sequência
  (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O capítulo do livro é um guia de depuração do ZX81
  BASIC; virou partida solo curta: listagem de 4 linhas
  com um bug, 7 temas girando, posição do bug sorteada,
  cartões com os números de linha, níveis, tempo, vidas,
  cota, pontos e bônus são acréscimos do padrão da
  frente. Do original vêm o cursor de sintaxe, os códigos
  2/4/5 com a linha do erro, o `REM` que gasta memória, a
  pontuação das tabelas e o acompanhamento dos laços. As
  linhas de exemplo são novas e curtas para caber na tela.
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/debugging-your-programs.c`) gera
três versões, cada uma com fita gaming/TLOAD e reserva
BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com
`.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `debugging-your-programs.wav` / `debugging-your-programs.cas` | `debugging-your-programs-basic.wav` / `debugging-your-programs-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `debugging-your-programs-mono.wav` / `debugging-your-programs-mono.cas` | `debugging-your-programs-mono-basic.wav` / `debugging-your-programs-mono-basic.cas` |
| SG6 em blocos | `debugging-your-programs-sg6.wav` / `debugging-your-programs-sg6.cas` | `debugging-your-programs-sg6-basic.wav` / `debugging-your-programs-sg6-basic.cas` |

Na CG6, fundo azul, textos amarelos e destaques vermelhos.
Na RG6, desenhos pretos sobre fundo branco. Na SG6, os
mesmos elementos em blocos sobre fundo preto, com o placar
também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (dica,
  listagem, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `debugging-your-programs` | `$2EEA` |
| `debugging-your-programs-basic` | `$30C8` |
| `debugging-your-programs-mono` | `$2F0D` |
| `debugging-your-programs-mono-basic` | `$30EB` |
| `debugging-your-programs-sg6` | `$3016` |
| `debugging-your-programs-sg6-basic` | `$31F4` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  tema e posição do bug, confere que o cartão certo é o
  número da linha do bug, move o cursor 2×2 nos quatro
  sentidos, confirma a linha certa até fechar a cota de 6
  pelo teclado e um acerto pelo joystick 1, além de Q
  inerte, pausa, cota 10 e derrota por erros:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre branco);
  - SG6: **93/93**.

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
