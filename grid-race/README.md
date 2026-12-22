# Grid Race — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 561 da frente ZX 81 - MC 1000. Numa pista
em grade de seis faixas, o piloto desvia dos rivais
que vêm ao encontro dele — e cata as bandeiras que
aparecem pelo caminho.

## Origem e troca declarada

O cogitado reservado da sequência era **“Hermistonmen
Apprentice Rat”**. Não foi localizada edição
ZX81/TS1000 confirmada desse título nas buscas. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Grid Race**, de **Tim Betts**, type-in ZX81 em
  *Sinclair User*, **agosto de 1983, p. 70**;
- a fonte foi conferida na lista ZX80/81 do *The Type
  Fantastic* (computador 81, jogo, BASIC, edição e
  página acima) e na Sinclair Library (ZX81 16K) —
  não é Spectrum nem ZX80. Candidatos de *Sinclair
  Programs* novembro/1983 conferidos no corpo da
  edição foram descartados por serem Spectrum
  (Quasimodo, Escape from Time, Laserbikes, Colouring,
  Space War).

Anti-duplicado: slug `grid-race`, título, variantes
com e sem hífen (`gridrace`) e fonte+edição+página
foram conferidos nos três catálogos
(`CATALOGO-ZX81.md`, `catalogo-faixa-b.md`,
`catalogo-faixa-c.md`), em `repo/` e em todas as
pastas `sequencia-*/`, incluindo as paralelas da
sequência 561 — livres. É distinto de *Dot Grid*,
*Drawing a Grid* e *Hunting on a Grid*, já
convertidos. A pasta reservada
`cogitado-hermistonmen-apprentice-rat/` foi renomeada
para `grid-race/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil, que muda a velocidade e o ritmo dos
  rivais), **B** alterna a cota (6 ou 10 bandeiras),
  **H** abre a ajuda com um exemplo, e **ENTER**
  começa no teclado. Começar pelo joystick 1 também é
  possível — quem começa escolhe o controle, sem
  misturar.
- O piloto fica à esquerda da pista, numa de **6
  faixas**. **A** sobe e **Z** desce de faixa (ou
  cima/baixo do joystick 1). Os **rivais** vêm da
  direita na faixa deles: se um encostar, é batida e
  perde uma vida (com um respiro de
  invulnerabilidade depois). Rival que passa sem
  bater vale **10** pontos.
- **Bandeiras** descem pela pista de tempos em
  tempos: pegue-as ficando na mesma faixa quando
  chegarem — cada uma vale **50** pontos e conta para
  a cota.
- **M** (ou o fogo do joystick 1) **buzina**: rival
  na mesma faixa, perto, sai da frente e vale **15**
  pontos; a buzina tem recarga de alguns segundos.
- São **3 vidas**; na metade da cota ganha-se uma
  vida extra. Cumprir a cota dá bônus de 300 mais 100
  por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado,
  pois é o “baixo” do joystick 1.
- O placar mostra pontos, bandeiras/cota e vidas; a
  linha de informação mostra bandeiras, metros da
  corrida e rivais na tela.

## Adaptações declaradas

- Do original vêm o título e a ideia de corrida em
  grade. As 6 faixas fixas, os rivais a evitar, as
  bandeiras da cota, a buzina que afasta, os pontos
  por rival que passa e os metros da corrida são
  acréscimos para dar objetivo e partida solo curta,
  pois a descrição pública localizada não detalha a
  mecânica original.
- Níveis, cota 6/10, vidas, vida extra na metade e
  bônus de cota são acréscimos do padrão da frente.
- Textos novos, em português e sem acentos, como no
  padrão da frente.
- Controles do MC-1000 (A/Z e M ou joystick 1).

## Versões e fitas

O mesmo fonte C (`src/grid-race.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva
BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com
`.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `grid-race.wav` / `grid-race.cas` | `grid-race-basic.wav` / `grid-race-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `grid-race-mono.wav` / `grid-race-mono.cas` | `grid-race-mono-basic.wav` / `grid-race-mono-basic.cas` |
| SG6 em blocos | `grid-race-sg6.wav` / `grid-race-sg6.cas` | `grid-race-sg6-basic.wav` / `grid-race-sg6-basic.cas` |

Na CG6, pista azul, faixas verdes, rivais e destaque
vermelhos e textos amarelos. Na RG6, desenhos pretos
sobre fundo branco. Na SG6, os mesmos elementos em
blocos sobre fundo preto, com o placar também em
blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway,
  `-Cz--audio -Cz--fast`; modo de jogo (gaming mode)
  e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só rivais, bandeira, piloto e
  linhas alteradas são redesenhados.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `grid-race` | `$3465` |
| `grid-race-basic` | `$3643` |
| `grid-race-mono` | `$3486` |
| `grid-race-mono-basic` | `$3664` |
| `grid-race-sg6` | `$354F` |
| `grid-race-sg6-basic` | `$372D` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, que confere
  a faixa e o valor da bandeira, joga pelo teclado
  desviando dos rivais e catando bandeiras até
  cumprir a cota de 6 (com vida extra na metade),
  testa pausa/R/T, cota 10, Q inerte e sobe/desce, e
  pelo joystick 1 sobe/desce de faixa e depois entra
  de propósito na faixa dos rivais até perder as
  vidas:
  - CG6: **79/79**;
  - RG6: **80/80** (checagem extra preto sobre
    branco);
  - SG6: **79/79**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação
  Z80; não prova carga de fita, som, teclado/joystick
  físicos nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e
  blocos célula a célula, e o placar vai em blocos. O
  EMU1000 não renderiza SG6; para essa versão, use o
  MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode
  ser necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
