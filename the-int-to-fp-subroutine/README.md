# The 'Integer to Floating-Point' Subroutine — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 531 da frente ZX 81 - MC 1000.
A sub-rotina que converte o inteiro da linha BASIC para ponto flutuante, na Parte B da desmontagem da ROM do ZX81, vira quiz: diante de uma pergunta sobre o endereço de início, como o primeiro dígito é salvo, o valor inicial, a chamada que empilha cada dígito, quando o laço sai, a conta de cada passagem e o endereço de volta do laço, escolhe-se, entre quatro cartões, a resposta certa, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"The Wineberrymen Apprentice and the Rat"** (série Apprentice Rat). Não foi localizada edição ZX81/TS1000 confirmada desse título nas buscas — sem jogo ZX81 localizado com esse título. Pela regra de troca da frente, ele foi substituído por um título ZX81 confirmado ainda não convertido:

- **The 'Integer to Floating-Point' Subroutine**, seção da **Parte B (0F55H–1DFFH)** de **The Complete Timex TS1000/Sinclair ZX81 ROM Disassembly**, de **Ian Logan** e **Frank O'Hara** (Melbourne House, **1982**): no corpo da edição, **INT-TO-FP** em **1548** converte o inteiro da linha BASIC (a parte inteira de um decimal ou o número de linha) para a forma de ponto flutuante — **PUSH AF** salva o primeiro dígito em A, **RST 0028** com **stk-zero (A0)** põe zero como último valor e **POP AF** restaura o dígito; o laço **NXT-DGT-2** em **154D** chama **STK-DIGIT (1514)** e sai com **RET C** se o caractere não for dígito; na calculadora, **exchange**, **stk-ten (A4)**, **multiply** e **addition** fazem o valor virar **×10 + dígito**; **RST 0020 (NEXT-CH)** traz o próximo caractere e o laço repete em **154D**;
- o corpo da edição confere: é material do ZX81/TS1000, não de Spectrum nem de ZX80.

Anti-duplicado: slug `the-int-to-fp-subroutine`, título e fonte livro+ano+parte+seção (INT-TO-FP, início 1548) foram conferidos no catálogo, em `repo/` e em todas as pastas `sequencia-*/`, incluindo variantes com e sem hífen (`theinttofpsubroutine`, `inttofp`, `integer-to-floating-point`, `1548` — este só como vizinho/distrator, por exemplo no README da seção Dec-To-FP da sequência 530, que chama INT-TO-FP) e as pastas paralelas da sequência 531 — livres (as paralelas ocupavam seções vizinhas distintas: STK-DIGIT, E-Format to Floating-Point e NXT-DGT-2). A pasta reservada `cogitado-wineberrymen-apprentice-rat/` foi renomeada para o slug final só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica foi recriada a partir do título e da descrição pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil), **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda com as 7 perguntas e **ENTER** começa no teclado. Começar pelo joystick 1 também é possível — quem começa escolhe o controle, sem misturar.
- Cada rodada gira por uma das **7 perguntas**, em ciclo, tiradas da seção: **INICIO?** (começa em 1548), **SALVA?** (PUSH AF salva o 1º dígito), **ZERO?** (stk-zero A0 põe o zero inicial), **DIGITO?** (STK-DIGIT em 1514 empilha o dígito), **SAI SE?** (sai se não for dígito), **CONTA?** (valor ×10 + dígito) e **VOLTA?** (o laço volta a 154D).
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor `>` entre os **4 cartões** em 2×2, com a resposta embaralhada e distratores vizinhos da própria seção (1514/1520/155A, PUSH BC/PUSH HL/POP AF, A1 UM/A4 DEZ/34 FIM, LETRA/PONTO/VIRGULA, X2+DIG//10+DIG/+10+DIG); **M** (ou fogo) confirma. Erro ou tempo esgotado custa uma vida, e a mensagem mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante e 10 por acerto da sequência. **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade da cota ganha-se uma vida extra. Cumprir a cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta ao título. **Q** é inerte no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha de informação mostra rodada, tempo e sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- A seção original é material de referência da desmontagem da ROM; virou partida solo curta: quiz de 4 cartões sobre as 7 perguntas da seção The 'Integer to Floating-Point' Subroutine, com distratores vizinhos, níveis, tempo, vidas, cota, pontos e bônus do padrão da frente. Da seção vêm o tema, o título e os fatos (início 1548, PUSH AF, zero A0, chamada 1514, saída se não for dígito, conta ×10+dígito, volta 154D, Parte B).
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/the-int-to-fp-subroutine.c`) gera três versões, cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-int-to-fp-subroutine.wav` / `.cas` | `the-int-to-fp-subroutine-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-int-to-fp-subroutine-mono.wav` / `.cas` | `the-int-to-fp-subroutine-mono-basic.wav` / `.cas` |
| SG6 em blocos | `the-int-to-fp-subroutine-sg6.wav` / `.cas` | `the-int-to-fp-subroutine-sg6-basic.wav` / `.cas` |

Na CG6, fundo verde, textos amarelos e destaques vermelhos. Na RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos elementos em blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (pergunta, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `the-int-to-fp-subroutine` | `$34D9` |
| `the-int-to-fp-subroutine-basic` | `$36B7` |
| `the-int-to-fp-subroutine-mono` | `$34FC` |
| `the-int-to-fp-subroutine-mono-basic` | `$36DA` |
| `the-int-to-fp-subroutine-sg6` | `$367D` |
| `the-int-to-fp-subroutine-sg6-basic` | `$385B` |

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
