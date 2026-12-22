# Racer — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 389 da frente ZX 81 - MC 1000. O carro **“V”**
corre numa **pista que serpenteia** e rola para baixo:
guie para ficar dentro das bordas, troque de marcha e
complete os trechos antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Plasterer
and the Rat”** (conto/fábula clássica). Não foi localizada
edição ZX81/TS1000 confirmada desse título — só o conto.
Pela regra de troca da frente, ele foi substituído por um
programa ZX81/TS1000 confirmado ainda não convertido:

- **Racer**, programa do livro **Getting Acquainted
  With Your ZX81**, de Tim Hartnell (Creative Computing
  Press, **1982**), página **61**;
- o corpo da edição confere a mecânica: o carro é um
  “V” invertido numa pista que serpenteia ao acaso com
  SCROLL, guiado com Z/M; bater na borda apaga o trecho
  da borda naquele ponto. É programa distinto do
  **Racer 2** já convertido (outra fonte; naquele, bater
  na borda para o jogo) e do Racer-Three do mesmo livro
  (carros em sentido contrário).

Anti-duplicado: slug `racer`, título e fonte
livro+página foram conferidos no catálogo, em `repo/` e
em todas as pastas `sequencia-*/`, incluindo as variantes
`racer-1` e `racer1` (sem ocorrência; só `racer-2`, já
convertido, de outra fonte) — a página 61 desse livro
estava livre. Também foram descartados os candidatos
Rock Scissors Paper (colide com `scissors-paper-rock`),
Moon Lander (colide com `moonlander`) e Number Guess
(colide com `guess-the-number`). A pasta reservada
`cogitado-plasterer-rat/` foi renomeada para `racer/` só
após confirmar que o destino não existia; as irmãs da
sequência 389 reivindicaram `spiral-plot-unplot`,
`sine-cos` e `high-flyer`, sem colisão com este título.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública do livro, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (3 ou 5 trechos), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- A pista tem 16 colunas e 8 fileiras visíveis, com
  bordas “I”, asfalto em pontinhos e faixa central “:”.
  Ela **rola para baixo** serpenteando ao acaso e o
  carro “V” fica na fileira de baixo. **O/P** (ou o
  joystick 1) **guia** o carro; **A/Z** sobe/desce a
  **marcha** (0 a 2, mais marcha rola mais rápido e
  vale mais pontos por avanço); **M** (ou fogo) é o
  **turbo**, que acelera a rolagem enquanto segurado.
- Cada trecho pede **30 avanços** da pista. Avanço vale
  5 pontos mais 5 por marcha (turbo soma 5); trecho
  completo vale **100 pontos** mais 2 por segundo
  restante. **Raspada na borda** (carro fora da pista
  quando ela avança) ou **tempo esgotado** custa **uma
  vida**, zera a sequência e o carro volta ao centro da
  pista, com breve invulnerabilidade.
- **Nível (A):** largura da pista 9/8/7 colunas, rolagem
  mais rápida e tempo por trecho de 40/35/30 segundos
  (fácil/normal/difícil).
- **Cota:** 3 trechos (padrão) ou 5. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, trechos/cota e vidas; a linha
  de informação mostra o trecho, o tempo e o avanço.

## Adaptações declaradas

- No original não havia placar nem fim: a pista rolava
  sem parar e bater na borda só apagava aquele trecho
  da borda. A pista de 16 colunas com bordas “I”, as
  marchas, o turbo, o tempo por trecho, a raspada
  custando vida, os trechos de 30 avanços, os níveis de
  largura/velocidade, as vidas, a cota de 3/5 trechos,
  os pontos e os bônus são acréscimos do padrão da
  frente para partida solo curta. Do original vêm o
  carro “V”, a pista que serpenteia ao acaso rolando
  com SCROLL e o guia esquerda/direita.
- Na SG6 a tela vai em blocos, com pista, carro e placar
  também em blocos.
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/racer.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `racer.wav` / `racer.cas` | `racer-basic.wav` / `racer-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `racer-mono.wav` / `racer-mono.cas` | `racer-mono-basic.wav` / `racer-mono-basic.cas` |
| SG6 em blocos | `racer-sg6.wav` / `racer-sg6.cas` | `racer-sg6-basic.wav` / `racer-sg6-basic.cas` |

Na CG6, fundo verde com pista amarela e destaques em
vermelho. Na RG6, tudo preto sobre fundo branco. Na SG6,
a tela em blocos sobre fundo preto, com o placar também
em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as fileiras da pista que
  mudaram (cache por fileira), a informação e o placar
  são redesenhados.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `racer` | `$2D2E` |
| `racer-basic` | `$2F0C` |
| `racer-mono` | `$2D51` |
| `racer-mono-basic` | `$2F2F` |
| `racer-sg6` | `$2E5A` |
| `racer-sg6-basic` | `$3038` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  lê bordas da pista, largura, carro, marcha e avanço da
  memória e guia o carro pelo centro da pista —
  movimentos nas duas direções, marchas, Q inerte no
  teclado, cota de 3 trechos pelo teclado com vida extra
  na metade, pausa, cota 5, trecho pelo joystick 1 e
  derrota por raspadas na borda:
  - CG6: **85/85**;
  - RG6: **86/86** (checagem extra preto sobre branco);
  - SG6: **85/85**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos
  nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid
  ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
