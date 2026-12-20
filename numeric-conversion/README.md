# Numeric Conversion — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 286 da frente ZX 81 - MC 1000. Um painel de oito
interruptores de bit: ligue os bits certos para montar o
número-alvo e teste o circuito antes que a faísca roube seu
tempo.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Fox, the Hare
and the Hound”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um clássico ZX81
confirmado ainda não convertido:

- **Numeric Conversion**, programa ZX81 de ***The ZX81 Pocket
  Book***, de **Trevor Toms**, **Phipps Associates**, **1981**,
  **p. 89** (sumário do livro; rotina de conversão entre
  bases numéricas).

Anti-duplicado: slug `numeric-conversion`, título e fonte
foram conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes de grafia com e sem hífen
— livres. Candidato descartado durante o trabalho: **Dice
Simulation**, do mesmo livro (p. 86), surgiu na sequência 286
por outro conversor e foi abandonado em favor deste título.
A pasta reservada `the-fox-the-hare-and-the-hound/` foi
renomeada para `numeric-conversion/` só após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título/descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 conversões), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo joystick
  1 também é possível — quem começa escolhe o controle, sem
  misturar.
- O painel tem **oito interruptores** valendo **128, 64, 32,
  16, 8, 4, 2 e 1**. **O/P** move o cursor entre eles, **M**
  (ou fogo) liga/desliga o bit, **A** (ou cima) **testa o
  circuito** e **Z** (ou baixo) limpa todos os bits. No
  joystick 1, as direções e o fogo fazem o mesmo.
- **Nível fácil:** alvo em decimal, rótulos dos bits e valor
  atual à vista, 45 s por conversão. **Normal:** alvo e valor
  em **hexadecimal** (dois dígitos), 35 s. **Difícil:** alvo
  decimal **sem rótulos e sem valor à vista**, 25 s.
- Testar com o valor certo vale **50 + 25 por nível +
  segundos restantes**; testar errado dá **curto** e custa
  uma vida, assim como deixar o tempo acabar.
- A **faísca** cruza o fio de cima de tempos em tempos
  (aviso “FAISCA VEM!”); se chegar ao fim antes do seu teste,
  rouba **5 s** do relógio.
- **Cota:** 6 conversões (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, conversões/cota e vidas, o alvo, o
  valor atual (quando o nível permite) e o tempo.

## Adaptações declaradas

- Do original vêm o tema e a conversão entre bases; o painel
  de interruptores, o teste com curto, a faísca que rouba
  tempo, o relógio por conversão, pontos, vidas, cota e bônus
  são acréscimos do padrão da frente, com desenhos próprios.
- Na SG6 os rótulos individuais dos bits não cabem sob cada
  interruptor: a linha de opções resume “BITS 128 A 1”.
- Controles do MC-1000 (O/P, M, A/Z ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/numeric-conversion.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de
cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `numeric-conversion.wav` / `numeric-conversion.cas` | `numeric-conversion-basic.wav` / `numeric-conversion-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `numeric-conversion-mono.wav` / `numeric-conversion-mono.cas` | `numeric-conversion-mono-basic.wav` / `numeric-conversion-mono-basic.cas` |
| SG6 em blocos | `numeric-conversion-sg6.wav` / `numeric-conversion-sg6.cas` | `numeric-conversion-sg6-basic.wav` / `numeric-conversion-sg6-basic.cas` |

Na CG6, painel azul, interruptores ligados amarelos e
desligados verdes, cursor e faísca vermelhos. Na RG6,
desenhos pretos sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar também
em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena 20×10
  são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `numeric-conversion` | `$315F` |
| `numeric-conversion-basic` | `$333D` |
| `numeric-conversion-mono` | `$3141` |
| `numeric-conversion-mono-basic` | `$331F` |
| `numeric-conversion-sg6` | `$302D` |
| `numeric-conversion-sg6-basic` | `$320B` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor/alvo, espera a faísca cruzar e roubar tempo, monta
  os bits e testa certo e errado de propósito, fecha a cota
  de 6 conversões pelo teclado, além de pausa, cota 10,
  acerto em hexadecimal no nível normal, tempo esgotado no
  difícil e derrota pelo joystick 1:
  - CG6: **107/107**;
  - RG6: **108/108** (checagem extra preto sobre branco);
  - SG6: **107/107**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80; não
  prova carga de fita, som, teclado/joystick físicos nem
  temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid ou
  hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Nada foi publicado no GitHub e nada foi tocado em catálogo,
  `repo/` ou anexos — só esta pasta, completa com 40 itens.
