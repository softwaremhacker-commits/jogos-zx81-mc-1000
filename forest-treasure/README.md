# Forest Treasure — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 290 da frente ZX 81 - MC 1000. O baú do tesouro
está numa clareira a leste da floresta; atravesse entre as
árvores, mas paredes encantadas invisíveis jogam você para
outro lugar e um monstro salta pela mata podendo matar
você — ou roubar o baú.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Jay and the
Peacock”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Forest Treasure**, de **Paul Frahm**;
- publicado na ***SYNC***, volume **3**, número **1**,
  **janeiro/fevereiro de 1983**, **pp. 102-104**, seção
  **8K Updates** (atualizações para a ROM 8K do
  ZX80/**TS1000**, o ZX81 norte-americano): o tesouro fica
  escondido na floresta, paredes encantadas invisíveis
  jogam o caçador para outra direção e monstros podem
  atacar, roubar o tesouro ou matar; pegar o tesouro
  vence a rodada.

Anti-duplicado: slug `forest-treasure`, título e fonte
revista+edição+páginas foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. A pasta
reservada `the-jay-and-the-peacock/` foi renomeada para
`forest-treasure/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir da descrição pública, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 tesouros), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- A floresta tem 16×10 casas, entre árvores e arbustos,
  com um vaga-lume passeando no topo. **O/P** e **A/Z**
  andam com o caçador e **M** (ou fogo) grita. No
  joystick 1, as direções e o fogo fazem o mesmo.
- O **baú** amarelo fica numa clareira a leste. Chegar
  nele vale **100 + 25 por nível + segundos restantes**.
- **Paredes encantadas invisíveis** estão espalhadas pela
  mata: bater numa joga você para uma casa ao acaso,
  custa 3 segundos, conta uma batida e **revela** a
  parede em vermelho, para desviar dela depois.
- O **monstro** vermelho salta para uma casa ao acaso de
  tempos em tempos: se cair em você, mata; se cair no
  baú, rouba o tesouro — nos dois casos, uma vida a
  menos. Pisar na casa dele também mata. Gritar com **M**
  quando ele está a até 2 casas espanta o monstro para
  longe e vale **+10**, mas a voz cansa por 10 segundos.
- **Nível fácil:** 6 paredes, 45 s por rodada, monstro
  salta a cada 5 s. **Normal:** 10 paredes, 40 s, salto a
  cada 3 s. **Difícil:** 14 paredes, 35 s, salto a cada
  1,8 s.
- Sem tempo, custa uma vida.
- **Cota:** 6 tesouros (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, tesouros/cota e vidas, as
  paredes do nível e o tempo com as batidas
  (`TEMPO 24/4`).

## Adaptações declaradas

- Do original vêm o tesouro escondido na floresta, as
  paredes encantadas invisíveis que jogam o caçador para
  outra direção e o monstro que pode matar ou roubar o
  tesouro.
- Floresta 16×10 com o baú visível na clareira a leste,
  parede revelada após a batida, grito para espantar o
  monstro vizinho, relógio por rodada, pontos, vidas,
  cota e bônus são acréscimos do padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1) em vez
  das letras U/D/R/L seguidas de ENTER do original.
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/forest-treasure.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `forest-treasure.wav` / `forest-treasure.cas` | `forest-treasure-basic.wav` / `forest-treasure-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `forest-treasure-mono.wav` / `forest-treasure-mono.cas` | `forest-treasure-mono-basic.wav` / `forest-treasure-mono-basic.cas` |
| SG6 em blocos | `forest-treasure-sg6.wav` / `forest-treasure-sg6.cas` | `forest-treasure-sg6-basic.wav` / `forest-treasure-sg6-basic.cas` |

Na CG6, céu azul, árvores e arbustos verdes, caçador, baú
e vaga-lume amarelos, monstro e paredes reveladas
vermelhos. Na RG6, floresta preta sobre fundo branco. Na
SG6, os mesmos elementos em blocos sobre fundo preto, com
o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena
  20×10 são redesenhadas; escrita na grade por
  `set_cell()` em passos simples, evitando o padrão
  `grid[y*20+x]` direto, que miscompila neste conjunto.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `forest-treasure` | `$3861` |
| `forest-treasure-basic` | `$3A3F` |
| `forest-treasure-mono` | `$37EC` |
| `forest-treasure-mono-basic` | `$39CA` |
| `forest-treasure-sg6` | `$354E` |
| `forest-treasure-sg6-basic` | `$372C` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  varre a floresta até bater numa parede invisível e
  confere a revelação, grita perto do monstro, fecha a
  cota de 6 tesouros pelo teclado (com vida extra na
  metade), deixa o tempo esgotar, além de pausa, cota 10,
  nível difícil e derrota pelo joystick 1 perseguindo o
  monstro:
  - CG6: **98/98**;
  - RG6: **99/99** (checagem extra preto sobre branco);
  - SG6: **98/98**.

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
- Nada foi publicado no GitHub e nada foi tocado em
  catálogo, `repo/` ou anexos — só esta pasta, completa
  com 40 itens.
