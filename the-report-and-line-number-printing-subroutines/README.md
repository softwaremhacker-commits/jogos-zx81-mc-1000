# The 'Report & Line Number' Printing Subroutines — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 499 da frente ZX 81 - MC 1000.
As subrotinas que imprimem o número da linha do relatório de erro e o número no início das linhas BASIC viram quiz: diante de uma pergunta sobre a seção, escolhe-se, entre quatro cartões, a resposta certa, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"The Raspmen Apprentice and the Rat"** (série Apprentice Rat). Não foi localizada edição ZX81/TS1000 confirmada desse título nas buscas — é conto/fábula clássica, sem jogo ZX81 localizado com esse título. Pela regra de troca da frente, ele foi substituído por um título ZX81 confirmado ainda não convertido:

- **The 'Report & Line Number' Printing Subroutines**, seção da **Parte A (0000H–0F54H)** de **The Complete Timex TS1000/Sinclair ZX81 ROM Disassembly**, de **Ian Logan** e **Frank O'Hara** (Melbourne House, **1982**): a entrada **OUT-NUM.** (**0A98**) imprime o número da linha do relatório de erro e a entrada **OUT-NO.** (**0AA5**) imprime o número no início das linhas BASIC; **THOUSAND** fica em **0AAD**, chama **OUT-DIGIT** em **07E1** e **UNITS** fica em **0ABF**;
- o sumário e o corpo da edição conferem: a Parte A lista "THE 'REPORT & LINE NUMBER' PRINTING SUBROUTINES" entre a seção E-LINE NUMBER e a seção UNSTACK-Z, e o corpo traz OUT-NUM. em 0A98, OUT-NO. em 0AA5, THOUSAND em 0AAD, as chamadas a OUT-DIGIT (07E1) e UNITS em 0ABF. É material do ZX81/TS1000, não de Spectrum nem de ZX80.

Anti-duplicado: slug `the-report-and-line-number-printing-subroutines`, título e fonte livro+ano+parte+seção foram conferidos no catálogo, em `repo/` e em todas as pastas `sequencia-*/`, incluindo variantes com e sem hífen e as pastas paralelas da sequência 499 — livres (distinto dos `report-1-next-without-for`, `report-4-out-of-ram`, `report-7-return-without-gosub`, `report-8-input-as-direct-command`, `report-b-integer-out-of-range` e das demais seções do Logan já convertidas). A pasta reservada `cogitado-raspmen-apprentice-rat/` foi renomeada para `the-report-and-line-number-printing-subroutines/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica foi recriada a partir do título e da descrição pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil), **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda com as 7 perguntas e **ENTER** começa no teclado. Começar pelo joystick 1 também é possível — quem começa escolhe o controle, sem misturar.
- Cada rodada gira por uma das **7 perguntas**, em ciclo, tiradas da seção: **INICIO?** (OUT-NUM. em 0A98), **ERRO?** (OUT-NUM. imprime o número da linha do relatório de erro), **LINHA?** (OUT-NO. imprime o número da linha BASIC), **MILHAR?** (THOUSAND em 0AAD), **DIGITO?** (chama OUT-DIGIT em 07E1), **UNIDADE?** (UNITS em 0ABF) e **PARTE?** (a seção fica na Parte A).
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor `>` entre os **4 cartões** em 2×2, com a resposta embaralhada e distratores vizinhos da própria seção (0AA5/0AAD/0ABF, TOKEN/CURSOR/TELA, PAGINA/COLUNA/TECLA, 0A98/0AA5/0ABF, 07EB/07F1/08F5, 0AAD/0AA5/0AC5, PARTE B/PARTE C/TABELA); **M** (ou fogo) confirma. Erro ou tempo esgotado custa uma vida, e a mensagem mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante, 10 por acerto da sequência e 50 extras nas perguntas de MILHAR e UNIDADE. **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade da cota ganha-se uma vida extra. Cumprir a cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta ao título. **Q** é inerte no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha de informação mostra rodada, tempo e sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- A seção original é texto de referência da desmontagem da ROM; virou partida solo curta: quiz de 4 cartões sobre as 7 perguntas da seção The 'Report & Line Number' Printing Subroutines, com distratores vizinhos, níveis, tempo, vidas, cota, pontos e bônus do padrão da frente. Da seção vêm o tema, o título e os fatos (OUT-NUM. 0A98, relatório de erro, linha BASIC, THOUSAND 0AAD, OUT-DIGIT 07E1, UNITS 0ABF, Parte A).
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/the-report-and-line-number-printing-subroutines.c`) gera três versões, cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-report-and-line-number-printing-subroutines.wav` / `.cas` | `the-report-and-line-number-printing-subroutines-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-report-and-line-number-printing-subroutines-mono.wav` / `.cas` | `the-report-and-line-number-printing-subroutines-mono-basic.wav` / `.cas` |
| SG6 em blocos | `the-report-and-line-number-printing-subroutines-sg6.wav` / `.cas` | `the-report-and-line-number-printing-subroutines-sg6-basic.wav` / `.cas` |

Na CG6, fundo verde, textos amarelos e destaques vermelhos. Na RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos elementos em blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (pergunta, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `the-report-and-line-number-printing-subroutines` | `$34B8` |
| `the-report-and-line-number-printing-subroutines-basic` | `$3696` |
| `the-report-and-line-number-printing-subroutines-mono` | `$34DB` |
| `the-report-and-line-number-printing-subroutines-mono-basic` | `$36B9` |
| `the-report-and-line-number-printing-subroutines-sg6` | `$365C` |
| `the-report-and-line-number-printing-subroutines-sg6-basic` | `$383A` |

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
