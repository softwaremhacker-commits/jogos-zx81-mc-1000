# Ganeymede II — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 361 da frente ZX 81 - MC 1000. Desça às cavernas
subterrâneas de Ganeymede II, recolha os cristais de
xylenium e traga-os de volta à nave antes que os monstros
— ou o oxigênio — acabem com a expedição.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Goat and the
Cat”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Ganeymede II** (grafia da revista), de **Nick Wilson**,
  type-in **ZX81 16K**;
- revista ***ZX Computing***, edição de
  **agosto/setembro de 1982**, página **18**
  (“Collecting Xylenium Crystals”);
- o corpo da edição confere a mecânica: o jogador está no
  voo espacial 12/03 ao planeta Ganeymede II, cuja missão
  é coletar cristais de xylenium num labirinto subterrâneo
  de salas e trazê-los de volta, pagos a £1.000.000 cada;
  monstros e transportadores de matéria são os obstáculos
  citados.

Anti-duplicado: slug `ganeymede-ii`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen (Ganeymede/Ganymede) —
livres. Candidatos descartados: Muncher II (ZX Computing,
ago/set 1983, p. 13; distinto, mas o Muncher! da Silversoft
já está convertido no conjunto), Fireman (colide com The
Fireman já convertido) e Three-Dimensional Cubes (já
convertido com a grafia por extenso). A pasta reservada
`cogitado-goat-cat/` foi renomeada para `ganeymede-ii/` só
após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (3 ou 5 expedições), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- **O/P** anda para esquerda/direita e **A/Z** para
  cima/baixo na caverna 20×10 (no joystick 1, as direções
  fazem o mesmo). **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- Há **5 cristais** espalhados por expedição. Pegar um
  cristal vale **25 pontos**; entregar na nave vale **100
  pontos por cristal** (a escala do placar resume o
  £1.000.000 do original). Entregar **3 cristais** fecha a
  expedição, com bônus de 150 mais o oxigênio restante.
  Dá para entregar em parcelas — mas ser pego faz perder
  os cristais carregados.
- **Monstros** perseguem o explorador pela caverna: 2 no
  fácil, 3 no normal, 4 no difícil, e mais rápidos a cada
  nível. Encostar num monstro custa uma vida.
- **Transportadores** em par levam de um ponto da caverna
  ao outro — atalho para fugir ou para voltar à nave.
- **Oxigênio:** 50/40/30 segundos por expedição conforme o
  nível; zerar custa uma vida.
- **Cota:** 3 expedições (padrão) ou 5. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título.
- O placar mostra pontos, expedições/cota e vidas; as
  linhas de informação mostram expedição e tempo, carga e
  entregues, e quantos cristais restam na caverna.

## Adaptações declaradas

- O labirinto de salas do original virou uma caverna única
  20×10 com paredes, cristais, monstros e o par de
  transportadores em posições que giram a cada expedição;
  a nave fica na borda esquerda.
- O pagamento de £1.000.000 por cristal virou 100 pontos
  por cristal entregue (25 ao pegar), com meta de 3
  entregues por expedição, oxigênio por nível, monstros
  perseguindo em tempo real, níveis, vidas, cota 3/5,
  vida extra na metade e bônus — acréscimos do padrão da
  frente para partida solo curta. Do original vêm o
  planeta, os cristais de xylenium, a coleta com retorno,
  os monstros e os transportadores de matéria.
- Controles do MC-1000 (O/P/A/Z ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/ganeymede-ii.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada
build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `ganeymede-ii.wav` / `ganeymede-ii.cas` | `ganeymede-ii-basic.wav` / `ganeymede-ii-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `ganeymede-ii-mono.wav` / `ganeymede-ii-mono.cas` | `ganeymede-ii-mono-basic.wav` / `ganeymede-ii-mono-basic.cas` |
| SG6 em blocos | `ganeymede-ii-sg6.wav` / `ganeymede-ii-sg6.cas` | `ganeymede-ii-sg6-basic.wav` / `ganeymede-ii-sg6-basic.cas` |

Na CG6, caverna azul, paredes verdes, cristais, explorador
e textos amarelos, nave e monstros vermelhos. Na RG6,
desenhos pretos sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar também
em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da caverna
  20×10 são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `ganeymede-ii` | `$39CF` |
| `ganeymede-ii-basic` | `$3BAD` |
| `ganeymede-ii-mono` | `$39F0` |
| `ganeymede-ii-mono-basic` | `$3BCE` |
| `ganeymede-ii-sg6` | `$39A2` |
| `ganeymede-ii-sg6-basic` | `$3B80` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto BFS
  que coleta cristais fugindo dos monstros e usando os
  transportadores — fecha a cota de 3 expedições pelo
  teclado e uma expedição pelo joystick 1, além de
  oxigênio esgotado fugindo, pausa, cota 5, difícil e
  derrota esperando os monstros:
  - CG6: **98/98**;
  - RG6: **99/99** (checagem extra preto sobre branco);
  - SG6: **98/98**.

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
