# The 'Str-Test' Section — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 541 da frente ZX 81 - MC 1000.
O trecho que fecha os testes das comparações de strings na ROM do ZX81, dentro de COMPARISON OPERATIONS, na Parte B da desmontagem, vira quiz: diante de uma pergunta sobre o endereço de início, o que empilha antes, como chama a calculadora, o que põe na pilha, o literal do zero, o literal que fecha o cálculo e para onde cai depois, escolhe-se, entre quatro cartões, a resposta certa, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"Coosbaymen Apprentice Rat"** (série Apprentice Rat). Não foi localizada edição ZX81/TS1000 confirmada desse título nas buscas — sem jogo ZX81 localizado com esse título. Pela regra de troca da frente, ele foi substituído por um título ZX81 confirmado ainda não convertido:

- **The 'Str-Test' Section**, rótulo **STR-TEST** em **1B50**, dentro de **THE 'COMPARISON' OPERATIONS** (início 1B03), **p. 60** da **Parte B (0F55H–1DFFH)** de **The Complete Timex TS1000/Sinclair ZX81 ROM Disassembly**, de **Ian Logan** e **Frank O'Hara** (Melbourne House, **1982**): no corpo da edição, STR-TEST empilha **AF** (PUSH AF), chama a calculadora com **RST 0028**, põe **zero** na pilha da calculadora (literal **A0**, stk-zero), fecha com o literal **34** (end-calc.) e cai em **END-TESTS (1B54)**, onde NOT (1AD5) e GREATER-0 (1ACE) dão o resultado das comparações;
- o corpo da edição confere: é material do ZX81/TS1000, não de Spectrum nem de ZX80.

Anti-duplicado: slug `the-str-test-section`, título e fonte livro+ano+parte+página+seção (STR-TEST, início 1B50, Parte B, p. 60) foram conferidos no catálogo, em `repo/` e em todas as pastas `sequencia-*/`, incluindo variantes com e sem hífen (`str-test`, `strtest` — nenhuma ocorrência como título convertido; a única menção no catálogo é como fato dentro da seção BYTE-COMP já convertida) e as pastas paralelas da sequência 541 — livres. A pasta reservada `cogitado-coosbaymen-apprentice-rat/` foi renomeada para o slug final só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica foi recriada a partir do título e da descrição pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil), **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda com as 7 perguntas e **ENTER** começa no teclado. Começar pelo joystick 1 também é possível — quem começa escolhe o controle, sem misturar.
- Cada rodada gira por uma das **7 perguntas**, em ciclo, tiradas da seção: **INICIO?** (começa em 1B50), **EMPILHA?** (empilha AF antes), **CHAMA?** (chama a calculadora via RST 0028), **POE?** (põe zero na pilha), **LITERAL?** (literal A0 do zero), **FECHA?** (fecha o cálculo com 34) e **DEPOIS?** (depois cai em 1B54).
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor `>` entre os **4 cartões** em 2×2, com a resposta embaralhada e distratores vizinhos da própria seção (1B54/1B2C/1B62, BC/HL/DE, 0010/0008/0030, um/menos um/sinal, 34/2B/17, A0/00/FF, 1B50/1B62/1B85); **M** (ou fogo) confirma. Erro ou tempo esgotado custa uma vida, e a mensagem mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante e 10 por acerto da sequência. **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade da cota ganha-se uma vida extra. Cumprir a cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta ao título. **Q** é inerte no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha de informação mostra rodada, tempo e sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- A seção original é material de referência da desmontagem da ROM; virou partida solo curta: quiz de 4 cartões sobre as 7 perguntas da seção The 'Str-Test' Section, com distratores vizinhos, níveis, tempo, vidas, cota, pontos e bônus do padrão da frente. Da seção vêm o tema, o título e os fatos (início 1B50, PUSH AF, RST 0028, zero na pilha, literal A0, fecha com 34, depois 1B54, Parte B, p. 60).
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/the-str-test-section.c`) gera três versões, cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-str-test-section.wav` / `.cas` | `the-str-test-section-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-str-test-section-mono.wav` / `.cas` | `the-str-test-section-mono-basic.wav` / `.cas` |
| SG6 em blocos | `the-str-test-section-sg6.wav` / `.cas` | `the-str-test-section-sg6-basic.wav` / `.cas` |

Na CG6, fundo verde, textos amarelos e destaques vermelhos. Na RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos elementos em blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (pergunta, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `the-str-test-section` | `$34A5` |
| `the-str-test-section-basic` | `$3683` |
| `the-str-test-section-mono` | `$34C8` |
| `the-str-test-section-mono-basic` | `$36A6` |
| `the-str-test-section-sg6` | `$3649` |
| `the-str-test-section-sg6-basic` | `$3827` |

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
