# The 'Floating-Point to A' Subroutine — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 532 da frente ZX 81 - MC 1000.
A sub-rotina curta e vital que põe o último valor da pilha da calculadora no registrador A, na Parte B da desmontagem da ROM do ZX81, vira quiz: diante de uma pergunta sobre o endereço de início, a chamada a FP-TO-BC, o limite do módulo, o retorno fora da faixa, o teste de B, a flag de sinal e o fim bom, escolhe-se, entre quatro cartões, a resposta certa, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"The Chehalemmen Apprentice and the Rat"** (série Apprentice Rat). Não foi localizada edição ZX81/TS1000 confirmada desse título nas buscas — sem jogo ZX81 localizado com esse título, é conto/fábula clássica. Pela regra de troca da frente, ele foi substituído por um título ZX81 confirmado ainda não convertido:

- **The 'Floating-Point to A' Subroutine**, seção da **Parte B (0F55H–1DFFH)**, de **The Complete Timex TS1000/Sinclair ZX81 ROM Disassembly**, de **Ian Logan** e **Frank O'Hara** (Melbourne House, **1982**): no corpo da edição, **FP-TO-A** em **15CD**, chamada ao menos 5 vezes para vários fins; usa **FP-TO-BC** (**158A**) para pôr o último valor da pilha da calculadora no registrador **A** quando possível, testando se o módulo do número arredonda para mais de **255** — se passar, retorna com a flag **carry** setada; senão retorna com o módulo arredondado ao inteiro mais próximo em A e a flag **zero** setada se o número era positivo (resetada, se negativo); o teste de faixa usa **DEC B / INC B** e o fim bom é **FP-A-END** em **15D9**;
- o corpo da edição confere: é material do ZX81/TS1000, não de Spectrum nem de ZX80.

Anti-duplicado: slug `the-floating-point-to-a-subroutine`, título e fonte livro+ano+parte+seção (FP-TO-A, início 15CD) foram conferidos no catálogo, em `repo/` e em todas as pastas `sequencia-*/`, incluindo variantes com e sem hífen (`thefloatingpointtoasubroutine`, `floating-point-to-a`, `fp-to-a`, `fptoa`, `15CD`, `chehalem`) e as pastas paralelas da sequência 532 — livres como título/slug (FP-TO-A só aparece citada dentro de outros quizzes, como POKE e Chr$). A pasta reservada `cogitado-chehalemmen-apprentice-rat/` foi renomeada para o slug final só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica foi recriada a partir do título e da descrição pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil), **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda com as 7 perguntas e **ENTER** começa no teclado. Começar pelo joystick 1 também é possível — quem começa escolhe o controle, sem misturar.
- Cada rodada gira por uma das **7 perguntas**, em ciclo, tiradas da seção: **FP-TO-A INICIO?** (começa em 15CD), **CHAMA FP PARA?** (TO-BC, ou seja FP-TO-BC), **LIMITE DO MODULO?** (255), **SE FORA DA FAIXA?** (CARRY 1), **TESTA B COM?** (DEC INC), **SINAL EM FLAG?** (ZERO) e **FIM BOM FP-A-END?** (15D9).
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor `>` entre os **4 cartões** em 2×2, com a resposta embaralhada e distratores vizinhos da própria seção (158A/15DB/1514, STACK-A/STK-DIG/E-TO-FP, 256/127/65535, CARRY 0/ZERO 1/RET Z, CP 00/AND A/OR C, CARRY/PARITY/HALF, 15CD/15DB/158A); **M** (ou fogo) confirma. Erro ou tempo esgotado custa uma vida, e a mensagem mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante e 10 por acerto da sequência. **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade da cota ganha-se uma vida extra. Cumprir a cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta ao título. **Q** é inerte no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha de informação mostra rodada, tempo e sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- A seção original é material de referência da desmontagem da ROM; virou partida solo curta: quiz de 4 cartões sobre as 7 perguntas da seção The 'Floating-Point to A' Subroutine, com distratores vizinhos, níveis, tempo, vidas, cota, pontos e bônus do padrão da frente. Da seção vêm o tema, o título e os fatos (início 15CD, chama FP-TO-BC 158A, limite do módulo 255, fora da faixa carry setado, testa B com DEC/INC, sinal na flag zero, fim bom FP-A-END 15D9, Parte B).
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/the-floating-point-to-a-subroutine.c`) gera três versões, cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-floating-point-to-a-subroutine.wav` / `.cas` | `the-floating-point-to-a-subroutine-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-floating-point-to-a-subroutine-mono.wav` / `.cas` | `the-floating-point-to-a-subroutine-mono-basic.wav` / `.cas` |
| SG6 em blocos | `the-floating-point-to-a-subroutine-sg6.wav` / `.cas` | `the-floating-point-to-a-subroutine-sg6-basic.wav` / `.cas` |

Na CG6, fundo verde, textos amarelos e destaques vermelhos. Na RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos elementos em blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (pergunta, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `the-floating-point-to-a-subroutine` | `$34FD` |
| `the-floating-point-to-a-subroutine-basic` | `$36DB` |
| `the-floating-point-to-a-subroutine-mono` | `$3520` |
| `the-floating-point-to-a-subroutine-mono-basic` | `$36FE` |
| `the-floating-point-to-a-subroutine-sg6` | `$36A1` |
| `the-floating-point-to-a-subroutine-sg6-basic` | `$387F` |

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
