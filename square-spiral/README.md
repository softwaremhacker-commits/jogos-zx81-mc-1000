# Square Spiral — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 371 da frente ZX 81 - MC 1000. A caneta
avança sozinha pela espiral quadrada de pontos, rumo
ao centro: vire nas esquinas na hora certa, pegue as
estrelas do caminho e não deixe a borracha — que vem
atrás apagando o traço — alcançar você.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Bull and
the Rat”** (fábula). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Square Spiral**, programa **2 (1K)** do
  **Apêndice 3** (Programs for the ZX81) de
  ***ZX81 BASIC Book***, de **Robin Norman**,
  editora **Newnes**, **1982**, página **123**;
- o corpo do livro confirma o ZX81: o programa
  desenha e apaga alternadamente uma espiral quadrada
  no meio da tela.

Anti-duplicado: slug `square-spiral`, título, variantes
(`square spiral`, `squarespiral`) e fonte
livro+página foram conferidos no catálogo, em `repo/`
e em todas as pastas `sequencia-*/` — livres.
Squareology e Wordsquare já convertidos são outros
jogos. A pasta reservada `cogitado-bull-rat/` foi
renomeada para `square-spiral/` só após confirmar que
o destino não existia e que nenhum outro conversor da
sequência 371 reivindicava o mesmo substituto.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (6 ou 10 espirais),
  **H** abre a ajuda e **ENTER** começa no teclado.
  Começar pelo joystick 1 também é possível — quem
  começa escolhe o controle, sem misturar.
- A caneta (vermelha) anda sozinha pela espiral-guia
  de pontos azuis, com as esquinas marcadas em
  quadrados. **O/P** e **A/Z** guardam a virada da
  próxima esquina (a virada guardada vale por alguns
  quadros, então pode apertar um pouco antes); no
  joystick 1, as direções fazem o mesmo. Sair da
  espiral — não virar na esquina — custa uma vida.
- A **borracha** vem atrás pelo mesmo caminho,
  apagando o traço amarelo (o desenha/apaga do
  programa original). Se ela alcançar a caneta, custa
  uma vida. **M** (ou fogo) **freia** a caneta, mas a
  borracha não freia: freio demais e ela pega você.
- **Estrelas** no caminho valem 25 pontos, cada
  esquina vencida vale 10 e chegar ao centro vale
  100 mais 2 por segundo de bônus de tempo restante.
  A barra vermelha mostra o progresso até o centro.
  São **4 orientações** da espiral em rodízio, uma por
  rodada.
- **Níveis:** fácil, passo a cada 6 quadros, borracha
  35 passos atrás e bônus de tempo de 35 s; normal,
  passo 5, borracha 28 atrás e 30 s; difícil, passo
  4, borracha 22 atrás e 24 s.
- **Cota:** 6 espirais fechadas (padrão) ou 10. São
  3 vidas; na metade da cota ganha-se uma vida extra.
  Cumprir a cota dá bônus de 300 mais 100 por vida
  restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado, pois
  é o “baixo” do joystick 1.
- O placar mostra pontos, espirais/cota e vidas; as
  linhas de informação mostram a orientação da espiral,
  as estrelas da rodada e o bônus de tempo.

## Adaptações declaradas

- Do original vêm o título, a fonte e a espiral
  quadrada que é desenhada e apagada alternadamente.
  A caneta que avança sozinha, a virada guardada nas
  esquinas, a borracha perseguidora apagando o traço,
  o freio, as estrelas, as 4 orientações, os níveis,
  vidas, pontos e cota de 6/10 espirais são acréscimos
  do padrão da frente para partida solo curta.
- Controles do MC-1000 (O/P, A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/square-spiral.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva
BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com
`.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `square-spiral.wav` / `square-spiral.cas` | `square-spiral-basic.wav` / `square-spiral-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `square-spiral-mono.wav` / `square-spiral-mono.cas` | `square-spiral-mono-basic.wav` / `square-spiral-mono-basic.cas` |
| SG6 em blocos | `square-spiral-sg6.wav` / `square-spiral-sg6.cas` | `square-spiral-sg6-basic.wav` / `square-spiral-sg6-basic.cas` |

Na CG6, fundo verde, guia azul, traço e estrelas
amarelos, caneta e centro vermelhos. Na RG6, desenhos
pretos sobre fundo branco. Na SG6, os mesmos elementos
em blocos sobre fundo preto, com o placar também em
blocos.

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
| `square-spiral` | `$3779` |
| `square-spiral-basic` | `$3957` |
| `square-spiral-mono` | `$3722` |
| `square-spiral-mono-basic` | `$3900` |
| `square-spiral-sg6` | `$364C` |
| `square-spiral-sg6-basic` | `$382A` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  lê a próxima casa da espiral e vira a caneta até o
  centro em 6 espirais pelo teclado e vira esquina pelo
  joystick 1, além de freio deixando a borracha
  aproximar, saída da espiral custando vida, pausa,
  cota 10, nível difícil e derrota:
  - CG6: **104/104**;
  - RG6: **105/105** (checagem extra preto sobre
    branco);
  - SG6: **104/104**.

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
- Pasta completa com 40 itens.
