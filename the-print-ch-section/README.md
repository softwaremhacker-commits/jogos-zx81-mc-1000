# The 'Print-Ch' Section — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 557 da frente ZX 81 - MC 1000. Uma pergunta
sobre a seção PRINT-CH da ROM do ZX81 aparece com 4 cartões:
acerte a resposta antes de o tempo acabar.

## Origem e troca declarada

O cogitado reservado da sequência era **“Harrismen Apprentice Rat”**. Não foi localizada edição
ZX81/TS1000 confirmada desse título nas buscas. Pela
regra de troca da frente, ele foi substituído por uma
seção ZX81/TS1000 confirmada ainda não convertida:

- **The 'Print-Ch' Section**, rótulo PRINT-CH (07F1)
  dentro da subrotina PRINTING, item ii) Printing
  characters, em *The Complete Timex
  TS1000/Sinclair ZX81 ROM Disassembly*, de Ian
  Logan e Frank O'Hara, Melbourne House, 1982,
  Parte A (0000H–0F54H);
- o corpo da edição foi conferido: é ZX81/TS1000
  (PRINT-CH em 07F1 faz RES 0,(FLAGS) e cai em
  PRINT-SP em 07F5; com o bit 1 de FLAGS ligado,
  saída para a impressora, desvia para LPRINT-A
  em 0802; sem impressora, chama ENTER-CH em
  0808 para pôr o caractere na tela; o restart
  PRINT-A em 0010 manda para PRINT-CH quando o
  código em A não é zero, e para PRINT-SP quando
  é zero, o espaço), não Spectrum nem ZX80. As
  seções vizinhas PRINT-SP (07F5) e OUT-CH
  (07EE), já convertidas, são outras; esta é a
  entrada de impressão de caractere.

Anti-duplicado: slug `the-print-ch-section`, título, variantes com e
sem hífen e fonte+seção foram conferidos no
catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo as paralelas da sequência
557 (Halseymen, Junctioncitymen e Monroemen
Apprentice Rat) — livres. A pasta reservada
`cogitado-harrismen-apprentice-rat/` foi renomeada
para `the-print-ch-section/` só após confirmar que o destino não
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
  início do PRINT-CH (07F1), primeira instrução
  que limpa o bit 0 de FLAGS (RES 0), quando o
  PRINT-A manda para cá (código em A não zero),
  rótulo seguinte em que cai (PRINT-SP), destino
  com o bit 1 de FLAGS ligado, saída para a
  impressora (LPRINT-A), endereço do ENTER-CH
  chamado sem impressora (0808) e a parte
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

- A seção virou quiz de 4 cartões sobre o PRINT-CH,
  com níveis, cota 6/10, vidas, pontos e bônus —
  acréscimos do padrão da frente para partida solo
  curta. Do original vêm os fatos perguntados
  (07F1, RES 0, A não zero, PRINT-SP, LPRINT-A
  com o bit 1 de FLAGS, ENTER-CH em 0808
  e Parte A).
- Perguntas e cartões são novos, em português e sem
  acentos, como no padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).

## Versões e fitas

O mesmo fonte C (`src/the-print-ch-section.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-print-ch-section.wav` / `the-print-ch-section.cas` | `the-print-ch-section-basic.wav` / `the-print-ch-section-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-print-ch-section-mono.wav` / `the-print-ch-section-mono.cas` | `the-print-ch-section-mono-basic.wav` / `the-print-ch-section-mono-basic.cas` |
| SG6 em blocos | `the-print-ch-section-sg6.wav` / `the-print-ch-section-sg6.cas` | `the-print-ch-section-sg6-basic.wav` / `the-print-ch-section-sg6-basic.cas` |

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
| `the-print-ch-section` | `$31A3` |
| `the-print-ch-section-basic` | `$3381` |
| `the-print-ch-section-mono` | `$31C6` |
| `the-print-ch-section-mono-basic` | `$33A4` |
| `the-print-ch-section-sg6` | `$3347` |
| `the-print-ch-section-sg6-basic` | `$3525` |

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
