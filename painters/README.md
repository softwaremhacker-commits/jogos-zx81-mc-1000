# Painters — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 345 da frente ZX 81 - MC 1000. Dois pintores
correm por uma sala pintando o piso: cada pincelada em piso
sem tinta vale pontos, mas pisar em piso já pintado demite o
pintor.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Man and the
Horse”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Painters**, de **Barry Smith**, type-in **ZX81 1K** em
  código de máquina;
- revista ***ZX Computing***, edição de **dezembro de
  1985/janeiro de 1986**, páginas **91–92**;
- o corpo da edição confere a mecânica: dois decoradores
  correm por uma sala, cada um tentando pintar o máximo do
  piso; são **10 pontos** por pincelada que cobre piso sem
  tinta; quem, na pressa, pisa em parte já pintada é
  **demitido**; a pausa do chá é pedida com **T** e encerrada
  com **Y**; o pintor um, à esquerda, usa Shift/Z/X/C e o
  pintor dois, à direita, usa N/M/,/espaço.

Anti-duplicado: slug `painters`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. Candidatos
descartados por já convertidos: Alien Shootout, Race Track,
Slithery Jim, Dress Designer, Mabel's Revenge, Number Blast,
Ravenous Reptile e Banner (Sinclair Programs, outubro de
1984); Sheep Roundup, Biroman, Nine Stop, Electricity Bill e
Killer Cornflake (setembro de 1984); Free Range, Clown, Cave
Flight, Pin the Donkey, Hurdle Hopper e Customs Officer
(junho de 1984); Mini Artist, Armida, Equations of Motion,
Formulae, Reflex, Hook-Up, Boxing, Periodic Table, Piranha,
Snuffles e 3D Bowling. Scrabbleboard (ZX Computing,
dezembro de 1985/janeiro de 1986, p. 106) é o Scrabble já
convertido, e Poojan, da mesma edição, é de Spectrum no
corpo da revista. A pasta reservada `cogitado-man-horse/` foi
renomeada para `painters/` só após confirmar que o destino
não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do corpo da edição, com as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 salas), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- O seu pincel, à esquerda, **anda sozinho** na direção
  escolhida: **O/P/A/Z** muda a direção (esquerda, direita,
  cima, baixo) e **M** (ou fogo) alterna a **pausa do chá**,
  que congela os dois pintores. No joystick 1, as direções e
  o fogo fazem o mesmo.
- A sala tem **20×10 casas** de piso e móveis que não se
  pintam. Cada casa nova pintada vale **10 pontos**. Parede e
  móvel só **param** o pincel — escolha outra direção para
  seguir. **Pisar em piso já pintado**, seu ou do rival,
  **demite** o pintor e custa uma vida.
- O pintor rival, à direita, pinta na cor dele e procura piso
  livre fugindo da própria tinta. Se ele ficar sem saída, é
  demitido e você vence a sala.
- **Meta:** pintar **35 casas** vence a sala (+500 pontos);
  rival demitido também vence. Se o rival pintar 35 casas
  antes, ou você for demitido, perde uma vida. O nível muda a
  velocidade do rival e a quantidade de móveis na sala.
- **Cota:** 2 salas (padrão) ou 3. São 3 vidas; na metade da
  cota ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, salas/cota e vidas; as linhas de
  informação mostram sala e suas casas (`SALA 1 VOCE 25`) e
  as do rival contra a meta (`RIVAL 15/35`).

## Adaptações declaradas

- O original é para **2 jogadores**; aqui a partida é solo
  contra um pintor rival controlado pelo computador, que
  procura piso livre e evita a própria tinta.
- Meta de **35 casas** por sala, cota de 2/3 salas, móveis na
  sala, parede/móvel apenas parando o pincel, velocidade do
  rival e móveis por nível, vidas, pontos de sala e bônus —
  acréscimos do padrão da frente para partida solo curta. Do
  original vêm os dois pintores nas laterais da sala, os 10
  pontos por pincelada em piso sem tinta, a demissão ao pisar
  em piso pintado e a pausa do chá.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1) no lugar
  das teclas dos dois pintores do original.
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/painters.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `painters.wav` / `painters.cas` | `painters-basic.wav` / `painters-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `painters-mono.wav` / `painters-mono.cas` | `painters-mono-basic.wav` / `painters-mono-basic.cas` |
| SG6 em blocos | `painters-sg6.wav` / `painters-sg6.cas` | `painters-sg6-basic.wav` / `painters-sg6-basic.cas` |

Na CG6, piso azul, sua tinta amarela, tinta do rival
vermelha e móveis verdes. Na RG6, desenhos pretos sobre
fundo branco, com a tinta do rival pontilhada. Na SG6, os
mesmos elementos em blocos sobre fundo preto, com o placar
também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as células alteradas da sala 20×10
  são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `painters` | `$2EC9` |
| `painters-basic` | `$30A7` |
| `painters-mono` | `$2EBB` |
| `painters-mono-basic` | `$3099` |
| `painters-sg6` | `$2F0B` |
| `painters-sg6-basic` | `$30E9` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto pintor
  que lê a grade e guia o pincel para piso livre com mais
  saídas — fecha a cota de 2 salas pelo teclado e uma sala
  pelo joystick 1, além de pausa do chá congelando os dois,
  Q inerte, pausa, cota 3 e derrota revertendo o pincel sobre
  a própria tinta até zerar as vidas:
  - CG6: **83/83**;
  - RG6: **84/84** (checagem extra preto sobre branco);
  - SG6: **83/83**.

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
