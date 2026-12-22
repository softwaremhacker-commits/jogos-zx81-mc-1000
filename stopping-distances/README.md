# Stopping Distances — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 310 da frente ZX 81 - MC 1000. A placa mostra a
velocidade em MPH e a bandeira marca o seu palpite: ajuste a
distância de parada em pés, freie e veja se o carro para no
lugar certo — curto demais, longe demais ou na mosca.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Lion and the
Wild Ass”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Stopping Distances**, de **Simon Cross**, type-in para
  **1K ZX81**;
- revista ***Sinclair Programs***, edição de
  **novembro/dezembro de 1982**, página **34**;
- o corpo da edição confere a mecânica: o programa mostra uma
  velocidade e pede a estimativa da distância de parada em
  condições ideais de frenagem; a resposta é marcada como
  “longe demais”, “curta demais” ou “certa”, com três chances
  antes de mostrar uma representação do efeito da frenagem
  tardia e a resposta correta.

Anti-duplicado: slug `stopping-distances`, título, variantes
`stopping distance`/`braking distance` e a fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/` — livres.
Solitaire e Anagram, já convertidos, são outros jogos; os
capítulos restantes de *Computer Puzzles for Spectrum &
ZX81* (Solitaire, Anagrams e a Torre de Hanói) já estavam
cobertos por títulos convertidos. A pasta reservada
`the-lion-and-the-wild-ass/` foi renomeada para
`stopping-distances/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do corpo da edição, com as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- A placa e a linha de informação mostram a **velocidade em
  MPH** e a tentativa (T1/3 a T3/3); a outra linha mostra o
  **palpite em pés**. **O/P** muda o palpite de 5 em 5 pés,
  **A/Z** de 25 em 25 (a bandeira anda pela estrada) e **M**
  (ou fogo) freia: o carro desacelera até a bandeira. No
  joystick 1, as direções e o fogo fazem o mesmo.
- A distância certa segue a fórmula clássica ensinada na
  ajuda: **V + V×V/20** pés para V em MPH (60 MPH → 240 pés).
- **Níveis:** fácil, velocidades de 20 a 50 MPH e tolerância
  de 20 pés; normal, 30 a 70 MPH e tolerância de 10 pés;
  difícil, 40 a 80 MPH e tolerância de 5 pés.
- Errar devolve **CURTO DEMAIS!** ou **LONGE DEMAIS!** e uma
  nova chance na mesma velocidade. Na **terceira errada**, o
  carro bate no muro na distância certa, a resposta é
  mostrada e custa uma vida.
- **Pontos:** acerto vale 120 menos o erro em pés, menos 25
  por tentativa extra (mínimo 40).
- **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas.

## Adaptações declaradas

- A fórmula V + V×V/20 (pés, MPH) é a clássica das tabelas de
  distância de parada da época e é ensinada na ajuda e no
  título; velocidades em passos de 10 MPH, sem repetir a da
  rodada anterior.
- O palpite digitado do original virou ajuste com O/P e A/Z
  (bandeira na estrada, de 20 a 420 pés), com tolerância por
  nível em vez de resposta exata.
- Do original vêm a velocidade mostrada, o palpite em pés, o
  “curto/longe demais”, as três chances e a batida com a
  resposta certa ao fim. Carro que freia até a bandeira,
  muro, placa de velocidade, pontos, vidas, níveis, cota e
  bônus são acréscimos do padrão da frente para partida solo
  curta.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/stopping-distances.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de
cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `stopping-distances.wav` / `stopping-distances.cas` | `stopping-distances-basic.wav` / `stopping-distances-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `stopping-distances-mono.wav` / `stopping-distances-mono.cas` | `stopping-distances-mono-basic.wav` / `stopping-distances-mono-basic.cas` |
| SG6 em blocos | `stopping-distances-sg6.wav` / `stopping-distances-sg6.cas` | `stopping-distances-sg6-basic.wav` / `stopping-distances-sg6-basic.cas` |

Na CG6, céu azul, grama verde, estrada e bandeira vermelhas,
carro, sol, placa e textos amarelos. Na RG6, desenhos pretos
sobre fundo branco. Na SG6, os mesmos elementos em blocos
sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só a bandeira, o carro e as linhas de
  informação alteradas são redesenhados.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `stopping-distances` | `$2E6C` |
| `stopping-distances-basic` | `$304A` |
| `stopping-distances-mono` | `$2E99` |
| `stopping-distances-mono-basic` | `$3077` |
| `stopping-distances-sg6` | `$2F4E` |
| `stopping-distances-sg6-basic` | `$312C` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a
  velocidade, calcula V + V×V/20, ajusta a bandeira e freia —
  erra curto e longe antes de acertar na terceira, fecha a
  cota de 6 pelo teclado e acerta pelo joystick 1, além de
  limite do palpite, pausa, cota 10, níveis e derrota por
  três batidas:
  - CG6: **106/106**;
  - RG6: **107/107** (checagem extra preto sobre branco);
  - SG6: **106/106**.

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
