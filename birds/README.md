# Birds — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 298 da frente ZX 81 - MC 1000. Cinco pares de
aves criam três filhotes por par a cada ano — e os adultos
morrem. Preveja o tamanho da próxima geração, ano após
ano, e complete os ciclos de cinco anos.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Bird and the
Glass”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por uma
listagem ZX81 confirmada ainda não convertida:

- **Birds**, listagem **ZX81** de **Tim Hartnell**;
- livro ***Getting Acquainted With Your ZX81*** (Creative
  Computing Press, **1982**; copyright UK 1981), páginas
  **19–20**;
- o corpo do livro confere a mecânica: é o problema de
  crescimento populacional em que cinco pares de aves
  criam três filhotes por par até a idade adulta e então
  morrem, repetindo-se o ciclo ano a ano — quantas aves
  haverá ao fim de cinco anos? Sem perdas, a conta dá
  10, 15, 22, 33, 49 e 73 aves.

Anti-duplicado: slug `birds`, título e fonte
livro+páginas foram conferidos no catálogo, em `repo/` e
em todas as pastas `sequencia-*/`, incluindo variantes de
grafia com e sem hífen — livres (`birdman`, já convertido,
é outro jogo). A pasta reservada `the-bird-and-the-glass/`
foi renomeada para `birds/` só após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir da descrição pública do
livro, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 ciclos), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- Cada ano, a tela mostra o **bando** (começa com **10
  aves**, 5 pares), os **pares**, o **clima** e a sua
  **previsão** da próxima geração. **O/P** ajusta a
  previsão de 1 em 1, **A/Z** de 10 em 10 e **M** (ou
  fogo) confirma a chocada. No joystick 1, as direções e
  o fogo fazem o mesmo.
- A conta do livro: cada par cria **3 filhotes** e os
  adultos morrem; a ave sem par, se houver, sobrevive.
  Próxima geração = **3 × (pares − ninhos perdidos) +
  (aves ímpares ? 1 : 0)**.
- O **clima** perde ninhos: **sol −0, nuvem −1, chuva
  −2, tempestade −3**. O sorteio depende do nível: fácil
  perde 0–1, normal 0–2, difícil 1–3 ninhos por ano.
- **Previsão exata** vale 100 pontos (+10 por nível acima
  do fácil, +5 por exato seguido); **perto** (erro até a
  tolerância de 3/2/1 conforme o nível) vale 40; **erro
  maior**, ou deixar o **tempo** do ano acabar (45/35/25
  segundos por nível), custa uma vida — mas a geração
  acontece do mesmo jeito.
- Completar um **ciclo de 5 anos** conta para a cota e
  rende 150 pontos mais o tamanho do bando, com **+100**
  se o bando bater a **meta** do nível (30/25/15 aves).
  O bando recomeça com 10 aves a cada ciclo.
- **Cota:** 2 ciclos (padrão) ou 3. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, ciclos/cota e vidas; as linhas
  de informação mostram ciclo e ano (`CICLO1/2 ANO3/5`) e
  meta/tolerância (`META30 TOL3`); na cena, o bando no
  céu, ninhos e ovos no galho, barra de tempo e barra da
  previsão com marcador do bando atual.

## Adaptações declaradas

- O original é um programa de cálculo que imprime a
  população ano a ano; aqui ele virou jogo de previsão:
  clima que perde ninhos, tolerância e tempo por nível,
  meta do bando, ciclos de 5 anos como cota de 2/3,
  níveis, vidas, pontos e bônus — acréscimos do padrão
  da frente para partida solo curta. Do original vêm os
  5 pares iniciais, os 3 filhotes por par, a morte dos
  adultos e a pergunta dos cinco anos.
- Controles do MC-1000 (O/P, A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/birds.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada
build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `birds.wav` / `birds.cas` | `birds-basic.wav` / `birds-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `birds-mono.wav` / `birds-mono.cas` | `birds-mono-basic.wav` / `birds-mono-basic.cas` |
| SG6 em blocos | `birds-sg6.wav` / `birds-sg6.cas` | `birds-sg6-basic.wav` / `birds-sg6-basic.cas` |

Na CG6, céu azul, aves vermelhas e amarelas, ovos e sol
amarelos, ninhos e galho vermelhos, grama verde. Na RG6,
desenhos pretos sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar
também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena
  20×10 são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `birds` | `$3C8D` |
| `birds-basic` | `$3E6B` |
| `birds-mono` | `$3C8D` |
| `birds-mono-basic` | `$3E6B` |
| `birds-sg6` | `$372D` |
| `birds-sg6-basic` | `$390B` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  lê bando/perdas/previsão, calcula a próxima geração
  pela conta do livro e ajusta a previsão com O/P e A/Z
  — fecha a cota de 2 ciclos pelo teclado (com ano exato
  e ano perto conferidos), um ano exato pelo joystick 1
  e a derrota por três previsões erradas, além de pausa,
  cota 3 e parâmetros dos três níveis:
  - CG6: **102/102**;
  - RG6: **103/103** (checagem extra preto sobre branco);
  - SG6: **102/102**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação
  Z80; não prova carga de fita, som, teclado/joystick
  físicos nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e
  blocos célula a célula, e o placar vai em blocos. O
  EMU1000 não renderiza SG6; para essa versão, use o
  MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Nada foi publicado no GitHub e nada foi tocado em
  catálogo, `repo/` ou anexos — só esta pasta, completa
  com 40 itens.
