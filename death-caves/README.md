# Death Caves — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 350 da frente ZX 81 - MC 1000. Explore a
caverna azul, pegue as gemas amarelas uma a uma e fuja
do morcego guardião, que vagueia, voa para outro canto
e solta aranhas pelo caminho.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Dove and
the Ant”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Death Caves**, type-in **ZX81** de **Stephen Ives**;
- revista ***ZX Computing***, edição de
  **junho/julho de 1985**, página **66**;
- o corpo da edição confere: o sumário anuncia
  “Death Caves 66 — Action and adventure for the ZX81”
  e a capa chama o programa de “An Exciting ZX81 Arcade
  Game”.

Candidatos descartados na conferência: Chess Clock
(reivindicado por outro conversor da sequência) e
Calculating VAT (colide com o VAT já convertido).

Anti-duplicado: slug `death-caves`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. A pasta
reservada `cogitado-dove-ant/` foi renomeada para
`death-caves/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (3 ou 5 cavernas), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- **O/P** move para esquerda/direita e **A/Z** para
  cima/baixo (ou direções do joystick 1) pela caverna
  20×10. As **pedras** verdes bloqueiam o caminho.
- Uma **gema** amarela por vez: pegá-la vale 50 pontos,
  repõe 4 de **óleo** da lanterna e faz outra aparecer.
  Juntar a meta de gemas vence a caverna: 150 pontos
  mais o óleo restante e o tempo que sobrou.
- O **morcego** vagueia ao acaso, às vezes **voa** para
  outro canto e solta uma **aranha** a cada tantos
  passos. Morcego ou aranha encostando em você custa
  uma vida; tempo esgotado também.
- **M** (ou fogo) dá o **flash da lanterna**: limpa as
  aranhas das casas vizinhas por 5 de óleo e 10 pontos
  por aranha.
- **Nível:** no fácil o morcego anda devagar, o óleo
  inicial é 60, nasce uma aranha a cada 7 passos dele,
  a meta é de 6 gemas e o prazo é de 100 s; no normal,
  óleo 45, aranha a cada 6, meta de 8 gemas e 85 s; no
  difícil, morcego rápido, óleo 35, aranha a cada 5,
  meta de 10 gemas e 70 s. As pedras também aumentam
  com o nível (16/21/26).
- **Cota:** 3 cavernas (padrão) ou 5. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a
  cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, cavernas/cota e vidas; as
  linhas de informação mostram óleo e aranhas (`OLEO 59
  AR 1`) e gemas e tempo (`GEMA 1/6 T 96`).

## Adaptações declaradas

- Caverna em grade com pedras, gemas uma a uma, morcego
  que solta aranhas, óleo da lanterna com flash em **M**/
  fogo, cota de 3/5 cavernas, níveis, vidas, pontos e
  prazo por rodada — recriação a partir do título e da
  descrição pública (“ação e aventura para o ZX81”),
  no padrão da frente para partida solo curta.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/death-caves.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `death-caves.wav` / `death-caves.cas` | `death-caves-basic.wav` / `death-caves-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `death-caves-mono.wav` / `death-caves-mono.cas` | `death-caves-mono-basic.wav` / `death-caves-mono-basic.cas` |
| SG6 em blocos | `death-caves-sg6.wav` / `death-caves-sg6.cas` | `death-caves-sg6-basic.wav` / `death-caves-sg6-basic.cas` |

Na CG6, caverna azul, pedras verdes, gema, explorador e
textos amarelos, morcego e aranhas vermelhos. Na RG6,
desenhos pretos sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar
também em blocos.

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
| `death-caves` | `$372C` |
| `death-caves-basic` | `$390A` |
| `death-caves-mono` | `$36EB` |
| `death-caves-mono-basic` | `$38C9` |
| `death-caves-sg6` | `$361A` |
| `death-caves-sg6-basic` | `$37F8` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  lê explorador, morcego, óleo e a grade da caverna,
  busca a gema desviando de pedras e aranhas e fugindo
  do morcego — vence a cota de 3 cavernas pelo teclado
  e uma pelo joystick 1, além de flash da lanterna,
  metade com vida extra, pausa, cota 5 e derrota
  pisando nas aranhas:
  - CG6: **90/90**;
  - RG6: **91/91** (checagem extra preto sobre branco);
  - SG6: **90/90**.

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
