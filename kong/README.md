# Kong — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 568 da frente ZX 81 - MC 1000. Suba os três
andares pela rota única, desvie dos barris que o Kong rola
e da bola de fogo do andar do meio, e resgate a dama no
topo antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"Richlandmen
Apprentice Rat"**. Não foi localizada edição ZX81/TS1000
confirmada desse título. Pela regra de troca da frente, ele
foi substituído por um type-in ZX81 confirmado ainda não
convertido:

- **Kong**, de **Conrad Jagger**, type-in **ZX81 16K**;
- revista ***Home Computing Weekly***, nº **21**, **26 de
  julho de 1983**, páginas **42–43**;
- o corpo da edição confere a mecânica: resgatar a dama das
  garras do Kong pela única rota — térreo, escada, andar do
  meio, segunda escada e último andar — desviando de barris
  e bolas de fogo, com a bandeira do sucesso no topo; os
  pontos do original são 1 por passo, 5 por salto sobre
  obstáculo, 10 por escada subida e 1.000 pelo resgate.

Anti-duplicado: slug `kong`, título, variantes e fonte
revista+edição+página foram conferidos nos três catálogos
(`CATALOGO-ZX81.md`, `catalogo-faixa-b.md` e
`catalogo-faixa-c.md`), em `repo/` e em todas as pastas
`sequencia-*/` — livres. Krazy Kong, Crazy Kong, Monkey
Kong e Kong Leap já convertidos são outros jogos e outras
fontes. Candidatos descartados: Starblasters e Brick Buster
(já convertidos, variantes de grafia), African Seeds
(Spectrum no corpo da edição), Ol' Faithful (ZX80 no corpo
da edição), Dodgems e Hyperdrive (já convertidos). A pasta
reservada `cogitado-richlandmen-apprentice-rat/` foi
renomeada para `kong/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do corpo da edição, com as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 resgates), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P** anda, **A** sobe a escada, **Z** desce e **M**
  pula. No joystick 1, as direções andam e sobem/descem
  escadas e o fogo pula. As teclas do original eram M, ponto
  final, A e Z; aqui valem os controles do padrão da frente.
- A rota é única: térreo até a escada em **x17**, andar do
  meio de volta até a escada em **x2** e último andar até a
  dama em **x18**, ao lado da bandeira.
- Os **barris** nascem junto ao Kong no topo, rolam pelo
  andar, descem ao andar seguinte na ponta e seguem rolando
  até sair pelo térreo. A **bola de fogo** patrulha o andar
  do meio. Tocar num barril ou na bola de fogo sem estar no
  ar custa uma vida; pular por cima vale **+5**.
- Pontos do original: **passo +1**, **salto +5**, **escada
  +10**, **resgate +1.000**, mais 5 por segundo restante do
  tempo do resgate.
- Tempo por resgate de **90/75/60 segundos** conforme o
  nível; o nível também muda a velocidade dos barris e o
  máximo simultâneo (3/4/5). Tempo esgotado custa uma vida.
- **Cota:** 2 resgates (padrão) ou 3. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  "baixo" do joystick 1.
- O placar mostra pontos, resgates/cota e vidas; as linhas
  de informação mostram andar e tempo (`ANDAR 2 T87`) e
  barris e saltos (`BARRIS 1 S0`).

## Adaptações declaradas

- Controles do MC-1000 (O/P/A/Z, M ou joystick 1) no lugar
  das teclas M, ponto final, A e Z do type-in.
- Barris descendo de andar ao rolar, bola de fogo patrulhando
  o andar do meio, tempo por resgate, cota de 2/3 resgates,
  níveis, vidas, bônus de tempo e de cota — acréscimos do
  padrão da frente para partida solo curta. Do original vêm
  a rota única pelos três andares com duas escadas, os
  barris, as bolas de fogo, a dama, a bandeira e a tabela de
  pontos 1/5/10/1.000.
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/kong.c`) gera três versões, cada uma
com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds,
12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `kong.wav` / `kong.cas` | `kong-basic.wav` / `kong-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `kong-mono.wav` / `kong-mono.cas` | `kong-mono-basic.wav` / `kong-mono-basic.cas` |
| SG6 em blocos | `kong-sg6.wav` / `kong-sg6.cas` | `kong-sg6-basic.wav` / `kong-sg6-basic.cas` |

Na CG6, fundo azul, vigas, Kong e bola de fogo vermelhos,
herói, dama, escadas, bandeira e textos amarelos e barris
verdes. Na RG6, desenhos pretos sobre fundo branco. Na SG6,
os mesmos elementos em blocos sobre fundo preto, com o
placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena 20×10
  são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `kong` | `$3581` |
| `kong-basic` | `$375F` |
| `kong-mono` | `$3518` |
| `kong-mono-basic` | `$36F6` |
| `kong-sg6` | `$3494` |
| `kong-sg6-basic` | `$3672` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  posição do herói, barris e bola de fogo, pula e atravessa
  no ar quando há perigo à frente e segue a rota das duas
  escadas — fecha a cota de 2 resgates pelo teclado e um
  resgate pelo joystick 1, além de passo, pulo, pausa, cota 3
  e derrota andando até os barris do térreo:
  - CG6: **80/80**;
  - RG6: **81/81** (checagem extra preto sobre branco);
  - SG6: **80/80**.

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
