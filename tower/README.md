# Tower — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 385 da frente ZX 81 - MC 1000. Escolha uma das
três torres e torça — bombeando tijolos — para a sua ficar
pronta antes das rivais.

## Origem e troca declarada

O cogitado reservado da sequência era **"The Librarian and
the Rat"** (conto/fábula). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só o conto. Pela regra
de troca da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Tower**, type-in **ZX81**;
- publicado em ***49 Explosive Games for the ZX81***, edição
  de **Tim Hartnell** (**Interface, 1981**), **p. 38**;
- o corpo da edição descreve o programa: escolher uma torre,
  1, 2 ou 3, deixar o ZX81 construir as três e ver se a sua
  fica pronta primeiro — ou seja, há edição ZX81 confirmada.

Anti-duplicado: título, slug `tower` e fonte (livro + edição
+ página) foram conferidos no catálogo, em `repo/` e em todas
as pastas `sequencia-*/` — livres (Tower of Hanoi, Tower of
Brahma, Tower of Destruction, Phoenix Tower e Tower Attack
são outros jogos, de outras fontes). Candidatos descartados:
Cover the Box (é o Shut the Box já convertido), Stopwatch
(ZX80 no corpo da edição) e Moon Base (lander como o Jupiter
Lander recém-convertido). A pasta reservada
`cogitado-librarian-rat/` foi renomeada para `tower/` só após
confirmar que o destino não existia; os irmãos da sequência
385 reivindicaram `minivaders`, `squares` e
`metric-conversions`, não este substituto.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir da descrição pública do
programa, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (3 ou 5 torres), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P** (ou esquerda/direita do joystick) escolhe a sua
  torre entre as três; **M** (ou fogo) confirma e a obra
  começa. As três torres crescem ao acaso, tijolo a tijolo.
- Durante a corrida, **M** (ou fogo) **bombeia +1 tijolo**
  para a sua torre, com recarga entre bombas (barra BOMBA).
  O **guindaste** que cruza o topo dá **+3 tijolos** se você
  bombear com ele sobre a sua torre.
- A primeira torre a atingir a **meta de altura** vence a
  corrida: se for a sua, vale **100 + 10 por tijolo de
  vantagem sobre a rival mais alta + o tempo restante**;
  cada bomba vale 5 pontos. Rival pronta primeiro, ou o
  relógio esgotado, custa uma vida.
- **Nível (A):** fácil meta 24, normal 30, difícil 36, com
  rivais mais rápidas e recarga mais longa nos níveis altos.
- **Cota:** 3 torres (padrão) ou 5. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  "baixo" do joystick 1.
- O placar mostra pontos, torres/cota e vidas; as linhas de
  informação mostram as alturas das três torres e a sua
  torre, a meta e o tempo (`T1 META24 T86`).

## Adaptações declaradas

- Do original vêm a escolha de uma entre três torres e a
  corrida de construção ao acaso até uma ficar pronta.
- Acréscimos do padrão da frente para partida solo curta:
  bomba de tijolos com recarga, guindaste bônus, meta de
  altura e relógio por nível, pontos, níveis, vidas, cota
  3/5 e bônus.
- Controles do MC-1000 (O/P, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/tower.c`) gera três versões, cada uma
com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds,
12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `tower.wav` / `tower.cas` | `tower-basic.wav` / `tower-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `tower-mono.wav` / `tower-mono.cas` | `tower-mono-basic.wav` / `tower-mono-basic.cas` |
| SG6 em blocos | `tower-sg6.wav` / `tower-sg6.cas` | `tower-sg6-basic.wav` / `tower-sg6-basic.cas` |

Na CG6, céu azul, sua torre amarela, rivais vermelhas, solo
verde e textos amarelos/vermelhos. Na RG6, desenhos pretos
sobre fundo branco. Na SG6, os mesmos elementos em blocos
sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as células alteradas da grade
  20×10 são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `tower` | `$350C` |
| `tower-basic` | `$36EA` |
| `tower-mono` | `$34D0` |
| `tower-mono-basic` | `$36AE` |
| `tower-sg6` | `$3283` |
| `tower-sg6-basic` | `$3461` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  escolhe cada torre e bombeia sempre que a recarga zera —
  fecha a cota de 3 torres pelo teclado e vence uma corrida
  pelo joystick 1, além de derrota sem bombear, pausa, cota
  5, nível difícil e derrota por vidas:
  - CG6: **86/86**;
  - RG6: **87/87** (checagem extra preto sobre branco);
  - SG6: **86/86**.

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
