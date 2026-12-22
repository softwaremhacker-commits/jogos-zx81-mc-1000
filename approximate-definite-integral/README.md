# Approximate Definite Integral — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 349 da frente ZX 81 - MC 1000. A curva aparece
com as faixas de Simpson pintadas sob ela: escolha, entre
quatro cartões, o valor aproximado da área sob a curva
entre os limites dados, antes de o tempo acabar.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Sculptor and
the Stone”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Approximate Definite Integral**, type-in **ZX81** na
  seção **ZX81 Programs** (“Making your ZX work”);
- revista ***ZX Computing***, edição de
  **outubro/novembro de 1982**, página **122**;
- o corpo da edição confere a mecânica: o utilitário pede
  a função, os limites de integração e o número de
  divisões e aproxima a integral definida pelo método de
  Simpson, com execução de exemplo na página. O autor não
  é identificado na listagem nem no índice de type-ins da
  revista.

Anti-duplicado: slug `approximate-definite-integral`,
título e fonte revista+edição+página foram conferidos no
catálogo, em `repo/` e em todas as pastas `sequencia-*/`,
incluindo variantes de grafia com e sem hífen — livres.
Candidatos descartados: Chess Clock (colide com o relógio
do Psion Chess já convertido), Cheque Book Balancer
(Checkbook Balance), Areas e Calculating VAT (Area
Calculator e VAT já convertidos). A pasta reservada
`cogitado-sculptor-stone/` foi renomeada para
`approximate-definite-integral/` só após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 acertos), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- Cada rodada mostra a função (**F=X**, **X2**, **2X+1** ou
  **X2+X**), os limites (**DE a A b**), o número de
  divisões (**N=2/4/8**) e o tempo restante (**T**). A
  curva é desenhada com as faixas de Simpson alternadas
  sob ela.
- **O/P** ou **A/Z** escolhe o cartão (1 a 4, marcado com
  `>` e pelo marcador sob o eixo) e **M** (ou fogo)
  confirma. No joystick 1, as direções e o fogo fazem o
  mesmo.
- Acertar vale **100 pontos mais 2 por segundo restante**.
  Errar o cartão, ou deixar o tempo esgotar, custa uma
  vida. São **3 vidas**; na metade da cota ganha-se uma
  vida extra. Cumprir a cota dá bônus de **300 mais 100
  por vida restante**.
- **Nível:** fácil usa X e 2X+1, intervalos curtos, N=2/4,
  cartões errados bem distantes e 30 s; normal acrescenta
  X2, N até 8 e 25 s; difícil acrescenta X2+X, intervalos
  mais largos, cartões errados próximos (92%/108%/85% do
  valor certo) e 20 s.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas.

## Adaptações declaradas

- O utilitário original calculava a integral da função
  digitada pelo usuário; aqui a função, os limites e o
  número de divisões são sorteados e o cálculo vira
  escolha entre 4 cartões, com níveis, tempo, vidas, cota
  e bônus — acréscimos do padrão da frente para partida
  solo curta. Do original vêm a integral definida, os
  limites, o número de divisões e o método de Simpson
  (exato para os polinômios usados, por isso o cartão
  certo é o valor exato da área).
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/approximate-definite-integral.c`)
gera três versões, cada uma com fita gaming/TLOAD e reserva
BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com
`.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `approximate-definite-integral.wav` / `.cas` | `approximate-definite-integral-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `approximate-definite-integral-mono.wav` / `.cas` | `approximate-definite-integral-mono-basic.wav` / `.cas` |
| SG6 em blocos | `approximate-definite-integral-sg6.wav` / `.cas` | `approximate-definite-integral-sg6-basic.wav` / `.cas` |

Na CG6, fundo azul, faixas vermelhas e verdes alternadas,
curva, eixos e textos amarelos, cartões vermelhos. Na RG6,
desenhos pretos sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto (faixas vermelhas e
azuis), com o placar também em blocos.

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
| `approximate-definite-integral` | `$3947` |
| `approximate-definite-integral-basic` | `$3B25` |
| `approximate-definite-integral-mono` | `$38E5` |
| `approximate-definite-integral-mono-basic` | `$3AC3` |
| `approximate-definite-integral-sg6` | `$3997` |
| `approximate-definite-integral-sg6-basic` | `$3B75` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  função/limites/divisões, calcula a integral e escolhe o
  cartão certo — fecha a cota de 6 pelo teclado (com um
  erro antes, vida extra na metade e tempo esgotado em
  outra partida) e acerta pelo joystick 1, além de pausa,
  cota 10 e derrota por erros:
  - CG6: **85/85**;
  - RG6: **86/86** (checagem extra preto sobre branco);
  - SG6: **85/85**.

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
