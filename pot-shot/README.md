# Pot Shot — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 396 da frente ZX 81 - MC 1000. Barraca de tiro ao
pote de feira: o pote desliza na prateleira e rebate nas
pontas; mova a mira, atire na hora certa e quebre o pote
antes de gastar os 3 tiros da rodada.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Gunsmith and
the Rat”**. Não foi localizada edição ZX81/TS1000 confirmada
desse título — só o conto/fábula. Pela regra de troca da
frente, ele foi substituído por um type-in ZX81 confirmado
ainda não convertido:

- **Pot Shot**, de **F A Slade**;
- revista ***ZX Computing***, edição de
  **outubro/novembro de 1984**, página **56**;
- o índice de type-ins da revista registra o programa como
  jogo ZX81 em BASIC e código de máquina.

Anti-duplicado: slug `pot-shot`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes `potshot`, com espaço e com hífen — livres.
Candidatos descartados por colisão: Nicomachus (já
convertido), Maths Maze (colide com Math Maze), House Name
File (a mesma fonte já convertida como House Names), Four
in a Row (Connect Four), Calculating VAT (VAT), Biorhythm
Calculator (Biorhythms), Cheque Book Balancer (Checkbook
Balance), 3-Dimensional Cubes (Three-Dimensional Cubes),
Pit with Monsters (Monster Pit), Pontoons (Pontoon) e
Muncher 2 (Muncher). A pasta reservada
`cogitado-gunsmith-rat/` foi renomeada para `pot-shot/` só
após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 potes), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P** move a mira **+** pela base (no joystick 1,
  esquerda/direita) e **M** (ou fogo) atira. O tiro sobe em
  linha reta; o pote **-O-** continua deslizando na
  prateleira, então é preciso antecipar a coluna.
- O tiro quebra o pote se chegar na coluna dele; acertar
  bem o **centro** vale **+50** extras. Acerto vale 100
  mais 5 por segundo restante e 10 por acerto seguido.
- São **3 tiros por rodada**. Errar os 3, ou o tempo da
  rodada acabar (**20/15/10 s** conforme o nível, que
  também muda a velocidade do pote), custa uma vida.
- **Cota:** 6 potes (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, potes/cota e vidas; as linhas de
  informação mostram rodada, tempo e sequência, e os tiros
  restantes da rodada.

## Adaptações declaradas

- Do original vêm o título, o autor e a fonte; a barraca
  de feira, a prateleira com o pote deslizante que rebate
  nas pontas, a mira móvel, o tiro que sobe, os 3 tiros
  por rodada, o bônus de centro, o tempo por nível, a
  cota de 6/10 potes, as vidas, os pontos e o bônus são
  acréscimos do padrão da frente para partida solo curta.
- Controles do MC-1000 (O/P, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/pot-shot.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `pot-shot.wav` / `pot-shot.cas` | `pot-shot-basic.wav` / `pot-shot-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `pot-shot-mono.wav` / `pot-shot-mono.cas` | `pot-shot-mono-basic.wav` / `pot-shot-mono-basic.cas` |
| SG6 em blocos | `pot-shot-sg6.wav` / `pot-shot-sg6.cas` | `pot-shot-sg6-basic.wav` / `pot-shot-sg6-basic.cas` |

Na CG6, fundo azul, prateleira, base e textos amarelos,
pote, mira e destaques vermelhos. Na RG6, desenhos pretos
sobre fundo branco. Na SG6, os mesmos elementos em blocos
sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (pote, tiro,
  mira, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `pot-shot` | `$2A92` |
| `pot-shot-basic` | `$2C70` |
| `pot-shot-mono` | `$2AB5` |
| `pot-shot-mono-basic` | `$2C93` |
| `pot-shot-sg6` | `$2BBA` |
| `pot-shot-sg6-basic` | `$2D98` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  mira, centro e direção do pote, antecipa a coluna,
  atira e quebra potes até fechar a cota de 6 pelo
  teclado e um pote pelo joystick 1, além de mira
  esquerda/direita, pote deslizando, Q inerte, pausa, cota
  10 e derrota errando os 3 tiros de cada rodada:
  - CG6: **89/89**;
  - RG6: **90/90** (checagem extra preto sobre branco);
  - SG6: **89/89**.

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
