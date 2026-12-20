# Asteroid Adventure — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 277 da frente ZX 81 - MC 1000. Derrube a nave
inimiga que desce entre asteroides na tempestade e depois
atravesse o túnel que estreita e serpenteia, sem bater na
parede.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Wolves and the
Sheep”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Asteroid Adventure**, de **Roger Ditchburn**, type-in
  **ZX81**;
- revista ***ZX Computing***, edição de **fevereiro/março de
  1984**, página **24**;
- a listagem e o índice chamam a primeira parte de
  **Asteroid Storm**; a descrição pública confirma a nave
  inimiga descendo cercada de quadrados pretos, o jogador
  movendo a própria nave e atirando com a tecla F, a segunda
  parte no túnel que vai estreitando, placar e Hall of Fame.
  O corpo da edição traz o cabeçalho “ZX81 GAME”, confirmando
  que não é Spectrum.

Anti-duplicado: slug `asteroid-adventure`, a variante
`asteroid-storm`, título, autor e fonte revista+edição+página
foram conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes de grafia com e sem hífen
— livres (existem Asteroid Belt e Asteroids, jogos distintos
de outras fontes). A pasta reservada
`the-wolves-and-the-sheep/` foi renomeada para
`asteroid-adventure/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (4 ou 6 travessias), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P** move a nave para esquerda/direita, **A/Z** para
  cima/baixo (na tempestade) e **M** (ou fogo) atira para
  cima. No joystick 1, as direções e o fogo fazem o mesmo.
- Cada travessia tem duas partes. Na **tempestade**, a nave
  inimiga (vermelha) desce em zigue-zague entre **asteroides**
  (verdes) que também descem: acerte o inimigo por **+100**
  antes que ele chegue à base ou colida com você — escapar ou
  colidir custa uma vida. Asteroide abatido vale **+25**;
  asteroide no casco tira **8 de HP**. HP zerado custa uma
  vida (a vida nova repõe o HP).
- A **célula de energia** aparece de tempos em tempos na
  tempestade: pegá-la repõe **+8 HP** (até 30), por **+25**
  pontos.
- Derrubado o inimigo, começa o **túnel**: a abertura
  serpenteia e estreita conforme a travessia e o nível.
  Sobreviva aos passos sem bater na parede, por **+5** por
  passo; bater custa uma vida. Completar o túnel fecha a
  travessia e repõe +6 HP.
- Níveis: fácil tem 2 asteroides lentos e túnel largo, normal
  3 e difícil 4 rápidos com túnel estreito; a descida do
  inimigo e a rolagem do túnel também aceleram.
- **Cota:** 4 travessias (padrão) ou 6. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o “baixo”
  do joystick 1.
- O placar mostra pontos, travessias/cota, vidas e HP, além da
  parte atual (tempestade ou passos restantes do túnel).

## Adaptações declaradas

- A arena 20×10, os asteroides que descem e renascem no topo,
  a célula de energia, o HP do casco, o túnel que serpenteia
  com passos contados, níveis, vidas, cota, pontos e bônus são
  acréscimos do padrão da frente; do original vêm a nave
  inimiga descendo cercada de blocos, o tiro contra ela e a
  segunda parte no túnel que estreita, com placar.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1) no lugar das
  teclas do ZX81.
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/asteroid-adventure.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `asteroid-adventure.wav` / `asteroid-adventure.cas` | `asteroid-adventure-basic.wav` / `asteroid-adventure-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `asteroid-adventure-mono.wav` / `asteroid-adventure-mono.cas` | `asteroid-adventure-mono-basic.wav` / `asteroid-adventure-mono-basic.cas` |
| SG6 em blocos | `asteroid-adventure-sg6.wav` / `asteroid-adventure-sg6.cas` | `asteroid-adventure-sg6-basic.wav` / `asteroid-adventure-sg6-basic.cas` |

Na CG6, espaço azul, nave e energia amarelas, inimigo vermelho
e asteroides/paredes do túnel verdes. Na RG6, desenhos pretos
sobre fundo branco. Na SG6, nave/energia/tiro amarelos, inimigo
vermelho, asteroides verdes e paredes azuis em blocos sobre
fundo preto, com o placar também em blocos.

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
| `asteroid-adventure` | `$3A2E` |
| `asteroid-adventure-basic` | `$3C0C` |
| `asteroid-adventure-mono` | `$39F3` |
| `asteroid-adventure-mono-basic` | `$3BD1` |
| `asteroid-adventure-sg6` | `$39AA` |
| `asteroid-adventure-sg6-basic` | `$3B88` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que alinha
  a nave com o inimigo e atira, atravessa o túnel seguindo o
  centro da abertura, pega a energia que repõe HP, cumpre a
  cota pelo teclado e uma travessia pelo joystick 1, além de
  parede do túnel, inimigo que escapa sem atirar, pausa, cota
  6 e derrota:
  - CG6: **96/96**;
  - RG6: **97/97** (checagem extra preto sobre branco);
  - SG6: **96/96**.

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
