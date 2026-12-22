# ZX Destroyer — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 551 da frente ZX 81 - MC 1000. Sua base laser
enfrenta a nave invasora: acerte a cúpula do alienígena
pela brecha das telas giratórias, sem deixar o laser
inimigo acertar a base.

## Origem e troca declarada

O cogitado reservado da sequência era **“Lakeoswegomen
Apprentice Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título nas buscas. Pela regra de troca da
frente, ele foi substituído por um type-in ZX81 confirmado
ainda não convertido:

- **ZX Destroyer**, type-in da revista ***SYNC***,
  volume 2, número 4, **julho/agosto de 1982**, páginas
  **48–59**;
- o corpo da edição confere duas versões: a de ROM 4K
  (ZX80) e a de **ROM 8K — ZX81/TS1000**, rodando com 2K
  de RAM ou mais; é essa edição ZX81 que esta conversão
  segue;
- a mecânica descrita: a nave alienígena fica no centro
  da tela, com o alienígena no meio da cúpula de comando;
  duas telas giratórias protegem a parte de baixo da nave;
  o laser do invasor anda de um lado a outro sob a nave e
  atira quando a base laser do jogador entra no alcance;
  a base começa no canto inferior e o contador “LASER” no
  canto superior mostra quantas bases restam; o nível de
  habilidade vai de 30 (iniciante) a 1 (especialista).

Anti-duplicado: slug `zx-destroyer`, título e fonte
revista+edição+páginas foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres (Planet
Destroyer, já convertido, é outro jogo). Candidatos
descartados: Space Warp (o corpo da edição prova que é
ZX80 de ROM 4K, apesar de sair na SYNC) e os já
convertidos ZX Maze, Chase, Space Taxi e Brick Buster. A
pasta reservada `cogitado-lakeoswegomen-apprentice-rat/`
foi renomeada para `zx-destroyer/` só após confirmar que
o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir da descrição pública do
corpo da edição, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 invasores), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- **O/P** move a base laser pelo chão e **M** (ou fogo)
  atira para cima, um tiro por vez. No joystick 1, as
  direções e o fogo fazem o mesmo.
- A **nave** fica no centro, com o alienígena na **cúpula**
  (colunas centrais). As **duas telas giratórias** sob a
  nave têm uma **brecha de 2 colunas** que vai e volta:
  tiro que bate na tela vale **10 pontos** e não passa.
- Tiro pela brecha na coluna central acerta a **cúpula** e
  destrói o invasor (**500 pontos mais 5 por segundo**
  restante do prazo). Tiro no **casco** vale **50 pontos**;
  o casco aguenta **3 acertos** antes de a nave cair.
- O **laser inimigo** anda de um lado a outro sob a nave e
  atira quando a base entra no alcance dele: desvie do
  raio, pois acertar a base custa uma vida. O contador
  **LASER** mostra as bases/vidas restantes, ao lado do
  casco restante e do tempo.
- **Prazo** por invasor: 60/50/40 segundos conforme o
  nível, que também acelera as telas e o laser inimigo
  (o nível de habilidade do original). Estourar o prazo
  custa uma vida.
- **Cota:** 2 invasores (padrão) ou 3. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, invasores/cota e vidas; as
  linhas de informação mostram `LASER n CASCO n` e
  `INV n TEMPO n`.

## Adaptações declaradas

- A brecha móvel nas telas, o poço central até a cúpula, o
  casco com 3 acertos, os pontos (tela 10, casco 50,
  cúpula 500 + 5/s), o prazo por invasor, a cota de 2/3
  invasores, os níveis na velocidade das telas/laser,
  vidas e bônus são acréscimos do padrão da frente para
  partida solo curta. Do original vêm a nave no centro
  com o alienígena na cúpula, as duas telas giratórias
  protegendo a parte de baixo, o laser inimigo andando
  sob a nave e atirando com a base no alcance, a base
  começando no canto inferior, o contador LASER de bases
  restantes e o nível de habilidade.
- Controles do MC-1000 (O/P, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/zx-destroyer.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `zx-destroyer.wav` / `zx-destroyer.cas` | `zx-destroyer-basic.wav` / `zx-destroyer-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `zx-destroyer-mono.wav` / `zx-destroyer-mono.cas` | `zx-destroyer-mono-basic.wav` / `zx-destroyer-mono-basic.cas` |
| SG6 em blocos | `zx-destroyer-sg6.wav` / `zx-destroyer-sg6.cas` | `zx-destroyer-sg6-basic.wav` / `zx-destroyer-sg6-basic.cas` |

Na CG6, céu azul, nave e laser inimigo vermelhos, cúpula,
base, estrelas e textos amarelos, telas e chão verdes. Na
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
| `zx-destroyer` | `$31BE` |
| `zx-destroyer-basic` | `$339C` |
| `zx-destroyer-mono` | `$315E` |
| `zx-destroyer-mono-basic` | `$333C` |
| `zx-destroyer-sg6` | `$3216` |
| `zx-destroyer-sg6-basic` | `$33F4` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  base/brecha/casco/laser inimigo, desvia do raio, atira na
  tela e no casco e destrói invasores pela brecha da cúpula
  — fecha a cota de 2 invasores pelo teclado e um invasor
  pelo joystick 1, além de pausa, cota 3 e derrota ficando
  no alcance do laser inimigo:
  - CG6: **89/89**;
  - RG6: **90/90** (checagem extra preto sobre branco);
  - SG6: **89/89**.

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
