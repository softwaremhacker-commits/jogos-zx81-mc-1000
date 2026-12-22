# Nicomachus — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 333 da frente ZX 81 - MC 1000. O computador pensa
um número secreto e mostra os restos da divisão dele por 3,
5 e 7: escolha, entre os 4 cartões, o único número que bate
com os três restos.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Snake and the
Mouse”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um type-in ainda
não convertido:

- **Nicomachus**, de **David Ahl e Laura L. McLaughlin**,
  type-in da revista ***SYNC***, vol. 1 nº 1,
  **janeiro/fevereiro de 1981**, página **18** (grafia
  original “Nicomacus”, para o ZX80), com a atualização para
  a ROM 8K (ZX81/TS1000) publicada em ***SYNC***, vol. 2
  nº 5, **setembro/outubro de 1982**, página **90**, na
  seção “8K ROM Updates”, junto de Hurkle, Castle Doors e
  Widget;
- é o clássico jogo dos restos de Nicômaco: pensado um
  número, os restos da divisão por 3, 5 e 7 o determinam
  (até 105, cada terna de restos corresponde a um só
  número).

Anti-duplicado: slug `nicomachus`, título e variantes
`nicomacus`/`nichomachus` foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/` — livres.
Candidatos descartados nas buscas: Cover the Box é o Shut the
Box já convertido, o Fire Brigade do sumário é o Fire Escape
no corpo da edição, Golf e Multiplication Train já foram
convertidos e Ol'Faithful é programa ZX80 sem atualização
para a ROM 8K. A pasta reservada `cogitado-snake-mouse/` foi
renomeada para `nicomachus/` só após confirmar que o destino
não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da descrição pública, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- O quadro mostra o teto do número secreto (painel ATE), as
  chances restantes, a linha dos restos (exemplo:
  `RESTOS /3=1 /5=3 /7=0`, do número 28), o tempo restante e
  os erros (E0/3 a E2/3). Os 4 cartões ficam em grade 2x2,
  com moldura vermelha no cartão escolhido. **O/P** muda a
  coluna, **A/Z** muda a fileira e **M** (ou fogo) confirma o
  cartão. No joystick 1, as direções e o fogo fazem o mesmo.
- Só um cartão bate com os três restos: os outros três são
  vizinhos do secreto por múltiplos de 3, 5 e 7 (mais ou
  menos 3, 5, 7, 15, 21, 35 etc.), partilham um ou dois
  restos com ele e servem de armadilha.
- **Níveis:** fácil, secreto de 1 a 30, com 45 segundos;
  normal, de 1 a 70, com 60 segundos; difícil, de 1 a 105,
  com 75 segundos.
- Cartão que não bate é marcado com **X** e gasta uma
  tentativa, com nova chance no mesmo número. Na **terceira
  errada**, ou quando o **tempo esgota**, o número secreto é
  revelado no quadro e custa uma vida.
- **Pontos:** acertar vale 80 mais o tempo restante em
  segundos, menos 20 por tentativa errada (mínimo 40).
- **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas.

## Adaptações declaradas

- Do original vem o jogo dos restos: os restos por 3, 5 e 7
  determinam o número pensado. A forma de jogo — o
  computador pensa o número em vez de o jogador pensar e
  informar os restos, resposta escolhida entre 4 cartões com
  distratores vizinhos, cartão errado marcado, tempo por
  número, níveis, vidas, pontos e bônus — é acréscimo do
  padrão da frente para partida solo curta.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/nicomachus.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `nicomachus.wav` / `nicomachus.cas` | `nicomachus-basic.wav` / `nicomachus-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `nicomachus-mono.wav` / `nicomachus-mono.cas` | `nicomachus-mono-basic.wav` / `nicomachus-mono-basic.cas` |
| SG6 em blocos | `nicomachus-sg6.wav` / `nicomachus-sg6.cas` | `nicomachus-sg6-basic.wav` / `nicomachus-sg6-basic.cas` |

Na CG6, céu azul, quadro verde com painéis amarelos, cartões
amarelos de moldura verde (vermelha no escolhido) e textos
vermelhos e amarelos. Na RG6, desenhos pretos sobre fundo
branco. Na SG6, os mesmos elementos em blocos sobre fundo
preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só os cartões do cursor, a barra do
  tempo e as linhas de informação são redesenhados.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `nicomachus` | `$30B0` |
| `nicomachus-basic` | `$328E` |
| `nicomachus-mono` | `$30CC` |
| `nicomachus-mono-basic` | `$32AA` |
| `nicomachus-sg6` | `$318E` |
| `nicomachus-sg6-basic` | `$336C` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  confere o teto e o segredo, erra cartões de propósito,
  acerta pelo único cartão que bate com os restos por 3, 5 e
  7, fecha a cota de 6 pelo teclado, joga uma rodada pelo
  joystick 1, acerta no difícil e perde as vidas errando
  cartões, além de cartão marcado, pausa, cota 10 e níveis:
  - CG6: **122/122**;
  - RG6: **123/123** (checagem extra preto sobre branco);
  - SG6: **122/122**.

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
