# ZX Mission — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 557 da frente ZX 81 - MC 1000. Você é um soldado
atrás das linhas inimigas: atravesse o campo, passe pelas
brechas do muro e entre na base secreta no topo da tela,
enquanto os aviões inimigos bombardeiam o lugar onde você
estava no turno anterior.

## Origem e troca declarada

O cogitado reservado da sequência era
**“Junctioncitymen Apprentice Rat”**. Não foi localizada
edição ZX81/TS1000 distinta confirmada desse título nas
buscas. Pela regra de troca da frente, ele foi substituído
por um type-in ZX81 confirmado ainda não convertido:

- **ZX Mission**, de **Adam Freed** e **Steve Hackett**;
- revista ***ZX Computing***, edição de
  **outubro/novembro de 1983**, página **126**;
- o corpo da edição confere a mecânica: jogo para o
  **ZX81 16K** em que o jogador é um soldado atrás das
  linhas inimigas e deve entrar na base secreta no topo da
  tela, atrás do muro cinza; a cruz se move até **4 casas
  por turno** nos pontos cardeais; depois os aviões
  inimigos bombardeiam em torno da **posição anterior**,
  sem radar; o bombardeio fica mais intenso ao avançar e a
  cada base alcançada, e há limite de turnos.

Anti-duplicado: slug `zx-mission`, título, variantes e
fonte revista+edição+página foram conferidos no catálogo,
em `repo/` e em todas as pastas `sequencia-*/` — livres
(existem `mission`, `space-mission` etc., títulos
distintos). Candidatos descartados na varredura da lista de
type-ins da *ZX Computing*: ZX Bingo (é o Mini Bingo da
mesma página, já convertido), Money Grabber, The Martian
Affair, Monster Pit (Pit with Monsters), Shoot-Out,
Sinclair Snooker, Smaug's Lair, Valley of Death e os demais
type-ins ZX81 da revista já convertidos ou de Spectrum/ZX80
no corpo da edição. A pasta reservada
`cogitado-junctioncitymen-apprentice-rat/` foi renomeada
para `zx-mission/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 missões), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- **O/P/A/Z** (ou direções do joystick 1) anda uma casa por
  aperto, até **4 passos por turno**; **M** (ou fogo)
  encerra o turno mais cedo. O ponto amarelo marca a
  posição anterior.
- Ao fim do turno, os aviões bombardeiam uma a uma em
  torno da posição anterior (até **2 casas** de distância):
  terminar o turno longe de onde você estava é a defesa.
  Bomba evitada vale 10 pontos; passo para o norte vale 5.
  Ser atingido custa uma vida.
- A **base** fica no topo, com portão amarelo no centro;
  o **muro** verde tem brechas nas colunas 4 e 15, e as
  **caixas** barram o caminho (a posição delas muda a cada
  missão cumprida). Entrar pelo portão cumpre a missão:
  200 pontos mais 10 por turno restante.
- **Bombas por turno:** 3/5/7 conforme o nível, mais 1 por
  missão já cumprida e mais 1 ou 2 ao se aproximar do muro
  (teto de 15). **Turnos por missão:** 12/10/8 conforme o
  nível; ficar sem turnos custa uma vida.
- **Cota:** 6 missões (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, missões/cota e vidas; as linhas
  de informação mostram missão e turno (`MISSAO 1 T1`) e
  passos e bombas do turno (`PASSOS 2 BOMB 3`).

## Adaptações declaradas

- Grade 20×10 com muro de duas brechas, caixas que mudam
  de lugar a cada missão e portão central no topo — o
  original tinha a base atrás do muro cinza sem esses
  obstáculos internos.
- Raio do bombardeio de 2 casas em torno da posição
  anterior, contagem de bombas por nível/missão/
  proximidade, limite de turnos por nível, cota de 6/10
  missões, vidas, pontos e bônus — acréscimos do padrão da
  frente para partida solo curta. Do original vêm o
  soldado atrás das linhas, a base no topo atrás do muro,
  a cruz, os 4 passos por turno, o bombardeio na posição
  anterior sem radar e o reforço de aviões a cada sucesso.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1), no
  lugar das teclas N/E/S/W do original.
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/zx-mission.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada
build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `zx-mission.wav` / `zx-mission.cas` | `zx-mission-basic.wav` / `zx-mission-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `zx-mission-mono.wav` / `zx-mission-mono.cas` | `zx-mission-mono-basic.wav` / `zx-mission-mono-basic.cas` |
| SG6 em blocos | `zx-mission-sg6.wav` / `zx-mission-sg6.cas` | `zx-mission-sg6-basic.wav` / `zx-mission-sg6-basic.cas` |

Na CG6, campo azul, base vermelha, muro e caixas verdes,
soldado, portão e textos amarelos. Na RG6, desenhos pretos
sobre fundo branco. Na SG6, os mesmos elementos em blocos
sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da grade
  20×10 são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `zx-mission` | `$2EF8` |
| `zx-mission-basic` | `$30D6` |
| `zx-mission-mono` | `$2EBA` |
| `zx-mission-mono-basic` | `$3098` |
| `zx-mission-sg6` | `$2F59` |
| `zx-mission-sg6-basic` | `$3137` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  planeja cada turno terminando fora do raio das bombas e
  avançando para o portão — fecha a cota de 6 missões pelo
  teclado e uma missão pelo joystick 1, além de nível,
  cota 10, ajuda, Q inerte, pausa, metade da cota com vida
  extra e derrota ficando parado sob o bombardeio:
  - CG6: **86/86**;
  - RG6: **87/87** (checagem extra preto sobre branco);
  - SG6: **86/86**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos
  nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid
  ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
