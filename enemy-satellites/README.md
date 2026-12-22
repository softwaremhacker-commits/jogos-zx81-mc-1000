# Enemy Satellites — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 384 da frente ZX 81 - MC 1000. Um satélite inimigo
cruza o topo da tela, da direita para a esquerda, fotografando
as bases. Mova o lançador no solo e derrube o satélite com um
míssil antes que ele escape com os segredos.

## Origem e troca declarada

O cogitado reservado da sequência era **"The Clerk and the
Rat"** (conto/fábula). Não foi localizada edição ZX81/TS1000
confirmada desse título — só o conto; o resultado próximo
**The Rats** é jogo de ZX Spectrum e Commodore 64, de 1985,
não ZX81. Pela regra de troca da frente, ele foi substituído
por um type-in ZX81 confirmado ainda não convertido:

- **Enemy Satellites**, de **Martin Clayton**, type-in
  **ZX81**;
- publicado na revista ***ZX Computing***, edição de
  **agosto/setembro de 1983**, **p. 40**;
- o corpo da edição traz o jogo para o ZX81 sem expansão
  (1K): o satélite cruza o topo da tela da direita para a
  esquerda, o jogador move um lançador de mísseis solo-ar e
  dispara para cima, precisando acertar o corpo do satélite;
  se ele alcançar a esquerda, escapa e retransmite as
  informações secretas das bases, encerrando o jogo com o
  placar — ou seja, há edição ZX81 confirmada.

Anti-duplicado: título, slug `enemy-satellites` e variantes
`enemy satellites`/`enemysatellites`, e fonte (revista +
edição + página) foram conferidos no catálogo, em `repo/` e
em todas as pastas `sequencia-*/` — livres (`satellite-collector`
é jogo distinto). Candidatos descartados na conferência do
corpo das edições incluem **Ol' Faithful** e **Stopwatch**
(ZX80), **Paintpad**, **Clearance** e **Generate** (Spectrum),
**Cover the Box** (é o **Shut the Box**, já convertido),
**Random Barchart** (variante de **Bar Chart**) e
**Alphabetical Sorting** (já convertido). A pasta reservada
`cogitado-clerk-rat/` foi renomeada para `enemy-satellites/`
só após confirmar que o destino não existia; nenhum outro
conversor da sequência 384 reivindicou o substituto (os
irmãos reivindicaram `jupiter-lander`, `moving-graphics` e
`heavy-oval-plot`).

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir da descrição pública do
programa, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (8 ou 12 satélites abatidos), **H**
  abre a ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- O satélite entra pela direita, numa de três faixas de
  altitude, e anda para a esquerda. **O/P** (ou esquerda/
  direita do joystick) move o lançador no solo; **M** (ou
  fogo) lança o míssil para cima. O acerto só conta quando o
  míssil alcança a faixa de altitude do satélite na mesma
  coluna — antecipe o movimento dele.
- Derrubar cedo, ainda à direita, vale mais: **50 + 5 por
  coluna** do satélite. A cada 4 satélites vem um **dourado**,
  que vale o dobro.
- Se o satélite escapar pela esquerda, os segredos vazam e
  você perde uma vida. A munição por satélite é limitada;
  ficar sem mísseis deixa o caminho livre para a fuga.
- **Nível A:** fácil, satélite a cada 16 quadros por coluna e
  8 mísseis; normal, 12 quadros e 6 mísseis; difícil, 8
  quadros e 4 mísseis.
- **Cota:** 8 satélites (padrão) ou 12. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  "baixo" do joystick 1.
- O placar mostra pontos, abatidos/cota e vidas; a linha de
  informação mostra coluna e altitude do satélite, mísseis
  restantes e fugas, e as barras ABATIDOS e MISSEIS
  acompanham a partida.

## Adaptações declaradas

- Do original vêm o satélite cruzando o topo da direita para
  a esquerda, o lançador solo-ar móvel, o míssil vertical, a
  necessidade de acertar o corpo do satélite e a fuga pela
  esquerda retransmitindo os segredos das bases.
- Acréscimos do padrão da frente para partida solo curta:
  três faixas de altitude sorteadas a cada satélite, munição
  limitada por satélite, fuga custando uma vida (no original
  encerrava o jogo), satélite dourado a cada 4 valendo o
  dobro, pontos maiores para acerto mais cedo, níveis,
  vidas, cota e bônus.
- Controles do MC-1000 (O/P, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/enemy-satellites.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `enemy-satellites.wav` / `enemy-satellites.cas` | `enemy-satellites-basic.wav` / `enemy-satellites-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `enemy-satellites-mono.wav` / `enemy-satellites-mono.cas` | `enemy-satellites-mono-basic.wav` / `enemy-satellites-mono-basic.cas` |
| SG6 em blocos | `enemy-satellites-sg6.wav` / `enemy-satellites-sg6.cas` | `enemy-satellites-sg6-basic.wav` / `enemy-satellites-sg6-basic.cas` |

Na CG6, fundo azul, satélite e informações vermelhos,
lançador, solo e textos amarelos e dourado em amarelo vivo.
Na RG6, desenhos pretos sobre fundo branco. Na SG6, os
mesmos elementos em blocos sobre fundo preto, com o placar
também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só satélite, lançador, míssil e
  explosão são redesenhados ao mudar de posição.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `enemy-satellites` | `$34FE` |
| `enemy-satellites-basic` | `$36DC` |
| `enemy-satellites-mono` | `$34BF` |
| `enemy-satellites-mono-basic` | `$369D` |
| `enemy-satellites-sg6` | `$31FA` |
| `enemy-satellites-sg6-basic` | `$33D8` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  posiciona o lançador e espera o satélite chegar à coluna
  de tiro calculada pelo avanço durante o voo do míssil —
  abate os 8 satélites da cota pelo teclado (com dourado na
  rodada 4 e vida extra na metade), deixa um escapar
  custando vida, confere pausa, cota 12, difícil, abate pelo
  joystick 1 e derrota completa por fugas:
  - CG6: **108/108**;
  - RG6: **109/109** (checagem extra preto sobre branco);
  - SG6: **108/108**.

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

Preparado por Marcelo Coelho Silva.
