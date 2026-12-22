# The 'Jump' Subroutine — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 517 da frente ZX 81 - MC 1000.
A seção da sub-rotina JUMP, da Parte B da desmontagem da ROM do ZX81, vira quiz: diante de uma pergunta sobre o offset, o início, a forma do salto, onde vem o tamanho, o valor de A com tamanho negativo ou positivo e a parte do livro, escolhe-se, entre quatro cartões, a resposta certa, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"The Chapelmen Apprentice and the Rat"** (série Apprentice Rat). Não foi localizada edição ZX81/TS1000 confirmada desse título nas buscas — é conto/fábula clássica, sem jogo ZX81 localizado com esse título. Pela regra de troca da frente, ele foi substituído por um título ZX81 confirmado ainda não convertido:

- **The 'Jump' Subroutine**, seção da **Parte B (0F55H–1DFFH)** de **The Complete Timex TS1000/Sinclair ZX81 ROM Disassembly**, de **Ian Logan** e **Frank O'Hara** (Melbourne House, **1982**): no corpo da edição, **offset 2F**, **jump** em **1C23** executa um salto incondicional ao ser chamado pelo literal **2F**, e também é usado por **DECREASE THE COUNTER** e por **JUMP ON TRUE**; o próximo literal é o tamanho do salto, posto em **E'**; se **E'** é negativo, **A** vira **FF**, senão **A** vira **00**, e **H'L'** recebe o novo ponteiro do próximo literal;
- o corpo da edição confere: é material do ZX81/TS1000, não de Spectrum nem de ZX80.

Anti-duplicado: slug `the-jump-subroutine`, título e fonte livro+ano+parte+seção (JUMP, offset 2F, início 1C23) foram conferidos no catálogo, em `repo/` e em todas as pastas `sequencia-*/`, incluindo variantes com e sem hífen (`thejumpsubroutine`, `jump-subroutine`, `the-jumpsubroutine`) e as pastas paralelas da sequência 517 — livres (menções a 1C23 nas seções vizinhas Jump on True/Decrease the Counter/Code não são esta seção; The 'Number and Number' Operation, The 'Comparison' Operations e The 'STK-PNTRS' Subroutine já estavam tomados por conversores paralelos da 517 e foram evitados). A pasta reservada `cogitado-chapelmen-apprentice-rat/` foi renomeada para o slug final só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica foi recriada a partir do título e da descrição pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil), **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda com as 7 perguntas e **ENTER** começa no teclado. Começar pelo joystick 1 também é possível — quem começa escolhe o controle, sem misturar.
- Cada rodada gira por uma das **7 perguntas**, em ciclo, tiradas da seção: **OFFSET?** (offset 2F), **INICIO?** (jump em 1C23), **SALTO?** (salto sempre, incondicional), **TAMANHO?** (o tamanho vem no próximo literal), **NEGATIVO?** (tamanho negativo, A vira FF), **POSITIVO?** (tamanho positivo, A vira 00) e **PARTE?** (a seção é da Parte B).
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor `>` entre os **4 cartões** em 2×2, com a resposta embaralhada e distratores vizinhos da própria seção (00/31/2E, 1C24/1C2F/1C17, SE TRUE/SE FALS/NUNCA, ANTERIO/REG B/PILHA, 00/7F/80, FF/01/7F, A/C/D); **M** (ou fogo) confirma. Erro ou tempo esgotado custa uma vida, e a mensagem mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante, 10 por acerto da sequência e 50 extras nas perguntas de NEGATIVO e POSITIVO. **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade da cota ganha-se uma vida extra. Cumprir a cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta ao título. **Q** é inerte no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha de informação mostra rodada, tempo e sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- A seção original é material de referência da desmontagem da ROM; virou partida solo curta: quiz de 4 cartões sobre as 7 perguntas da seção The 'Jump' Subroutine, com distratores vizinhos, níveis, tempo, vidas, cota, pontos e bônus do padrão da frente. Da seção vêm o tema, o título e os fatos (offset 2F, início 1C23, salto incondicional, tamanho no próximo literal, negativo FF, positivo 00, Parte B).
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/the-jump-subroutine.c`) gera três versões, cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-jump-subroutine.wav` / `.cas` | `the-jump-subroutine-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-jump-subroutine-mono.wav` / `.cas` | `the-jump-subroutine-mono-basic.wav` / `.cas` |
| SG6 em blocos | `the-jump-subroutine-sg6.wav` / `.cas` | `the-jump-subroutine-sg6-basic.wav` / `.cas` |

Na CG6, fundo verde, textos amarelos e destaques vermelhos. Na RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos elementos em blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (pergunta, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `the-jump-subroutine` | `$3488` |
| `the-jump-subroutine-basic` | `$3666` |
| `the-jump-subroutine-mono` | `$34AB` |
| `the-jump-subroutine-mono-basic` | `$3689` |
| `the-jump-subroutine-sg6` | `$362C` |
| `the-jump-subroutine-sg6-basic` | `$380A` |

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
