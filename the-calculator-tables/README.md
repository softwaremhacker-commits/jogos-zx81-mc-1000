# The Calculator Tables — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 575 da frente ZX 81 - MC 1000.
As tabelas da calculadora de ponto flutuante na desmontagem da ROM do ZX81 viram quiz: diante de uma pergunta sobre o início da tabela de constantes, quantas constantes há, o valor de stk-half, quantas rotinas a tabela de endereços tem, onde ela começa e qual é o último literal, escolhe-se, entre quatro cartões, a resposta certa, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"Riddlemen Apprentice Rat"** (série Apprentice Rat). Não foi localizada edição ZX81/TS1000 confirmada desse título nas buscas. Pela regra de troca da frente, ele foi substituído por um título ZX81 confirmado ainda não convertido:

- **The Calculator Tables**, seção da **Parte B (0F55H–1DFFH)** de **The Complete Timex TS1000/Sinclair ZX81 ROM Disassembly**, de **Ian Logan** e **Frank O'Hara** (Melbourne House, **1982**): no corpo da edição, a tabela de constantes **TABLE-CON** começa em **1915** e guarda **5** constantes frequentes (zero, um, meio, pi/2 e dez) em forma condensada, com **stk-half** em **191A** valendo **0.5**; a tabela de endereços **TABLE-ADD** começa em **1923** e é o índice das **61** rotinas operacionais da calculadora, e o último literal de uma lista é sempre **34** (end-calc);
- o corpo da edição confere: é material do ZX81/TS1000, não de Spectrum nem de ZX80.

Anti-duplicado: slug `the-calculator-tables`, título e fonte livro+ano+parte+seção (The Calculator Tables, TABLE-CON 1915) foram conferidos no catálogo, nos catálogos das faixas B e C, em `repo/` e em todas as pastas `sequencia-*/`, incluindo variantes com e sem hífen (`thecalculatortables`, `calculator-tables`, `calculatortables`) e as pastas paralelas das sequências 575/576 — livres (`table-of-addresses` já convertida é outro jogo, de outra seção; `the-stack-a-constant-subroutine` e `the-stk-zero-section`, vizinhas, também são outros jogos). A pasta reservada `cogitado-riddlemen-apprentice-rat/` foi renomeada para `the-calculator-tables/` logo ao decidir o substituto, só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica foi recriada a partir do título e da descrição pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil), **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda com as 7 perguntas e **ENTER** começa no teclado. Começar pelo joystick 1 também é possível — quem começa escolhe o controle, sem misturar.
- Cada rodada gira por uma das **7 perguntas**, em ciclo, tiradas da seção: **INICIO?** (TABLE-CON começa em 1915), **CONSTS?** (são 5 constantes), **MEIO?** (stk-half vale 0.5), **ROTINAS?** (a tabela de endereços tem 61 rotinas), **ENDER?** (TABLE-ADD começa em 1923), **LITERAL?** (o último literal é 34) e **PARTE?** (a seção é da Parte B).
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor `>` entre os **4 cartões** em 2×2, com a resposta embaralhada e distratores vizinhos da própria seção (1923/191A/199D, 4/6/61, 1/10/PI/2, 5/38/34, 1915/1921/19E3, 30/3A/02, A/C/D); **M** (ou fogo) confirma. Erro ou tempo esgotado custa uma vida, e a mensagem mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante, 10 por acerto da sequência e 50 extras nas perguntas de ROTINAS e LITERAL. **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade da cota ganha-se uma vida extra. Cumprir a cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta ao título. **Q** é inerte no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha de informação mostra rodada, tempo e sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- A seção original é material de referência da desmontagem da ROM; virou partida solo curta: quiz de 4 cartões sobre as 7 perguntas da seção The Calculator Tables, com distratores vizinhos, níveis, tempo, vidas, cota, pontos e bônus do padrão da frente. Da seção vêm o tema, o título e os fatos (TABLE-CON 1915, 5 constantes, stk-half 191A = 0.5, 61 rotinas, TABLE-ADD 1923, último literal 34, Parte B).
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/the-calculator-tables.c`) gera três versões, cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-calculator-tables.wav` / `.cas` | `the-calculator-tables-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-calculator-tables-mono.wav` / `.cas` | `the-calculator-tables-mono-basic.wav` / `.cas` |
| SG6 em blocos | `the-calculator-tables-sg6.wav` / `.cas` | `the-calculator-tables-sg6-basic.wav` / `.cas` |

Na CG6, fundo verde, textos amarelos e destaques vermelhos. Na RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos elementos em blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (pergunta, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `the-calculator-tables` | `$3485` |
| `the-calculator-tables-basic` | `$3663` |
| `the-calculator-tables-mono` | `$34A8` |
| `the-calculator-tables-mono-basic` | `$3686` |
| `the-calculator-tables-sg6` | `$3629` |
| `the-calculator-tables-sg6-basic` | `$3807` |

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
