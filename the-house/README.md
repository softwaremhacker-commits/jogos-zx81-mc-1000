# The House — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 365 da frente ZX 81 - MC 1000. Você está preso numa
casa assombrada: pegue as 3 chaves escondidas nos cômodos,
desvie dos fantasmas que perseguem você e saia pela porta
antes que os passos acabem.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Fox and the
Rat”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **The House**, de **Chris Cox**, na matéria **The House of
  Horror**;
- revista ***ZX Computing***, edição de **agosto/setembro de
  1983**, página **136**;
- o índice de type-ins da revista confirma o programa como
  jogo para **ZX81** em BASIC. A mecânica foi recriada a
  partir do título e da matéria, com as adaptações declaradas
  abaixo.

Anti-duplicado: slug `the-house`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo as
variantes `house` e `house-of-horror` — livres. **Haunted
House** (Usborne) e **House Names** (ZX Computing,
fevereiro/março de 1983) já convertidos são outros jogos, e
**House of Horrors** da revista SYNC (v2 n5, 1982) é programa
de ZX80, descartado. A pasta reservada `cogitado-fox-rat/` foi
renomeada para `the-house/` só após confirmar que o destino
não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título/matéria, com as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 fugas), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P** move para esquerda/direita, **A/Z** para cima/baixo
  na grade 20×10 da casa, e **M** (ou fogo) acende a vela. No
  joystick 1, as direções e o fogo fazem o mesmo.
- Pegue as **3 chaves** (100 pontos cada) e saia pela
  **porta** à direita; sem as 3, a porta está trancada. Cada
  fuga vale 500 pontos mais 5 por passo restante.
- Os **fantasmas** perseguem você avançando um passo a cada
  2 passos seus: 2 no fácil, 3 no normal, 4 no difícil. Se um
  fantasma encostar, custa uma vida e você volta à entrada,
  mantendo as chaves já pegas.
- A **vela** (3 cargas por casa) atordoa todos os fantasmas
  por 6 passos seus. **Velas extras** nos cômodos dão +1 carga,
  +20 passos e 25 pontos.
- O limite é de **140/110/85 passos** por casa conforme o
  nível; ficar sem passos custa uma vida. São 3 casas com
  paredes em posições diferentes, em rodízio.
- **Cota:** 2 fugas (padrão) ou 3. São 3 vidas; na metade da
  cota ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, fugas/cota e vidas; as linhas de
  informação mostram casa e chaves (`CASA1 CHAVE 1/3`) e
  passos e cargas de vela (`PASSO 132 V2`).

## Adaptações declaradas

- A casa em grade 20×10 com 3 chaves, porta trancada,
  fantasmas por turnos, vela que atordoa, velas extras,
  limite de passos, 3 casas em rodízio, níveis, cota de
  fugas, vidas, pontos e bônus são acréscimos do padrão da
  frente para partida solo curta, recriados do título e da
  matéria do type-in.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/the-house.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-house.wav` / `the-house.cas` | `the-house-basic.wav` / `the-house-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-house-mono.wav` / `the-house-mono.cas` | `the-house-mono-basic.wav` / `the-house-mono-basic.cas` |
| SG6 em blocos | `the-house-sg6.wav` / `the-house-sg6.cas` | `the-house-sg6-basic.wav` / `the-house-sg6-basic.cas` |

Na CG6, casa azul, paredes vermelhas, visitante, chaves,
velas e textos amarelos, fantasmas e porta verdes. Na RG6,
desenhos pretos sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar também
em blocos.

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
| `the-house` | `$3BDA` |
| `the-house-basic` | `$3DB8` |
| `the-house-mono` | `$3B7F` |
| `the-house-mono-basic` | `$3D5D` |
| `the-house-sg6` | `$3AA1` |
| `the-house-sg6-basic` | `$3C7F` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a
  grade estável, busca as chaves e a porta por caminho mais
  curto desviando dos fantasmas, acende a vela quando um
  fantasma se aproxima e recua quando um fantasma bloqueia a
  passagem — fecha a cota de 2 fugas pelo teclado e uma fuga
  pelo joystick 1, além de vela, pausa, cota 3 e derrota:
  - CG6: **86/86**;
  - RG6: **87/87** (checagem extra preto sobre branco);
  - SG6: **86/86**.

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
