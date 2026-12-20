# Cat-swap — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 304 da frente ZX 81 - MC 1000. Uma fila de
gatos numerados senta no muro, com um espaço vazio à
esquerda: inverta a ordem da fila movendo um gato de cada
vez para o vazio, vizinho ou saltando exatamente um gato,
e termine com o vazio de volta à esquerda.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Goat and the
Ass”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 distinta confirmada desse título — só a
fábula. Pela regra de troca da frente, ele foi substituído
por um type-in ZX81 confirmado ainda não convertido:

- **Cat-swap**, de **Ian Stewart e Robin Jones**, type-in
  **ZX81** (ao menos 4K de RAM);
- livro ***Computer Puzzles for Spectrum & ZX81***
  (**Shiva Publishing, 1982**), capítulo **3**, página
  **13**;
- o corpo da edição confere a mecânica: o programa
  apresenta uma fila de gatos numerados em ordem
  (1 2 3 4 5 6 7, por exemplo), com um espaço vazio na
  extremidade esquerda, e o objetivo é rearranjá-los na
  ordem inversa; um gato pode entrar no espaço se for
  vizinho dele ou saltar exatamente um gato até o espaço
  vago, e o espaço deve terminar onde começou, à esquerda.

Anti-duplicado: slug `cat-swap`, título e fonte
livro+capítulo+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia `catswap` e `cat swap` — livres.
Candidato descartado: Zombie, de *Getting Acquainted With
Your ZX81* (Hartnell, 1982, p. 55), por colidir com o
Zombies já convertido. A pasta reservada
`the-goat-and-the-ass/` foi renomeada para `cat-swap/` só
após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir da descrição pública, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 muros), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P** move o cursor sobre o muro (a barra sobre o
  gato) e **M** (ou fogo) move o gato sob o cursor para o
  espaço vazio, se ele for vizinho do vazio ou estiver a
  um salto de exatamente um gato. Gato longe do vazio não
  se move. O cursor acompanha o gato movido. No joystick
  1, esquerda/direita e fogo fazem o mesmo.
- **A/Z** (ou cima/baixo no joystick) mostra quantos gatos
  já estão no lugar certo da ordem invertida. Gato que
  entra no lugar certo pela primeira vez vale **10
  pontos**; gato certo aparece em verde (CG6/SG6).
- O nível muda o tamanho da fila e o limite de
  movimentos: **fácil 5 gatos / 35 movimentos**, **normal
  6 / 50**, **difícil 7 / 75**. Estourar o limite custa
  uma vida e recomeça o muro. Inverter a fila vale **300
  pontos** mais **5 por movimento** que sobrou do limite.
- **Cota:** 2 muros (padrão) ou 3. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, muros/cota e vidas; as linhas
  de informação mostram gatos certos, movimentos/limite e
  a ordem meta (por exemplo, `META -54321`).

## Adaptações declaradas

- No original escolhe-se o número do gato a mover; aqui o
  cursor O/P (ou joystick 1) escolhe o gato e M/fogo move,
  no padrão de controle da frente. A/Z mostrando os gatos
  certos é acréscimo.
- Níveis com 5/6/7 gatos, limites de movimentos, cota de
  muros, vidas, pontos e bônus são acréscimos do padrão da
  frente para partida solo curta. Do original vêm a fila
  de gatos numerados no muro, o vazio à esquerda no começo
  e no fim, inverter a ordem e o movimento vizinho ou com
  salto sobre exatamente um gato.
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/cat-swap.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `cat-swap.wav` / `cat-swap.cas` | `cat-swap-basic.wav` / `cat-swap-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `cat-swap-mono.wav` / `cat-swap-mono.cas` | `cat-swap-mono-basic.wav` / `cat-swap-mono-basic.cas` |
| SG6 em blocos | `cat-swap-sg6.wav` / `cat-swap-sg6.cas` | `cat-swap-sg6-basic.wav` / `cat-swap-sg6-basic.cas` |

Na CG6, fundo azul, gatos amarelos com número azul, gato
certo verde, espaço vazio vermelho de borda amarela, muro
vermelho e textos amarelos/vermelhos. Na RG6, desenhos
pretos sobre fundo branco. Na SG6, os mesmos elementos em
blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as casas do muro alteradas (cursor,
  gato movido e vazio) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `cat-swap` | `$2C24` |
| `cat-swap-basic` | `$2E02` |
| `cat-swap-mono` | `$2C48` |
| `cat-swap-mono-basic` | `$2E26` |
| `cat-swap-sg6` | `$2CAE` |
| `cat-swap-sg6-basic` | `$2E8C` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  a fila e resolve a inversão em BFS (16 movimentos no
  fácil, 21 no normal) — fecha a cota de 2 muros pelo
  teclado e um muro pelo joystick 1, além de movimento
  inválido longe do vazio, pausa, cota 3 e derrota
  estourando o limite de movimentos:
  - CG6: **91/91**;
  - RG6: **92/92** (checagem extra preto sobre branco);
  - SG6: **91/91**.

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
