# Comet Crusher — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 348 da frente ZX 81 - MC 1000. Um fragmento de
cometa risca o céu rumo às cidades: aperte o botão no
instante certo para o míssil da bateria subir e encontrá-lo
antes que ele escape pela direita.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Woodman and
the Snake”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um type-in
ZX81 confirmado ainda não convertido:

- **Comet Crusher**, type-in **ZX81** de **Chuck Dawson**;
- revista ***SYNC***, vol. 2, nº 4, **julho/agosto de
  1982**, página **62**;
- o corpo da edição confere a mecânica: fragmento de cometa
  risca o céu da esquerda para a direita, a bateria de
  mísseis fica no meio da tela e o jogador aperta **F** no
  instante certo para o míssil subir e encontrar o
  fragmento; há versões para ZX81 com mais de 1K e para 1K.

Anti-duplicado: slug `comet-crusher`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. Candidatos
descartados: Moon Lander, Addresser e afins (o corpo da
edição prova que são de Spectrum, apesar do sumário), Space
Warp (ZX80 no corpo da edição), Teacher's Pet, Pig Latin
Generator, Knight's Tour e An Assortment of Sorts (já
convertidos). A pasta reservada `cogitado-woodman-snake/`
foi renomeada para `comet-crusher/` só após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (8 ou 12 fragmentos), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- O fragmento entra pela esquerda, numa altitude sorteada
  (fileiras 0–3), e cruza o céu para a direita com rastro.
  A bateria fica na coluna do meio, entre as cidades.
- **M** ou **F** (a tecla do original) dispara no teclado;
  no joystick 1, o **fogo** dispara. O míssil sobe reto:
  acerta se passar a até uma célula do fragmento. Cedo ou
  tarde demais, ele se perde no topo.
- Mísseis por fragmento: **4** no fácil, **3** no normal e
  no difícil. Ficar sem mísseis, ou deixar o fragmento
  escapar pela direita, custa uma vida.
- Nível: o fragmento anda mais depressa no normal e no
  difícil, e nesses níveis ele também deriva de altitude
  durante a travessia.
- Acerto vale **100** mais bônus de altitude (até 30) e
  **10** por míssil restante.
- **Cota:** 8 fragmentos (padrão) ou 12. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, fragmentos/cota e vidas; as
  linhas de informação mostram mísseis restantes e o
  fragmento/altitude da vez.

## Adaptações declaradas

- O disparo único do original virou bateria com 4/3/3
  mísseis por fragmento, com raio de acerto de uma célula,
  altitudes sorteadas, deriva nos níveis altos, cidades no
  solo, cota de 8/12 fragmentos, níveis, vidas, pontos e
  bônus — acréscimos do padrão da frente para partida solo
  curta. Do original vêm o fragmento que risca o céu, a
  bateria no meio, o míssil que sobe reto e o disparo por
  timing com a tecla F.
- Controles do MC-1000 (M ou F, ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/comet-crusher.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `comet-crusher.wav` / `comet-crusher.cas` | `comet-crusher-basic.wav` / `comet-crusher-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `comet-crusher-mono.wav` / `comet-crusher-mono.cas` | `comet-crusher-mono-basic.wav` / `comet-crusher-mono-basic.cas` |
| SG6 em blocos | `comet-crusher-sg6.wav` / `comet-crusher-sg6.cas` | `comet-crusher-sg6-basic.wav` / `comet-crusher-sg6-basic.cas` |

Na CG6, céu azul, fragmento e cidades vermelhos, rastro,
míssil, bateria e textos amarelos, solo verde. Na RG6,
desenhos pretos sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar também
em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena
  20×10 são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `comet-crusher` | `$2E7B` |
| `comet-crusher-basic` | `$3059` |
| `comet-crusher-mono` | `$2E1A` |
| `comet-crusher-mono-basic` | `$2FF8` |
| `comet-crusher-sg6` | `$2E9D` |
| `comet-crusher-sg6-basic` | `$307B` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  calcula o instante do disparo pelo tempo do fragmento até
  a coluna da bateria e pela subida do míssil — fecha a
  cota de 8 fragmentos pelo teclado (incluindo disparo cedo
  demais que se perde no topo e acerto com a tecla F) e um
  fragmento pelo joystick 1, além de pausa, cota 12 e
  derrota por fragmentos escapando:
  - CG6: **85/85**;
  - RG6: **86/86** (checagem extra preto sobre branco);
  - SG6: **85/85**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos
  nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid ou
  hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
