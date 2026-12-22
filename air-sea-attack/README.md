# Air-Sea Attack — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 309 da frente ZX 81 - MC 1000. Um avião cruza o
céu soltando bombas sobre o seu navio: manobre o navio pelo
mar, mire o canhão antiaéreo e derrube o avião antes que ele
fuja — ou acerte você.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Lion and the
Fox”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Air-Sea Attack**, type-in **ZX81** (autor não localizado
  no sumário da edição);
- revista ***Sinclair User***, edição de **agosto de 1982**,
  página **32**;
- o sumário da edição lista os type-ins como programas para
  ZX81 salvo indicação contrária, e Air-Sea Attack consta
  nessa seção, entre Bazooka (p. 31) e ZX-Man (p. 33).

Anti-duplicado: slug `air-sea-attack`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. Air-Sea Rescue
e Air-Sea Lander são outros jogos, já convertidos. A pasta
reservada `the-lion-and-the-fox/` foi renomeada para
`air-sea-attack/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título, com as adaptações declaradas
abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 aviões), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P** navega para a esquerda/direita e **A/Z** sobe/desce
  entre as duas fileiras do mar; **M** (ou fogo) dispara o
  tiro antiaéreo para cima. No joystick 1, as direções e o
  fogo fazem o mesmo.
- O **avião** cruza o céu nos dois sentidos, mudando de
  altitude, e **solta bombas** de tempos em tempos (mais
  rápido e com mais cadência nos níveis altos). Se a bomba
  acertar o navio, ou se o avião fugir pelo outro lado,
  perde uma vida. Bomba que cai na água vale **+10**.
- As **nuvens** entre o céu e o mar seguram tiros e bombas e
  aguentam **2 impactos** antes de dissipar (dissipar uma com
  o tiro vale **+10**).
- Acerto no avião vale **+50** e derrubá-lo, **+100** a mais.
  A cada **3 aviões** vem um **blindado** com 2 HP.
  Interceptar a bomba com o seu tiro vale **+25**. Um tiro
  por vez, com recarga curta entre tiros.
- **Cota:** 6 aviões (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, aviões/cota e vidas; as linhas de
  informação mostram posição e HP do avião
  (`AVIAO X13 HP1`) e o estado do canhão (`M FOGO T1`).

## Adaptações declaradas

- Os controles viraram o padrão da frente (O/P/A/Z e M, ou
  joystick 1), com o navio livre nas duas fileiras do mar.
- Nuvens como cobertura destrutível, blindado a cada
  3 aviões, interceptação de bomba, pontos por bomba na água,
  níveis, cota de 6/10 aviões, vidas e bônus são acréscimos
  do padrão da frente para partida solo curta. Do título vêm
  o combate ar-mar: avião que bombardeia e navio que revida
  com fogo antiaéreo.
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/air-sea-attack.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `air-sea-attack.wav` / `air-sea-attack.cas` | `air-sea-attack-basic.wav` / `air-sea-attack-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `air-sea-attack-mono.wav` / `air-sea-attack-mono.cas` | `air-sea-attack-mono-basic.wav` / `air-sea-attack-mono-basic.cas` |
| SG6 em blocos | `air-sea-attack-sg6.wav` / `air-sea-attack-sg6.cas` | `air-sea-attack-sg6-basic.wav` / `air-sea-attack-sg6-basic.cas` |

Na CG6, céu e mar verdes, nuvens e textos amarelos, avião e
minas azuis, navio e tiros vermelhos. Na RG6, desenhos pretos
sobre fundo branco. Na SG6, os mesmos elementos em blocos
sobre fundo preto, com o placar também em blocos.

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
| `air-sea-attack` | `$3977` |
| `air-sea-attack-basic` | `$3B55` |
| `air-sea-attack-mono` | `$3911` |
| `air-sea-attack-mono-basic` | `$3AEF` |
| `air-sea-attack-sg6` | `$38AD` |
| `air-sea-attack-sg6-basic` | `$3A8B` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que se
  alinha com o avião, atira (inclusive através das nuvens e
  contra o blindado de 2 HP) e desvia das bombas — fecha a
  cota de 6 aviões pelo teclado e derruba um avião pelo
  joystick 1, além de pausa, cota 10 e derrota sem atirar,
  deixando os aviões fugirem/bombardearem:
  - CG6: **88/88**;
  - RG6: **89/89** (checagem extra preto sobre branco);
  - SG6: **88/88**.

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
