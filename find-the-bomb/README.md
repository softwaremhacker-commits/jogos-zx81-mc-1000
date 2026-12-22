# Find the Bomb — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 348 da frente ZX 81 - MC 1000. A bomba está
escondida numa caixa do depósito: sonde as caixas e
siga a pista — quente é perto, frio é longe — para
desarmá-la antes de as sondas ou o tempo acabarem.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Traveller
and the Bear”** (fábula de Esopo). Não foi localizada
edição ZX81/TS1000 confirmada desse título — só a
fábula (variantes “The Travellers and the Bear” e
“The Travelers and the Bear” também são só a fábula).
Pela regra de troca da frente, ele foi substituído por
um clássico ZX81 confirmado ainda não convertido:

- **Find the Bomb**, de **Oliver Fritsch**, type-in
  para **ZX81** (BASIC);
- publicado na ***ZX Computing***, **dezembro de
  1983/janeiro de 1984**, **p. 112**, na seção
  **Time Bomb**; o sumário da edição anuncia um
  programa para o ZX81 em que o tempo é da essência
  (*where time is of the essence*), com listagem de
  Oliver Fritsch, e o índice de type-ins da revista
  registra o código G/1/B (jogo, ZX81, BASIC).

É título distinto dos jogos de bomba já convertidos
na frente (Bomb, Bomb Disposal, Bomb Run, Bomber e
outros): autor, fonte e mecânica são outros.

Anti-duplicado: slug `find-the-bomb` (e variantes
`findthebomb`, `time-bomb`), título, autor e fonte
(revista+edição+página) foram conferidos no catálogo,
em `repo/` e em todas as pastas `sequencia-*/`,
incluindo variantes de grafia com e sem hífen — livres.
A pasta reservada `cogitado-traveller-bear/` foi
renomeada para `find-the-bomb/` só após confirmar que
o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
do sumário, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (3 ou 5 bombas), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- **O/P** e **A/Z** movem o cursor pelo depósito de
  caixas; **M** (ou fogo) **sonda** a caixa sob o cursor.
  No joystick 1, as direções e o fogo fazem o mesmo.
- A pista da sonda diz a distância até a bomba:
  **QUENTE** (bem perto), **MORNO** (chegando) ou
  **FRIO** (longe). Cada sonda vale **+5** e a caixa
  sondada fica marcada com a cor da pista. Sondar a
  caixa certa **desarma** a bomba: 100 + 10 por sonda
  que sobrou + segundos restantes.
- A **caixa dourada** visível no depósito vale **+50**
  e **3 sondas extras** quando sondada.
- Acabar as **sondas** ou o **tempo** sem achar a bomba
  faz ela explodir e custa uma vida.
- **Nível fácil:** 20 sondas, 60 s. **Normal:** 16
  sondas, 45 s. **Difícil:** 12 sondas, 30 s. A bomba
  e a caixa dourada mudam de lugar a cada rodada.
- **Cota:** 3 bombas desarmadas (padrão) ou 5. São 3
  vidas; na metade da cota ganha-se uma vida extra.
  Cumprir a cota dá bônus de 300 mais 100 por vida
  restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, bombas/cota e vidas, o tempo
  restante, as sondas da rodada e mensagens do depósito
  (“QUENTE! +5”, “DOURADA! +50 +3S”).

## Adaptações declaradas

- Do título e do sumário vêm a bomba a achar e o tempo
  como essência; o resto é desenho próprio: depósito de
  caixas, sondas com pista quente/morno/frio, caixa
  dourada, relógio por rodada, pontos, vidas, cota e
  bônus são acréscimos do padrão da frente.
- Controles do MC-1000 (O/P, A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/find-the-bomb.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `find-the-bomb.wav` / `find-the-bomb.cas` | `find-the-bomb-basic.wav` / `find-the-bomb-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `find-the-bomb-mono.wav` / `find-the-bomb-mono.cas` | `find-the-bomb-mono-basic.wav` / `find-the-bomb-mono-basic.cas` |
| SG6 em blocos | `find-the-bomb-sg6.wav` / `find-the-bomb-sg6.cas` | `find-the-bomb-sg6-basic.wav` / `find-the-bomb-sg6-basic.cas` |

Na CG6, depósito verde, textos amarelos, cursor,
pista quente e destaques vermelhos, caixas azuis e
caixa dourada amarela. Na RG6, desenhos pretos sobre
fundo branco. Na SG6, os mesmos elementos em blocos
sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da grade
  20×10 são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `find-the-bomb` | `$36FD` |
| `find-the-bomb-basic` | `$38DB` |
| `find-the-bomb-mono` | `$3682` |
| `find-the-bomb-mono-basic` | `$3860` |
| `find-the-bomb-sg6` | `$33CE` |
| `find-the-bomb-sg6-basic` | `$35AC` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  lê cursor, bomba e caixa dourada, sonda a dourada e
  uma caixa errada (pista), desarma as 3 bombas da cota
  pelo teclado, explode sondando caixas erradas até
  acabar as sondas, além de pausa, cota 5, nível
  difícil, desarme e derrota pelo joystick 1:
  - CG6: **105/105**;
  - RG6: **106/106** (checagem extra preto sobre branco);
  - SG6: **105/105**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos
  nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000
  não renderiza SG6; para essa versão, use o
  MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
