# The 'Sine' Function — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 509 da frente ZX 81 - MC 1000.
A função que devolve SIN X pela série de Chebyshev, na Parte B da desmontagem da ROM do ZX81, vira quiz: diante de uma pergunta sobre o offset, o endereço, W, Z, a série e a multiplicação final, escolhe-se, entre quatro cartões, a resposta certa, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"The Spiremen Apprentice and the Rat"** (série Apprentice Rat). Não foi localizada edição ZX81/TS1000 confirmada desse título nas buscas — é conto/fábula clássica, sem jogo ZX81 localizado com esse título. Pela regra de troca da frente, ele foi substituído por um título ZX81 confirmado ainda não convertido:

- **The 'Sine' Function** (offset **1C**, `sin`), na **Parte B (0F55H–1DFFH)**, **p. 70**, de **The Complete Timex TS1000/Sinclair ZX81 ROM Disassembly**, de **Ian Logan** e **Frank O'Hara** (Melbourne House, **1982**): no corpo da edição, **sin** em **1D49** devolve **SIN X**, terceira das quatro rotinas que usam a **SERIES GENERATOR** para polinômios de Chebyshev; o argumento é reduzido com **W = V** direto (**-1<=W<=1**), forma-se **Z = 2·W·W-1**, a série com **6 constantes** devolve **(SIN (PI·W/2))/W** e a multiplicação final por **W** dá **SIN X**; a entrada comum com a COSINE é **C-ENT** (1D4B);
- o corpo da edição confere: é material do ZX81/TS1000, não de Spectrum nem de ZX80.

Anti-duplicado: slug `the-sine-function`, título e fonte livro+ano+parte+página foram conferidos no catálogo, em `repo/` e em todas as pastas `sequencia-*/`, incluindo variantes com e sem hífen (`thesinefunction`, `sine-function`, `the-sin-function`, `sin-function`) e as pastas paralelas da sequência 509 — livres (`sine-cos`, `sine-curves`, `sines` e `the-cosine-function`, da sequência 508, são outros jogos/seções). A pasta reservada `cogitado-spiremen-apprentice-rat/` foi renomeada para `the-sine-function/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica foi recriada a partir do título e da descrição pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil), **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda com as 7 perguntas e **ENTER** começa no teclado. Começar pelo joystick 1 também é possível — quem começa escolhe o controle, sem misturar.
- Cada rodada gira por uma das **7 perguntas**, em ciclo, tiradas da seção: **OFFSET?** (sin é o offset 1C), **INICIO?** (começa em 1D49), **W=V?** (W é igual a V), **Z?** (Z vale 2WW-1), **SERIE?** (a série tem 6 constantes), **FIM?** (no fim multiplica por W) e **PARTE?** (a seção é da Parte B, p. 70).
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor `>` entre os **4 cartões** em 2×2, com a resposta embaralhada e distratores vizinhos da própria seção (1D/1E/27, 1D3E/1D4B/1D6E, X/Z/PI, WW-1/2W-1/2WW+1, 8/12/5, Z/PI/2, A/C/D); **M** (ou fogo) confirma. Erro ou tempo esgotado custa uma vida, e a mensagem mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante, 10 por acerto da sequência e 50 extras nas perguntas de Z e FIM. **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade da cota ganha-se uma vida extra. Cumprir a cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta ao título. **Q** é inerte no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha de informação mostra rodada, tempo e sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- A seção original é material de referência da desmontagem da ROM; virou partida solo curta: quiz de 4 cartões sobre as 7 perguntas da seção The 'Sine' Function, com distratores vizinhos, níveis, tempo, vidas, cota, pontos e bônus do padrão da frente. Da seção vêm o tema, o título e os fatos (offset 1C, início 1D49, W = V, Z = 2·W·W-1, série com 6 constantes, multiplicação final por W, Parte B p. 70).
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/the-sine-function.c`) gera três versões, cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-sine-function.wav` / `.cas` | `the-sine-function-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-sine-function-mono.wav` / `.cas` | `the-sine-function-mono-basic.wav` / `.cas` |
| SG6 em blocos | `the-sine-function-sg6.wav` / `.cas` | `the-sine-function-sg6-basic.wav` / `.cas` |

Na CG6, fundo verde, textos amarelos e destaques vermelhos. Na RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos elementos em blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (pergunta, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `the-sine-function` | `$347F` |
| `the-sine-function-basic` | `$365D` |
| `the-sine-function-mono` | `$34A2` |
| `the-sine-function-mono-basic` | `$3680` |
| `the-sine-function-sg6` | `$3623` |
| `the-sine-function-sg6-basic` | `$3801` |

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
