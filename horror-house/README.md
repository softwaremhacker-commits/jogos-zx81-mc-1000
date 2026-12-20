# Horror House — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 278 da frente ZX 81 - MC 1000. O espião atravessa
as salas do castelo escocês atrás das joias: em cada sala um
monstro o persegue, e é preciso sobreviver até o tempo da
sala acabar — sem resistir ao saco de ouro que o monstro
solta pelo caminho.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Astrologer”**
(fábula de Esopo). Não foi localizada edição ZX81/TS1000
confirmada desse título — só a fábula. Pela regra de troca
da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Horror House**, de **Michael Chadwick**, type-in
  **ZX81 16K**;
- revista ***Sinclair Programs***, edição de **julho de
  1985**, página **23**;
- o índice de type-ins The Type Fantastic (seção ZX80/81)
  registra o título nessa edição e página; o corpo da
  edição confere a mecânica: para recolher as joias é
  preciso cruzar as quinze salas de um castelo escocês,
  cada sala habitada por um monstro que deve ser evitado e
  que de vez em quando solta sacos de ouro, tentadores de
  pegar; sobrevivendo às unidades de tempo da sala, o
  monstro desiste da perseguição e o espião passa à sala
  seguinte.

Anti-duplicado: slug `horror-house`, título, autor e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. Candidatos
descartados por já convertidos sob outra grafia incluíram
Knockout Fred and the Circlemen, The Fireman e Venuzian
Invasion; Safari, Ladder Attack, Dinosaur Muncher, London
Raid, Dalek Raid, Grid Battle e Chirper foram descartados
por o corpo da edição de julho/1984 provar que são de
Spectrum, não ZX81. A pasta reservada `the-astrologer/` foi
renomeada para `horror-house/` só após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e do corpo da
edição, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (8 ou 15 salas), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P** move o espião para esquerda/direita e **A/Z**
  para cima/baixo pela sala 20×10, desviando das paredes e
  dos pilares. No joystick 1, as direções fazem o mesmo.
- O **monstro** da sala persegue o espião o tempo todo,
  mais rápido nos níveis altos e um pouco mais a cada sala.
  Ser pego custa uma vida e a sala recomeça.
- Sobreviva até o **tempo da sala** acabar (30 s no fácil,
  25 no normal, 20 no difícil): o monstro desiste, a sala
  é vencida (+50 pontos) e a seguinte abre.
- De vez em quando cai um **saco de ouro** na sala: pegar
  vale **+25 pontos**, mas o desvio pode custar caro.
- **M** (ou fogo) é o **grito**: paralisa o monstro por
  alguns segundos, com tempo de recarga até o próximo
  grito — o placar mostra `GRITO OK` ou `GRITO...`.
- **Cota:** 8 salas (padrão) ou as 15 do castelo. São 3
  vidas; na metade da cota ganha-se uma vida extra.
  Cumprir a cota dá bônus de 300 mais 100 por vida
  restante, e as joias são achadas.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, salas/cota e vidas, a sala atual
  (`SALA 1/8`) e o tempo com o estado do grito
  (`T22 GRITO...`).

## Adaptações declaradas

- A sala 20×10 com pilares que mudam de posição a cada
  sala, os tempos por nível, a velocidade do monstro, o
  grito que paralisa com recarga, os pontos da sala e do
  ouro, níveis, vidas, cota, pontos e bônus são acréscimos
  do padrão da frente; do original vêm o castelo de quinze
  salas, o monstro perseguidor em cada sala, os sacos de
  ouro soltados como tentação e sobreviver ao tempo da
  sala para avançar.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/horror-house.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada
build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `horror-house.wav` / `horror-house.cas` | `horror-house-basic.wav` / `horror-house-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `horror-house-mono.wav` / `horror-house-mono.cas` | `horror-house-mono-basic.wav` / `horror-house-mono-basic.cas` |
| SG6 em blocos | `horror-house-sg6.wav` / `horror-house-sg6.cas` | `horror-house-sg6-basic.wav` / `horror-house-sg6-basic.cas` |

Na CG6, sala azul, paredes/pilares/ouro amarelos, espião e
tapete vermelhos, monstro/porta/janelas verdes. Na RG6,
desenhos pretos sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar também
em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena
  20×10 são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `horror-house` | `$3585` |
| `horror-house-basic` | `$3763` |
| `horror-house-mono` | `$3526` |
| `horror-house-mono-basic` | `$3704` |
| `horror-house-sg6` | `$3468` |
| `horror-house-sg6-basic` | `$3646` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  espião/monstro/ouro, foge do monstro por busca de caminho
  na grade, usa o grito, sobrevive às 8 salas da cota pelo
  teclado e a uma sala pelo joystick 1, é pego parado,
  além de pausa, cota 15 e derrota:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre branco);
  - SG6: **93/93**.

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
- Nada foi publicado no GitHub e nada foi tocado em
  catálogo, `repo/` ou anexos — só esta pasta, completa
  com 40 itens.
