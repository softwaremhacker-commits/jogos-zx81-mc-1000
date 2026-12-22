# The 'Flow Diagram' for Part B — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 501 da frente ZX 81 - MC 1000.
O fluxograma que abre a Parte B da desmontagem da ROM do ZX81 vira quiz: diante de uma pergunta sobre a seção, escolhe-se, entre quatro cartões, a resposta certa, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"The Toolmen Apprentice and the Rat"** (série Apprentice Rat). Não foi localizada edição ZX81/TS1000 confirmada desse título nas buscas — é conto/fábula clássica, sem jogo ZX81 localizado com esse título. Pela regra de troca da frente, ele foi substituído por um título ZX81 confirmado ainda não convertido:

- **The 'Flow Diagram' for Part B**, p. 1 da **Parte B (0F55H–1DFFH)**, de **The Complete Timex TS1000/Sinclair ZX81 ROM Disassembly**, de **Ian Logan** e **Frank O'Hara** (Melbourne House, **1982**): o sumário da Parte B lista o fluxograma na **p. 1**, **SCANNING** na p. 2, **LOOK-VARS** na p. 9, **STK-VAR** na p. 11, **LET** na p. 18, **DIM** na p. 22, **'utility subroutines'** na p. 24, **PRINT-FP** na p. 31, **CALCULATOR** na p. 49, o apêndice **BASIC programs for the main series** na p. 76 e o **Index** na p. 82;
- o sumário e o corpo da edição conferem: o sumário da Parte B abre com "The 'flow diagram for PART B'" na p. 1, e o corpo abre a Parte B com "THE 'FLOW DIAGRAM' FOR PART B of the 8K ROM Program", antes da seção SCANNING em 0F55. É material do ZX81/TS1000, não de Spectrum nem de ZX80.

Anti-duplicado: slug `the-flow-diagram-for-part-b`, título e fonte livro+ano+parte+página+seção foram conferidos no catálogo, em `repo/` e em todas as pastas `sequencia-*/`, incluindo variantes com e sem hífen (`flow-diagram-for-part-b`, `the-flow-diagram-part-b`, `flow-diagram-part-b`) e as pastas paralelas da sequência 501 — livres (distinto de The 'Flow Diagram' for Part A, já convertido na sequência 500, e das seções da Parte B já convertidas, como The 'Scanning' Subroutine, The 'Look-Vars' Subroutine e The 'Stk-Var' Subroutine). A pasta reservada `cogitado-toolmen-apprentice-rat/` foi renomeada para `the-flow-diagram-for-part-b/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica foi recriada a partir do título e da descrição pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil), **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda com as 7 perguntas e **ENTER** começa no teclado. Começar pelo joystick 1 também é possível — quem começa escolhe o controle, sem misturar.
- Cada rodada gira por uma das **7 perguntas**, em ciclo, tiradas da seção: **INICIO?** (a Parte B começa em 0F55), **FIM?** (termina em 1DFF), **FLUXO?** (fluxograma na p. 1), **SCANNING?** (p. 2), **LOOKVARS?** (p. 9), **CALC?** (CALCULATOR na p. 49) e **INDICE?** (p. 82).
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor `>` entre os **4 cartões** em 2×2, com a resposta embaralhada e distratores vizinhos da própria seção (0000/0F54/1E00, 0F54/1FFF/1D00, págs. 2/9/82, 1/9/11, 2/11/18, 31/76/82 e 76/49/31); **M** (ou fogo) confirma. Erro ou tempo esgotado custa uma vida, e a mensagem mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante, 10 por acerto da sequência e 50 extras nas perguntas de SCANNING e CALCULATOR. **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade da cota ganha-se uma vida extra. Cumprir a cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta ao título. **Q** é inerte no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha de informação mostra rodada, tempo e sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- A seção original é texto de referência da desmontagem da ROM; virou partida solo curta: quiz de 4 cartões sobre as 7 perguntas da seção The 'Flow Diagram' for Part B, com distratores vizinhos, níveis, tempo, vidas, cota, pontos e bônus do padrão da frente. Da seção vêm o tema, o título e os fatos (Parte B de 0F55 a 1DFF, fluxograma p. 1, SCANNING p. 2, LOOK-VARS p. 9, CALCULATOR p. 49, índice p. 82).
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/the-flow-diagram-for-part-b.c`) gera três versões, cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-flow-diagram-for-part-b.wav` / `.cas` | `the-flow-diagram-for-part-b-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-flow-diagram-for-part-b-mono.wav` / `.cas` | `the-flow-diagram-for-part-b-mono-basic.wav` / `.cas` |
| SG6 em blocos | `the-flow-diagram-for-part-b-sg6.wav` / `.cas` | `the-flow-diagram-for-part-b-sg6-basic.wav` / `.cas` |

Na CG6, fundo verde, textos amarelos e destaques vermelhos. Na RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos elementos em blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (pergunta, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `the-flow-diagram-for-part-b` | `$34B5` |
| `the-flow-diagram-for-part-b-basic` | `$3693` |
| `the-flow-diagram-for-part-b-mono` | `$34D8` |
| `the-flow-diagram-for-part-b-mono-basic` | `$36B6` |
| `the-flow-diagram-for-part-b-sg6` | `$3659` |
| `the-flow-diagram-for-part-b-sg6-basic` | `$3837` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`, `preview-mono.png`, `preview-sg6.png`, `preview-title.png`, `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a pergunta da memória, confere a resposta certa da seção, cartões distintos e resposta única, move o cursor 2×2 nos quatro sentidos, confirma o certo até fechar a cota de 6 pelo teclado e um acerto pelo joystick 1, além de Q inerte, pausa, cota 10 e derrota por erros:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre branco);
  - SG6: **93/93**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80; não prova carga de fita, som, teclado/joystick físicos nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos célula a célula, e o placar vai em blocos. O EMU1000 não renderiza SG6; para essa versão, use o MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
