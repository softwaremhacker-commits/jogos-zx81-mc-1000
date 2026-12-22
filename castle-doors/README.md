# Castle Doors — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 362 da frente ZX 81 - MC 1000. Aventure-se pelas
portas do castelo: abra portas, ganhe força com princesas,
fadas e monstros vencidos, e enfrente o mago quando estiver
forte o bastante.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Hen and the
Mouse”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Castle Doors**, de **Weldon J. Horton**, na seção
  **8K ROM Updates** (versão para a ROM 8K, ZX81/TS1000,
  traduzida por James Grosjean);
- revista ***SYNC***, **vol. 2 nº 5**, edição de
  **setembro/outubro de 1982**, páginas **90–91**;
- o corpo da edição confere a mecânica: o aventureiro tem
  força sorteada e deve derrotar o mago, cuja força também é
  sorteada; abrir uma porta pode trazer ciclope, bruxa,
  dragão, gárgula ou zumbi — contra os quais se luta
  apostando força, se oferece suborno ou se foge, com a fuga
  custando força — ou ainda uma princesa que soma 50 de
  força, uma fada cuja poção dobra a força, ou um morcego
  gigante que leva a outra porta.

Anti-duplicado: slug `castle-doors`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. Candidatos
descartados: Ol' Faithful (o corpo da *Sinclair Programs* de
julho/agosto de 1982 prova que é programa de ZX80, apesar do
sumário), Cover the Box (variante do Shut the Box, já
convertido) e Fire Brigade (no corpo da mesma edição é o
Fire Escape, já convertido). A pasta reservada
`cogitado-hen-mouse/` foi renomeada para `castle-doors/` só
após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do corpo da edição, com as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 magos), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P** escolhe a opção e **M** (ou fogo) executa. Diante
  das portas: **ABRIR PORTA** ou **LUTAR MAGO**. Num
  encontro: **LUTA**, **SUBORNO** ou **FUGA**, com **A/Z**
  ajustando o valor apostado de 5 em 5. No joystick 1, as
  direções e o fogo fazem o mesmo.
- Começa com **força 20–50**. O **mago** tem força sorteada
  por nível — fácil 100–199, normal 150–299, difícil
  200–349 — e a faixa dele aparece na tela (`MAGO 150-199`).
  Lutar com o mago tendo força maior ou igual à dele vence a
  rodada; com menos, custa uma vida.
- **Abrir porta** sorteia: ciclope, bruxa, dragão, gárgula
  ou zumbi (força crescente conforme o monstro, mostrada na
  tela), **princesa +50** de força, **fada** que **dobra** a
  força (teto 380) ou **morcego**, que leva a outra porta.
- No encontro: **LUTA** aposta força — vence quem aposta
  pelo menos a força do monstro, gastando metade da aposta e
  ganhando tesouro; aposta fraca perde o valor apostado.
  Lutar sendo mais fraco que o monstro custa uma vida.
  **SUBORNO** é aceito se o valor alcançar a exigência oculta
  do monstro (1–50), somando o tesouro; recusado, pode-se
  aumentar a oferta. **FUGA** custa 1–15 de força.
- **Portas por rodada:** 45/35/28 conforme o nível; acabar
  as portas sem vencer o mago custa uma vida.
- **Cota:** 2 magos (padrão) ou 3. São 3 vidas; na metade da
  cota ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, magos/cota e vidas; as linhas de
  informação mostram força e portas restantes (`FORCA 123
  P12`) e o monstro ou a faixa do mago.

## Adaptações declaradas

- A força do monstro é **mostrada** e a do mago aparece em
  **faixa**; no original, ambas eram ocultas.
- A luta vencida **gasta metade da aposta** e rende tesouro;
  no original, vencer não gastava força, o que tornava
  apostar tudo sempre ótimo.
- A fuga **não mata** pelo morcego (no original havia uma
  chance pequena de morte ao fugir); o morcego segue como
  evento de porta.
- Limite de **portas por rodada**, força do mago e do
  monstro por nível, cota de 2/3 magos, vidas, pontos e
  bônus — acréscimos do padrão da frente para partida solo
  curta. Do original vêm as portas, os cinco monstros, a
  princesa +50, a fada que dobra a força, o morcego, lutar
  apostando força, subornar, fugir custando força e o mago
  como meta.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/castle-doors.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `castle-doors.wav` / `castle-doors.cas` | `castle-doors-basic.wav` / `castle-doors-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `castle-doors-mono.wav` / `castle-doors-mono.cas` | `castle-doors-mono-basic.wav` / `castle-doors-mono-basic.cas` |
| SG6 em blocos | `castle-doors-sg6.wav` / `castle-doors-sg6.cas` | `castle-doors-sg6-basic.wav` / `castle-doors-sg6-basic.cas` |

Na CG6, castelo azul, muralha, torres e monstros vermelhos,
portas verdes, herói, porta aberta e textos amarelos. Na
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
| `castle-doors` | `$361D` |
| `castle-doors-basic` | `$37FB` |
| `castle-doors-mono` | `$35C0` |
| `castle-doors-mono-basic` | `$379E` |
| `castle-doors-sg6` | `$35EA` |
| `castle-doors-sg6-basic` | `$37C8` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto
  aventureiro que lê força/mago/monstro/suborno, suborna,
  luta, foge e enfrenta o mago quando forte o bastante —
  fecha a cota de 2 magos pelo teclado e um mago pelo
  joystick 1, além de suborno aceito, aposta fraca, fuga,
  pausa, cota 3 e derrota lutando com o mago fraco demais:
  - CG6: **84/84**;
  - RG6: **85/85** (checagem extra preto sobre branco);
  - SG6: **84/84**.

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
