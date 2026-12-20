# Phoenix Tower — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 275 da frente ZX 81 - MC 1000. Aventura na torre
escura: em cada andar, pegue a chave e suba a escada,
desviando das criaturas; no último andar da cota, a Fênix
guarda a escada.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Wasps and the
Partridges”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Phoenix Tower**, de **Colin Hunniford**, de Berkhamsted;
- revista ***Sinclair User***, edição de **junho de 1983**,
  página **58**;
- o corpo da edição foi conferido: a busca começa no escuro,
  no primeiro andar de uma torre de quinze andares, em busca
  da Grande Joia da Luz, com chaves, armadura e outros objetos
  pelo caminho, criaturas surgindo da penumbra e a Fênix no
  alto da torre. O programa foi escrito para o **ZX81 de
  16K** — não é type-in de Spectrum.

Anti-duplicado: slug `phoenix-tower`, título e fonte foram
conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes de grafia com e sem hífen
— livre. A pasta reservada `the-wasps-and-the-partridges/`
foi renomeada para `phoenix-tower/` só após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da descrição pública da
revista, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 andares), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1 também
  é possível — quem começa escolhe o controle, sem misturar.
- **A/Z** sobem e descem, **O/P** vão para a esquerda e a
  direita e **M** (ou fogo) golpeia o monstro vizinho. No
  joystick 1, as direções e o fogo fazem o mesmo.
- Em cada andar, pegue a **chave** (+25) e suba a **escada**
  no alto (+50). Sem a chave, a escada não aceita a subida.
- **Ouro** vale +50. A **espada** permite matar o monstro
  vizinho com o golpe (+25); sem espada, o golpe só atordoa.
  Andar contra um monstro também golpeia ou atordoa. A
  **armadura** absorve um toque, recuando o herói à entrada
  do andar.
- Monstro que alcança o herói custa uma vida. Os monstros
  perseguem o herói e ficam mais numerosos e rápidos conforme
  o andar e o nível.
- No último andar da cota, a **Fênix** guarda a escada e pede
  **3 golpes** (+150 ao cair).
- **Cota:** 6 andares (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o “baixo”
  do joystick 1.
- O placar mostra pontos, andares/cota, vidas e andar atual,
  além de chave, espada e armadura (`ANDAR n SEM/CHAVE ESP
  ARM`).

## Adaptações declaradas

- A aventura de texto original (comandos digitados, quinze
  andares) vira grade 20×10 em tempo real, com cota de 6 ou
  10 andares; chave, escada, ouro, espada, armadura, monstros
  e a Fênix guardando o alto vêm da descrição da revista.
- Pontos, vidas, níveis, perseguição dos monstros, atordoamento
  e bônus são acréscimos do padrão da frente.
- Controles do MC-1000 (A/Z, O/P, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/phoenix-tower.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `phoenix-tower.wav` / `phoenix-tower.cas` | `phoenix-tower-basic.wav` / `phoenix-tower-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `phoenix-tower-mono.wav` / `phoenix-tower-mono.cas` | `phoenix-tower-mono-basic.wav` / `phoenix-tower-mono-basic.cas` |
| SG6 em blocos | `phoenix-tower-sg6.wav` / `phoenix-tower-sg6.cas` | `phoenix-tower-sg6-basic.wav` / `phoenix-tower-sg6-basic.cas` |

Na CG6, torre azul, paredes verdes, herói, chave, escada,
ouro, espada e armadura amarelos e monstros e Fênix vermelhos.
Na RG6, desenhos pretos sobre fundo branco. Na SG6, paredes
azuis, herói e itens amarelos e monstros vermelhos em blocos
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
| `phoenix-tower` | `$3B02` |
| `phoenix-tower-basic` | `$3CE0` |
| `phoenix-tower-mono` | `$3AB0` |
| `phoenix-tower-mono-basic` | `$3C8E` |
| `phoenix-tower-sg6` | `$397C` |
| `phoenix-tower-sg6-basic` | `$3B5A` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto BFS que
  pega a espada e a chave, golpeia monstros vizinhos e sobe a
  cota de 6 andares pelo teclado e um andar pelo joystick 1,
  além de toque de monstro, pausa, cota 10 e derrota:
  - CG6: **79/79**;
  - RG6: **80/80** (checagem extra preto sobre branco);
  - SG6: **79/79**.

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
