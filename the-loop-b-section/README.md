# The 'Loop-B' Section — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 590 da frente ZX 81 - MC 1000.
O laço de espera das rotinas de tela da ROM do ZX81 vira
quiz: diante de uma pergunta sobre o endereço de início,
a instrução executada, para onde ela salta, o que carrega
o registrador B logo depois, a porta de saída, o que se
chama no fim e em que parte do livro a seção fica,
escolhe-se, entre quatro cartões, a resposta certa, antes
que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"Lowellmen
Apprentice Rat"**. Não foi localizada edição ZX81/TS1000
confirmada desse título nas buscas — sem jogo ZX81
localizado com esse título. Pela regra de troca da
frente, ele foi substituído por um título ZX81
confirmado ainda não convertido:

- **The 'Loop-B' Section**, rótulo **LOOP-B** em **026A**,
  nas rotinas de tela (**DISPLAY**), **Parte A
  (0000H–0F54H)** de **The Complete Timex
  TS1000/Sinclair ZX81 ROM Disassembly**, de **Ian Logan**
  e **Frank O'Hara** (Melbourne House, **1982**): no corpo
  da edição, LOOP-B é o laço `DJNZ 026A,LOOP-B` logo após
  **NO-KEY (0264**: `LD HL,+DEBOUNCE`, `CCF`, `RL B`);
  depois vêm `LD B,(HL)`, `LD A,E`, `CP +FE`, `SBC A,A`,
  `LD B,+1F`, `OR (HL)`, `AND B`, `RRA`, `LD (HL),A`,
  `OUT (+FF),A`, `LD HL,(D-FILE)`, `SET 7,H` e
  `CALL 0292,DISPLAY-3`;
- o corpo da edição confere: é material do ZX81/TS1000,
  não de Spectrum nem de ZX80.

Anti-duplicado: slug `the-loop-b-section`, título e
fonte livro+ano+parte+seção (LOOP-B, início 026A,
Parte A, rotinas de tela) foram conferidos nos
3 catálogos (`CATALOGO-ZX81.md`, `catalogo-faixa-b.md`,
`catalogo-faixa-c.md`), em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes com e sem hífen
(`loop-b`, `loopb`, `the-loop-b` — nenhuma ocorrência
como título/slug; LOOP-B só aparece citado dentro da
entrada de The 'No-Key' Section) e as pastas paralelas
das sequências 589 e 590 — livres. A pasta reservada
`cogitado-lowellmen-apprentice-rat/` foi renomeada
para o slug final logo ao decidir o substituto, como
reserva imediata, e as pastas de `sequencia-589/` e
`sequencia-590/` foram reconferidas antes de finalizar,
sem slug igual de outro conversor.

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
  tiradas da seção: **INICIO?** (começa em 026A),
  **EXECUTA?** (executa DJNZ), **SALTA P/?** (salta para o
  próprio LOOP-B), **DEPOIS?** (carrega B de `(HL)`, cartão
  `B,(HL)`), **SAIDA?** (sai pela porta +FF, cartão
  `OUT+FF`), **CHAMA?** (chama DISPLAY-3, cartão `DISP-3`)
  e **NO LIVRO PARTE?** (Parte A, cartão `PT-A`).
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor
  `>` entre os **4 cartões** em 2×2, com a resposta
  embaralhada e distratores vizinhos da própria seção
  (0264/0292/02B5, JP/CALL/RET, NO-KEY/DISPLAY-3/
  DISPLAY-5, `B,+1F`/`A,E`/`HL D-F`, OUT+FE/IN+FE/OUT+FB,
  DISPLAY-5/KEYBOARD/DISPLAY, Parte B/apêndice/índice);
  **M** (ou fogo) confirma. Erro ou tempo esgotado custa
  uma vida, e a mensagem mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e
  difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante e 10
  por acerto da sequência (mais 50 nas perguntas DEPOIS e
  CHAMA). **Cota:** 6 acertos (padrão) ou 10. São 3 vidas;
  na metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha de
  informação mostra rodada, tempo e sequência
  (`ROD2 T17 SEQ1`).

## Adaptações declaradas

- A seção original é material de referência da desmontagem
  da ROM; virou partida solo curta: quiz de 4 cartões sobre
  as 7 perguntas da seção The 'Loop-B' Section, com
  distratores vizinhos, níveis, tempo, vidas, cota, pontos
  e bônus do padrão da frente. Da seção vêm o tema, o título
  e os fatos (início 026A, DJNZ, salto para o próprio
  LOOP-B, `LD B,(HL)` depois, `OUT (+FF),A`, chamada a
  DISPLAY-3, Parte A do livro). Os cartões abreviam
  DISPLAY-3, DISPLAY-5, KEYBOARD, DISPLAY e Parte A/B, para
  caberem na tela.
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/the-loop-b-section.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-loop-b-section.wav` / `.cas` | `the-loop-b-section-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-loop-b-section-mono.wav` / `.cas` | `the-loop-b-section-mono-basic.wav` / `.cas` |
| SG6 em blocos | `the-loop-b-section-sg6.wav` / `.cas` | `the-loop-b-section-sg6-basic.wav` / `.cas` |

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
| `the-loop-b-section` | `$34F4` |
| `the-loop-b-section-basic` | `$36D2` |
| `the-loop-b-section-mono` | `$3517` |
| `the-loop-b-section-mono-basic` | `$36F5` |
| `the-loop-b-section-sg6` | `$3698` |
| `the-loop-b-section-sg6-basic` | `$3876` |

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
