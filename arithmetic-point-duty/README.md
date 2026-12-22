# Arithmetic Point Duty — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 344 da frente ZX 81 - MC 1000. Você é o
sinaleiro: resolva a conta no alto da tela e ponha a
agulha na via com a resposta certa antes de o trem
passar pela junção.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Dog and the
Ass”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 distinta confirmada desse título — só a
fábula. Pela regra de troca da frente, ele foi
substituído por um type-in ZX81 confirmado ainda não
convertido:

- **Arithmetic Point Duty**, type-in **ZX81** do
  **Periton Mead School Computer Club**;
- revista ***ZX Computing***, edição de **dezembro de
  1982/janeiro de 1983**, página **87**, na seção
  **Train entries steam in**;
- o índice de type-ins da revista marca o programa como
  jogo para ZX81 em BASIC (`[G/1/B]`) — corpo da seção
  conferido, não é Spectrum nem ZX80.

Anti-duplicado: slug `arithmetic-point-duty`, título e
fonte revista+edição+página foram conferidos no
catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes de grafia com e sem
hífen — livres. Candidatos descartados: Catch a Star,
Caterpillar, Alley Driver, Ants, Apple Catcher, Bandit
e Between the Stars (já convertidos) e Bumper (colide
com Bumper 7). A pasta reservada `cogitado-dog-ass/` foi
renomeada para `arithmetic-point-duty/` só após
confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública (contas e agulhas de trem), com as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (2 ou 3 turnos), **H**
  abre a ajuda e **ENTER** começa no teclado. Começar
  pelo joystick 1 também é possível — quem começa
  escolhe o controle, sem misturar.
- O trem entra pela esquerda na via do meio. A conta vai
  na linha `CONTA 4+3=?` e as três vias da direita têm
  as respostas possíveis na linha `VIAS 9 8 7` (via de
  cima, do meio e de baixo, nessa ordem).
- **A/Z** (ou **O/P**) sobe e desce a agulha entre as
  três vias — a bandeira marca a via escolhida — mas só
  antes da junção: depois que o trem entra no desvio, a
  via está travada. No joystick 1, as direções fazem o
  mesmo.
- **M** (ou fogo) apita antes da junção: o trem vira
  **expresso**, anda o dobro mais rápido e vale **+20**
  a mais se chegar na via certa.
- Via certa despacha o trem: **+50 pontos**, mais 10 por
  nível acima do fácil e o bônus do expresso. Via
  errada faz o trem descarrilar na estação e custa uma
  vida; vem um trem novo com conta nova.
- **Turno:** despachar **6 trens** fecha o turno, que
  vale **500 pontos mais 10 por trem**. **Cota:** 2
  turnos (padrão) ou 3. São 3 vidas; na metade da cota
  ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **Níveis:** fácil só soma, com trem lento; normal soma
  e subtrai; difícil soma, subtrai e multiplica, com
  trem rápido e contas maiores.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado, pois
  é o “baixo” do joystick 1.
- O placar mostra pontos, turnos/cota e vidas; as
  linhas de informação mostram a conta e as respostas
  das três vias.

## Adaptações declaradas

- Do original vêm o título e o tema (contas com agulhas
  de trem). As três vias com respostas, o apito que põe
  o trem expresso, o turno de 6 trens, os níveis com
  operações crescentes, as vidas, os pontos e o bônus
  são acréscimos do padrão da frente para partida solo
  curta.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/arithmetic-point-duty.c`) gera
três versões, cada uma com fita gaming/TLOAD e reserva
BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com
`.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `arithmetic-point-duty.wav` / `arithmetic-point-duty.cas` | `arithmetic-point-duty-basic.wav` / `arithmetic-point-duty-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `arithmetic-point-duty-mono.wav` / `arithmetic-point-duty-mono.cas` | `arithmetic-point-duty-mono-basic.wav` / `arithmetic-point-duty-mono-basic.cas` |
| SG6 em blocos | `arithmetic-point-duty-sg6.wav` / `arithmetic-point-duty-sg6.cas` | `arithmetic-point-duty-sg6-basic.wav` / `arithmetic-point-duty-sg6-basic.cas` |

Na CG6, céu azul, trilhos, bandeira, sinaleiro e textos
amarelos, locomotiva e estações vermelhas, vagão e chão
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
| `arithmetic-point-duty` | `$34BC` |
| `arithmetic-point-duty-basic` | `$369A` |
| `arithmetic-point-duty-mono` | `$3541` |
| `arithmetic-point-duty-mono-basic` | `$371F` |
| `arithmetic-point-duty-sg6` | `$3395` |
| `arithmetic-point-duty-sg6-basic` | `$3573` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto
  sinaleiro que lê a conta e as respostas das vias,
  põe a agulha na via certa, apita para o expresso e
  fecha a cota de 2 turnos pelo teclado e um turno pelo
  joystick 1, além de Q inerte, pausa, cota 3 e derrota
  por vias erradas:
  - CG6: **89/89**;
  - RG6: **90/90** (checagem extra preto sobre branco);
  - SG6: **89/89**.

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
