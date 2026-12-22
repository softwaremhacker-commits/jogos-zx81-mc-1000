# Cricket Averages — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 326 da frente ZX 81 - MC 1000. Calcule a média
do rebatedor ou do lançador e escolha o cartão certo
entre quatro, contra o relógio — e com o lançador
cruzando o campo para roubar tempo.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Crow and
the Sheep”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Cricket Averages**, de **G. Evans** (de Dartford,
  Kent);
- type-in para **ZX81** em ***Sinclair Programs***,
  edição de **maio/junho de 1982**, **p. 35** (sumário;
  corpo da edição conferido);
- o corpo da edição confere a mecânica: programa para
  calcular médias de cricket, pensado para uso junto a
  jogos de cricket da época; a revista avisa que era
  longo de digitar (cerca de três horas de entrada de
  dados) e que o programa chegou sem teste.

Anti-duplicado: slug `cricket-averages`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. Distinto de
Martian Cricket, Owzat e The Ashes, outros jogos de
críquete já convertidos. Star Map, da mesma edição
(p. 15), foi cogitado antes e abandonado: outro
conversor da sequência 326 reivindicou o slug. A pasta
reservada `cogitado-crow-sheep/` foi renomeada para
`cricket-averages/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 acertos), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- Cada rodada alterna **REBATEDOR** e **LANÇADOR**. O
  painel mostra as corridas (**R**, ou **C** cedidas pelo
  lançador) e as saídas (**E** eliminações, ou **W**
  wickets). A média é corridas divididas pelas saídas,
  com duas casas: escolha o cartão certo entre quatro
  com **O/P** e **A/Z** para mover e **M** (ou fogo) para
  escolher. No joystick 1, as direções e o fogo fazem o
  mesmo.
- Errar risca o cartão; **3 erros** ou o tempo esgotado
  revelam a média certa e custam uma vida. Acertar vale
  50 mais 25 por nível e os segundos restantes, menos 15
  por erro na rodada (mínimo 40).
- O lançador cruza o topo do campo sem parar: ao chegar
  ao fim, rouba **5 segundos** do relógio da rodada.
- **Nível (A):** fácil média de 10 a 40, cartões a 5,00
  de distância, 30 s; normal média de 8 a 50, cartões a
  2,50, 25 s; difícil média de 6 a 60, cartões a 1,25,
  20 s, e o rebatedor mostra entradas (**I**) e não
  eliminados (**N**) — as saídas são entradas menos não
  eliminados.
- **Cota (B):** 6 acertos (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.

## Adaptações declaradas

- O calculador original de médias virou jogo de cartões
  com rodadas alternadas de rebatedor e lançador,
  relógio, lançador que rouba tempo, pontos, vidas e
  cota — acréscimos do padrão da frente para partida
  solo curta. Do original vêm as médias de cricket como
  tema e cálculo.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/cricket-averages.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `cricket-averages.wav` / `cricket-averages.cas` | `cricket-averages-basic.wav` / `cricket-averages-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `cricket-averages-mono.wav` / `cricket-averages-mono.cas` | `cricket-averages-mono-basic.wav` / `cricket-averages-mono-basic.cas` |
| SG6 em blocos | `cricket-averages-sg6.wav` / `cricket-averages-sg6.cas` | `cricket-averages-sg6-basic.wav` / `cricket-averages-sg6-basic.cas` |

Na CG6, campo verde, pitch e cartões amarelos, céu e
textos dos cartões azuis, wickets, defensores e moldura
do cartão escolhido vermelhos. Na RG6, desenhos pretos
sobre fundo branco, com o cartão escolhido invertido. Na
SG6, os mesmos elementos em blocos sobre fundo preto,
com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena
  são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `cricket-averages` | `$32FF` |
| `cricket-averages-basic` | `$34DD` |
| `cricket-averages-mono` | `$3349` |
| `cricket-averages-mono-basic` | `$3527` |
| `cricket-averages-sg6` | `$33D6` |
| `cricket-averages-sg6-basic` | `$35B4` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  lê corridas e saídas, calcula a média, confere os
  quatro cartões e escolhe o certo — fecha a cota de 6
  pelo teclado e acerta pelo joystick 1, além de cartão
  errado e riscado, pausa, cota 10, níveis e derrota por
  três erros:
  - CG6: **109/109**;
  - RG6: **110/110** (checagem extra preto sobre branco);
  - SG6: **109/109**.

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
