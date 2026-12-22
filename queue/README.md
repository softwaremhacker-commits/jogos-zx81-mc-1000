# Queue — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 328 da frente ZX 81 - MC 1000. A fila do correio
não para de crescer: chame o próximo cliente para o guiché
livre, regule a taxa de chegada e feche a meta do turno
antes que a fila encha ou o expediente acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Jackdaw and
the Peacocks”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Queue**, type-in **ZX81 1K** de **W. E. Thompson**;
- revista ***Sinclair Programs***, edição de
  **janeiro/fevereiro de 1983**, página **15**;
- o corpo da edição confere a mecânica: simulação de um
  sistema de filas num correio, no ZX81 sem expansão, com
  **cinco guichês**, clientes formando uma **fila única**,
  representados por **M** e **F**, ponto para guiche livre
  e um dígito de 0 a 9, mudado pelo teclado, mostrando a
  **taxa média de chegada** — abaixo de 5 os guichês ficam
  subcarregados, acima de 5 sobrecarregados, com a fila
  podendo ficar longe da média por longos períodos.

Anti-duplicado: slug `queue`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. Candidatos
descartados na conferência do corpo das edições: Clearance,
Generate, Pattern Maker e Cube Rotate (Sinclair Programs,
setembro/outubro de 1982) são programas de Spectrum;
Alphabet Sort já foi convertido como Alphabetical Sorting,
da mesma edição, p. 46; Prime Factors (novembro/dezembro
de 1982, p. 38) é programa de ZX80 sem expansão, só
adaptável ao ZX81. A pasta reservada
`cogitado-jackdaw-peacocks/` foi renomeada para `queue/`
só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do corpo da edição, com as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 turnos), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P** escolhe o guiché (1–5, marcador sob o balcão),
  **M** (ou fogo) chama o próximo cliente da fila para esse
  guiché, se ele estiver livre. Chamar vale 2 pontos;
  cliente atendido vale **10 + taxa**. No joystick 1, as
  direções e o fogo fazem o mesmo.
- **A/Z** regula a **taxa de chegada** de 1 a 9, como o
  dígito do original. Taxa 5 equilibra os cinco guichês;
  acima disso a fila cresce, mas cada atendimento vale mais.
  A fila começa com 6 clientes M/F e enche até **18**: se
  chegar cliente com a fila cheia, perde-se uma vida.
- **Meta do turno:** atender **12/16/20** clientes conforme
  o nível, antes do fim do expediente de **120/100/85
  segundos**; o atendimento também fica mais lento no
  difícil. Fechar o turno vale 500 mais 5 por segundo
  restante; estourar o expediente custa uma vida.
- **Cota:** 2 turnos (padrão) ou 3. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, turnos/cota e vidas; as linhas
  de informação mostram fila e taxa (`FILA 9 TX7`) e
  atendidos/meta com o relógio (`AT 3/12 T110`).

## Adaptações declaradas

- A simulação do original virou jogo de despacho: o jogador
  chama o próximo da fila para o guiché livre escolhido e
  regula a taxa de chegada, em vez de só observar a fila.
- Meta de atendidos por turno, expediente com relógio, fila
  cheia custando vida, cota de 2/3 turnos, níveis, vidas,
  pontos e bônus são acréscimos do padrão da frente para
  partida solo curta. Do original vêm o correio, os 5
  guichês, a fila única de clientes M/F e a taxa de chegada
  de 1 a 9 com equilíbrio em 5.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/queue.c`) gera três versões, cada uma
com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds,
12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `queue.wav` / `queue.cas` | `queue-basic.wav` / `queue-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `queue-mono.wav` / `queue-mono.cas` | `queue-mono-basic.wav` / `queue-mono-basic.cas` |
| SG6 em blocos | `queue-sg6.wav` / `queue-sg6.cas` | `queue-sg6-basic.wav` / `queue-sg6-basic.cas` |

Na CG6, fundo azul, prédio e clientes F vermelhos, guichês
ocupados, clientes M e textos amarelos, guiché livre e
balcão verdes. Na RG6, desenhos pretos sobre fundo branco.
Na SG6, os mesmos elementos em blocos sobre fundo preto,
com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena 20×10
  são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `queue` | `$326C` |
| `queue-basic` | `$344A` |
| `queue-mono` | `$320E` |
| `queue-mono-basic` | `$33EC` |
| `queue-sg6` | `$315D` |
| `queue-sg6-basic` | `$333B` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto
  atendente que sobe a taxa para 7 e chama o próximo sempre
  que há guiché livre — fecha a cota de 2 turnos pelo
  teclado e um turno pelo joystick 1, além de chamada em
  guiché ocupado, taxa subindo/descendo, cliente atendido,
  pausa, cota 3 e derrota por fila cheia com taxa 9:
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
- Pasta completa com 40 itens.
