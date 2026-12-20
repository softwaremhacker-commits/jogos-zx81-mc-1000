# City of Alzan — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 288 da frente ZX 81 - MC 1000. A peste tomou a
cidade: recolha madeira, tocha, pregos e martelo pelas ruas,
monte a escada no portão e escape antes que os vigias — ou o
tempo — peguem você.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Grasshopper and
the Owl”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um programa ZX81
confirmado ainda não convertido:

- **City of Alzan**, aventura ZX81 de **Trevor Toms**;
- livro ***The ZX81 Pocket Book*** (Phipps Associates, 1981),
  capítulo 9, **página 119** — a aventura de exemplo do
  sistema de aventuras apresentado no livro;
- a descrição pública confere a mecânica: sem tesouros para
  achar, o objetivo é **escapar da cidade e da peste**,
  reunindo objetos pelo caminho — madeira num beco, a tocha
  do lanterninha do cinema, pregos num bueiro, um martelo na
  loja de ferragens — para **construir uma escada** e sair
  pelos muros.

Anti-duplicado: slug `city-of-alzan`, título e fonte
livro+ano+página foram conferidos no catálogo, em `repo/` e
em todas as pastas `sequencia-*/`, incluindo variantes de
grafia com e sem hífen — livres (City of Xon é outro jogo, já
convertido). Candidatos descartados do mesmo livro por já
convertidos: Pinning the Tail on a Donkey, Ski Run, Ball &
Bucket, Pro-Am Golf Putting, Eyeball Characters, Etch-a-Sketch,
Jaws, Searching for Strings, Standard Deviation, Dice
Simulation e Numeric Conversion. A pasta reservada
`the-grasshopper-and-the-owl/` foi renomeada para
`city-of-alzan/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte, listagem ou texto foi copiado: a
mecânica foi recriada a partir do título e da descrição
pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 fugas), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P/A/Z** anda pelas ruas da cidade (grade 20×10 entre
  os prédios); no joystick 1, as direções fazem o mesmo.
  **M** (ou fogo) golpeia com a espada: vigia vizinho fica
  atordoado por alguns segundos (+25 pontos), com recarga
  entre golpes.
- Recolha os **4 itens** — **madeira**, **tocha**, **pregos**
  e **martelo** (+100 cada; a linha de informação mostra os
  que faltam, ex.: `MAD --- PRE MAR`). Com os 4, o **portão**
  no canto superior direito abre: chegue até ele para montar
  a escada e escapar (+500 mais 2 por segundo restante).
- **Vigias da peste** patrulham as ruas: o toque custa uma
  vida e devolve você ao ponto de partida, mantendo os itens
  já pegos. O **tempo** da rodada também conta: esgotar custa
  uma vida e o relógio recomeça.
- **Nível (A):** fácil tem 2 vigias e 150 segundos; normal,
  3 vigias e 120; difícil, 4 vigias e 90 — e os vigias andam
  mais rápido a cada nível. Os itens mudam de lugar a cada
  fuga.
- **Cota:** 2 fugas (padrão) ou 3. São 3 vidas; na metade da
  cota ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, fugas/cota e vidas; as linhas de
  informação mostram itens e tempo (`ITENS 1/4 T145`) e os
  itens que faltam.

## Adaptações declaradas

- A aventura de texto original virou **ação em grade**: as
  salas e comandos digitados viraram ruas, prédios e
  movimento direto; do original vêm a cidade da peste, os
  quatro objetos (madeira, tocha, pregos, martelo) e a fuga
  pela escada montada no muro.
- Vigias patrulhando, espada que atordoa, tempo por nível,
  cota de 2/3 fugas, níveis, vidas, pontos e bônus são
  acréscimos do padrão da frente para partida solo curta.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/city-of-alzan.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `city-of-alzan.wav` / `city-of-alzan.cas` | `city-of-alzan-basic.wav` / `city-of-alzan-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `city-of-alzan-mono.wav` / `city-of-alzan-mono.cas` | `city-of-alzan-mono-basic.wav` / `city-of-alzan-mono-basic.cas` |
| SG6 em blocos | `city-of-alzan-sg6.wav` / `city-of-alzan-sg6.cas` | `city-of-alzan-sg6-basic.wav` / `city-of-alzan-sg6-basic.cas` |

Na CG6, ruas azuis, prédios e vigias vermelhos, jogador,
portão fechado e textos amarelos, itens e árvores verdes. Na
RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos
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
| `city-of-alzan` | `$3896` |
| `city-of-alzan-basic` | `$3A74` |
| `city-of-alzan-mono` | `$3839` |
| `city-of-alzan-mono-basic` | `$3A17` |
| `city-of-alzan-sg6` | `$38B8` |
| `city-of-alzan-sg6-basic` | `$3A96` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a
  grade, desvia dos vigias por busca de caminho, atordoa o
  vigia na emboscada, recolhe os 4 itens e escapa pelo portão
  — fecha a cota de 2 fugas pelo teclado e uma fuga pelo
  joystick 1, além de espada no ar, Q inerte, pausa, cota 3 e
  derrota pelos vigias:
  - CG6: **88/88**;
  - RG6: **89/89** (checagem extra preto sobre branco);
  - SG6: **88/88**.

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
