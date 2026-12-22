# Chess Clock — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 350 da frente ZX 81 - MC 1000. Partida relâmpago
contra a CPU com os dois relógios na mesa: mova a peça
branca até o alvo indicado antes que a sua bandeira caia,
aproveite o incremento de cada lance e torça pelo erro da
CPU.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Crow and the
Jug”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Chess Clock**, type-in **ZX81** de **J H Wall**;
- revista ***ZX Computing***, edição de
  **fevereiro/março de 1985**, página **88**;
- o índice de type-ins da revista registra o programa como
  `[D/1/B]` — doméstico, ZX81, BASIC: um relógio de xadrez
  para dois jogadores, com os dois mostradores correndo
  alternadamente e a bandeira de queda de tempo.

Anti-duplicado: slug `chess-clock`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. **1K ZX
Chess**, **Psion Chess**, **Super Chess** e **ZX Chess II**
são outros jogos, já convertidos. A pasta reservada
`cogitado-crow-jug/` foi renomeada para `chess-clock/` só
após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e do registro
público do type-in, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 partidas), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- **O/P** e **A/Z** movem o cursor pelo tabuleiro 8×5 e
  **M** (ou fogo) move a peça branca para a casa do
  cursor. A linha de informação mostra os dois relógios
  (`VOCE 94 CPU 88`), os lances (`LANCE 2/8`) e a casa do
  alvo em notação (ex.: `G2`, também na mensagem
  `MOVA PARA G2`); o peão sob cada relógio indica de quem
  é a vez, e a bandeira vermelha aparece quando um relógio
  chega a 10 segundos ou menos.
- **Acerto no alvo:** lance feito, +50 pontos e **+2
  segundos de incremento** (estilo Fischer) no seu
  relógio. A vez passa à CPU, que pensa de 1 a 2 segundos
  com o relógio dela andando; às vezes ela erra e você
  ganha **+5 segundos** (`ERRO DA CPU +5S`).
- **Lance errado** — casa que não é o alvo, inclusive casa
  com peão preto — desconta **3/5/8 segundos** conforme o
  nível. Seu relógio só anda na sua vez.
- **Nível (A):** relógio de **90/60/40 segundos** para
  cada lado, meta de **8/10/12 lances** por partida e
  chance de erro da CPU de 25/15/8%.
- **Meta:** completar os lances vence a partida (+500 mais
  5 por segundo restante do seu relógio); se a bandeira da
  CPU cair enquanto ela pensa, a partida também é sua. Se
  a sua bandeira cair, perde uma vida.
- **Cota:** 2 partidas (padrão) ou 3. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, partidas/cota e vidas.

## Adaptações declaradas

- O relógio de xadrez para dois jogadores do original
  virou **partida relâmpago solo contra a CPU**: tabuleiro
  8×5 com peça branca, alvo sorteado em notação, três
  peões pretos como casas proibidas, incremento de 2 s
  por lance, erro da CPU, desconto por lance errado, meta
  de lances, níveis, cota de partidas, vidas, pontos e
  bônus — acréscimos do padrão da frente para partida solo
  curta. Do original vêm os dois relógios alternando, a
  bandeira de queda e a pressão do tempo.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/chess-clock.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada
build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `chess-clock.wav` / `chess-clock.cas` | `chess-clock-basic.wav` / `chess-clock-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `chess-clock-mono.wav` / `chess-clock-mono.cas` | `chess-clock-mono-basic.wav` / `chess-clock-mono-basic.cas` |
| SG6 em blocos | `chess-clock-sg6.wav` / `chess-clock-sg6.cas` | `chess-clock-sg6-basic.wav` / `chess-clock-sg6-basic.cas` |

Na CG6, sala azul, tabuleiro amarelo e verde, peça branca
e relógios amarelos, alvo e bandeiras vermelhos, peões
pretos verdes. Na RG6, desenhos pretos sobre fundo branco,
com o tabuleiro xadrez preto e branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar também
em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena
  20×10 são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `chess-clock` | `$34B1` |
| `chess-clock-basic` | `$368F` |
| `chess-clock-mono` | `$3460` |
| `chess-clock-mono-basic` | `$363E` |
| `chess-clock-sg6` | `$3448` |
| `chess-clock-sg6-basic` | `$3626` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor e alvo, navega até a casa indicada e joga —
  fecha a cota de 2 partidas pelo teclado e uma partida
  pelo joystick 1, além de lance errado com desconto,
  relógio da CPU andando, pausa, cota 3 e derrota por
  bandeira caída no difícil:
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
