# Building Heat Load — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 438 da frente ZX 81 - MC 1000. A casa perde calor
pelo piso, teto, parede, janela e frestas — isole a incógnita
das fórmulas e acerte o cartão antes que o relógio zere.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Rowers'
Apprentice and the Rat”**. Não foi localizada edição
ZX81/TS1000 confirmada desse título nas buscas. Pela regra
de troca da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Building Heat Load**, type-in ZX81 na revista ***SYNC***,
  vol. 2, nº 6, novembro/dezembro de 1982, pp. 98–99;
- sumário e corpo conferidos: o programa calcula a carga
  térmica da casa somando, para piso, teto, parede e janela,
  a condução `Q = A·ΔT/R` (área, diferença de temperatura e
  resistência térmica R), mais a infiltração pelas frestas
  `Q = 0,018·CL·IR·ΔT` (comprimento das frestas e taxa de
  infiltração), com tabelas de valores R e de infiltração, e
  converte o total de BTU/h para kW (3.413 BTU/h = 1 kW).

Anti-duplicado: slug `building-heat-load`, título e fonte
(revista+edição+página) foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen, com espaço e tudo junto
— livres. A pasta reservada `cogitado-rowers-apprentice-rat/`
foi renomeada para `building-heat-load/` só após confirmar
que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da descrição pública, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1 também
  é possível — quem começa escolhe o controle, sem misturar.
- Cada rodada mostra o enunciado em quatro linhas numeradas
  (como uma listagem) e **quatro cartões** embaixo: um certo e
  três vizinhos. **O/P** e **A/Z** movem o cursor entre os
  cartões e **M** (ou fogo) confirma. No joystick 1, as
  direções e o fogo fazem o mesmo.
- São **7 perguntas** girando sobre 12 cenários de valores
  exatos: a carga **Q** de um componente (piso, teto, parede
  ou janela), a área **A**, a resistência **R**, a diferença
  **DT**, a **infiltração** pelas frestas, o **total** de três
  componentes e a conversão para **kW**. A linha 40 traz a
  fórmula já isolada (por exemplo, `R=A DT/Q`).
- Tempo por pergunta: 20 s no fácil, 15 s no normal, 10 s no
  difícil. Acertar vale **100 + 5 por segundo restante + 10
  pela sequência** (infiltração e kW dão 50 extras); errar ou
  deixar o tempo acabar custa uma vida e mostra a resposta
  certa (“ERA …”).
- **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o “baixo”
  do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a segunda
  linha mostra rodada, tempo e sequência de acertos.

## Adaptações declaradas

- O utilitário de cálculo vira quiz de quatro cartões sobre as
  duas fórmulas do artigo; os cenários são próprios, com
  valores escolhidos para divisão exata, e os cartões errados
  são vizinhos da resposta.
- Relógio por pergunta, pontos, vidas, cota, vida extra na
  metade e bônus são acréscimos do padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente;
  `DT` representa a diferença de temperatura (ΔT).

## Versões e fitas

O mesmo fonte C (`src/building-heat-load.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de
cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `building-heat-load.wav` / `building-heat-load.cas` | `building-heat-load-basic.wav` / `building-heat-load-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `building-heat-load-mono.wav` / `building-heat-load-mono.cas` | `building-heat-load-mono-basic.wav` / `building-heat-load-mono-basic.cas` |
| SG6 em blocos | `building-heat-load-sg6.wav` / `building-heat-load-sg6.cas` | `building-heat-load-sg6-basic.wav` / `building-heat-load-sg6-basic.cas` |

Na CG6, fundo azul, textos amarelos e enunciado/cartões
vermelhos. Na RG6, preto sobre fundo branco. Na SG6, os
mesmos elementos em blocos sobre fundo preto, com o placar
também em blocos e os cartões em fonte de blocos 3×5.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas do painel são
  redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `building-heat-load` | `$37AF` |
| `building-heat-load-basic` | `$398D` |
| `building-heat-load-mono` | `$37D2` |
| `building-heat-load-mono-basic` | `$39B0` |
| `building-heat-load-sg6` | `$3953` |
| `building-heat-load-sg6-basic` | `$3B31` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  recalcula a resposta de cada cenário pelas duas fórmulas,
  confere cartões distintos e o cartão certo, acerta até a
  cota de 6 pelo teclado, pausa/recomeça/título, cota 10 e
  derrota pelo joystick 1:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre branco);
  - SG6: **93/93**.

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
- Pasta completa com 40 itens.
