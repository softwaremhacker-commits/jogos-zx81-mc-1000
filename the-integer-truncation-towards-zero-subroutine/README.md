# The 'Integer Truncation Towards Zero' Subroutine — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 507 da frente ZX 81 - MC 1000.
A sub-rotina que trunca um número em ponto flutuante para o inteiro rumo a zero, na Parte B da desmontagem da ROM do ZX81, vira quiz: diante de uma pergunta sobre o offset, o endereço, os exemplos e os limites do expoente da seção, escolhe-se, entre quatro cartões, a resposta certa, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"The Joistmen Apprentice and the Rat"** (série Apprentice Rat). Não foi localizada edição ZX81/TS1000 confirmada desse título nas buscas — é conto/fábula clássica, sem jogo ZX81 localizado com esse título. Pela regra de troca da frente, ele foi substituído por um título ZX81 confirmado ainda não convertido:

- **The 'Integer Truncation Towards Zero' Subroutine** (offset **36**, `truncate`), na **Parte B (0F55H–1DFFH)**, de **The Complete Timex TS1000/Sinclair ZX81 ROM Disassembly**, de **Ian Logan** e **Frank O'Hara** (Melbourne House, **1982**): no corpo da edição, **truncate** em **18E4** devolve a truncagem inteira de X rumo a zero — I(2.4) é **2** e I(-2.4) é **-2**; se o expoente de X é menor que **81H** (|X| menor que 1), devolve **zero**; se o expoente é **A0H ou maior**, devolve o **próprio X**, sem parte fracionária significativa; no meio, zera os bytes certos da mantissa e mascara os bits restantes;
- o corpo da edição confere: é material do ZX81/TS1000, não de Spectrum nem de ZX80.

Anti-duplicado: slug `the-integer-truncation-towards-zero-subroutine`, título e fonte livro+ano+parte+seção foram conferidos no catálogo, em `repo/` e em todas as pastas `sequencia-*/`, incluindo variantes com e sem hífen (`theintegertruncationtowardszerosubroutine`, `truncate`, `truncation`) e as pastas paralelas da sequência 507 — livres (as paralelas ficaram com division, addition e absolute magnitude, outras seções; os dois primeiros cogitados de substituto foram abandonados ao surgirem nas paralelas). A pasta reservada `cogitado-joistmen-apprentice-rat/` foi renomeada para `the-integer-truncation-towards-zero-subroutine/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica foi recriada a partir do título e da descrição pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil), **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda com as 7 perguntas e **ENTER** começa no teclado. Começar pelo joystick 1 também é possível — quem começa escolhe o controle, sem misturar.
- Cada rodada gira por uma das **7 perguntas**, em ciclo, tiradas da seção: **OFFSET?** (truncate é o offset 36), **INICIO?** (começa em 18E4), **EXEMPLO?** (I de 2.4 vira 2), **NEGATIV?** (I de -2.4 vira -2), **EXP 81?** (expoente menor que 81H dá zero), **EXP A0?** (expoente A0H ou maior dá o X mesmo) e **PARTE?** (a seção é da Parte B).
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor `>` entre os **4 cartões** em 2×2, com a resposta embaralhada e distratores vizinhos da própria seção (35/37/34, 1882/17C6/1915, 3/-2/2.4, 2/-3/-2.4, X MESMO/UM/REPORT6, ZERO/UM/REPORT6, A/C/D); **M** (ou fogo) confirma. Erro ou tempo esgotado custa uma vida, e a mensagem mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante, 10 por acerto da sequência e 50 extras nas perguntas de NEGATIV e EXP A0. **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade da cota ganha-se uma vida extra. Cumprir a cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta ao título. **Q** é inerte no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha de informação mostra rodada, tempo e sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- A seção original é material de referência da desmontagem da ROM; virou partida solo curta: quiz de 4 cartões sobre as 7 perguntas da seção The 'Integer Truncation Towards Zero' Subroutine, com distratores vizinhos, níveis, tempo, vidas, cota, pontos e bônus do padrão da frente. Da seção vêm o tema, o título e os fatos (offset 36, início 18E4, 2.4 vira 2, -2.4 vira -2, expoente menor que 81H dá zero, expoente A0H ou maior dá o X mesmo, Parte B).
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/the-integer-truncation-towards-zero-subroutine.c`) gera três versões, cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-integer-truncation-towards-zero-subroutine.wav` / `.cas` | `the-integer-truncation-towards-zero-subroutine-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-integer-truncation-towards-zero-subroutine-mono.wav` / `.cas` | `the-integer-truncation-towards-zero-subroutine-mono-basic.wav` / `.cas` |
| SG6 em blocos | `the-integer-truncation-towards-zero-subroutine-sg6.wav` / `.cas` | `the-integer-truncation-towards-zero-subroutine-sg6-basic.wav` / `.cas` |

Na CG6, fundo verde, textos amarelos e destaques vermelhos. Na RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos elementos em blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (pergunta, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `the-integer-truncation-towards-zero-subroutine` | `$348E` |
| `the-integer-truncation-towards-zero-subroutine-basic` | `$366C` |
| `the-integer-truncation-towards-zero-subroutine-mono` | `$34B1` |
| `the-integer-truncation-towards-zero-subroutine-mono-basic` | `$368F` |
| `the-integer-truncation-towards-zero-subroutine-sg6` | `$3632` |
| `the-integer-truncation-towards-zero-subroutine-sg6-basic` | `$3810` |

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
