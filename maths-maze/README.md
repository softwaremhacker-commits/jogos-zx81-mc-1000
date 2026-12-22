# Maths Maze — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 551 da frente ZX 81 - MC 1000. Atravesse o
labirinto de cinco câmaras: cada portão entre elas só abre
para quem responde à conta, e os passos são contados.

## Origem e troca declarada

O cogitado reservado da sequência era **“Westlinnmen
Apprentice Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título — nenhum jogo ZX81 com esse nome
apareceu nas buscas. Pela regra de troca da frente, ele foi
substituído por um type-in ZX81 confirmado ainda não
convertido:

- **Maths Maze**, de **Nick Broom**, type-in educacional
  **ZX81** em BASIC;
- revista ***ZX Computing***, edição de **dezembro de
  1983/janeiro de 1984**, página **147**;
- o sumário da edição o descreve como jogo educacional para
  melhorar a matemática e se divertir, perdendo-se no
  labirinto de contas; uma carta de leitor publicada na
  edição de outubro/novembro de 1984 relata ter carregado o
  programa num **ZX81 16K**, o que confirma a máquina (o
  índice de type-ins grafava o autor como “Nick Brown”).

Anti-duplicado: slug `maths-maze`, título, variantes com e
sem hífen e fonte revista+edição+página foram conferidos no
catálogo, em `repo/` e em todas as pastas `sequencia-*/` —
livres (próximos já convertidos são outros títulos: Baby
Maths, Junior Maths, Maths Demonstration, Mathspeed e
Monster Maths). Candidatos descartados: Tourist Trap e
Shift (o corpo da edição prova que são de ZX80), Ol'
Faithful (ZX80), Patience (já descartado antes no catálogo),
Micromouse (colide com `micro-mouse` já convertido) e
Anagrams (colide com `anagram` já convertido). A pasta
reservada `cogitado-westlinnmen-apprentice-rat/` foi
renomeada para `maths-maze/` só após confirmar que o destino
não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da descrição pública, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 labirintos), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo joystick
  1 também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P/A/Z** anda pelo labirinto (ou as direções do joystick
  1). Pisar num **portão** abre uma conta com três cartões de
  resposta: **O/P** escolhe o cartão e **M** (ou fogo)
  responde.
- **Acerto** abre o portão, vale **100 pontos** e você entra
  na câmara seguinte. **Erro** custa **1 vida**, empurra você
  de volta e o portão continua fechado, com conta nova na
  próxima tentativa.
- São **4 portões** por labirinto, em três desenhos que se
  alternam. **Estrelas** espalhadas valem **25 pontos** cada.
  Chegar à **saída** fecha o labirinto e vale 200 pontos mais
  2 por passo que sobrar.
- **Passos limitados** por labirinto, conforme o nível:
  120 (fácil, contas de soma e subtração pequenas), 90
  (normal, soma, subtração e multiplicação) e 60 (difícil,
  multiplicação, divisão exata e somas maiores). Acabar os
  passos custa uma vida e recomeça o labirinto.
- **Cota:** 2 labirintos (padrão) ou 3. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, labirintos/cota e vidas; as linhas
  de informação mostram o labirinto e os passos/portões
  (`PASSOS 115 P1/4`), ou a conta e os cartões (`9-6=?`,
  `>9 5 3`).

## Adaptações declaradas

- Do original vêm o labirinto e as contas para atravessá-lo;
  o desenho de cinco câmaras com quatro portões, os três
  cartões de resposta, as estrelas, o orçamento de passos, os
  níveis, a cota de 2/3 labirintos, as vidas, os pontos e os
  bônus são acréscimos do padrão da frente para partida solo
  curta no MC-1000.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/maths-maze.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `maths-maze.wav` / `maths-maze.cas` | `maths-maze-basic.wav` / `maths-maze-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `maths-maze-mono.wav` / `maths-maze-mono.cas` | `maths-maze-mono-basic.wav` / `maths-maze-mono-basic.cas` |
| SG6 em blocos | `maths-maze-sg6.wav` / `maths-maze-sg6.cas` | `maths-maze-sg6-basic.wav` / `maths-maze-sg6-basic.cas` |

Na CG6, paredes vermelhas, portões e chão pretos, jogador,
saída e estrelas amarelos e fundo azul. Na RG6, desenhos
pretos sobre fundo branco. Na SG6, os mesmos elementos em
blocos sobre fundo preto, com o placar também em blocos.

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
| `maths-maze` | `$34F4` |
| `maths-maze-basic` | `$36D2` |
| `maths-maze-mono` | `$3494` |
| `maths-maze-mono-basic` | `$3672` |
| `maths-maze-sg6` | `$3486` |
| `maths-maze-sg6-basic` | `$3664` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que faz
  busca em largura lendo a grade, responde às contas lendo a
  pergunta e os cartões, fecha a cota de 2 labirintos pelo
  teclado e um labirinto pelo joystick 1, além de estrela,
  Q inerte, pausa, cota 3 e derrota respondendo errado nos
  portões até zerar as vidas:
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
