# Profitability Measures — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 424 da frente ZX 81 - MC 1000. As
medidas de rentabilidade de um projeto:
retorno, payback, margem, lucro, ROI, ponto
de equilíbrio e o melhor projeto. Cada rodada
mostra os números no quadro e o jogador
escolhe a medida certa entre quatro cartões,
antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The
Monks Apprentice and the Rat”** (conto/fábula
clássica). Não foi localizada edição ZX81/TS1000
confirmada desse título — só o conto. Pela regra
de troca da frente, ele foi substituído por um
título ZX81 confirmado ainda não convertido:

- **Profitability Measures** (artigo **The
  Profit Prophet**), de **Michael Carroll**,
  type-in ZX81 de negócios em **ZX Computing**,
  **agosto/setembro de 1983**, página **100**,
  código [B/1/B] (negócios/ZX81/BASIC) na lista
  pública de type-ins da revista;
- o programa calculava medidas de
  rentabilidade; aqui as medidas viraram as
  perguntas da partida (retorno, payback,
  margem, lucro, ROI e ponto de equilíbrio).

Anti-duplicado: slug `profitability-measures`,
título e fonte revista+ano+página foram
conferidos no catálogo, em `repo/` e em todas
as pastas `sequencia-*/`, incluindo variantes
com e sem hífen, com espaço e tudo junto —
livres. Candidatos vizinhos da mesma lista
foram rejeitados por variantes já convertidas:
Shoot-Out (Shootout já convertido), Sinclair
Snooker (Snooker) e Snaker (Snake).

Nenhuma ROM, código, arte ou listagem foi
copiada: a mecânica foi recriada a partir do
título e da descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (6 ou 10
  acertos), **H** abre a ajuda e **ENTER** começa
  no teclado. Começar pelo joystick 1 também é
  possível — quem começa escolhe o controle, sem
  misturar.
- Cada rodada gira por uma das **7 medidas**,
  em ciclo, com os números no quadro (linhas
  10–40): investe 200 e lucra 50/ano, retorno
  `25PC`; investe 300 e lucra 100/ano, payback
  `3A` (3 anos); vende por 400 e custa 300,
  margem `25PC`; vende por 500 e custa 350,
  lucro `150`; investe 400 e recebe 460, ROI
  `15PC`; custo fixo 200 e margem unitária 20,
  equilíbrio `10U` (10 unidades); projetos A/B/C
  rendendo 10/18/12PC, o melhor é `B`.
  `PC` é “por cento” (a fonte 3×5 não tem o
  glifo de %).
- **O/P/A/Z** (ou as direções do joystick 1)
  move o cursor `>` entre os **4 cartões** A–D
  em 2×2, com as respostas embaralhadas e
  distratores plausíveis do cálculo; **M** (ou
  fogo) confirma. Erro ou tempo esgotado custa
  uma vida e mostra a resposta certa.
- **Nível:** fácil dá 20 s por rodada, normal
  15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50
  extras nas medidas do ROI e do melhor projeto.
  **Cota:** 6 acertos (padrão) ou 10. São 3
  vidas; na metade da cota ganha-se uma vida
  extra. Cumprir a cota dá bônus de 300 mais
  100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R**
  recomeça, **T** volta ao título. **Q** é inerte
  no teclado, pois é o “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas;
  a linha de informação mostra rodada, tempo e
  sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O original é um programa de negócios que
  calculava medidas de rentabilidade no ZX81;
  virou partida solo curta: quiz de 4 cartões
  de cálculo, 7 medidas girando, distratores,
  níveis, tempo, vidas, cota, pontos e bônus
  são acréscimos do padrão da frente. Do
  original vêm o tema e as medidas perguntadas.
- Os valores de cada rodada são fixos e
  redondos para caber no quadro e nos cartões;
  percentuais aparecem como `PC` (por cento),
  anos como `A` e unidades como `U`.
- Controles do MC-1000 (O/P/A/Z e M, ou
  joystick 1).
- Textos em português, sem acentos, como no
  padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/profitability-measures.c`)
gera três versões, cada uma com fita gaming/TLOAD
e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas
WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `profitability-measures.wav` / `.cas` | `profitability-measures-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `profitability-measures-mono.wav` / `.cas` | `profitability-measures-mono-basic.wav` / `.cas` |
| SG6 em blocos | `profitability-measures-sg6.wav` / `.cas` | `profitability-measures-sg6-basic.wav` / `.cas` |

Na CG6, fundo azul, textos amarelos e destaques
vermelhos. Na RG6, desenhos pretos sobre fundo
branco. Na SG6, os mesmos elementos em blocos
sobre fundo preto, com o placar também em
blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway,
  `-Cz--audio -Cz--fast`; modo de jogo (gaming
  mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas
  (quadro, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no
  `build.sh`:

| Build | BSS_END |
|---|---|
| `profitability-measures` | `$2FBF` |
| `profitability-measures-basic` | `$319D` |
| `profitability-measures-mono` | `$2FE2` |
| `profitability-measures-mono-basic` | `$31C0` |
| `profitability-measures-sg6` | `$3163` |
| `profitability-measures-sg6-basic` | `$3341` |

## Previews e testes

- 6 previews conferidos visualmente:
  `preview.png`, `preview-mono.png`,
  `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com
  piloto que lê a medida e os cartões, confere
  que o cartão certo é a resposta do cálculo,
  move o cursor 2×2 nos quatro sentidos, confirma
  o certo até fechar a cota de 6 pelo teclado e um
  acerto pelo joystick 1, além de Q inerte,
  pausa, cota 10 e derrota por erros:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre
    branco);
  - SG6: **93/93**.

## Ressalvas

- O smoke prova comportamento e desenho em
  simulação Z80; não prova carga de fita, som,
  teclado/joystick físicos nem temporização em
  hardware real.
- A SG6 é tela cheia em blocos: não mistura
  texto e blocos célula a célula, e o placar vai
  em blocos. O EMU1000 não renderiza SG6; para
  essa versão, use o MAME/MAME4droid ou hardware
  compatível.
- As fitas usam `-Cz--fast`; em hardware real
  pode ser necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
