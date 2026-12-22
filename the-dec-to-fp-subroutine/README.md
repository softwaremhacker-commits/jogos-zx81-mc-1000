# The 'Dec-To-FP' Subroutine — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 530 da frente ZX 81 - MC 1000.
A sub-rotina que converte o número decimal de uma linha BASIC para ponto flutuante, dígito a dígito, na Parte B da desmontagem da ROM do ZX81, vira quiz: diante de uma pergunta sobre o endereço de início, a chamada que forma a parte inteira, o código que testa o ponto, para onde salta sem ponto, onde guarda o 1 da fração, a chamada de cada dígito e por quanto divide o divisor, escolhe-se, entre quatro cartões, a resposta certa, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"The Boysenberrymen Apprentice and the Rat"** (série Apprentice Rat). Não foi localizada edição ZX81/TS1000 confirmada desse título nas buscas — sem jogo ZX81 localizado com esse título. Pela regra de troca da frente, ele foi substituído por um título ZX81 confirmado ainda não convertido:

- **The 'Dec-To-FP' Subroutine**, sub-rotina da **Parte B (0F55H–1DFFH)**, **pp. 26–27**, de **The Complete Timex TS1000/Sinclair ZX81 ROM Disassembly**, de **Ian Logan** e **Frank O'Hara** (Melbourne House, **1982**): no corpo da edição, **DEC-TO-FP** em **14D9** converte os números decimais da linha BASIC, na checagem de sintaxe, para a forma de ponto flutuante, lendo dígito a dígito e deixando o resultado como último valor da pilha da calculadora — **CALL 1548 (INT-TO-FP)** forma a parte inteira, **CP +1B** testa o ponto e, sem ponto, salta a **E-FORMAT (14F5)**; havendo fração, guarda **1 em mem-0** e, em **NXTDGT-1 (14E5)**, chama **STK-DIGIT (1514)** a cada dígito, dividindo o divisor **por 10** (0,1, 0,01, 0,001…) e somando dígito vezes divisor ao último valor;
- o corpo da edição confere: é material do ZX81/TS1000, não de Spectrum nem de ZX80.

Anti-duplicado: slug `the-dec-to-fp-subroutine`, título e fonte livro+ano+parte+páginas+seção (DEC-TO-FP, início 14D9) foram conferidos no catálogo, em `repo/` e em todas as pastas `sequencia-*/`, incluindo variantes com e sem hífen (`thedectofpsubroutine`, `dec-to-fp`, `dectofp`, `decimal-to-floating-point`, `14D9`) e as pastas paralelas da sequência 530 — livres. Um primeiro substituto cogitado, The 'E-Format' Section, foi abandonado porque uma pasta paralela da 530 o ocupou antes; as paralelas ficaram com `the-e-format-section`, `the-d-no-loop-section` e `the-set-stk-b-subroutine`, seções distintas. A pasta reservada `cogitado-boysenberrymen-apprentice-rat/` foi renomeada para o slug final só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica foi recriada a partir do título e da descrição pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil), **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda com as 7 perguntas e **ENTER** começa no teclado. Começar pelo joystick 1 também é possível — quem começa escolhe o controle, sem misturar.
- Cada rodada gira por uma das **7 perguntas**, em ciclo, tiradas da seção: **INICIO?** (começa em 14D9), **INTEIRO?** (a parte inteira chama 1548), **PONTO?** (testa o ponto com CP +1B), **SEM PT?** (sem ponto salta a 14F5), **GUARDA?** (guarda 1 em MEM-0), **DIGITO?** (cada dígito chama 1514) e **DIVIDE?** (o divisor divide por 10).
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor `>` entre os **4 cartões** em 2×2, com a resposta embaralhada e distratores vizinhos da própria seção (14E5/14F5/1548, 1514/14F5/1305, +2A/+15/+16, 14E5/1509/1548, MEMBOT/STKBOT/DEST, 1548/14D9/12DE, POR 2/POR 5/POR 100); **M** (ou fogo) confirma. Erro ou tempo esgotado custa uma vida, e a mensagem mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante e 10 por acerto da sequência. **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade da cota ganha-se uma vida extra. Cumprir a cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta ao título. **Q** é inerte no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha de informação mostra rodada, tempo e sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- A seção original é material de referência da desmontagem da ROM; virou partida solo curta: quiz de 4 cartões sobre as 7 perguntas da seção The 'Dec-To-FP' Subroutine, com distratores vizinhos, níveis, tempo, vidas, cota, pontos e bônus do padrão da frente. Da seção vêm o tema, o título e os fatos (início 14D9, parte inteira em 1548, ponto CP +1B, sem ponto salta a 14F5, 1 em mem-0, dígito em 1514, divisor dividido por 10, Parte B).
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/the-dec-to-fp-subroutine.c`) gera três versões, cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-dec-to-fp-subroutine.wav` / `.cas` | `the-dec-to-fp-subroutine-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-dec-to-fp-subroutine-mono.wav` / `.cas` | `the-dec-to-fp-subroutine-mono-basic.wav` / `.cas` |
| SG6 em blocos | `the-dec-to-fp-subroutine-sg6.wav` / `.cas` | `the-dec-to-fp-subroutine-sg6-basic.wav` / `.cas` |

Na CG6, fundo verde, textos amarelos e destaques vermelhos. Na RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos elementos em blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (pergunta, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `the-dec-to-fp-subroutine` | `$34E8` |
| `the-dec-to-fp-subroutine-basic` | `$36C6` |
| `the-dec-to-fp-subroutine-mono` | `$350B` |
| `the-dec-to-fp-subroutine-mono-basic` | `$36E9` |
| `the-dec-to-fp-subroutine-sg6` | `$368C` |
| `the-dec-to-fp-subroutine-sg6-basic` | `$386A` |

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
