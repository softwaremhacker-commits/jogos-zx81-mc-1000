# The 'Stack a Constant' Subroutine — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 538 da frente ZX 81 - MC 1000.
A sub-rotina que empilha uma constante da calculadora da ROM do ZX81, na Parte B da desmontagem, vira quiz: diante de uma pergunta sobre o endereço de início, os literais que a chamam, quantas constantes são, onde a constante pedida é procurada, onde ela é expandida, como se chama a tabela e o que o resultado vira no topo da pilha, escolhe-se, entre quatro cartões, a resposta certa, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"Pistolmen Apprentice Rat"** (série Apprentice Rat). Não foi localizada edição ZX81/TS1000 confirmada desse título nas buscas — sem jogo ZX81 localizado com esse título. Pela regra de troca da frente, ele foi substituído por um título ZX81 confirmado ainda não convertido:

- **The 'Stack a Constant' Subroutine** (offsets **A0 a A4**: `stk-zero`, `stk-one`, `stk-half`, `stk-pi/2` e `stk-ten`, início **1A51**), seção **STACK A CONSTANT** da **Parte B (0F55H–1DFFH)** de **The Complete Timex TS1000/Sinclair ZX81 ROM Disassembly**, de **Ian Logan** e **Frank O'Hara** (Melbourne House, **1982**): no corpo da edição, a rotina usa **SKIP CONSTANTS** (**SKIP-CONS**, **1A2D**) para achar o endereço-base da constante pedida na tabela de constantes da calculadora (**TABLE-CON**, **1915**) e depois chama **STACK LITERALS**, entrando em **STK-CONST** (**19FE**), para pôr a forma expandida da constante como "último valor" (**last value**) no topo da pilha da calculadora; são **cinco** constantes: zero, um, meio, pi/2 e dez;
- o corpo da edição confere: é material do ZX81/TS1000, não de Spectrum nem de ZX80.

Anti-duplicado: slug `the-stack-a-constant-subroutine`, título e fonte livro+ano+parte+seção (STACK A CONSTANT, offsets A0–A4, início 1A51, Parte B) foram conferidos no catálogo, em `repo/` e em todas as pastas `sequencia-*/`, incluindo variantes com e sem hífen (`stack-a-constant`, `stackaconstant` — nenhuma ocorrência como título convertido) e as pastas paralelas da sequência 538 — livres. A pasta reservada `cogitado-pistolmen-apprentice-rat/` foi renomeada para o slug final só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica foi recriada a partir do título e da descrição pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil), **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda com as 7 perguntas e **ENTER** começa no teclado. Começar pelo joystick 1 também é possível — quem começa escolhe o controle, sem misturar.
- Cada rodada gira por uma das **7 perguntas**, em ciclo, tiradas da seção: **INICIO?** (stk-zero começa em 1A51), **LITERAIS?** (os literais são A0–A4), **QUANTAS?** (são 5 constantes), **PROCURA?** (a constante é procurada por SKIP-CONS em 1A2D), **EXPANDE?** (a expansão entra em STK-CONST, 19FE), **TABELA?** (a tabela é a TABLE-CON, cartão TAB-CON) e **RESULTA?** (no topo vira o "último valor", cartão ULT VAL).
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor `>` entre os **4 cartões** em 2×2, com a resposta embaralhada e distratores vizinhos da própria seção (1A45/1A63/1A72, C0–C5/E0–E5/B6–8C, 3/4/6, 1A3C/19FE/19EB, 19FC/1A2D/19F6, MEM/STKEND/BERG, MEM-0/HL/DE); **M** (ou fogo) confirma. Erro ou tempo esgotado custa uma vida, e a mensagem mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante e 10 por acerto da sequência. **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade da cota ganha-se uma vida extra. Cumprir a cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta ao título. **Q** é inerte no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha de informação mostra rodada, tempo e sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- A seção original é material de referência da desmontagem da ROM; virou partida solo curta: quiz de 4 cartões sobre as 7 perguntas da seção The 'Stack a Constant' Subroutine, com distratores vizinhos, níveis, tempo, vidas, cota, pontos e bônus do padrão da frente. Da seção vêm o tema, o título e os fatos (início 1A51, literais A0–A4, cinco constantes, procura em SKIP-CONS 1A2D, expansão em STK-CONST 19FE, tabela TABLE-CON, resultado como "último valor", Parte B).
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/the-stack-a-constant-subroutine.c`) gera três versões, cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-stack-a-constant-subroutine.wav` / `.cas` | `the-stack-a-constant-subroutine-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-stack-a-constant-subroutine-mono.wav` / `.cas` | `the-stack-a-constant-subroutine-mono-basic.wav` / `.cas` |
| SG6 em blocos | `the-stack-a-constant-subroutine-sg6.wav` / `.cas` | `the-stack-a-constant-subroutine-sg6-basic.wav` / `.cas` |

Na CG6, fundo verde, textos amarelos e destaques vermelhos. Na RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos elementos em blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (pergunta, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `the-stack-a-constant-subroutine` | `$34EB` |
| `the-stack-a-constant-subroutine-basic` | `$36C9` |
| `the-stack-a-constant-subroutine-mono` | `$350E` |
| `the-stack-a-constant-subroutine-mono-basic` | `$36EC` |
| `the-stack-a-constant-subroutine-sg6` | `$368F` |
| `the-stack-a-constant-subroutine-sg6-basic` | `$386D` |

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
