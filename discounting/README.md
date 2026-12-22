# Discounting — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 323 da frente ZX 81 - MC 1000. O banco mostra
quanto você vai receber no futuro, a taxa anual e o prazo:
ajuste o palpite de quanto esse valor vale hoje — o desconto
é o juro composto ao contrário, ano a ano — e confirme antes
que o cofre feche.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Ass and the
Shadow”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um type-in ainda
não convertido:

- **Discounting**, type-in da revista ***Sinclair Programs***,
  edição de **setembro/outubro de 1982**, página **48**;
- o corpo da edição confere a mecânica: desconto é o juro
  composto ao contrário — dado o valor a receber em certo
  prazo e a taxa de juros anual, o programa diz quanto
  investir hoje para chegar àquele valor (o valor presente);
  a listagem é em BASIC simples, sem comandos de Spectrum,
  entre Laser Cannon (ZX81 1K) e A Lander (ZX81 sem
  expansão) na mesma edição.

Anti-duplicado: slug `discounting`, título, variantes
`discount`/`present-value` e a fonte revista+edição+página
foram conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes com e sem hífen — livres.
Interest Calculation (sequência 311) é outro programa, o juro
direto. Candidatos descartados da mesma edição: Clearance e
Generate, que o corpo da edição prova serem de Spectrum, e
Skittles, já convertido. A pasta reservada
`cogitado-ass-shadow/` foi renomeada para `discounting/` só
após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do corpo da edição, com as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- A linha de informação mostra **FUT** (valor futuro), **T**
  (taxa anual) e os **anos**; a outra mostra o **palpite** e a
  tentativa (T1/3 a T3/3). **O/P** muda o palpite de 10 em
  10, **A/Z** de 100 em 100 (a bandeira anda pelo gráfico de
  barras descendentes ano a ano) e **M** (ou fogo) confirma:
  a moeda corre do valor futuro até o palpite. No joystick 1,
  as direções e o fogo fazem o mesmo.
- O valor certo é o **valor presente**: a cada ano desconta-se
  a taxa do saldo, arredondando o resultado final à dezena
  (exemplo da ajuda: 121 à taxa 10 por 2 anos desconta para
  110, depois 100). O palpite começa na metade do valor
  futuro.
- **Níveis:** fácil, futuro de 200 a 800, taxa 5 ou 10, 2 a
  3 anos e tolerância de 50; normal, futuro de 400 a 1200,
  taxa 10 ou 15, 3 a 4 anos e tolerância de 30; difícil,
  futuro de 800 a 2000, taxa 15 ou 20, 4 a 5 anos e
  tolerância de 10.
- Errar devolve **BAIXO DEMAIS!** ou **ALTO DEMAIS!** e uma
  nova chance no mesmo valor. Na **terceira errada**, o cofre
  fecha sobre o valor certo, a resposta é mostrada e custa
  uma vida.
- **Pontos:** acerto vale 120 menos o erro, menos 25 por
  tentativa extra (mínimo 40).
- **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas.

## Adaptações declaradas

- Do original vêm o valor futuro, a taxa anual, o prazo em
  anos e o cálculo do valor presente pelo desconto composto.
  A forma de jogo — palpite ajustável de 50 a 3000 em vez de
  valores digitados, três chances com dica baixo/alto,
  tolerância por nível, gráfico de barras descendentes ano a
  ano, banco, moeda, bandeira, níveis, vidas, pontos e bônus
  — é acréscimo do padrão da frente para partida solo curta.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/discounting.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `discounting.wav` / `discounting.cas` | `discounting-basic.wav` / `discounting-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `discounting-mono.wav` / `discounting-mono.cas` | `discounting-mono-basic.wav` / `discounting-mono-basic.cas` |
| SG6 em blocos | `discounting-sg6.wav` / `discounting-sg6.cas` | `discounting-sg6-basic.wav` / `discounting-sg6-basic.cas` |

Na CG6, céu azul, banco amarelo de telhado vermelho, barras
verdes descendentes com topo amarelo, bandeira e textos
vermelhos e amarelos. Na RG6, desenhos pretos sobre fundo
branco. Na SG6, os mesmos elementos em blocos sobre fundo
preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só bandeira, moeda e barras alteradas
  são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `discounting` | `$32B0` |
| `discounting-basic` | `$348E` |
| `discounting-mono` | `$32D4` |
| `discounting-mono-basic` | `$34B2` |
| `discounting-sg6` | `$338C` |
| `discounting-sg6-basic` | `$356A` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  valor futuro/taxa/anos, confere a fórmula do valor presente,
  erra baixo e alto de propósito, acerta na terceira, fecha a
  cota de 6 pelo teclado e uma rodada pelo joystick 1, além
  de limite do palpite, pausa, cota 10, níveis e derrota pelo
  cofre:
  - CG6: **109/109**;
  - RG6: **110/110** (checagem extra preto sobre branco);
  - SG6: **109/109**.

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
