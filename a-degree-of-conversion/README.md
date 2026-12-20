# A Degree of Conversion — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 292 da frente ZX 81 - MC 1000. A tabela de
temperaturas do livro virou quiz: converta entre Fahrenheit,
Celsius e Kelvin nos quatro cartões antes que a frente fria
cruze a tela e roube seu tempo.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Mice and the
Weasels”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um programa ZX81
confirmado ainda não convertido:

- **A Degree of Conversion**, programa ZX81 de **Tim
  Hartnell** em ***Making the Most of Your ZX81*** (Reston,
  1981), página **88**;
- o corpo do livro confere a mecânica: o programa pede a
  menor e a maior temperatura em Fahrenheit que se quer
  converter e o passo em graus, e imprime a tabela com as
  colunas F, C e K, convertendo cada linha para Celsius e
  Kelvin.

Anti-duplicado: slug `a-degree-of-conversion`, título e fonte
livro+página foram conferidos no catálogo, em `repo/` e em
todas as pastas `sequencia-*/`, incluindo variantes com e sem
hífen e sem o “A” inicial — livres. Candidatos descartados:
**Toying with the Muse**, do mesmo livro (pp. 36–39), foi
abandonado por surgir pasta com o mesmo slug de outro
conversor na mesma sequência, conforme o brief; **Lunar
Landing**, também do livro, por já haver Lunar Lander,
Moonlander e Touchdown convertidos. A pasta reservada
`the-mice-and-the-weasels/` foi renomeada para
`a-degree-of-conversion/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do corpo do livro, com as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 conversões), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo joystick
  1 também é possível — quem começa escolhe o controle, sem
  misturar.
- Cada pergunta mostra a temperatura a converter (ex.:
  `86F PARA C`), a **cena da faixa** no centro — neve, flor,
  sol ou forno, conforme o calor — entre a pilha de neve e o
  termômetro, com a **gota de mercúrio** voando entre os
  dois, e **quatro cartões** embaixo: um certo e três
  próximos. **O/P** e **A/Z** movem o cursor entre os
  cartões e **M** (ou fogo) confirma. No joystick 1, as
  direções e o fogo fazem o mesmo.
- Os modos giram a cada pergunta: **F→C, C→F, F→K e K→C**.
  As fórmulas estão na ajuda (**H**): C = (F−32)×5/9,
  F = C×9/5+32 e K = C+273.
- **Nível fácil:** dezenas redondas de Celsius, 30 s por
  pergunta. **Normal:** múltiplos de 5, 25 s. **Difícil:**
  distratores mais próximos, 20 s e frente fria mais cedo.
- Acertar vale **50 + 25 por nível + segundos restantes**;
  errar ou deixar o tempo acabar custa uma vida e mostra a
  conversão certa (“ERA …”).
- A **frente fria** cruza o topo de tempos em tempos (aviso
  “FRENTE FRIA!”); se chegar ao termômetro antes da sua
  resposta, rouba **5 s** do relógio.
- **Cota:** 6 conversões (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; as linhas de
  informação mostram a conversão pedida e o tempo com o
  número da conversão (`TEMPO 25 CONV 2`).

## Adaptações declaradas

- A tabela impressa do original virou quiz de conversão com
  quatro cartões, modos em rotação, cena conforme a faixa de
  temperatura e desenhos próprios. Do original vêm o tema, as
  três escalas F, C e K e as conversões entre elas.
- A frente fria que rouba tempo, o relógio por pergunta,
  pontos, vidas, cota e bônus são acréscimos do padrão da
  frente para partida solo curta.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/a-degree-of-conversion.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de
cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `a-degree-of-conversion.wav` / `a-degree-of-conversion.cas` | `a-degree-of-conversion-basic.wav` / `a-degree-of-conversion-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `a-degree-of-conversion-mono.wav` / `a-degree-of-conversion-mono.cas` | `a-degree-of-conversion-mono-basic.wav` / `a-degree-of-conversion-mono-basic.cas` |
| SG6 em blocos | `a-degree-of-conversion-sg6.wav` / `a-degree-of-conversion-sg6.cas` | `a-degree-of-conversion-sg6-basic.wav` / `a-degree-of-conversion-sg6-basic.cas` |

Na CG6, céu azul, cena e termômetro amarelos, neve e chão
verdes, frente fria e cursor vermelhos. Na RG6, desenhos
pretos sobre fundo branco. Na SG6, os mesmos elementos em
blocos sobre fundo preto, com o placar também em blocos e os
cartões em fonte de blocos 3×5.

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
| `a-degree-of-conversion` | `$3625` |
| `a-degree-of-conversion-basic` | `$3803` |
| `a-degree-of-conversion-mono` | `$35B4` |
| `a-degree-of-conversion-mono-basic` | `$3792` |
| `a-degree-of-conversion-sg6` | `$35B8` |
| `a-degree-of-conversion-sg6-basic` | `$3796` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor/cartão certo, espera a frente fria cruzar e roubar
  tempo, acerta e erra de propósito, fecha a cota de 6
  conversões pelo teclado, deixa o tempo esgotar, além de
  pausa, cota 10, nível difícil e derrota pelo joystick 1:
  - CG6: **100/100**;
  - RG6: **101/101** (checagem extra preto sobre branco);
  - SG6: **100/100**.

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
