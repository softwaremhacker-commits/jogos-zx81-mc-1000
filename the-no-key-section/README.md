# The 'No-Key' Section — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 580 da frente ZX 81 - MC 1000.
O trecho da rotina principal de exibição da ROM do ZX81
para onde o fluxo vai quando não há tecla nova vira quiz:
diante de uma pergunta sobre o endereço de início, a rotina
que a contém, de onde o salto chega, para onde HL aponta,
onde espera, por que porta sai e quem chama depois,
escolhe-se, entre quatro cartões, a resposta certa, antes
que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"Warrentonmen
Apprentice Rat"** (série Apprentice Rat). Não foi localizada
edição ZX81/TS1000 confirmada desse título nas buscas — sem
jogo ZX81 localizado com esse título. Pela regra de troca da
frente, ele foi substituído por um título ZX81 confirmado
ainda não convertido:

- **The 'No-Key' Section**, rótulo **NO-KEY** em **0264**,
  na seção **DISPLAY ROUTINES ii** (a rotina principal de
  exibição), **Parte A (0000H–0F54H)** de **The Complete
  Timex TS1000/Sinclair ZX81 ROM Disassembly**, de **Ian
  Logan** e **Frank O'Hara** (Melbourne House, **1982**):
  no corpo da edição, **DISPLAY-2 (023E)** lê o teclado,
  coleta LAST-K, testa DEBOUNCE e, sem tecla nova, salta
  **JR NZ** para **NO-KEY (0264)**; NO-KEY aponta HL para
  **DEBOUNCE**, espera em **LOOP-B (026A)**, atualiza o
  DEBOUNCE, sai pela porta **00FF**, coleta o D-FILE e
  chama **DISPLAY-3 (0292)** e DISPLAY-5 (02B5), voltando
  a DISPLAY-1 (0229);
- o corpo da edição confere: é material do ZX81/TS1000,
  não de Spectrum nem de ZX80.

Anti-duplicado: slug `the-no-key-section`, título e fonte
livro+ano+parte+seção (NO-KEY, início 0264, Parte A,
DISPLAY ROUTINES ii) foram conferidos nos 3 catálogos
(`CATALOGO-ZX81.md`, `catalogo-faixa-b.md`,
`catalogo-faixa-c.md`), em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes com e sem hífen
(`no-key`, `nokey` — nenhuma ocorrência como título
convertido; 0264 só aparece citado dentro da entrada do
Display-2 já convertido) e as pastas paralelas das
sequências 579 e 580 — livres. Candidatos descartados:
Micro-Mouse (já convertido, do livro do Hartnell) e
Tourist Trap (no corpo da ZX Computing de verão de 1982 é
aventura de ZX80 4K, e a da ZX Computing de ago/set 1983 é
de Spectrum 48K). A pasta reservada
`cogitado-warrentonmen-apprentice-rat/` foi renomeada para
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
  tiradas da seção: **INICIO?** (começa em 0264),
  **DENTRO?** (dentro das rotinas DISPLAY), **CHEGA?**
  (chega de DISPLAY-2, no JR NZ), **APONTA?** (HL aponta
  para DEBOUNCE, cartão `DBOUNCE`), **ESPERA?** (espera em
  LOOP-B), **SAI?** (sai pela porta 00FF) e **CHAMA?**
  (chama DISPLAY-3 em 0292).
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor
  `>` entre os **4 cartões** em 2×2, com a resposta
  embaralhada e distratores vizinhos da própria seção
  (023E/0292/02A9, KEYTBL/NMI/ERROR2, KEYBRD/NMI-CNT/
  ERROR-2, FRAMES/MARGIN/CDFLAG, LOOP-11/EACH-LN/WAIT-INT,
  00FE/00FD/02BB, 023E/02BB/0229); **M** (ou fogo)
  confirma. Erro ou tempo esgotado custa uma vida, e a
  mensagem mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e
  difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante e 10
  por acerto da sequência (mais 50 nas perguntas APONTA e
  SAI). **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na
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
  as 7 perguntas da seção The 'No-Key' Section, com
  distratores vizinhos, níveis, tempo, vidas, cota, pontos
  e bônus do padrão da frente. Da seção vêm o tema, o título
  e os fatos (início 0264, dentro das rotinas DISPLAY,
  chegada de DISPLAY-2 no JR NZ, HL para DEBOUNCE, espera
  em LOOP-B, saída pela porta 00FF, DISPLAY-3 em 0292,
  Parte A). Os cartões abreviam DISPLAY-2 para `DISPL-2`,
  KEYBOARD para `KEYBRD`, NMI-CONT para `NMI-CNT` e
  DEBOUNCE para `DBOUNCE`, para caberem na tela.
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/the-no-key-section.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-no-key-section.wav` / `.cas` | `the-no-key-section-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-no-key-section-mono.wav` / `.cas` | `the-no-key-section-mono-basic.wav` / `.cas` |
| SG6 em blocos | `the-no-key-section-sg6.wav` / `.cas` | `the-no-key-section-sg6-basic.wav` / `.cas` |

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
| `the-no-key-section` | `$34ED` |
| `the-no-key-section-basic` | `$36CB` |
| `the-no-key-section-mono` | `$3510` |
| `the-no-key-section-mono-basic` | `$36EE` |
| `the-no-key-section-sg6` | `$3691` |
| `the-no-key-section-sg6-basic` | `$386F` |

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
