# An Alternative Subroutine for EXP X — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 511 da frente ZX 81 - MC 1000.
A sub-rotina alternativa em BASIC que expande EXP X por Chebyshev sem o gerador de séries, no Apêndice da Parte B da desmontagem da ROM do ZX81, vira quiz: diante de uma pergunta sobre o que ela substitui, as linhas 550/560, as constantes, o coeficiente de A(1) e o exercício do leitor, escolhe-se, entre quatro cartões, a resposta certa, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"The Drawbridgemen Apprentice and the Rat"** (série Apprentice Rat). Não foi localizada edição ZX81/TS1000 confirmada desse título nas buscas — é conto/fábula clássica, sem jogo ZX81 localizado com esse título. Pela regra de troca da frente, ele foi substituído por um título ZX81 confirmado ainda não convertido:

- **An Alternative Subroutine for EXP X**, no **Apêndice da Parte B (0F55H–1DFFH)**, **p. 81**, de **The Complete Timex TS1000/Sinclair ZX81 ROM Disassembly**, de **Ian Logan** e **Frank O'Hara** (Melbourne House, **1982**): no corpo da edição, a expansão completa dos polinômios de Chebyshev para **EXP X** é escrita em BASIC na linha **550** (`LET T=...`, com as constantes **A(1) a A(8)** e coeficiente **128** em A(1)), com **560 RETURN**; a sub-rotina é chamada **no lugar do SERIES GENERATOR**, com precisão semelhante, e fica como **exercício do leitor** produzir as alternativas de **LN X** e **ATN X**;
- o corpo da edição confere: é material do ZX81/TS1000, não de Spectrum nem de ZX80.

Anti-duplicado: slug `an-alternative-subroutine-for-exp-x`, título, variantes com e sem hífen (`analternativesubroutineforexpx`, `alternative-subroutine-for-exp`, `alternativesubroutine`) e fonte livro+ano+parte+apêndice+página foram conferidos no catálogo, em `repo/` e em todas as pastas `sequencia-*/`, incluindo as pastas paralelas da sequência 511 — livres. A pasta reservada `cogitado-drawbridgemen-apprentice-rat/` foi renomeada para `an-alternative-subroutine-for-exp-x/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica foi recriada a partir do título e da descrição pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil), **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda com as 7 perguntas e **ENTER** começa no teclado. Começar pelo joystick 1 também é possível — quem começa escolhe o controle, sem misturar.
- Cada rodada gira por uma das **7 perguntas**, em ciclo, tiradas da seção: **SUBST?** (substitui o SERIES GENERATOR, cartão SERIES), **LINHA?** (o `LET T=...` fica na linha 550), **RET?** (o RETURN fica na linha 560), **CONSTS?** (são 8 constantes, A(1) a A(8)), **COEF?** (o coeficiente de A(1) é 128), **EXERC?** (o exercício do leitor é produzir as alternativas de LN e ATN) e **PARTE?** (a seção é do Apêndice da Parte B, p. 81).
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor `>` entre os **4 cartões** em 2×2, com a resposta embaralhada e distratores vizinhos da própria seção (SIN X/LN X/ATN X, 500/560/600, 550/570/500, 6/12/4, 64/32/224, SIN EXP/SO LN/SO ATN, A/C/D); **M** (ou fogo) confirma. Erro ou tempo esgotado custa uma vida, e a mensagem mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante, 10 por acerto da sequência e 50 extras nas perguntas CONSTS e EXERC. **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade da cota ganha-se uma vida extra. Cumprir a cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta ao título. **Q** é inerte no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha de informação mostra rodada, tempo e sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- A seção original é material de referência da desmontagem da ROM; virou partida solo curta: quiz de 4 cartões sobre as 7 perguntas da seção An Alternative Subroutine for EXP X, com distratores vizinhos, níveis, tempo, vidas, cota, pontos e bônus do padrão da frente. Da seção vêm o tema, o título e os fatos (substitui o SERIES GENERATOR, linhas 550/560, 8 constantes, coeficiente 128 em A(1), exercício LN/ATN, Apêndice da Parte B p. 81).
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/an-alternative-subroutine-for-exp-x.c`) gera três versões, cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `an-alternative-subroutine-for-exp-x.wav` / `.cas` | `an-alternative-subroutine-for-exp-x-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `an-alternative-subroutine-for-exp-x-mono.wav` / `.cas` | `an-alternative-subroutine-for-exp-x-mono-basic.wav` / `.cas` |
| SG6 em blocos | `an-alternative-subroutine-for-exp-x-sg6.wav` / `.cas` | `an-alternative-subroutine-for-exp-x-sg6-basic.wav` / `.cas` |

Na CG6, fundo verde, textos amarelos e destaques vermelhos. Na RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos elementos em blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (pergunta, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `an-alternative-subroutine-for-exp-x` | `$34B9` |
| `an-alternative-subroutine-for-exp-x-basic` | `$3697` |
| `an-alternative-subroutine-for-exp-x-mono` | `$34DC` |
| `an-alternative-subroutine-for-exp-x-mono-basic` | `$36BA` |
| `an-alternative-subroutine-for-exp-x-sg6` | `$365D` |
| `an-alternative-subroutine-for-exp-x-sg6-basic` | `$383B` |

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
