# Adding Machine — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 328 da frente ZX 81 - MC 1000. A fita da somadora
mostra os lançamentos do mês, entradas e saídas com sinal e
descrição: some tudo de cabeça, ajuste o palpite do total
corrente e confirme para a cabeça imprimir — antes que o
carimbo de erro feche a fita.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Snake and the
Farmer”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um type-in ainda
não convertido:

- **Adding Machine**, de **Mike Salem**, da Hilderbay Ltd,
  type-in da revista ***Sinclair Programs***, edição de
  **maio/junho de 1982**, página **21**;
- o corpo da edição confere a mecânica: uma somadora de fita
  para despesas e receitas — entra-se o valor (receita como
  número negativo), depois a descrição do item, e a fita
  imprime cada lançamento com o total corrente, na tela e na
  impressora; a listagem usa `SCROLL` e `LPRINT`, comandos do
  ZX81.

Anti-duplicado: slug `adding-machine`, título, variante
`addingmachine` e a fonte revista+edição+página foram
conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes com e sem hífen — livres.
Candidatos descartados da mesma edição: Wizard Wiz e
Stopwatch são programas ZX80 no corpo da edição, e
Spaceshootdown já foi convertido (Space Shootdown, sequência
284). A pasta reservada `cogitado-snake-farmer/` foi renomeada
para `adding-machine/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do corpo da edição, com as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 totais), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- A fita mostra os lançamentos com descrição e valor com
  sinal (entrada positiva, saída negativa) e a linha **TOTAL**
  com o palpite, que começa em zero. A linha de informação
  mostra o número de lançamentos, o palpite e a tentativa
  (T1/3 a T3/3). **O/P** muda o palpite de 10 em 10, **A/Z**
  de 100 em 100 (entre −900 e +900) e **M** (ou fogo)
  confirma: a cabeça de impressão corre até o palpite. No
  joystick 1, as direções e o fogo fazem o mesmo.
- O total certo é a soma dos lançamentos da fita (exemplo da
  ajuda: +120 −70 = +50), sempre entre −600 e +600.
- **Níveis:** fácil, 4 lançamentos de até 90 e tolerância de
  20; normal, 5 lançamentos de até 190 e tolerância de 10;
  difícil, 6 lançamentos de até 490 e tolerância zero — só o
  total exato vale.
- Errar devolve **BAIXO DEMAIS!** ou **ALTO DEMAIS!** e uma
  nova chance na mesma fita. Na **terceira errada**, o carimbo
  **ERRO** fecha a fita, o total certo é mostrado e custa uma
  vida.
- **Pontos:** acerto vale 120 menos o erro, menos 25 por
  tentativa extra (mínimo 40).
- **Cota:** 6 totais (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, totais/cota e vidas.

## Adaptações declaradas

- Do original vêm a fita de lançamentos com valor com sinal,
  descrição e total corrente. A forma de jogo — palpite
  ajustável do total em vez de valores digitados, três chances
  com dica baixo/alto, tolerância por nível, descrições em
  português (SALARIO, ALUGUEL, TELEFONE etc.), cabeça de
  impressão, carimbo de erro, níveis, vidas, pontos e bônus —
  é acréscimo do padrão da frente para partida solo curta.
- Na SG6, valores positivos vão sem o sinal “+” (o glifo em
  blocos se confunde com “−”); saídas seguem com “−”.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/adding-machine.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `adding-machine.wav` / `adding-machine.cas` | `adding-machine-basic.wav` / `adding-machine-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `adding-machine-mono.wav` / `adding-machine-mono.cas` | `adding-machine-mono-basic.wav` / `adding-machine-mono-basic.cas` |
| SG6 em blocos | `adding-machine-sg6.wav` / `adding-machine-sg6.cas` | `adding-machine-sg6-basic.wav` / `adding-machine-sg6-basic.cas` |

Na CG6, céu azul, fita amarela com lançamentos azuis, rolos
vermelhos da somadora e textos vermelhos e amarelos. Na RG6,
desenhos pretos sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar também em
blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só a linha do total, o marcador e a
  cabeça de impressão são redesenhados.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `adding-machine` | `$2FF8` |
| `adding-machine-basic` | `$31D6` |
| `adding-machine-mono` | `$3018` |
| `adding-machine-mono-basic` | `$31F6` |
| `adding-machine-sg6` | `$309B` |
| `adding-machine-sg6-basic` | `$3279` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que soma
  os lançamentos da fita, erra baixo e alto de propósito,
  acerta na terceira, fecha a cota de 6 pelo teclado e uma
  rodada pelo joystick 1, além de limite do palpite, pausa,
  cota 10, níveis e derrota pelo carimbo:
  - CG6: **110/110**;
  - RG6: **111/111** (checagem extra preto sobre branco);
  - SG6: **110/110**.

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
