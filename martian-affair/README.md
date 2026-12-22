# The Martian Affair — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 371 da frente ZX 81 - MC 1000. Expedição em
Marte: o sinal da sonda perdida traz rumo e distância
a partir da base, e você escolhe entre quatro sítios o
ponto exato do pouso antes que o relógio acabe — e sem
deixar a poeira marciana roubar seu tempo.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Kid and
the Rat”** (fábula). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **The Martian Affair**, de **Andrew Turner**, type-in
  ZX81 (jogo de aventura);
- revista ***ZX Computing***, edição de
  **abril/maio de 1984**, página **104**;
- o sumário da edição confirma o ZX81: “The ZX81 takes
  you where no man has ever been before! A Turner pilots
  you to this adventure game”, e a lista de type-ins da
  revista registra o programa como jogo ZX81 em BASIC.

Anti-duplicado: slug `martian-affair`, título, variantes
(`martian affair`, `martian-affair`, `martianaffair`) e
fonte revista+edição+página foram conferidos no
catálogo, em `repo/` e em todas as pastas `sequencia-*/`
— livres. Martian Knock Out, Martian Cricket, Martian
Dome e o Martian Affairs (plural, da Logical Computers)
já conhecidos são outros jogos. Candidatos descartados
na conferência do corpo da edição de fevereiro/março de
1984: Trap It, Squares, Pelmanism, Ladders e WordSheep
são Spectrum. A pasta reservada `cogitado-kid-rat/` foi
renomeada para `martian-affair/` só após confirmar que
o destino não existia e que nenhum outro conversor da
sequência 371 reivindicava o mesmo substituto.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (6 ou 10 sítios),
  **H** abre a ajuda (com o exemplo de rumo) e **ENTER**
  começa no teclado. Começar pelo joystick 1 também é
  possível — quem começa escolhe o controle, sem
  misturar.
- Cada expedição mostra no topo o sinal, por exemplo
  `RUMO SE DIST 3`, e a base, por exemplo `BASE X2 Y5`,
  com o tempo ao lado. O sítio certo fica a essa
  distância, nesse rumo, a partir da base: rumos são
  N, NE, L, SE, S, SO, O e NO, e na diagonal X e Y
  andam juntos (base X5 Y5, rumo NE, distância 2 =
  X7 Y7). **O/P** e **A/Z** movem o cursor entre os
  4 cartões de coordenadas e **M** (ou fogo) confirma.
  No joystick 1, as direções e o fogo fazem o mesmo.
  O cartão do cursor fica vermelho e sublinhado; os
  sítios candidatos e a base aparecem na cena, entre
  crateras, com o rover patrulhando o solo.
- São **2 tentativas** por sítio: cartão errado vira
  `X` e rouba 5 s; o segundo erro perde o sítio e
  custa uma vida. Acerto vale 50 pontos, mais 25 por
  nível, mais os segundos restantes. Tempo esgotado
  também custa uma vida. A **poeira** cruza o céu de
  tempos em tempos e rouba mais 5 s.
- **Níveis:** fácil, distância 2–3, dica com o X do
  alvo na linha de mensagem e 40 s por sítio; normal,
  distância 3–4 e 35 s; difícil, distância 4–6 e 25 s.
- **Cota:** 6 sítios achados (padrão) ou 10. São
  3 vidas; na metade da cota ganha-se uma vida extra.
  Cumprir a cota dá bônus de 300 mais 100 por vida
  restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado, pois
  é o “baixo” do joystick 1.
- O placar mostra pontos, sítios/cota e vidas; as
  linhas de informação mostram rumo, distância, base
  e tempo.

## Adaptações declaradas

- Do original vêm o título, o autor, a fonte e o tema
  de aventura em Marte no ZX81. A dedução por rumo e
  distância entre quatro cartões de coordenadas, as
  2 tentativas, o erro e a poeira roubando 5 s, os
  níveis por distância e tempo, vidas, pontos e cota
  de 6/10 sítios são acréscimos do padrão da frente
  para partida solo curta.
- Controles do MC-1000 (O/P, A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/martian-affair.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com
`.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `martian-affair.wav` / `martian-affair.cas` | `martian-affair-basic.wav` / `martian-affair-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `martian-affair-mono.wav` / `martian-affair-mono.cas` | `martian-affair-mono-basic.wav` / `martian-affair-mono-basic.cas` |
| SG6 em blocos | `martian-affair-sg6.wav` / `martian-affair-sg6.cas` | `martian-affair-sg6-basic.wav` / `martian-affair-sg6-basic.cas` |

Na CG6, fundo verde estilizado, texto e sítios amarelos,
solo, crateras e destaques vermelhos. Na RG6, desenhos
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
| `martian-affair` | `$3928` |
| `martian-affair-basic` | `$3B06` |
| `martian-affair-mono` | `$3915` |
| `martian-affair-mono-basic` | `$3AF3` |
| `martian-affair-sg6` | `$3871` |
| `martian-affair-sg6-basic` | `$3A4F` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  lê o cartão certo, acha 6 sítios pelo teclado e acerta
  pelo joystick 1, além de cartão errado roubando 5 s,
  poeira roubando 5 s, tempo esgotado, pausa, cota 10,
  nível difícil e derrota:
  - CG6: **103/103**;
  - RG6: **104/104** (checagem extra preto sobre
    branco);
  - SG6: **103/103**.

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
