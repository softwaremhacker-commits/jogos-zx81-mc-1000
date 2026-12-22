# Galactic Scout — TS1000 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 563 da frente ZX 81 - MC 1000. A nave batedora
atravessa o campo de meteoros pegando cristais de energia
e fugindo dos meteoros que a perseguem, sem deixar o
combustível acabar.

## Origem e troca declarada

O cogitado reservado da sequência era **“Valeemen
Apprentice Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título nas buscas. Pela regra de troca da
frente, ele foi substituído por um jogo TS1000 confirmado
ainda não convertido:

- **Galactic Scout**, jogo da fita **5 2K Games**,
  **Timeworks, Inc.**, para **TS1000** (2K): cinco jogos
  numa fita;
- a descrição pública da fita diz que neste jogo é preciso
  achar o caminho entre os meteoros e depois batalhar o
  inimigo para salvar a galáxia (os outros quatro são
  Spider Sam, Artist, Labyrinth e Mine Field; Spider Sam,
  Artist, Labyrinth e Minefield, já convertidos, são
  outros jogos).

Anti-duplicado: slug `galactic-scout`, título, variantes
sem hífen (`galacticscout`, `scout`) e fonte fita+edição
foram conferidos no catálogo, nos catálogos das faixas B
e C, em `repo/` e em todas as pastas `sequencia-*/`,
incluindo as paralelas da sequência 563 — livres
(Galactic Abductor, Galactic Gunner, Galactic Intruders,
Galactic Invasion, Galactic Patrol e Galactic Trooper, já
convertidos, são outros jogos). A pasta reservada
`cogitado-valeemen-apprentice-rat/` foi renomeada para
`galactic-scout/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 cristais), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- **O/P/A/Z** pilota a nave pelo campo 20×10 (ou direções
  do joystick 1); encoste no cristal para pegá-lo
  (**50 pontos** e combustível reposto) e um novo cristal
  surge em outro ponto. **M** (ou fogo) dispara o raio e
  afasta o meteoro mais perto a até 2 casas na horizontal
  e 1 na vertical (**10 pontos**).
- Os meteoros perseguem a nave, alternando o eixo a cada
  passo. Meteoro que encosta ou combustível zerado custa
  uma vida. O **combustível** (40) drena sempre e só repõe
  pegando cristal (+8, até o teto).
- **Nível:** fácil/normal/difícil muda a velocidade dos
  meteoros e do dreno do combustível; no difícil são
  **4 meteoros** em campo (3 nos demais).
- **Cota:** 6 cristais (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, cristais/cota e vidas; as linhas
  de informação mostram cristais e combustível/colisões.

## Adaptações declaradas

- Da descrição pública vêm o título, o contexto da fita
  (TS1000, 2K) e atravessar os meteoros para salvar a
  galáxia. O campo 20×10 com estrelas, os cristais de
  energia, os meteoros que perseguem, o raio que afasta, o
  combustível que drena e repõe no cristal, os 3/4
  meteoros em campo, a cota de 6/10, os níveis, as vidas,
  os pontos e o bônus são acréscimos do padrão da frente
  para partida solo curta.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/galactic-scout.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `galactic-scout.wav` / `galactic-scout.cas` | `galactic-scout-basic.wav` / `galactic-scout-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `galactic-scout-mono.wav` / `galactic-scout-mono.cas` | `galactic-scout-mono-basic.wav` / `galactic-scout-mono-basic.cas` |
| SG6 em blocos | `galactic-scout-sg6.wav` / `galactic-scout-sg6.cas` | `galactic-scout-sg6-basic.wav` / `galactic-scout-sg6-basic.cas` |

Na CG6, espaço azul com estrelas e cristal amarelos, nave
vermelha e meteoros verdes. Na RG6, desenhos pretos sobre
fundo branco. Na SG6, os mesmos elementos em blocos sobre
fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: a cena 20×10 só é redesenhada
  quando algo muda.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `galactic-scout` | `$31E2` |
| `galactic-scout-basic` | `$33C0` |
| `galactic-scout-mono` | `$3209` |
| `galactic-scout-mono-basic` | `$33E7` |
| `galactic-scout-sg6` | `$3201` |
| `galactic-scout-sg6-basic` | `$33DF` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  nave/cristal e vai até o cristal — fecha a cota de 6
  pelo teclado e pega cristal pelo joystick 1, além de
  combustível drenando, Q inerte, pausa, cota 10 e derrota
  por vidas zeradas:
  - CG6: **84/84**;
  - RG6: **85/85** (checagem extra preto sobre branco);
  - SG6: **84/84**.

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
