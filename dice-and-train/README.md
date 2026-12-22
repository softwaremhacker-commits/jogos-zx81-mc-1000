# Dice and Train — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 309 da frente ZX 81 - MC 1000. Dois
programinhas de 1K viram uma partida só: pare os dados
rolando para somar pontos e depois chute em quantas
horas o carro faz a viagem que o trem faz mais devagar.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Lion and
the Hare”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Dice and Train**, de **Joseph R. Sutton**, type-in
  **8K ROM / 1K RAM** em ***SYNC Magazine***, volume 2,
  número 1, janeiro/fevereiro de 1982, página 43;
- o corpo da edição confere: são dois programinhas de
  1K vindos de *Basic Computer Games* e *More Basic
  Computer Games* — **Dice**, que simula lançamentos de
  dois dados e mostra a distribuição das somas, e
  **Train**, desafio de cálculo mental: um carro a C
  faz a viagem em D horas a menos que um trem a T;
  em quantas horas o carro faz a viagem? No original,
  resposta dentro de 5% era “boa resposta”.

Anti-duplicado: slug `dice-and-train`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres (Dice Game,
Dice Simulation e Bar Dice são outros jogos). Os
primeiros substitutos cogitados, Hidden Words e
Cryptograms (capítulos 18 e 19 de *Computer Puzzles for
Spectrum & ZX81*), já estavam reivindicados por outros
conversores da mesma sequência e foram abandonados, com
as pastas alheias deixadas intactas; Tioga Toads e
Battleship Solitaire, da mesma edição da SYNC, são de
4K ROM/ZX80 no corpo da revista e foram descartados. A
pasta reservada `the-lion-and-the-hare/` foi renomeada
para `dice-and-train/` só após confirmar que o destino
não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 viagens), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- Cada viagem começa com os **dois dados rolando**:
  **M** (ou fogo) para os dados e a soma entra nos
  pontos. Só então o relógio da viagem começa.
- A tela mostra `CARRO44 TREM36` (velocidades) e
  `DIF 5H CHUTE 50`: o trem demora 5 horas a mais que
  o carro. Ajuste o chute das horas do carro com
  **O/P** (±1) e **A/Z** (±10) — no joystick 1, as
  quatro direções — e confirme com **M**/fogo. A barra
  sob o trem e o carro acompanha o chute.
- Chute dentro da tolerância cumpre a viagem. Chute
  fora gasta uma tentativa e rende a dica **MAIOR!** ou
  **MENOR!**. Sem tentativas ou sem tempo, perde-se uma
  vida e a viagem recomeça com números novos.
- **Nível:** fácil tolerância de **10%**, 60 segundos e
  3 tentativas; normal **5%** (a margem do original),
  45 segundos e 3 tentativas; difícil **2%**, 30
  segundos e 2 tentativas.
- Pontos: soma dos dados ao parar, e por viagem certa
  100 mais 10 por ponto da soma, 2 por segundo restante
  e 300 da viagem. São 3 vidas; na metade da cota
  ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **Cota:** 2 viagens (padrão) ou 3.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, viagens/cota, vidas e o tempo
  restante da viagem.

## Adaptações declaradas

- No original os dois programas são separados e sem
  partida: Dice só tabula a distribuição das somas e
  Train aceita um palpite digitado por rodada. Aqui os
  dados abrem cada viagem (parar os dados rende a soma
  em pontos) e o chute é ajustado com direções, com
  tentativas, dicas de maior/menor, relógio, vidas,
  pontos, cota e bônus — acréscimos do padrão da frente
  para partida solo curta. Do original vêm os dois
  dados, o enunciado carro/trem/diferença e a margem de
  5% como nível normal.
- As velocidades viraram km/h implícitos e a resposta é
  sempre entre 20 e 140 horas, para o chute caber na
  barra; no original os números eram sorteados sem essa
  faixa.
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/dice-and-train.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `dice-and-train.wav` / `dice-and-train.cas` | `dice-and-train-basic.wav` / `dice-and-train-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `dice-and-train-mono.wav` / `dice-and-train-mono.cas` | `dice-and-train-mono-basic.wav` / `dice-and-train-mono-basic.cas` |
| SG6 em blocos | `dice-and-train-sg6.wav` / `dice-and-train-sg6.cas` | `dice-and-train-sg6-basic.wav` / `dice-and-train-sg6-basic.cas` |

Na CG6, céu azul, dados e carro amarelos com pinos
vermelhos, trem vermelho, textos amarelos e vermelhos e
solo verde. Na RG6, desenhos pretos sobre fundo branco.
Na SG6, os mesmos elementos em blocos sobre fundo preto,
com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: a cena 20×10 só é reconstruída
  quando os dados, o chute ou a fase mudam, e só as
  células mudadas são redesenhadas.
- O erro percentual é calculado sem estourar o `int` de
  16 bits do alvo (erro×10 sobre resposta/10, em vez de
  erro×100).
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `dice-and-train` | `$36E3` |
| `dice-and-train-basic` | `$38C1` |
| `dice-and-train-mono` | `$360E` |
| `dice-and-train-mono-basic` | `$37EC` |
| `dice-and-train-sg6` | `$368A` |
| `dice-and-train-sg6-basic` | `$3868` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  para os dados, lê carro/trem/diferença da memória,
  calcula a resposta e ajusta o chute até ela — fecha a
  cota de 2 viagens pelo teclado (com um chute errado e
  dica antes) e uma viagem pelo joystick 1, além de
  limite do chute, pausa, cota 3 e derrota por
  tentativas esgotadas no nível difícil:
  - CG6: **106/106**;
  - RG6: **107/107** (checagem extra preto sobre branco);
  - SG6: **106/106**.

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
