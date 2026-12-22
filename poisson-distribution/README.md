# Poisson Distribution — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 405 da frente ZX 81 - MC 1000. No quadro,
a média L de eventos raros por período: o jogador
calcula a probabilidade pedida — nenhum evento, um,
dois, três, quatro, pelo menos um ou até um — e
escolhe o valor certo entre quatro cartões, em
valor por mil (368 = 36,8 por cento), antes que o
tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Waiters
Apprentice and the Rat”** (conto/fábula clássica).
Não foi localizada edição ZX81/TS1000 confirmada
desse título — só o conto. Pela regra de troca da
frente, ele foi substituído por um programa ZX81
confirmado ainda não convertido:

- **Poisson Distribution**, type-in ZX81 na
  **ZX Computing**, **outubro/novembro de 1982**,
  página **122**;
- o índice de type-ins da revista confere o corpo
  da edição: utilitário em BASIC para o ZX81
  ([U/1/B]), na mesma página de Approximate
  Definite Integral, já convertido — título
  distinto, sem colisão de fonte+página.

Anti-duplicado: slug `poisson-distribution`, título
e fonte revista+edição+página foram conferidos no
catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes com e sem hífen,
com espaço e tudo junto — livres. As irmãs da 405
(cogitados The Cooks Apprentice, The Postmans
Apprentice e The Barbers Apprentice and the Rat)
reivindicaram em paralelo `zx81-graphics-and-symbols`,
`the-zx81-as-teacher` e `delving-numerically-deeper`,
sem colisão com este substituto. A pasta reservada
`cogitado-waiters-apprentice-rat/` foi renomeada para
`poisson-distribution/` só após confirmar que o
destino estava livre.

Nenhuma ROM, código, arte ou listagem foi copiada:
a mecânica foi recriada a partir do título e da
descrição pública, com as adaptações declaradas
abaixo. A tabela de probabilidades é própria,
arredondada da fórmula de Poisson.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (6 ou 10 acertos),
  **H** abre a ajuda e **ENTER** começa no teclado.
  Começar pelo joystick 1 também é possível — quem
  começa escolhe o controle, sem misturar.
- Cada rodada gira por uma das **7 formas**, em
  ciclo, com a média e a dica no quadro (linhas
  10–40): **P(X=0)**, **P(X=1)**, **P(X=2)**,
  **P(X=3)**, **P(X=4)**, **P(X>0) = 1-P0** e
  **P(X=0/1) = P0+P1**, com
  P(K) = E-L x L^K/K! (a tela escreve `E-L L2/K!`
  por falta de glifo de potência).
- **O/P/A/Z** (ou as direções do joystick 1) move o
  cursor `>` entre os **4 cartões** A–D em 2×2, com
  os valores por mil embaralhados e distratores de
  erro comum (P do vizinho, média errada, P0 em vez
  do complemento); **M** (ou fogo) confirma. Erro ou
  tempo esgotado custa uma vida e mostra o valor
  certo.
- **Nível:** fácil dá 20 s por rodada e L de 1 a 2,
  normal 15 s e L de 1 a 3, difícil 10 s e L de 2
  a 5.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50 extras
  nas formas pelo menos um e até um. **Cota:** 6
  acertos (padrão) ou 10. São 3 vidas; na metade da
  cota ganha-se uma vida extra. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado,
  pois é o “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a
  linha de informação mostra rodada, tempo e
  sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O original é um utilitário de distribuição de
  Poisson; virou partida solo curta: achar P entre
  4 cartões por mil, 7 formas girando, dicas da
  fórmula, distratores, níveis, tempo, vidas, cota,
  pontos e bônus são acréscimos do padrão da frente.
  Do original vêm o tema — a probabilidade de
  eventos raros com média L — e o espírito de
  quadro de aula. Cartões em valor por mil porque a
  fonte do conjunto não tem glifo de %.
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão
  da frente.

## Versões e fitas

O mesmo fonte C (`src/poisson-distribution.c`) gera
três versões, cada uma com fita gaming/TLOAD e
reserva BASIC (LOAD+RUN): 6 builds, 12 fitas
WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `poisson-distribution.wav` / `poisson-distribution.cas` | `poisson-distribution-basic.wav` / `poisson-distribution-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `poisson-distribution-mono.wav` / `poisson-distribution-mono.cas` | `poisson-distribution-mono-basic.wav` / `poisson-distribution-mono-basic.cas` |
| SG6 em blocos | `poisson-distribution-sg6.wav` / `poisson-distribution-sg6.cas` | `poisson-distribution-sg6-basic.wav` / `poisson-distribution-sg6-basic.cas` |

Na CG6, fundo azul, textos amarelos e destaques
vermelhos. Na RG6, desenhos pretos sobre fundo
branco. Na SG6, os mesmos elementos em blocos sobre
fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway,
  `-Cz--audio -Cz--fast`; modo de jogo (gaming mode)
  e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas
  (média, dica, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `poisson-distribution` | `$34E5` |
| `poisson-distribution-basic` | `$36C3` |
| `poisson-distribution-mono` | `$3508` |
| `poisson-distribution-mono-basic` | `$36E6` |
| `poisson-distribution-sg6` | `$3689` |
| `poisson-distribution-sg6-basic` | `$3867` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto
  que lê forma e média, confere que o cartão certo
  é o P da tabela, move o cursor 2×2 nos quatro
  sentidos, confirma o valor certo até fechar a
  cota de 6 pelo teclado e um acerto pelo joystick
  1, além de Q inerte, pausa, cota 10 e derrota por
  erros:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre
    branco);
  - SG6: **93/93**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação
  Z80; não prova carga de fita, som, teclado/joystick
  físicos nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e
  blocos célula a célula, e o placar vai em blocos. O
  EMU1000 não renderiza SG6; para essa versão, use o
  MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode
  ser necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
