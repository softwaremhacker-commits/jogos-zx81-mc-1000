# Weather Report — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 276 da frente ZX 81 - MC 1000. No gráfico do mês,
registre a leitura do parâmetro do dia desviando das frentes
de tempestade: o balão dissipa a frente e o sol repõe o
instrumento.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Wolf and the
Horse”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Weather Report**, de **Cathryn Corns**, type-in **ZX81**;
- revista ***ZX Computing***, edição de **junho/julho de
  1983**, página **16** (sumário: “Weather Report 16”);
- o corpo da edição confirma a máquina e a mecânica: seção
  **ZX81 DOMESTIC**, programa para manter o registro do tempo
  do mês e plotar gráficos de temperatura máxima, temperatura
  mínima, umidade, pressão, horas de sol e chuva, com dado
  faltante marcado como 100.

Anti-duplicado: slug `weather-report`, título, variantes com e
sem hífen, autora e fonte revista+edição+página foram
conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/` — livres (só existia `weather-predictor`, outro
título e outra fonte). Candidato da mesma edição descartado:
Greyhound Racing, por não confirmar a máquina no sumário/corpo
consultado. A pasta reservada `the-wolf-and-the-horse/` foi
renomeada para `weather-report/` só após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 leituras), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1 também
  é possível — quem começa escolhe o controle, sem misturar.
- **O/P** anda para esquerda/direita, **A/Z** para cima/baixo
  e **M** (ou fogo) lança um balão. No joystick 1, as
  direções e o fogo fazem o mesmo.
- O gráfico é uma arena 20×10 com barras. A **leitura**
  (amarela, à direita) vale **+100** e conta para a cota;
  cada leitura fecha o dia e abre o próximo, com o parâmetro
  ciclando pelos seis do original: TEMP MAX, TEMP MIN,
  UMIDADE, PRESSAO, SOL e CHUVA. O valor da leitura, conforme
  a altura no gráfico, aparece na mensagem `VALOR n`.
- As **frentes de tempestade** (vermelhas) perseguem o
  meteorologista. O contato danifica o instrumento: o IN cai
  2–4 mais o nível, a frente fica atordoada um tempo e o IN
  zerado custa uma vida (a vida nova repõe o IN e dá +4
  balões).
- O **balão** persegue a frente mais perto e a dissipa por
  **+50**; os balões são limitados (começa com 8).
- O **sol** (verde) aparece de tempos em tempos no gráfico:
  pegá-lo repõe **+8 IN** (até 24) e **+2 balões**, por
  **+25** pontos.
- Níveis: fácil tem 2 frentes lentas, normal 3 e difícil 4
  rápidas, e o dano do contato cresce com o nível.
- **Cota:** 6 leituras (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o “baixo”
  do joystick 1.
- O placar mostra pontos, leituras/cota, vidas e IN (com a
  barra), além de dia, parâmetro e balões restantes
  (`D1 TEMP MAX B8`).

## Adaptações declaradas

- A arena-gráfico 20×10 com barras, a perseguição célula a
  célula, o balão teleguiado, os valores de IN/dano/reposição,
  níveis, vidas, cota, pontos e bônus são acréscimos do padrão
  da frente; do original vêm o registro mensal do tempo, os
  seis parâmetros plotados (temperatura máxima/mínima,
  umidade, pressão, sol e chuva) e os gráficos de barras.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/weather-report.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `weather-report.wav` / `weather-report.cas` | `weather-report-basic.wav` / `weather-report-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `weather-report-mono.wav` / `weather-report-mono.cas` | `weather-report-mono-basic.wav` / `weather-report-mono-basic.cas` |
| SG6 em blocos | `weather-report-sg6.wav` / `weather-report-sg6.cas` | `weather-report-sg6-basic.wav` / `weather-report-sg6-basic.cas` |

Na CG6, céu azul, meteorologista e leitura amarelos, frentes
vermelhas e barras/sol verdes. Na RG6, desenhos pretos sobre
fundo branco. Na SG6, meteorologista/leitura/balão amarelos,
frentes vermelhas, barras azuis e sol verde em blocos sobre
fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena 20×10
  são redesenhadas; as barras do gráfico são pré-computadas
  por dia e copiadas com `memcpy` a cada quadro.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `weather-report` | `$3BEA` |
| `weather-report-basic` | `$3DC8` |
| `weather-report-mono` | `$3BB1` |
| `weather-report-mono-basic` | `$3D8F` |
| `weather-report-sg6` | `$3ADC` |
| `weather-report-sg6-basic` | `$3CBA` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto BFS que lê
  a grade e as posições do meteorologista/leitura/sol/frentes,
  dissipa com o balão, pega o sol que repõe o instrumento,
  confere parâmetro/valor da leitura e as barras do gráfico,
  coleta a cota de leituras pelo teclado e uma pelo joystick
  1, além de contato até perder vida, pausa, cota 10 e
  derrota:
  - CG6: **94/94**;
  - RG6: **95/95** (checagem extra preto sobre branco);
  - SG6: **94/94**.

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
- Nada foi publicado no GitHub e nada foi tocado em catálogo,
  `repo/` ou anexos — só esta pasta, completa com 40 itens.
