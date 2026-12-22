# U.K. Map — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 318 da frente ZX 81 - MC 1000. Dois pontos
piscam no mapa da Grã-Bretanha, com coordenadas E/N na
grade nacional: estime a distância em milhas entre eles,
entre quatro opções, contra o relógio, e acerte a cota
de distâncias antes de perder as vidas.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Ass and the
Salt Merchant”** (fábula de Esopo). Não foi localizada
edição ZX81/TS1000 confirmada desse título — só a fábula.
Pela regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **U.K. Map**, de **D G Chapman**, type-in para o
  **ZX81 1K** em *Sinclair Programs*, **novembro/dezembro
  de 1982**, página **37**;
- o corpo da edição confere a mecânica: os manuais
  listam cidades com referências de quatro algarismos
  dos quadrados de 10 km da grade nacional (National
  Grid); informando um par dessas referências (ex.:
  SK57 e NW32), o programa calcula a distância em
  milhas entre os cantos sudoeste dos quadrados.

Anti-duplicado: slug `uk-map`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes `ukmap` e “U.K. Map” — livres. `map-of-great-britain`
(Sinclair Programs, março de 1984, p. 34, identificar
cidades) e `towns` são outros jogos. Na mesma edição,
“Prime Numbers” do sumário (p. 38) é no corpo “Prime
Factors”, para ZX80 sem expansão — armadilha conferida
e evitada. A pasta reservada `cogitado-salt-merchant/`
foi renomeada para `uk-map/` só após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (8 ou 12 distâncias), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- A linha de informação mostra as coordenadas dos dois
  pontos (ex.: `E6 N6 A E1 N7`), que também piscam no
  mapa. Cada quadrado da grade vale **10 km = 6,2
  milhas**; a distância é 6,2 × √(dx² + dy²). **O/P** e
  **A/Z** movem a escolha entre as **4 opções** em milhas
  e **M** (ou fogo) confirma. No joystick 1, as direções
  e o fogo fazem o mesmo.
- **Nível (A):** fácil dá **30 s** por distância, pontos
  próximos e a dica `6.2 X QUADRADOS`; normal dá **22 s**
  e a dica `10KM=6.2MI`; difícil dá **15 s**, sem dica,
  pontos mais afastados e opções próximas do valor certo.
- São **2 tentativas** por distância: o primeiro erro
  elimina aquela opção; o segundo erro, ou o tempo
  esgotado, custa uma vida. Acerto vale **50 pontos mais
  2 por segundo restante**.
- **Cota:** 8 distâncias (padrão) ou 12. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, distâncias/cota e vidas; a
  linha de informação mostra pergunta, tempo e tentativas
  (`P1 TEMPO 29 T2`).

## Adaptações declaradas

- Em vez de digitar as duas referências de grade e ler a
  distância, como na listagem original, o jogo sorteia os
  dois pontos e pergunta a distância em milhas, entre 4
  opções — o que também permite jogar só com o joystick 1.
- As referências com letras (SK57, NW32) viraram
  coordenadas E/N em quadrados de 10 km sobre um mapa
  desenhado para esta conversão, com os pontos piscando.
- Relógio por distância, 2 tentativas, níveis, vidas,
  cota de 8/12 distâncias, pontos e bônus são acréscimos
  do padrão da frente para partida solo curta. Do
  original vêm a grade nacional de quadrados de 10 km e
  a distância em milhas entre os pontos.
- Controles do MC-1000 (O/P, A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/uk-map.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada
build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `uk-map.wav` / `.cas` | `uk-map-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `uk-map-mono.wav` / `.cas` | `uk-map-mono-basic.wav` / `.cas` |
| SG6 em blocos | `uk-map-sg6.wav` / `.cas` | `uk-map-sg6-basic.wav` / `.cas` |

Na CG6, fundo azul, terra verde, textos amarelos e
pontos vermelhos piscando. Na RG6, desenhos pretos sobre
fundo branco. Na SG6, os mesmos elementos em blocos sobre
fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: só os pontos piscando, as opções e
  as linhas alteradas são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `uk-map` | `$35FC` |
| `uk-map-basic` | `$37DA` |
| `uk-map-mono` | `$361C` |
| `uk-map-mono-basic` | `$37FA` |
| `uk-map-sg6` | `$36AE` |
| `uk-map-sg6-basic` | `$388C` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  as coordenadas e as opções, confere dx/dy e milhas ≈
  6,214 × √(dx² + dy²), erra uma vez, acerta até a cota
  pelo teclado e acerta pelo joystick 1, além de escolha
  O/P, Q inerte, pausa, cota 12, limites de tempo dos três
  níveis, opções próximas no difícil e derrota por dois
  erros em três distâncias:
  - CG6: **108/108**;
  - RG6: **109/109** (checagem extra preto sobre branco);
  - SG6: **108/108**.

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
