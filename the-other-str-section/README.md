# The 'Other-Str' Section — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 555 da frente ZX 81 - MC 1000. Uma pergunta
sobre a seção OTHER-STR da ROM do ZX81 aparece com 4 cartões:
acerte a resposta antes de o tempo acabar.

## Origem e troca declarada

O cogitado reservado da sequência era **“Turnermen
Apprentice Rat”**. Não foi localizada edição
ZX81/TS1000 confirmada desse título nas buscas. Pela
regra de troca da frente, ele foi substituído por uma
seção ZX81/TS1000 confirmada ainda não convertida:

- **The 'Other-Str' Section**, rótulo OTHER-STR
  (1B7D) dentro da operação de concatenação de
  strings (strs-add), em *The Complete Timex
  TS1000/Sinclair ZX81 ROM Disassembly*, de Ian
  Logan e Frank O'Hara, Melbourne House, 1982,
  Parte B (0F55H–1DFFH);
- o corpo da edição foi conferido: é ZX81/TS1000
  (a segunda string é copiada pelo mesmo processo,
  dando A$+B$; se nula, salta para STK-PNTRS em
  1B85, senão copia com LDIR; STK-PNTRS deixa HL
  em STKEND-5 e DE em STKEND), não Spectrum nem
  ZX80.

Anti-duplicado: slug `the-other-str-section`, título, variantes
com e sem hífen e fonte+seção foram conferidos no
catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo as paralelas da sequência
555 (Aumsvillemen, Marionmen e Jeffersonmen
Apprentice Rat) — livres. A pasta reservada
`cogitado-turnermen-apprentice-rat/` foi renomeada
para `the-other-str-section/` só após confirmar que o destino
não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública da seção, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil,
  que muda o tempo por rodada), **B** alterna a cota
  (6 ou 10 acertos), **H** abre a ajuda com um exemplo,
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle,
  sem misturar.
- Cada rodada mostra uma pergunta e **4 cartões**; um
  só é a resposta certa. São 7 perguntas da seção:
  início do OTHER-STR (1B7D), qual string é copiada
  pelo mesmo processo (a segunda), resultado da
  cópia (A$+B$), endereço do salto se a segunda é
  nula (STK-PNTRS em 1B85), instrução da cópia
  (LDIR), quanto HL fica abaixo de STKEND (5) e a
  parte do livro (Parte B). Mova o cursor
  com **O/P/A/Z** (ou as direções do joystick 1) e
  confirme com **M** (ou fogo). Acerto vale 100
  pontos mais bônus de tempo e de sequência; erro ou
  tempo esgotado custa uma vida.
- São **3 vidas**; na metade da cota ganha-se uma vida
  extra. Cumprir a cota dá bônus de 300 mais 100 por
  vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado, pois
  é o “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha
  de informação mostra rodada, tempo e sequência.

## Adaptações declaradas

- A seção virou quiz de 4 cartões sobre o
  OTHER-STR, com níveis, cota 6/10, vidas, pontos
  e bônus — acréscimos do padrão da frente para
  partida solo curta. Do original vêm os fatos
  perguntados (1B7D, segunda string, A$+B$, salto
  para 1B85 se nula, LDIR, HL em STKEND-5 e
  Parte B).
- Perguntas e cartões são novos, em português e sem
  acentos, como no padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).

## Versões e fitas

O mesmo fonte C (`src/the-other-str-section.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-other-str-section.wav` / `the-other-str-section.cas` | `the-other-str-section-basic.wav` / `the-other-str-section-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-other-str-section-mono.wav` / `the-other-str-section-mono.cas` | `the-other-str-section-mono-basic.wav` / `the-other-str-section-mono-basic.cas` |
| SG6 em blocos | `the-other-str-section-sg6.wav` / `the-other-str-section-sg6.cas` | `the-other-str-section-sg6-basic.wav` / `the-other-str-section-sg6-basic.cas` |

Na CG6, fundo verde, textos amarelos e destaque
vermelho. Na RG6, desenhos pretos sobre fundo branco.
Na SG6, os mesmos elementos em blocos sobre fundo
preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas são
  redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `the-other-str-section` | `$317F` |
| `the-other-str-section-basic` | `$335D` |
| `the-other-str-section-mono` | `$31A2` |
| `the-other-str-section-mono-basic` | `$3380` |
| `the-other-str-section-sg6` | `$3323` |
| `the-other-str-section-sg6-basic` | `$3501` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, que confere as
  7 perguntas, os 4 cartões e a resposta certa de cada
  uma, joga pelo teclado até cumprir a cota de 6 (com
  vida extra na metade), testa pausa/R/T, cota 10, Q
  inerte, e pelo joystick 1 acerta e depois erra até
  perder as vidas:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre branco);
  - SG6: **93/93**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação
  Z80; não prova carga de fita, som, teclado/joystick
  físicos nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e
  blocos célula a célula, e o placar vai em blocos. O
  EMU1000 não renderiza SG6; para essa versão, use o
  MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
