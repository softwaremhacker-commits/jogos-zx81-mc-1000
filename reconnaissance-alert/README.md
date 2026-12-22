# Reconnaissance Alert — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 370 da frente ZX 81 - MC 1000. O radar
mostra 10 contatos numerados e embaralhados:
fotografe todos na ordem de prioridade pedida —
de 1 a 10 ou de 10 a 1 — antes que o relógio
acabe e sem deixar a patrulha embaralhar o sinal.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Fish and
the Rat”** (fábula). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Reconnaissance Alert**, de **Stephen Smith**,
  type-in ZX81 em BASIC;
- revista ***ZX Computing***, edição de
  **outubro/novembro de 1983**, página **32**;
- o índice de type-ins da revista registra o programa
  como `[G/1/B]` (jogo, ZX81, BASIC).

Anti-duplicado: slug `reconnaissance-alert`, título,
variantes (recon/reconnaissance/alert) e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/` — livres.
Spyplane, Satellite Collector, Daylight/Highway
Robbery e Smugglers Bold são outros jogos já
convertidos; Signalman e Black Box foram tomados por
outros conversores desta sequência 370. A pasta
reservada `cogitado-fish-rat/` foi renomeada para
`reconnaissance-alert/` só após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (6 ou 10 missões), **H**
  abre a ajuda e **ENTER** começa no teclado. Começar
  pelo joystick 1 também é possível — quem começa
  escolhe o controle, sem misturar.
- O radar mostra **10 contatos** numerados de 1 a 10,
  embaralhados em duas fileiras de cinco; os números
  ficam sob a cena, na mesma posição dos contatos. O
  pedido aparece no topo (`FOTO 1 A 10` ou
  `FOTO 10 A 1`), com o tempo e o próximo número
  (`PROX`). **O/P** e **A/Z** movem a mira entre os
  contatos e **M** (ou fogo) fotografa. No joystick 1,
  as direções e o fogo fazem o mesmo. O contato da mira
  fica vermelho e sublinhado; o próximo da ordem pisca
  no radar; contato fotografado vira `X`.
- Contato certo vale 10 pontos. Completar a missão
  vale mais 50, mais 25 por nível, mais os segundos
  restantes. **Contato errado** embaralha o sinal e
  rouba 5 s. Tempo esgotado custa uma vida. A
  **patrulha** cruza a tela de tempos em tempos e, ao
  embaralhar o sinal, rouba mais 5 s; o avião de
  reconhecimento voa no topo da cena.
- **Níveis:** fácil, ordem crescente de 1 a 10 e 40 s
  por missão; normal, ordem sorteada a cada missão e
  35 s; difícil, ordem decrescente de 10 a 1 e 25 s.
- **Cota:** 6 missões (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a
  cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado, pois
  é o “baixo” do joystick 1.
- O placar mostra pontos, missões/cota e vidas; as
  linhas de informação mostram o pedido, o tempo e o
  próximo número.

## Adaptações declaradas

- Do original vêm o título, o autor e a fonte. O radar
  com 10 contatos numerados para fotografar na ordem de
  prioridade pedida, o contato errado e a patrulha
  roubando 5 s, os níveis por ordem e tempo, vidas,
  pontos e cota de 6/10 missões são acréscimos do padrão
  da frente para partida solo curta.
- Controles do MC-1000 (O/P, A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/reconnaissance-alert.c`) gera
três versões, cada uma com fita gaming/TLOAD e reserva
BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com
`.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `reconnaissance-alert.wav` / `reconnaissance-alert.cas` | `reconnaissance-alert-basic.wav` / `reconnaissance-alert-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `reconnaissance-alert-mono.wav` / `reconnaissance-alert-mono.cas` | `reconnaissance-alert-mono-basic.wav` / `reconnaissance-alert-mono-basic.cas` |
| SG6 em blocos | `reconnaissance-alert-sg6.wav` / `reconnaissance-alert-sg6.cas` | `reconnaissance-alert-sg6-basic.wav` / `reconnaissance-alert-sg6-basic.cas` |

Na CG6, fundo azul de céu, radar e números amarelos,
mira e pedido vermelhos, solo e contatos fotografados
verdes. Na RG6, desenhos pretos sobre fundo branco. Na
SG6, os mesmos elementos em blocos sobre fundo preto,
com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena
  20×10 são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `reconnaissance-alert` | `$3478` |
| `reconnaissance-alert-basic` | `$3656` |
| `reconnaissance-alert-mono` | `$33F6` |
| `reconnaissance-alert-mono-basic` | `$35D4` |
| `reconnaissance-alert-sg6` | `$3379` |
| `reconnaissance-alert-sg6-basic` | `$3557` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  lê o próximo contato, completa 6 missões pelo teclado
  e fotografa pelo joystick 1, além de contato errado
  roubando 5 s, patrulha roubando 5 s, tempo esgotado,
  pausa, cota 10, nível difícil e derrota:
  - CG6: **102/102**;
  - RG6: **103/103** (checagem extra preto sobre
    branco);
  - SG6: **102/102**.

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
