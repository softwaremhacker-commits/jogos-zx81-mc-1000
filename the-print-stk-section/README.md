# The 'PRINT-STK' Section — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 588 da frente ZX 81 - MC 1000.
O trecho da rotina do comando PRINT da ROM do ZX81 que
recolhe os detalhes de uma string da pilha da calculadora
vira quiz: diante de uma pergunta sobre o endereço de
início, a primeira chamada, o bit testado, o que se chama
para string, para onde a string salta, para onde o número
salta e em que parte do livro a seção fica, escolhe-se,
entre quatro cartões, a resposta certa, antes que o tempo
acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"Independencemen
Apprentice Rat"**. Não foi localizada edição ZX81/TS1000
confirmada desse título nas buscas — sem jogo ZX81
localizado com esse título. Pela regra de troca da
frente, ele foi substituído por um título ZX81
confirmado ainda não convertido:

- **The 'PRINT-STK' Section**, rótulo **PRINT-STK** em
  **0B55**, na rotina do comando **PRINT**, **Parte A
  (0000H–0F54H)** de **The Complete Timex
  TS1000/Sinclair ZX81 ROM Disassembly**, de **Ian Logan**
  e **Frank O'Hara** (Melbourne House, **1982**): no corpo
  da edição, PRINT-STK recolhe os detalhes de uma string
  da pilha da calculadora; chama **UNSTACK-2 (0AC5)**,
  testa `BIT 6,(FLAGS)`, chama **STK-FETCH (13F8)** se o
  bit é zero (string) e salta para **PR-STR-4 (0B6B)**;
  número salta para **PRINT-FP (15DB)**. É chamado de
  NOT-TAB (0B31), após SCANNING (0F55);
- o corpo da edição confere: é material do ZX81/TS1000,
  não de Spectrum nem de ZX80.

Anti-duplicado: slug `the-print-stk-section`, título e
fonte livro+ano+parte+seção (PRINT-STK, início 0B55,
Parte A, rotina do comando PRINT) foram conferidos nos
3 catálogos (`CATALOGO-ZX81.md`, `catalogo-faixa-b.md`,
`catalogo-faixa-c.md`), em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes com e sem hífen
(`print-stk`, `printstk`, `the-print-stk` — nenhuma
ocorrência) e as pastas paralelas das sequências 587 e
588 — livres. A pasta reservada
`cogitado-independencemen-apprentice-rat/` foi renomeada
para o slug final logo ao decidir o substituto, como
reserva imediata, e as pastas de `sequencia-587/` e
`sequencia-588/` foram reconferidas antes de finalizar,
sem slug igual de outro conversor.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda
  com as 7 perguntas e **ENTER** começa no teclado. Começar
  pelo joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- Cada rodada gira por uma das **7 perguntas**, em ciclo,
  tiradas da seção: **INICIO?** (começa em 0B55),
  **CHAMA PRIMEIRO?** (chama UNSTACK-2, cartão `UNSTK2`),
  **BIT6 DE?** (testa o bit 6 de FLAGS), **SE FOR STRING?**
  (chama STK-FETCH, cartão `STKFTC`), **STRING SALTA P/?**
  (salta para PR-STR-4, cartão `PR-STR4`), **NUMERO SALTA
  P/?** (salta para PRINT-FP, cartão `PRNT-FP`) e **NO
  LIVRO PARTE?** (Parte A, cartão `PT-A`).
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor
  `>` entre os **4 cartões** em 2×2, com a resposta
  embaralhada e distratores vizinhos da própria seção
  (0B31/0B64/0B84, STK-FETCH/PRINT-FP/SCANNING,
  PR-CC/ERR-NR/CDFLAG, PRINT-FP/TOKENS/FIELD,
  PR-STR-2/PR-ON/PR-END, STK-FETCH/PRINT-CH/PRINT-SP,
  Parte B/apêndice/índice); **M** (ou fogo) confirma. Erro
  ou tempo esgotado custa uma vida, e a mensagem mostra o
  valor certo.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e
  difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante e 10
  por acerto da sequência (mais 50 nas perguntas STRING e
  NUMERO). **Cota:** 6 acertos (padrão) ou 10. São 3 vidas;
  na metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha de
  informação mostra rodada, tempo e sequência
  (`ROD2 T17 SEQ1`).

## Adaptações declaradas

- A seção original é material de referência da desmontagem
  da ROM; virou partida solo curta: quiz de 4 cartões sobre
  as 7 perguntas da seção The 'PRINT-STK' Section, com
  distratores vizinhos, níveis, tempo, vidas, cota, pontos
  e bônus do padrão da frente. Da seção vêm o tema, o título
  e os fatos (início 0B55, UNSTACK-2 primeiro, bit 6 de
  FLAGS, STK-FETCH para string, salto para PR-STR-4,
  número para PRINT-FP, Parte A do livro). Os cartões
  abreviam UNSTACK-2, STK-FETCH, PR-STR-4, PRINT-FP,
  PRINT-CH, PRINT-SP e Parte A/B, para caberem na tela.
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/the-print-stk-section.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-print-stk-section.wav` / `.cas` | `the-print-stk-section-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-print-stk-section-mono.wav` / `.cas` | `the-print-stk-section-mono-basic.wav` / `.cas` |
| SG6 em blocos | `the-print-stk-section-sg6.wav` / `.cas` | `the-print-stk-section-sg6-basic.wav` / `.cas` |

Na CG6, fundo verde, textos amarelos e destaques vermelhos.
Na RG6, desenhos pretos sobre fundo branco. Na SG6, os
mesmos elementos em blocos sobre fundo preto, com o placar
também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (pergunta,
  cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `the-print-stk-section` | `$34FB` |
| `the-print-stk-section-basic` | `$36D9` |
| `the-print-stk-section-mono` | `$351E` |
| `the-print-stk-section-mono-basic` | `$36FC` |
| `the-print-stk-section-sg6` | `$369F` |
| `the-print-stk-section-sg6-basic` | `$387D` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a
  pergunta da memória, confere a resposta certa da seção,
  cartões distintos e resposta única, move o cursor 2×2 nos
  quatro sentidos, confirma o certo até fechar a cota de 6
  pelo teclado e um acerto pelo joystick 1, além de Q
  inerte, pausa, cota 10 e derrota por erros:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre branco);
  - SG6: **93/93**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos nem
  temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid ou
  hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
