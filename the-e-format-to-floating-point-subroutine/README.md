# The 'E Format To Floating-Point' Subroutine — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 531 da frente ZX 81 - MC 1000.
A sub-rotina que converte um número na forma xEm em ponto flutuante, na Parte B da desmontagem da ROM do ZX81, vira quiz: diante de uma pergunta sobre o endereço de início, o offset na calculadora, o resultado, a flag de sinal, o valor de p, o passo maior e o caso negativo, escolhe-se, entre quatro cartões, a resposta certa, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"The Marionberrymen Apprentice and the Rat"** (série Apprentice Rat). Não foi localizada edição ZX81/TS1000 confirmada desse título nas buscas — sem jogo ZX81 localizado com esse título, é conto/fábula clássica. Pela regra de troca da frente, ele foi substituído por um título ZX81 confirmado ainda não convertido:

- **The 'E Format To Floating-Point' Subroutine**, seção da **Parte B (0F55H–1DFFH)**, **pp. 29–30**, de **The Complete Timex TS1000/Sinclair ZX81 ROM Disassembly**, de **Ian Logan** e **Frank O'Hara** (Melbourne House, **1982**): no corpo da edição, **e-to-fp** em **155A**, **offset 38** da calculadora, converte **xEm** (m inteiro positivo ou negativo, no topo da pilha da calculadora e x embaixo dele) no último valor **x×10**m**; o primeiro byte de **mem-0** guarda a flag de sinal, **p = ABS m**, p é reduzido de 7 em 7 multiplicando/dividindo por **10**7** e depois de 1 em 1 por 10, conforme o sinal (se m é negativo, divide), até **END-E** em **1587**;
- o corpo da edição confere: é material do ZX81/TS1000, não de Spectrum nem de ZX80.

Anti-duplicado: slug `the-e-format-to-floating-point-subroutine`, título e fonte livro+ano+parte+páginas+seção (e-to-fp, início 155A, offset 38) foram conferidos no catálogo, em `repo/` e em todas as pastas `sequencia-*/`, incluindo variantes com e sem hífen (`theeformattofloatingpointsubroutine`, `e-format-to-floating`, `e-to-fp`, `etofp`, `155A`, `marionberry`) e as pastas paralelas da sequência 531 — livres (a seção vizinha E-FORMAT/14F5, já convertida na sequência 530, é outra). A pasta reservada `cogitado-marionberrymen-apprentice-rat/` foi renomeada para o slug final só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica foi recriada a partir do título e da descrição pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil), **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda com as 7 perguntas e **ENTER** começa no teclado. Começar pelo joystick 1 também é possível — quem começa escolhe o controle, sem misturar.
- Cada rodada gira por uma das **7 perguntas**, em ciclo, tiradas da seção: **E-TO-FP INICIO?** (começa em 155A), **OFFSET CALC?** (38), **RESULTADO DE XEM?** (X10**M), **SINAL GUARDA EM?** (MEM-0), **P VALE O QUE?** (ABS M), **PASSO MAIOR?** (10**7) e **SE M E NEGATIVO?** (DIVIDE).
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor `>` entre os **4 cartões** em 2×2, com a resposta embaralhada e distratores vizinhos da própria seção (1548/1560/1587, 34/2D/27, X+M/X-M/M10**X, STKEND/CH-ADD/E-LINE, M+1/M-1/10**M, 10/10**6/10**38, MULTIPL/NEGA X/RET NZ); **M** (ou fogo) confirma. Erro ou tempo esgotado custa uma vida, e a mensagem mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante e 10 por acerto da sequência. **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade da cota ganha-se uma vida extra. Cumprir a cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta ao título. **Q** é inerte no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha de informação mostra rodada, tempo e sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- A seção original é material de referência da desmontagem da ROM; virou partida solo curta: quiz de 4 cartões sobre as 7 perguntas da seção The 'E Format To Floating-Point' Subroutine, com distratores vizinhos, níveis, tempo, vidas, cota, pontos e bônus do padrão da frente. Da seção vêm o tema, o título e os fatos (início 155A, offset 38, xEm vira x×10**m, flag de sinal em mem-0, p = ABS m, passo maior 10**7, divide se m é negativo, Parte B pp. 29–30).
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/the-e-format-to-floating-point-subroutine.c`) gera três versões, cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-e-format-to-floating-point-subroutine.wav` / `.cas` | `the-e-format-to-floating-point-subroutine-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-e-format-to-floating-point-subroutine-mono.wav` / `.cas` | `the-e-format-to-floating-point-subroutine-mono-basic.wav` / `.cas` |
| SG6 em blocos | `the-e-format-to-floating-point-subroutine-sg6.wav` / `.cas` | `the-e-format-to-floating-point-subroutine-sg6-basic.wav` / `.cas` |

Na CG6, fundo verde, textos amarelos e destaques vermelhos. Na RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos elementos em blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (pergunta, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `the-e-format-to-floating-point-subroutine` | `$34F3` |
| `the-e-format-to-floating-point-subroutine-basic` | `$36D1` |
| `the-e-format-to-floating-point-subroutine-mono` | `$3516` |
| `the-e-format-to-floating-point-subroutine-mono-basic` | `$36F4` |
| `the-e-format-to-floating-point-subroutine-sg6` | `$3697` |
| `the-e-format-to-floating-point-subroutine-sg6-basic` | `$3875` |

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
