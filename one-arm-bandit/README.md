# One-Arm Bandit — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 313 da frente ZX 81 - MC 1000. O caça-níqueis
de um braço só: três rolos de letras A–E, empurrões para
ajeitar o resultado depois que os rolos param, diagonal
que paga e a aposta 50-50 no jackpot. Feche a cota de
bancas antes de falir três vezes.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Man and the
Weasel”** (fábula clássica). Não foi localizada edição
ZX81/TS1000 distinta confirmada desse título — só a
fábula. Pela regra de troca da frente, ele foi substituído
por um type-in ZX81 confirmado ainda não convertido:

- **One-Arm Bandit**, de **Andrew Jackson** e **Paul
  Jenner** (Warrington, Cheshire), type-in **ZX81 16K**;
- revista ***Sinclair Programs***, edição de
  **novembro/dezembro de 1982**, página **33**;
- o corpo da edição confere a mecânica: o objetivo é
  alinhar as letras mostradas nos três “rolos”; no
  jackpot, o jogador pode apostar os ganhos numa chance
  de cinquenta por cento (ganhar cinco pence ou perder
  dez); uma linha diagonal também vale cinco pontos; de
  vez em quando vem a opção de empurrar (*nudge*) — mudar
  três letras, com 1/2/3 subindo cada rolo um passo,
  Q/W/E descendo e N para não empurrar.

Anti-duplicado: slug `one-arm-bandit`, variantes
`onearm-bandit`/`one-armbandit`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/` — livres.
**Bandit** (livro de Tim Hartnell), **Slot Machine** e
**Fruit Machine**, já convertidos, são outros jogos, de
outras fontes. Candidatos descartados na varredura da
mesma edição: Prime Numbers (no corpo da edição é
*Prime Factors*, para ZX80 sem expansão, só adaptável ao
ZX81) e City Bomber (Spectrum no corpo, apesar do
sumário). A pasta reservada `the-man-and-the-weasel/` foi
renomeada para `one-arm-bandit/` só após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir da descrição pública, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 bancas), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **M** (ou fogo) puxa a alavanca: o giro custa **5** da
  banca (10 no difícil) e os três rolos param um a um.
  Cada rolo mostra três letras (A–E em ciclo), com a linha
  central marcada.
- Depois do giro vem a fase de **empurrar** (o *nudge* do
  original): **O/P** escolhe o rolo, **A/Z** empurra a
  letra um passo para cima/baixo e **M** (ou fogo) avalia
  o prêmio. O orçamento de empurrões por giro é do nível:
  **fácil 5, normal 3** (os três do original) e
  **difícil 2**. No joystick 1, as direções e o fogo fazem
  o mesmo.
- **Prêmios:** jackpot (três letras iguais na linha
  central) paga **+30** de banca e **100 pontos** e abre a
  **aposta 50-50** do original — **O/P** escolhe
  COLETAR/APOSTAR e **M** confirma: apostar dá **+50** ou
  **−30** de banca. **Diagonal** (três letras iguais numa
  das diagonais do 3×3) paga **+10** e **50 pontos** (os
  5 pontos do original ×10). **Par** na linha central paga
  **+5** e **20 pontos**.
- A banca começa em **50**; chegar a **200** fecha uma
  **banca** (+200 pontos mais o excedente, banca volta a
  50). Ficar sem banca para girar custa uma vida e a banca
  recomeça em 50.
- **Cota:** 2 bancas (padrão) ou 3. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1 (no original, Q descia o rolo 1).
- O placar mostra pontos, bancas/cota e vidas; as linhas
  de informação mostram banca e giro (`BANCO 50 GIRO 0`) e
  a fase (`GIRO CUSTA 5`, `EMPURRA 3 ROLO 1`,
  `> APOSTAR`). A barra sob a máquina mostra a banca rumo
  aos 200.

## Adaptações declaradas

- O *nudge* ocasional do original virou fase de todo giro,
  com orçamento por nível (o normal mantém os três
  empurrões do original); escolher o rolo com O/P e
  empurrar com A/Z substitui as teclas 1/2/3 e Q/W/E,
  porque Q é o “baixo” do joystick 1 no MC-1000.
- Os rolos mostram três linhas de letras para a diagonal
  do original ser visível e jogável nos dois sentidos.
- Banca de 50, custo do giro, prêmios em banca (jackpot
  +30, diagonal +10, par +5), aposta +50/−30, banca de
  200, cota de 2/3 bancas, níveis, vidas, pontos e bônus
  são o acréscimo do padrão da frente para partida solo
  curta. Do original vêm os três rolos de letras, o
  jackpot com aposta 50-50, a diagonal de cinco pontos e
  os três empurrões.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/one-arm-bandit.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `one-arm-bandit.wav` / `one-arm-bandit.cas` | `one-arm-bandit-basic.wav` / `one-arm-bandit-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `one-arm-bandit-mono.wav` / `one-arm-bandit-mono.cas` | `one-arm-bandit-mono-basic.wav` / `one-arm-bandit-mono-basic.cas` |
| SG6 em blocos | `one-arm-bandit-sg6.wav` / `one-arm-bandit-sg6.cas` | `one-arm-bandit-sg6-basic.wav` / `one-arm-bandit-sg6-basic.cas` |

Na CG6, máquina vermelha sobre fundo azul, janelas dos
rolos amarelas com letras azuis, linha de prêmio e
alavanca marcadas e barra da banca verde/amarela. Na RG6,
desenhos pretos sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar
também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: só o rolo empurrado, a escolha e as
  linhas alteradas são redesenhados.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `one-arm-bandit` | `$3012` |
| `one-arm-bandit-basic` | `$31F0` |
| `one-arm-bandit-mono` | `$3032` |
| `one-arm-bandit-mono-basic` | `$3210` |
| `one-arm-bandit-sg6` | `$3120` |
| `one-arm-bandit-sg6-basic` | `$32FE` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  as letras dos rolos e empurra pelo caminho curto —
  constrói diagonal, par, giro sem prêmio e jackpot com
  aposta, fecha a cota de 2 bancas só com jackpots
  coletados pelo teclado e um jackpot pelo joystick 1,
  além de Q inerte, pausa, cota 3, orçamentos dos três
  níveis e derrota por falência no difícil (piloto que
  procura a combinação de empurrões sem prêmio):
  - CG6: **127/127**;
  - RG6: **128/128** (checagem extra preto sobre branco);
  - SG6: **127/127**.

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
