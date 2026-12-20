# Lost in Space — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 291 da frente ZX 81 - MC 1000. Uma cápsula está
perdida num cubo de espaço e o ar dura 15 horas: chute as
três coordenadas, siga a dica de cada eixo e ache a cápsula
antes que as horas acabem.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Lion and the
Bear”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por uma listagem ZX81
confirmada ainda não convertida:

- **Lost in Space**, listagem ZX81 de **Tim Hartnell**;
- livro ***Making the Most of Your ZX81*** (Reston, 1981),
  página **46** (sumário e corpo conferidos);
- o corpo da edição confere a mecânica: a cápsula está
  perdida num **cubo de espaço de 7 km**, com **15 horas**
  para achá-la chutando **3 coordenadas**; a cada erro, o
  programa diz se é para **subir ou descer**, se é para
  **atravessar** (no eixo do meio, sem dizer a direção) e se
  é para ir **para a frente ou para trás**; na penúltima
  hora vem o aviso de perigo (“death imminent”) e, esgotadas
  as horas, revela onde a cápsula estava; achando, mostra
  quantas horas de ar restavam.

Anti-duplicado: slug `lost-in-space`, título e fonte
livro+página foram conferidos no catálogo, em `repo/` e em
todas as pastas `sequencia-*/`, incluindo variantes de grafia
com e sem hífen — livres. Não confundir com
`hunting-on-a-grid`, outro programa do mesmo livro, da mesma
sequência. Candidatos descartados do mesmo sumário por já
convertidos: Pinning the Tail on a Donkey (Pin the Tail),
Ski Run, Ball & Bucket, Pro-Am Golf Putting, Jaws e Fruit
Machine (The ZX81 Pocket Book), Russian Roulette (Reckless
Russian Roulette, de outra fonte), Labyrinth e Lunar Landing
(Lunar Lander). A pasta reservada `the-lion-and-the-bear/`
foi renomeada para `lost-in-space/` só após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do corpo da edição, com as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 resgates), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- Os três trilhos são os eixos **X, Y e Z**. **O/P** escolhe
  o eixo, **A/Z** ajusta a coordenada (de 1 até o tamanho do
  cubo) e **M** (ou fogo) busca, gastando **1 hora**. No
  joystick 1, as direções e o fogo fazem o mesmo. A linha de
  informação mostra cubo e busca atual (`CUBO 7 4-4-4`) e o
  eixo com as horas restantes (`EIXO X HORAS 15`).
- **Nível fácil:** cubo de **5 km** e 15 horas. **Normal:**
  cubo de **7 km** e 15 horas (o original). **Difícil:** cubo
  de **9 km** e 12 horas.
- Busca errada mostra a dica no formato do original:
  **SOBE/DESCE** (eixo Y), **LADO** (eixo X, sem direção) e
  **FRENTE/TRAS** (eixo Z) — eixo já exato vira
  **XOK/YOK/ZOK** e vale **10 pontos**. Repetir a mesma busca
  não gasta hora. Com 1 hora restante vem o aviso
  **“PERIGO! ULTIMA HORA”**.
- Resgatar vale **100 + 25 por nível + 20 por hora que
  restava**. Ficar sem horas custa uma vida e a cápsula
  aparece, com a mensagem das coordenadas onde estava.
- **Cota:** 2 resgates (padrão) ou 3. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, resgates/cota e vidas.

## Adaptações declaradas

- Do original vêm o cubo de 7 km no nível normal, as 15
  horas, as 3 coordenadas, a dica por eixo com o eixo do
  meio sem direção, o aviso de perigo na penúltima hora e a
  revelação das coordenadas ao falhar.
- Eixos ajustáveis com O/P e A/Z em vez de coordenadas
  digitadas, trilhos com marcadores, estrelas, planetas e
  farol, níveis fácil (cubo 5) e difícil (cubo 9, 12 horas),
  pontos por eixo exato e por resgate, vidas, cota e bônus
  são acréscimos do padrão da frente para partida solo curta.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/lost-in-space.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `lost-in-space.wav` / `lost-in-space.cas` | `lost-in-space-basic.wav` / `lost-in-space-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `lost-in-space-mono.wav` / `lost-in-space-mono.cas` | `lost-in-space-mono-basic.wav` / `lost-in-space-mono-basic.cas` |
| SG6 em blocos | `lost-in-space-sg6.wav` / `lost-in-space-sg6.cas` | `lost-in-space-sg6-basic.wav` / `lost-in-space-sg6-basic.cas` |

Na CG6, espaço azul, estrelas, planetas e textos amarelos,
trilhos verdes e marcadores e dicas vermelhos. Na RG6,
desenhos pretos sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar também
em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena 20×10
  são redesenhadas; escrita na grade por `set_cell()` em
  passos simples, evitando o padrão `grid[y*20+x]` direto,
  que miscompila neste conjunto.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `lost-in-space` | `$33F3` |
| `lost-in-space-basic` | `$35D1` |
| `lost-in-space-mono` | `$3382` |
| `lost-in-space-mono-basic` | `$3560` |
| `lost-in-space-sg6` | `$32DB` |
| `lost-in-space-sg6-basic` | `$34B9` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cápsula, busca, eixo e cubo, busca errado conferindo horas
  e pontos de eixo exato, repete a busca sem gastar hora,
  esgota as horas e perde vida, fecha a cota de 2 resgates
  pelo teclado (com vida extra na metade), além de pausa,
  cota 3, níveis normal (cubo 7) e difícil (cubo 9, 12 horas)
  e derrota pelo joystick 1:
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
