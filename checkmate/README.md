# Checkmate — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 279 da frente ZX 81 - MC 1000. O tabuleiro duplo
mostra a partida gravada das duas perspectivas — reproduza
cada lance na origem e no destino antes que o relógio caia.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Crow and the
Raven”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um clássico ZX81
confirmado ainda não convertido:

- **Checkmate**, de **Mike Biddell**, type-in para **ZX81**;
- publicado em ***ZX User*** nº **3**, suplemento da ***Home
  Computing Weekly*** de **3 de julho de 1984**, pp. **3–5**
  do suplemento, sob o cabeçalho “ZX81 PROGRAM”;
- o corpo da matéria confere a mecânica: programa para guardar
  e reproduzir partidas de xadrez, com **tabuleiro duplo**
  (peças movidas nos dois tabuleiros ao mesmo tempo, cada
  jogador vendo da sua perspectiva), **auto-replay** das
  partidas gravadas, listagem da notação dos lances, registro
  lance a lance, partidas de até 80 lances e comandos de
  replay, correção e fim de gravação.

Anti-duplicado: slug `checkmate`, variante `check-mate`,
título e fonte (revista+edição+página) foram conferidos no
catálogo, em `repo/` e em todas as pastas `sequencia-*/`,
incluindo variantes de grafia com e sem hífen — livres.
Candidatos descartados por colisão: Applejack, já convertido
como **Apple Jack** (Sinclair Programs, abril de 1984, p. 50,
o mesmo type-in grafado com espaço no corpo da edição), e
Weather Forecast, que é o **Weather Predictor** já convertido
(Sinclair Programs, outubro de 1984, p. 21). Convict, Wolf
Attack, Tree Snake, Car Park, Jogger e Chip Raid
(Sinclair Programs, maio de 1984) foram descartados por o
corpo/sumário da edição provar que são da seção Spectrum,
não ZX81. A pasta reservada `the-crow-and-the-raven/` foi
renomeada para `checkmate/` só após confirmar que o destino
não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir da descrição pública da matéria, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 lances), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1 também
  é possível — quem começa escolhe o controle, sem misturar.
- A tela mostra o **tabuleiro duplo**: à esquerda a vista das
  brancas, à direita a mesma posição espelhada, vista das
  pretas, com as peças em letras (P peão, C cavalo, B bispo,
  T torre, D dama, R rei). Embaixo, a **notação do lance
  gravado** a reproduzir (por exemplo `LANCE G1-F3`).
- **O/P** e **A/Z** movem o cursor no tabuleiro esquerdo e
  **M** (ou fogo) seleciona: primeiro a **origem** da peça,
  depois o **destino**. No joystick 1, as direções e o fogo
  fazem o mesmo. Origem errada custa **5 s**; destino errado
  ou tempo esgotado custa uma vida e mostra o lance certo.
  Ao acertar, a peça anda nos dois tabuleiros (auto-replay).
- **Nível fácil:** notação completa, origem piscando, 30 s por
  lance. **Normal:** notação completa sem piscar, 25 s.
  **Difícil:** só a peça e o destino (`CAVALO PARA F3`), 20 s.
- Acertar vale **50 + 25 por nível + segundos restantes**.
- O **peão-relógio** cruza o topo de tempos em tempos (aviso
  “RELOGIO VEM!”); se completar a travessia antes da sua
  resposta, rouba **5 s** do relógio.
- **Cota:** 6 lances reproduzidos (padrão) ou 10. São 3 vidas;
  na metade da cota ganha-se uma vida extra. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante — xeque-mate!
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o “baixo”
  do joystick 1.
- O placar mostra pontos, lances/cota e vidas, o tipo de
  notação do nível e o tempo (`TEMPO 25 LANCES 3`).

## Adaptações declaradas

- Do original vêm o tabuleiro duplo com as duas perspectivas,
  guardar/reproduzir partidas, a notação dos lances e o
  auto-replay ao acertar. Os 18 lances gravados (6 por nível)
  e as posições simplificadas (reis, damas, peça do lance e,
  em lances pares, um peão preto para capturar no destino) são
  próprios; não é um motor de xadrez nem valida regras além da
  origem/destino do lance gravado.
- O peão-relógio que rouba tempo, o relógio por lance, pontos,
  vidas, cota e bônus são acréscimos do padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/checkmate.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `checkmate.wav` / `checkmate.cas` | `checkmate-basic.wav` / `checkmate-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `checkmate-mono.wav` / `checkmate-mono.cas` | `checkmate-mono-basic.wav` / `checkmate-mono-basic.cas` |
| SG6 em blocos | `checkmate-sg6.wav` / `checkmate-sg6.cas` | `checkmate-sg6-basic.wav` / `checkmate-sg6-basic.cas` |

Na CG6, fundo azul, casas claras amarelas e escuras verdes,
peças brancas amarelas com letra azul, peças pretas vermelhas
com letra amarela, cursor vermelho e moldura vermelha. Na
RG6, tabuleiros pretos sobre fundo branco, com letras das
peças em contraste. Na SG6, os mesmos elementos em blocos
sobre fundo preto, com o placar também em blocos e a notação
em fonte de blocos 3×5.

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
| `checkmate` | `$3659` |
| `checkmate-basic` | `$3837` |
| `checkmate-mono` | `$3602` |
| `checkmate-mono-basic` | `$37E0` |
| `checkmate-sg6` | `$34CC` |
| `checkmate-sg6-basic` | `$36AA` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor, origem e destino do lance, espera o peão-relógio
  cruzar e roubar tempo, erra a origem de propósito, acerta e
  erra o destino, fecha a cota de 6 lances pelo teclado, deixa
  o tempo esgotar, além de pausa, cota 10, nível difícil e
  derrota pelo joystick 1:
  - CG6: **103/103**;
  - RG6: **104/104** (checagem extra preto sobre branco);
  - SG6: **103/103**.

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
