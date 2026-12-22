# Doodle-Bug — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 356 da frente ZX 81 - MC 1000. O besouro risca
seu rastro de tinta pela folha até a flor, desviando das
manchas e da aranha que apaga o desenho.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Owl and the
Dog”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um clássico ZX81
confirmado ainda não convertido:

- **Doodle-Bug**, de **Paul Morris**, type-in para **ZX81**
  na ***ZX Computing***, **outubro/novembro de 1982**, **p. 69**
  (o índice de type-ins da revista confirma a máquina ZX81);
  utilitário de desenho do besouro que risca a tela.

Anti-duplicado: slug `doodle-bug`, título e fonte
(revista + edição + página) foram conferidos no catálogo,
em `repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. O **Doodle**
já convertido é outro título, de outra fonte (Sinclair
Programs, nov/dez 1982, p. 25) e outra mecânica (copiar a
figura-alvo). Candidatos descartados por colisão/armadilha:
Tourist Trap (ZX Computing, verão de 1982) é programa de
ZX80 4K, não ZX81; Ganeymede II (ZX Computing, ago/set
1982, p. 18) já foi convertido como **Xylenium Search**, da
mesma página; Three-Dimensional Cubes e Computer Golf
também já constavam do catálogo. A pasta reservada
`cogitado-owl-dog/` foi renomeada para `doodle-bug/` só após
confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título, com a adaptação de jogo
declarada abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (3 ou 5 desenhos), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1 também
  é possível — quem começa escolhe o controle, sem misturar.
- O **besouro** parte do canto inferior esquerdo da folha
  20×10 e precisa alcançar a **flor** no canto superior
  direito, deixando um **rastro de tinta** por onde passa.
  **O/P** e **A/Z** andam (no joystick 1, as direções).
- As **manchas de tinta** bloqueiam o caminho (há sempre uma
  rota garantida). As **folhas** valem **50 pontos** e
  **+5 s de tinta** cada. Cruzar o próprio rastro borra o
  desenho e custa **10 pontos**.
- A **aranha** persegue o besouro passo a passo, apaga o
  rastro por onde passa e borra mancha que a bloqueie; se
  pegar o besouro, custa uma vida. **M** (ou fogo) usa a
  **borracha** — 3 por desenho — que apaga o rastro ao redor
  do besouro, cega a aranha por 2 s e vale 25 pontos.
- A **tinta** drena com o tempo; se acabar, custa uma vida.
  **Nível fácil:** 12 manchas, aranha a cada 24 quadros,
  90 s de tinta. **Normal:** 18 manchas, 19 quadros, 75 s.
  **Difícil:** 24 manchas, 15 quadros, 60 s.
- Chegar à flor fecha o desenho e vale **300 + 5 por segundo
  de tinta** restante. **Cota:** 3 desenhos (padrão) ou 5.
  São 3 vidas; na metade da cota ganha-se uma vida extra.
  Cumprir a cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o “baixo”
  do joystick 1.
- O placar mostra pontos, desenhos/cota e vidas, a tinta, a
  distância da aranha, as borrachas e as folhas.

## Adaptações declaradas

- O original é um utilitário de desenho; a adaptação de jogo
  declarada transforma o risco do besouro em travessia da
  folha até a flor, com rastro de tinta permanente, manchas
  bloqueando, folhas coletáveis, aranha perseguidora que
  apaga o rastro, borracha limitada, tinta drenando, pontos,
  vidas, cota e bônus — acréscimos do padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/doodle-bug.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `doodle-bug.wav` / `doodle-bug.cas` | `doodle-bug-basic.wav` / `doodle-bug-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `doodle-bug-mono.wav` / `doodle-bug-mono.cas` | `doodle-bug-mono-basic.wav` / `doodle-bug-mono-basic.cas` |
| SG6 em blocos | `doodle-bug-sg6.wav` / `doodle-bug-sg6.cas` | `doodle-bug-sg6-basic.wav` / `doodle-bug-sg6-basic.cas` |

Na CG6, papel amarelo, besouro e flor vermelhos, manchas e
aranha azuis, folhas e rastro verdes. Na RG6, desenho preto
sobre fundo branco. Na SG6, os mesmos elementos em blocos
sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as células alteradas da folha 20×10
  são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `doodle-bug` | `$3936` |
| `doodle-bug-basic` | `$3B14` |
| `doodle-bug-mono` | `$38CE` |
| `doodle-bug-mono-basic` | `$3AAC` |
| `doodle-bug-sg6` | `$3825` |
| `doodle-bug-sg6-basic` | `$3A03` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto BFS que
  usa a borracha, fecha a cota de 3 desenhos pelo teclado,
  pausa/recomeça/título, cota 5, nível normal e derrota pelo
  joystick 1:
  - CG6: **87/87**;
  - RG6: **88/88** (checagem extra preto sobre branco);
  - SG6: **87/87**.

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
