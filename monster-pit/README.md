# Monster Pit — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 275 da frente ZX 81 - MC 1000. Um morcego derruba o
herói num fosso fundo de uma torre em ruínas: pegue o ouro
desviando dos monstros que perseguem, lance magias para
matá-los e apanhe o tesouro para recuperar o HP.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Weasel and the
Man”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Monster Pit** (também referido como *Pit With Monsters*),
  de **Jim Enness**, type-in **ZX81 16K**;
- revista ***ZX Computing***, edição de **junho/julho de
  1983**, página **60** (sumário: “MonsterPit 60”);
- a descrição pública confirma: um morcego derruba o jogador
  num fosso profundo de uma torre em ruínas; os pontos de vida
  diminuem em quantidade aleatória no combate, conforme a força
  do inimigo; coletar tesouro recupera pontos de vida; ouro
  serve como placar, sem recuperar vida; as magias são do tipo
  “Magic Missile”, comparáveis a projéteis. Há entrada separada
  “Monster Pit — ZX-Spectrum 48K”, aparentemente porte
  posterior, que não é o type-in ZX81 original.

Anti-duplicado: slug `monster-pit`, título, variante
“Pit With Monsters”, autor e fonte revista+edição+página foram
conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes de grafia com e sem hífen
— livres (só existia `hoppit`, outro título). Candidatos
descartados por o corpo da edição provar que são de Spectrum,
não ZX81, incluíram Card Gambit, Acid Run, Shore Battery,
Harvester, Convict, Wolf Attack, Tree Snake, Weights e Thirst.
A pasta reservada `the-weasel-and-the-man/` foi renomeada para
`monster-pit/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 ouros), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1 também
  é possível — quem começa escolhe o controle, sem misturar.
- **O/P** anda para esquerda/direita, **A/Z** para cima/baixo
  e **M** (ou fogo) lança uma magia. No joystick 1, as
  direções e o fogo fazem o mesmo.
- O fosso é uma arena 20×10 com muros. O **ouro** (amarelo,
  à direita) vale **+100** e conta para a cota; cada ouro
  abre um fosso novo.
- Os **monstros** (vermelhos) perseguem o herói. O contato é
  combate: o HP cai 2–4 mais o nível (força do inimigo), o
  monstro fica atordoado um tempo e o HP zerado custa uma
  vida (a vida nova repõe o HP e dá +4 magias).
- A **magia** é um míssil mágico que persegue o monstro mais
  perto e o mata por **+50**; as magias são limitadas
  (começa com 8).
- O **tesouro** (verde) aparece de tempos em tempos no fosso:
  pegá-lo cura **+8 HP** (até 24) e repõe **+2 magias**, por
  **+25** pontos — é ele, não o ouro, que recupera vida, como
  no original.
- Níveis: fácil tem 2 monstros lentos, normal 3 e difícil 4
  rápidos, e o dano de combate cresce com o nível.
- **Cota:** 6 ouros (padrão) ou 10. São 3 vidas; na metade da
  cota ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o “baixo”
  do joystick 1.
- O placar mostra pontos, ouros/cota, vidas e HP (com a
  barra), além de fosso e magias restantes
  (`FOSSO n MAGIA m`).

## Adaptações declaradas

- A arena 20×10 com muros, a perseguição célula a célula, o
  míssil teleguiado, os valores de HP/dano/cura, níveis,
  vidas, cota, pontos e bônus são acréscimos do padrão da
  frente; do original vêm o fosso da torre em ruínas, o HP que
  cai no combate conforme a força do inimigo, o tesouro que
  cura, o ouro só como placar e as magias tipo Magic Missile.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/monster-pit.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `monster-pit.wav` / `monster-pit.cas` | `monster-pit-basic.wav` / `monster-pit-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `monster-pit-mono.wav` / `monster-pit-mono.cas` | `monster-pit-mono-basic.wav` / `monster-pit-mono-basic.cas` |
| SG6 em blocos | `monster-pit-sg6.wav` / `monster-pit-sg6.cas` | `monster-pit-sg6-basic.wav` / `monster-pit-sg6-basic.cas` |

Na CG6, fosso azul, herói e ouro amarelos, monstros vermelhos
e muros/tesouro verdes. Na RG6, desenhos pretos sobre fundo
branco. Na SG6, herói/ouro/magia amarelos, monstros vermelhos,
muros azuis e tesouro verde em blocos sobre fundo preto, com o
placar também em blocos.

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
| `monster-pit` | `$3990` |
| `monster-pit-basic` | `$3B6E` |
| `monster-pit-mono` | `$3957` |
| `monster-pit-mono-basic` | `$3B35` |
| `monster-pit-sg6` | `$3882` |
| `monster-pit-sg6-basic` | `$3A60` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto BFS que lê
  a grade e as posições do herói/ouro/tesouro/monstros, mata
  com a magia, pega o tesouro que cura, coleta a cota de ouros
  pelo teclado e um ouro pelo joystick 1, além de combate até
  perder vida, pausa, cota 10 e derrota:
  - CG6: **90/90**;
  - RG6: **91/91** (checagem extra preto sobre branco);
  - SG6: **90/90**.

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
