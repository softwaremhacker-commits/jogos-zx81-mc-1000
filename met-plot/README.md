# Met. Plot — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 382 da frente ZX 81 - MC 1000. O boletim do
tempo pede uma estação da costa, a direção do vento e a
condição do céu; embaixo do mapa há quatro cartões de
plotagem e você marca o cartão igual ao boletim antes de
o tempo acabar. Cartão errado, ou tempo esgotado, custa
uma vida.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Pilot and
the Rat”** (conto/fábula clássica). Não foi localizada
edição ZX81/TS1000 confirmada desse título — só o conto;
o *Pilot* da Hewson é outro programa, já convertido.
Pela regra de troca da frente, ele foi substituído por um
programa ZX81 confirmado ainda não convertido:

- **Met. Plot**, de **David Lockyer**, type-in **ZX81**;
- publicado na ***ZX Computing***, **outubro/novembro de
  1984**, página **89**;
- o índice de type-ins da revista classifica a entrada
  como educacional ZX81 em BASIC (`[E/1/B]`, em que 1 =
  ZX81, distinto de 0 = ZX80 e S = Spectrum), e o sumário
  da edição descreve o programa de plotar as condições do
  tempo ao redor da costa inglesa — o nome veio de o
  editor não saber escrever *meteorological*.

Anti-duplicado: slug `met-plot`, título e as variantes
`metplot`/`met-plot` e fonte revista+edição+página foram
conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes com e sem hífen e
tudo junto — livres. Descartados na conferência:
*Tourist Trap* e *Mars Landing* (ZX80 no corpo/índice da
edição, apesar do sumário), *Maths Maze* (variante do
*Math Maze* já convertido), *Reaction Timer* e *Random
Barchart* (variantes de *Reaction* e *Bar Chart*). A
pasta reservada `cogitado-pilot-rat/` foi renomeada para
`met-plot/` só após confirmar que o destino não existia
e que as pastas irmãs da sequência 382 não haviam
reivindicado o título.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 cartas), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- O mapa mostra a costa com **8 estações numeradas**. As
  linhas de informação trazem o boletim: `EST n VENTO
  dir` e `condição TEMPO s`, com vento em N, NE, L, SE,
  S, SO, O ou NO e condição SOL, NUVEM, CHUVA ou NEVE.
- Embaixo do mapa, **quatro cartões** mostram estação,
  vento e condição abreviada (SOL/NUV/CHU/NEV). **O/P**
  (ou esquerda/direita do joystick 1) move o cursor de
  cartão em cartão, um passo por toque; **M** (ou fogo)
  **marca** o cartão escolhido.
- Marcar o cartão **igual ao boletim** completa a carta e
  vale **100 pontos** mais o tempo restante dividido por
  10. Marcar cartão **errado**, ou deixar o **tempo
  esgotar**, custa **uma vida** e sorteia um boletim novo.
- **Nível (A):** no fácil os cartões errados diferem do
  boletim em dois campos e o tempo é de 45 segundos; no
  normal diferem em um campo, com 35 segundos; no
  difícil diferem em um campo por um só passo (estação,
  vento ou condição vizinhos), com 25 segundos.
- **Cota:** 6 cartas (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, cartas/cota e vidas.

## Adaptações declaradas

- O original plotava as condições do tempo ao redor da
  costa a partir dos dados digitados, sem partida. O
  boletim sorteado, os quatro cartões de plotagem com um
  só igual ao boletim, o erro que custa vida, o tempo por
  carta, os níveis de semelhança dos cartões, as vidas, a
  cota de 6/10 cartas, os pontos e os bônus são
  acréscimos do padrão da frente para partida solo curta.
  Do original vêm o tema da carta meteorológica da costa
  e o nome *Met. Plot*.
- A costa desenhada é própria desta conversão, com 8
  estações numeradas; os ventos usam os pontos cardeais
  em português (L/O no lugar de E/W).
- Na SG6 o mapa e os cartões vão em blocos (terra verde,
  mar azul, estação amarela, cartão escolhido vermelho) e
  boletim, placar e cartões aparecem em letras de bloco,
  pois a SG6 é tela cheia em blocos.
- Controles do MC-1000 (O/P/M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/met-plot.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `met-plot.wav` / `.cas` | `met-plot-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `met-plot-mono.wav` / `.cas` | `met-plot-mono-basic.wav` / `.cas` |
| SG6 em blocos | `met-plot-sg6.wav` / `.cas` | `met-plot-sg6-basic.wav` / `.cas` |

Na CG6, mar azul, terra verde, estações amarelas com
número vermelho e cartão escolhido em vermelho. Na RG6,
terra e cartão escolhido em preto sobre fundo branco,
com estações em preto e número branco. Na SG6, o mapa em
blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas do mapa e
  dos cartões são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `met-plot` | `$3010` |
| `met-plot-basic` | `$31EE` |
| `met-plot-mono` | `$30AA` |
| `met-plot-mono-basic` | `$3288` |
| `met-plot-sg6` | `$30F1` |
| `met-plot-sg6-basic` | `$32CF` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  estação, vento, condição e cartão certo da memória e
  escolhe com O/P/M ou joystick 1 — erro proposital, cota
  de 6 cartas pelo teclado com vida extra na metade,
  pausa, cota 10, acerto pelo joystick 1 e derrota por
  erros:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre branco);
  - SG6: **93/93**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos
  nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid
  ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
