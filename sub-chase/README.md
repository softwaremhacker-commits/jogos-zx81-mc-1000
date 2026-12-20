# Sub Chase — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 273 da frente ZX 81 - MC 1000. Jogo de caça ao
submarino: um contratorpedeiro na superfície solta cargas de
profundidade sobre o submarino que cruza o mar da esquerda
para a direita; acerte a torre de comando para afundá-lo
antes que ele escape pela direita.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Stag at the
Pool”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula (o
“Deerhunt” da *Sinclair Programs* de setembro de 1983 é da
seção Spectrum, não ZX81, e foi evitado). Pela regra de troca
da frente, ele foi substituído por um type-in ZX81 confirmado
ainda não convertido:

- **Sub Chase**, da dupla pai e filho **Looker**;
- revista ***Sinclair Programs***, edição de **maio/junho de
  1982**, página **43**;
- o corpo da edição foi conferido: programa de 1K em que o
  jogador tem um contratorpedeiro estático no canto superior
  esquerdo, o submarino inimigo viaja da esquerda para a
  direita, a tecla **F** solta a carga de profundidade, que
  deve ser solta no momento preciso para acertar direto a
  torre de comando, e são 10 submarinos por partida. A edição
  é ZX80/ZX81 e a listagem usa `PRINT AT` — não é type-in de
  Spectrum.

Anti-duplicado: slug `sub-chase`, título, autores e fonte
foram conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes de grafia com e sem hífen
— livre (os vizinhos `submarine`, `sub-hunt` e `substrike`
são outros jogos). A pasta reservada
`the-stag-at-the-pool/` foi renomeada para `sub-chase/` só
após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da descrição pública da
revista, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 submarinos), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P** movem o contratorpedeiro para esquerda/direita na
  superfície; **M** (ou fogo) solta a carga de profundidade,
  uma por vez. No joystick 1, esquerda/direita e fogo fazem o
  mesmo.
- O submarino cruza em profundidade variável (fileiras 5–8 do
  campo 20×10). Acerto direto na **torre** afunda na hora e
  vale **+100**; acerto no **casco** vale **+25** e dois
  acertos no casco afundam com **+50** extras. Submarino que
  escapa pela direita custa uma vida.
- Níveis: o submarino acelera do fácil ao difícil.
- **Cota:** 6 submarinos (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o “baixo”
  do joystick 1.
- O placar mostra pontos, afundados/cota, vidas, distância do
  submarino até escapar (`W` e a barra), número do submarino,
  profundidade e dano no casco (`SUB n PROF p Dd`).

## Adaptações declaradas

- O contratorpedeiro se move com O/P (no original ele é fixo
  no canto superior esquerdo e só o momento da solta importa);
  a carga sai da coluna do navio, com uma carga por vez.
- Profundidade variável do submarino, acerto no casco com
  dano, níveis, vidas, cota, pontos e bônus são acréscimos do
  padrão da frente; o original é a carga cronometrada na torre
  em 10 submarinos.
- Controles do MC-1000 (O/P, M ou joystick 1) no lugar da
  tecla F do original.
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/sub-chase.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `sub-chase.wav` / `sub-chase.cas` | `sub-chase-basic.wav` / `sub-chase-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `sub-chase-mono.wav` / `sub-chase-mono.cas` | `sub-chase-mono-basic.wav` / `sub-chase-mono-basic.cas` |
| SG6 em blocos | `sub-chase-sg6.wav` / `sub-chase-sg6.cas` | `sub-chase-sg6-basic.wav` / `sub-chase-sg6-basic.cas` |

Na CG6, mar azul, navio e carga amarelos, submarino vermelho
e ondas verdes. Na RG6, desenhos pretos sobre fundo branco.
Na SG6, navio amarelo, submarino vermelho e ondas azuis em
blocos sobre fundo preto, com o placar também em blocos.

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
| `sub-chase` | `$2DAA` |
| `sub-chase-basic` | `$2F88` |
| `sub-chase-mono` | `$2D6E` |
| `sub-chase-mono-basic` | `$2F4C` |
| `sub-chase-sg6` | `$2DA7` |
| `sub-chase-sg6-basic` | `$2F85` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a
  posição/profundidade/período do submarino, antecipa a queda
  da carga e afunda a cota pelo teclado e um submarino pelo
  joystick 1, além de escape, pausa, cota 10 e derrota:
  - CG6: **78/78**;
  - RG6: **79/79** (checagem extra preto sobre branco);
  - SG6: **78/78**.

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
