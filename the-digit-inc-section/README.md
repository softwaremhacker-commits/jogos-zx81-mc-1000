# The 'Digit-Inc' Section — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 555 da frente ZX 81 - MC 1000. Uma pergunta
sobre a seção DIGIT-INC da ROM do ZX81 aparece com 4 cartões:
acerte a resposta antes de o tempo acabar.

## Origem e troca declarada

O cogitado reservado da sequência era **“Marionmen Apprentice Rat”**. Não foi localizada edição
ZX81/TS1000 confirmada desse título nas buscas. Pela
regra de troca da frente, ele foi substituído por uma
seção ZX81/TS1000 confirmada ainda não convertida:

- **The 'Digit-Inc' Section**, rótulo DIGIT-INC (07E2)
  dentro da subrotina PRINTING, item i) Printing
  digits, em *The Complete Timex
  TS1000/Sinclair ZX81 ROM Disassembly*, de Ian
  Logan e Frank O'Hara, Melbourne House, 1982,
  Parte A (0000H–0F54H);
- o corpo da edição foi conferido: é ZX81/TS1000
  (o laço DIGIT-INC em 07E2 soma BC a HL com
  ADD HL,BC, conta o dígito com INC A e repete
  com JR C enquanto há carry; ao sair, SBC HL,BC
  desfaz a última soma, DEC A ajusta o contador
  e JR Z salta para LEAD-SP em 07DC se o dígito
  é zero), não Spectrum nem ZX80. A seção vizinha
  OUT-DIGIT (07E1, XOR A que zera o contador),
  já convertida, é outra; esta é o laço.

Anti-duplicado: slug `the-digit-inc-section`, título, variantes com e
sem hífen e fonte+seção foram conferidos no
catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo as paralelas da sequência
555 (Aumsvillemen, Turnermen e Jeffersonmen
Apprentice Rat) — livres. A pasta reservada
`cogitado-marionmen-apprentice-rat/` foi renomeada
para `the-digit-inc-section/` só após confirmar que o destino não
existia.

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
  início do DIGIT-INC (07E2), instrução que soma
  BC a HL a cada volta (ADD HL), instrução que
  conta o dígito em A (INC A), salto que repete
  enquanto há carry (JR C), instrução que desfaz
  a última soma ao sair (SBC HL), rótulo do salto
  se o dígito é zero (LEAD-SP, em 07DC) e a parte
  do livro (Parte A). Mova o cursor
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

- A seção virou quiz de 4 cartões sobre o DIGIT-INC,
  com níveis, cota 6/10, vidas, pontos e bônus —
  acréscimos do padrão da frente para partida solo
  curta. Do original vêm os fatos perguntados
  (07E2, ADD HL, INC A, JR C, SBC HL, LEAD-SP
  em 07DC e Parte A).
- Perguntas e cartões são novos, em português e sem
  acentos, como no padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).

## Versões e fitas

O mesmo fonte C (`src/the-digit-inc-section.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-digit-inc-section.wav` / `the-digit-inc-section.cas` | `the-digit-inc-section-basic.wav` / `the-digit-inc-section-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-digit-inc-section-mono.wav` / `the-digit-inc-section-mono.cas` | `the-digit-inc-section-mono-basic.wav` / `the-digit-inc-section-mono-basic.cas` |
| SG6 em blocos | `the-digit-inc-section-sg6.wav` / `the-digit-inc-section-sg6.cas` | `the-digit-inc-section-sg6-basic.wav` / `the-digit-inc-section-sg6-basic.cas` |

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
| `the-digit-inc-section` | `$31A0` |
| `the-digit-inc-section-basic` | `$337E` |
| `the-digit-inc-section-mono` | `$31C3` |
| `the-digit-inc-section-mono-basic` | `$33A1` |
| `the-digit-inc-section-sg6` | `$3344` |
| `the-digit-inc-section-sg6-basic` | `$3522` |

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
