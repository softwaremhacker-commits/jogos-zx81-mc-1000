# Robbery — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 415 da frente ZX 81 - MC 1000. Assalte o banco:
abra os três cofres, carregue um saco por vez até o carro de
fuga e não deixe os guardas encostarem em você.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Shepherds
Apprentice and the Rat”**. Não foi localizada edição
ZX81/TS1000 confirmada desse título — é conto/fábula
clássica. Pela regra de troca da frente, ele foi substituído
por um type-in ZX81 confirmado ainda não convertido:

- **Robbery**, de **David Webber**, type-in ZX81 da seção
  **The 1K Corral**;
- revista ***ZX Computing***, edição de **junho/julho de
  1984**, página **39**;
- o índice de type-ins da revista registra o programa como
  jogo ZX81 em BASIC (G/1/B). A mesma página da seção traz
  outros programas curtos (Back to Base, Digger, Catch e
  Outer Space, já convertidos em outras sequências) — o
  Robbery é um programa distinto da seção, não uma parte
  deles.

Anti-duplicado: slug `robbery`, título e fonte
revista+edição+página+seção foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. Daylight
Robbery e Highway Robbery já convertidos são outros jogos.
Candidatos descartados por já convertidos ou armadilha de
grafia/fonte: Three-Dimensional Cubes (o “3-Dimensional
Cubes” da ZX Computing), Powerboat (o “Power Boat” da mesma
revista), Math Maze (contra “Maths Maze”), Moneygrabber e
Money Grabba (contra “Money Grabber”), The Circle Game
(contra “Circle”) e Solitaire (a paciência Klondike, contra
“Patience”). A pasta reservada
`cogitado-shepherds-apprentice-rat/` foi renomeada para
`robbery/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da descrição pública da
seção, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (3 ou 5 assaltos), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P/A/Z** move o ladrão pela sala do banco (grade
  20×10, com balcões que barram a passagem) e **M** (ou
  fogo) abre o cofre quando você está ao lado dele. No
  joystick 1, as direções e o fogo fazem o mesmo.
- São **3 cofres** por assalto. Abrir um cofre vale 50
  pontos e põe um **saco** na sua mão — um por vez, com as
  mãos cheias o próximo cofre não abre. Leve o saco ao
  **carro de fuga**, na abertura da parede esquerda:
  entregar vale 100 pontos. Entregar os 3 sacos fecha o
  assalto (+200 mais 2 por segundo restante do alarme).
- **Pilhas de dinheiro** espalhadas pela sala valem 25
  pontos ao passar por cima.
- **Guardas** patrulham as fileiras da sala, indo e
  voltando. Se um guarda encostar em você, perde uma vida
  e o assalto recomeça. O **relógio do alarme** também
  corre: zerar custa uma vida.
- **Nível (A):** fácil tem 2 guardas e 120 s de alarme;
  normal, 3 guardas um pouco mais rápidos e 100 s; difícil,
  4 guardas mais rápidos ainda e 80 s.
- **Cota:** 3 assaltos (padrão) ou 5. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, assaltos/cota e vidas; as linhas
  de informação mostram sacos entregues e tempo
  (`SACOS 0/3 T118`) e se você está com o saco na mão e
  quantos guardas há (`SACO NA MAO G2`).

## Adaptações declaradas

- Do type-in de 1K vêm o título, o tema do assalto e o
  formato curto de programa de revista. A sala 20×10 com
  balcões, os 3 cofres, o saco um por vez, o carro de fuga,
  as pilhas de dinheiro, os guardas em patrulha, o relógio
  do alarme, os níveis, a cota de 3/5 assaltos, as vidas, os
  pontos e os bônus são a recriação no padrão da frente
  para partida solo curta.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/robbery.c`) gera três versões, cada uma
com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds,
12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `robbery.wav` / `robbery.cas` | `robbery-basic.wav` / `robbery-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `robbery-mono.wav` / `robbery-mono.cas` | `robbery-mono-basic.wav` / `robbery-mono-basic.cas` |
| SG6 em blocos | `robbery-sg6.wav` / `robbery-sg6.cas` | `robbery-sg6-basic.wav` / `robbery-sg6-basic.cas` |

Na CG6, sala azul, paredes e balcões verdes, ladrão, carro
e dinheiro amarelos, cofres e guardas vermelhos. Na RG6,
desenhos pretos sobre fundo branco. Na SG6, os mesmos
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
| `robbery` | `$385F` |
| `robbery-basic` | `$3A3D` |
| `robbery-mono` | `$37FC` |
| `robbery-mono-basic` | `$39DA` |
| `robbery-sg6` | `$3796` |
| `robbery-sg6-basic` | `$3974` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a
  grade e as posições dos guardas, traça caminho até o cofre
  fechado mais próximo desviando dos guardas, abre com o
  fogo, entrega o saco no carro e fecha a cota de 3
  assaltos pelo teclado e um assalto pelo joystick 1, além
  de movimentos nas quatro direções, Q inerte, pausa, cota 5
  e derrota encostando nos guardas:
  - CG6: **85/85**;
  - RG6: **86/86** (checagem extra preto sobre branco);
  - SG6: **85/85**.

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
