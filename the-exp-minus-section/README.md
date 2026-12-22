# The 'Exp-Minus' Section — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 534 da frente ZX 81 - MC 1000.
A seção do formato decimal com expoente negativo da desmontagem da ROM do ZX81, dentro de PRINT-FP na Parte B, vira quiz: diante de uma pergunta sobre o endereço de início, o formato pedido, quantos zeros, o que se imprime primeiro, os códigos do ponto e do zero e por onde se sai, escolhe-se, entre quatro cartões, a resposta certa, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"The Willamettemen Apprentice and the Rat"** (série Apprentice Rat). Não foi localizada edição ZX81/TS1000 confirmada desse título nas buscas — sem jogo ZX81 localizado com esse título, é conto/fábula clássica. Pela regra de troca da frente, ele foi substituído por um título ZX81 confirmado ainda não convertido:

- **The 'Exp-Minus' Section**, seção da **Parte B (0F55H–1DFFH)**, de **The Complete Timex TS1000/Sinclair ZX81 ROM Disassembly**, de **Ian Logan** e **Frank O'Hara** (Melbourne House, **1982**): no corpo da edição, **EXP-MINUS** em **16B2** é o formato decimal quando o expoente é negativo mas na faixa de impressão simples (`.000...dddd`, com até 4 zeros) — **NEG** e **LD B,A** contam os zeros, **LD A,+1B** e **RST 0010,PRINT-A** imprimem o ponto decimal, **LD A,+1C** dá o zero e o laço **OUT-ZEROS** em 16BA imprime os zeros com **DJNZ**, saindo via **TEST-DONE** em 16C8 para imprimir os dígitos;
- o corpo da edição confere: é material do ZX81/TS1000, não de Spectrum nem de ZX80.

Anti-duplicado: slug `the-exp-minus-section`, título e fonte livro+ano+parte+seção (EXP-MINUS, início 16B2, Parte B) foram conferidos no catálogo, em `repo/` e em todas as pastas `sequencia-*/`, incluindo variantes com e sem hífen (`exp-minus`, `expminus`, `exp minus` — zero ocorrências) e as pastas paralelas da sequência 534 — livres. (Um primeiro substituto cogitado, Fetch-Two, foi abandonado ao surgir pasta paralela da mesma seção, `the-fetch-two-numbers-subroutine/`.) A pasta reservada `cogitado-willamettemen-apprentice-rat/` foi renomeada para o slug final só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica foi recriada a partir do título e da descrição pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil), **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda com as 7 perguntas e **ENTER** começa no teclado. Começar pelo joystick 1 também é possível — quem começa escolhe o controle, sem misturar.
- Cada rodada gira por uma das **7 perguntas**, em ciclo, tiradas da seção: **INICIO?** (começa em 16B2), **FORMATO?** (formato decimal), **ZEROS?** (até 4 zeros), **PRIMEIRO?** (imprime o ponto primeiro), **PONTO?** (código do ponto é +1B), **ZERO?** (código do zero é +1C) e **SAI?** (sai via TEST-DONE, em 16C8).
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor `>` entre os **4 cartões** em 2×2, com a resposta embaralhada e distratores vizinhos da própria seção (1682/16BF/16C2, E-FORM/INTEIRO/HEXA, ATE 8/ATE 2/ATE 13, ZERO/E/SINAL, +1C/+2A/+16, +1B/+2A/+15, 16D0/1682/15DB); **M** (ou fogo) confirma. Erro ou tempo esgotado custa uma vida, e a mensagem mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante e 10 por acerto da sequência. **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade da cota ganha-se uma vida extra. Cumprir a cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta ao título. **Q** é inerte no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha de informação mostra rodada, tempo e sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- A seção original é material de referência da desmontagem da ROM; virou partida solo curta: quiz de 4 cartões sobre as 7 perguntas da seção The 'Exp-Minus' Section, com distratores vizinhos, níveis, tempo, vidas, cota, pontos e bônus do padrão da frente. Da seção vêm o tema, o título e os fatos (início 16B2, formato decimal, até 4 zeros, ponto primeiro, código do ponto +1B, código do zero +1C, saída via TEST-DONE em 16C8, Parte B). No cartão da saída vai o endereço 16C8 por largura do cartão.
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/the-exp-minus-section.c`) gera três versões, cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-exp-minus-section.wav` / `.cas` | `the-exp-minus-section-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-exp-minus-section-mono.wav` / `.cas` | `the-exp-minus-section-mono-basic.wav` / `.cas` |
| SG6 em blocos | `the-exp-minus-section-sg6.wav` / `.cas` | `the-exp-minus-section-sg6-basic.wav` / `.cas` |

Na CG6, fundo verde, textos amarelos e destaques vermelhos. Na RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos elementos em blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (pergunta, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `the-exp-minus-section` | `$34C7` |
| `the-exp-minus-section-basic` | `$36A5` |
| `the-exp-minus-section-mono` | `$34EA` |
| `the-exp-minus-section-mono-basic` | `$36C8` |
| `the-exp-minus-section-sg6` | `$366B` |
| `the-exp-minus-section-sg6-basic` | `$3849` |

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
