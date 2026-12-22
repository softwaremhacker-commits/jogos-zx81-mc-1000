# The 'String Concatenation' Operation — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 515 da frente ZX 81 - MC 1000.
A seção da operação de concatenação de strings, na Parte B da desmontagem da ROM do ZX81, vira quiz: diante de uma pergunta sobre o offset, o endereço de início, a forma da operação, a busca dos parâmetros, a abertura de espaço no workspace, a cópia das strings e a parte do livro, escolhe-se, entre quatro cartões, a resposta certa, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"The Machicolationmen Apprentice and the Rat"** (série Apprentice Rat). Não foi localizada edição ZX81/TS1000 confirmada desse título nas buscas — é conto/fábula clássica, sem jogo ZX81 localizado com esse título. Pela regra de troca da frente, ele foi substituído por um título ZX81 confirmado ainda não convertido:

- **The 'String Concatenation' Operation**, seção da **Parte B (0F55H–1DFFH)** de **The Complete Timex TS1000/Sinclair ZX81 ROM Disassembly**, de **Ian Logan** e **Frank O'Hara** (Melbourne House, **1982**): no corpo da edição, é a operação **A$+B$** (offset **17**, `strs-add` em **1B62**), que busca os parâmetros das duas strings com **STK-FETCH (13F8)**, soma os comprimentos, abre espaço no workspace com **RST 0030 BC-SPACES**, passa os parâmetros novos com **STK-STORE** e copia A$ e depois B$ com **LDIR** (string nula é pulada); o resultado é uma variável temporária que reside no workspace;
- o corpo da edição confere: é material do ZX81/TS1000, não de Spectrum nem de ZX80.

Anti-duplicado: slug `the-string-concatenation-operation`, título e fonte livro+ano+parte+seção (offset 17, início 1B62) foram conferidos no catálogo, em `repo/` e em todas as pastas `sequencia-*/`, incluindo variantes com e sem hífen (`thestringconcatenationoperation`, `string-concatenation`, `the-stringconcatenation-operation`) e as pastas paralelas da sequência 515 — livres. A pasta reservada `cogitado-machicolationmen-apprentice-rat/` foi renomeada para o slug final só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica foi recriada a partir do título e da descrição pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil), **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda com as 7 perguntas e **ENTER** começa no teclado. Começar pelo joystick 1 também é possível — quem começa escolhe o controle, sem misturar.
- Cada rodada gira por uma das **7 perguntas**, em ciclo, tiradas da seção: **OFFSET?** (offset 17), **INICIO?** (strs-add em 1B62), **FORMA?** (a operação é A$+B$), **BUSCA?** (parâmetros buscados em 13F8), **ESPACO?** (workspace aberto com RST30), **COPIA?** (strings copiadas com LDIR) e **PARTE?** (a seção é da Parte B).
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor `>` entre os **4 cartões** em 2×2, com a resposta embaralhada e distratores vizinhos da própria seção (16/18/10, 1B03/1B85/1B8F, A$ANDY/A$-B$/B$+A$, 12C3/0030/1B85, RST28/RST18/RST08, LDDR/LDI/CPIR, A/C/D); **M** (ou fogo) confirma. Erro ou tempo esgotado custa uma vida, e a mensagem mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante, 10 por acerto da sequência e 50 extras nas perguntas de BUSCA e COPIA. **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade da cota ganha-se uma vida extra. Cumprir a cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta ao título. **Q** é inerte no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha de informação mostra rodada, tempo e sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- A seção original é material de referência da desmontagem da ROM; virou partida solo curta: quiz de 4 cartões sobre as 7 perguntas da seção The 'String Concatenation' Operation, com distratores vizinhos, níveis, tempo, vidas, cota, pontos e bônus do padrão da frente. Da seção vêm o tema, o título e os fatos (offset 17, início 1B62, forma A$+B$, busca 13F8, espaço RST30, cópia LDIR, Parte B).
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/the-string-concatenation-operation.c`) gera três versões, cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-string-concatenation-operation.wav` / `.cas` | `the-string-concatenation-operation-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-string-concatenation-operation-mono.wav` / `.cas` | `the-string-concatenation-operation-mono-basic.wav` / `.cas` |
| SG6 em blocos | `the-string-concatenation-operation-sg6.wav` / `.cas` | `the-string-concatenation-operation-sg6-basic.wav` / `.cas` |

Na CG6, fundo verde, textos amarelos e destaques vermelhos. Na RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos elementos em blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (pergunta, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `the-string-concatenation-operation` | `$3485` |
| `the-string-concatenation-operation-basic` | `$3663` |
| `the-string-concatenation-operation-mono` | `$34A8` |
| `the-string-concatenation-operation-mono-basic` | `$3686` |
| `the-string-concatenation-operation-sg6` | `$3629` |
| `the-string-concatenation-operation-sg6-basic` | `$3807` |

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
