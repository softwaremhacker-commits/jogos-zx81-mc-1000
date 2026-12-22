# The 'Print-End' Section — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 582 da frente ZX 81 - MC 1000.
A rotina da ROM do ZX81 que fecha um comando PRINT
imprimindo a nova linha vira quiz: diante de uma pergunta
sobre o endereço de início, a primeira chamada, o código
do N/L, o restart usado, quando imprime, que flag lê e em
que parte/página está, escolhe-se, entre quatro cartões, a
resposta certa, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"Cathlametmen
Apprentice Rat"** (série Apprentice Rat). Não foi localizada
edição ZX81/TS1000 confirmada desse título nas buscas — sem
jogo ZX81 localizado com esse título. Pela regra de troca da
frente, ele foi substituído por um título ZX81 confirmado
ainda não convertido:

- **The 'Print-End' Section**, rótulo **PRINT-END** em
  **0B84**, item **xi** das rotinas do comando PRINT,
  **Parte A (0000H–0F54H)**, **p. 19**, de **The Complete
  Timex TS1000/Sinclair ZX81 ROM Disassembly**, de **Ian
  Logan** e **Frank O'Hara** (Melbourne House, **1982**):
  no corpo da edição, PRINT-END lê a flag de sintaxe e,
  durante a execução da linha, imprime o caractere N/L —
  **CALL 0AC5,UNSTACK-Z**, **LD A,+76**, **RST 0010**
  (PRINT-A) e **RET**; a rotina seguinte é FIELD (0B8B);
- o corpo da edição confere: é material do ZX81/TS1000,
  não de Spectrum nem de ZX80.

Anti-duplicado: slug `the-print-end-section`, título e fonte
livro+ano+parte+seção (PRINT-END, início 0B84, Parte A,
p. 19, item xi) foram conferidos nos 3 catálogos
(`CATALOGO-ZX81.md`, `catalogo-faixa-b.md`,
`catalogo-faixa-c.md`), em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes com e sem hífen
(`print-end`, `printend` — nenhuma ocorrência como título
convertido) e as pastas paralelas das sequências 581 e 582
— livres. A pasta reservada
`cogitado-cathlametmen-apprentice-rat/` foi renomeada para
o slug final logo ao decidir o substituto, só após
confirmar que o destino não existia, e reconferida antes
de finalizar.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda
  com as 7 perguntas e **ENTER** começa no teclado. Começar
  pelo joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- Cada rodada gira por uma das **7 perguntas**, em ciclo,
  tiradas da seção: **INICIO?** (começa em 0B84),
  **CHAMA?** (chama primeiro UNSTACK-Z, cartão `UNSTK-Z`),
  **CODIGO?** (código do N/L é +76), **VIA?** (imprime via
  RST 0010), **QUANDO?** (imprime na execução da linha),
  **FLAG?** (lê a flag de sintaxe) e **PARTE?** (Parte A,
  p. 19).
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor
  `>` entre os **4 cartões** em 2×2, com a resposta
  embaralhada e distratores vizinhos da própria seção
  (0B8B/0B55/0ACF, FIELD/PR-STK/SCANNING, +7F/+00/+E3,
  RST0008/RST0028/RST0030, SINTAXE/SAVE/LOAD,
  S-POSN/PR-CC/DF-SZ, B P.19/A P.20/B P.82); **M** (ou fogo)
  confirma. Erro ou tempo esgotado custa uma vida, e a
  mensagem mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e
  difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante e 10
  por acerto da sequência (mais 50 nas perguntas VIA e
  FLAG). **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha de
  informação mostra rodada, tempo e sequência
  (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- A seção original é material de referência da desmontagem
  da ROM; virou partida solo curta: quiz de 4 cartões sobre
  as 7 perguntas da seção The 'Print-End' Section, com
  distratores vizinhos, níveis, tempo, vidas, cota, pontos
  e bônus do padrão da frente. Da seção vêm o tema, o título
  e os fatos (início 0B84, chamada a UNSTACK-Z em 0AC5,
  código +76 do N/L, RST 0010, impressão na execução da
  linha, leitura da flag de sintaxe, Parte A p. 19). Os
  cartões abreviam UNSTACK-Z para `UNSTK-Z` e PRINT-STK
  para `PR-STK`, para caberem na tela.
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/the-print-end-section.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-print-end-section.wav` / `.cas` | `the-print-end-section-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-print-end-section-mono.wav` / `.cas` | `the-print-end-section-mono-basic.wav` / `.cas` |
| SG6 em blocos | `the-print-end-section-sg6.wav` / `.cas` | `the-print-end-section-sg6-basic.wav` / `.cas` |

Na CG6, fundo verde, textos amarelos e destaques vermelhos.
Na RG6, desenhos pretos sobre fundo branco. Na SG6, os
mesmos elementos em blocos sobre fundo preto, com o placar
também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (pergunta,
  cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `the-print-end-section` | `$350D` |
| `the-print-end-section-basic` | `$36EB` |
| `the-print-end-section-mono` | `$3530` |
| `the-print-end-section-mono-basic` | `$370E` |
| `the-print-end-section-sg6` | `$36B1` |
| `the-print-end-section-sg6-basic` | `$388F` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a
  pergunta da memória, confere a resposta certa da seção,
  cartões distintos e resposta única, move o cursor 2×2 nos
  quatro sentidos, confirma o certo até fechar a cota de 6
  pelo teclado e um acerto pelo joystick 1, além de Q
  inerte, pausa, cota 10 e derrota por erros:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre branco);
  - SG6: **93/93**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos nem
  temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid ou
  hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
