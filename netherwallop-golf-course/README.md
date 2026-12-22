# Netherwallop Golf Course — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 380 da frente ZX 81 - MC 1000. Golfe de
campo visto de cima: em cada buraco, gire a **mira**
em 8 direções, ajuste a **força** da tacada e faça a
bola **cair exatamente no buraco** antes de estourar
o limite de tacadas. Árvore barra a bola, areia
limita a força, água e fora do campo custam tacada
de penalidade — e no nível difícil o vento deriva a
bola.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Plumber
and the Rat”** (conto/fábula clássica). Não foi
localizada edição ZX81/TS1000 confirmada desse
título — só o conto. Pela regra de troca da frente,
ele foi substituído por um programa ZX81 confirmado
ainda não convertido:

- **Netherwallop Golf Course**, type-in **ZX81** de
  **Norman Brooks** em ***ZX Computing***,
  **fevereiro/março de 1985**, página **42** (o
  sumário de type-ins da revista marca o programa
  como jogo ZX81 em BASIC; a Sinclair Library lista
  *Netherwallop Golf* para ZX81 16K).

Anti-duplicado: slug `netherwallop-golf-course`,
título e fonte revista+edição+página foram
conferidos no catálogo, em `repo/` e em todas as
pastas `sequencia-*/`, incluindo as variantes sem
hífen e tudo junto — livres. Outros jogos de golfe
já convertidos são outros jogos, de outras fontes.
A pasta reservada `cogitado-plumber-rat/` foi
renomeada para `netherwallop-golf-course/` só após
confirmar que o destino não existia e que as pastas
irmãs da sequência 380 (`random-rectangles`,
`neutrino-bomb`, `steam-power`) não haviam
reivindicado o título.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da
descrição pública, com as adaptações declaradas
abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (3 ou 5 buracos),
  **H** abre a ajuda e **ENTER** começa no teclado.
  Começar pelo joystick 1 também é possível — quem
  começa escolhe o controle, sem misturar.
- O **campo 14×9** mostra tee, fairway, árvores,
  areia, água, green e o buraco com bandeira. **O/P**
  (ou esquerda/direita do joystick 1) gira a mira
  nas 8 direções, com o marcador mostrando onde a
  bola pararia; **A/Z** (ou cima/baixo) ajusta a
  **força de 1 a 6** casas; **M** (ou fogo) bate.
- A bola avança casa a casa: **árvore** barra e ela
  para antes; cair na **areia** limita a força
  seguinte a 3; cair na **água** custa **+1 tacada**
  e a bola volta ao ponto da tacada; sair do campo
  custa **+1 tacada** e a bola para na borda. Cair
  **exatamente no buraco** fecha o buraco.
- Fechar vale **100 pontos**, mais **10 por tacada
  abaixo do limite** e **50 de bônus** fechando no
  par ou abaixo. Estourar o **limite de tacadas** ou
  o **tempo** do buraco custa **uma vida** e o
  buraco recomeça do tee.
- São **8 buracos** próprios em sequência (par 3 ou
  4), com rios, bunkers e fileiras de árvores.
- **Nível (A):** buraco inicial 1/3/5, limite de
  par+5/par+4/par+3 tacadas e tempo de 120/90/60
  segundos (fácil/normal/difícil). No difícil há
  **vento lateral** que deriva a bola 1 casa em
  tacada de força 3 ou mais, indicado no painel.
- **Cota:** 3 buracos (padrão) ou 5. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a
  cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado,
  pois é o “baixo” do joystick 1.
- O placar mostra pontos, buracos/cota e vidas; o
  painel mostra buraco, par, tempo, tacadas/limite,
  força e vento.

## Adaptações declaradas

- O campo 14×9 visto de cima, os 8 buracos, a mira
  em 8 direções com marcador, a força de 1 a 6
  casas, as penalidades de água/fora, o limite de
  areia, o vento do nível difícil, o limite de
  tacadas, o tempo por buraco, os níveis, as vidas,
  a cota de 3/5 buracos, os pontos e os bônus são
  acréscimos do padrão da frente para partida solo
  curta, recriados do título e da descrição pública
  do type-in, sem copiar listagem nem desenho.
- Na SG6 a tela vai em blocos (fairway verde, árvore
  e buraco vermelhos, areia e green amarelos, água
  azul, mira azul) e o placar também em blocos.
- Textos em português, sem acentos, como no padrão
  da frente.

## Versões e fitas

O mesmo fonte C (`src/netherwallop-golf-course.c`)
gera três versões, cada uma com fita gaming/TLOAD e
reserva BASIC (LOAD+RUN): 6 builds, 12 fitas
WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `netherwallop-golf-course.wav` / `netherwallop-golf-course.cas` | `netherwallop-golf-course-basic.wav` / `netherwallop-golf-course-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `netherwallop-golf-course-mono.wav` / `netherwallop-golf-course-mono.cas` | `netherwallop-golf-course-mono-basic.wav` / `netherwallop-golf-course-mono-basic.cas` |
| SG6 em blocos | `netherwallop-golf-course-sg6.wav` / `netherwallop-golf-course-sg6.cas` | `netherwallop-golf-course-sg6-basic.wav` / `netherwallop-golf-course-sg6-basic.cas` |

Na CG6, campo verde sobre fundo azul, areia e green
amarelos, árvores e bandeira vermelhas, rio azul.
Na RG6, o mesmo campo em preto sobre branco. Na
SG6, a tela em blocos sobre fundo preto, com o
placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway,
  `-Cz--audio -Cz--fast`; modo de jogo (gaming
  mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas do
  campo são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `netherwallop-golf-course` | `$3839` |
| `netherwallop-golf-course-basic` | `$3A17` |
| `netherwallop-golf-course-mono` | `$388D` |
| `netherwallop-golf-course-mono-basic` | `$3A6B` |
| `netherwallop-golf-course-sg6` | `$386D` |
| `netherwallop-golf-course-sg6-basic` | `$3A4B` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto
  que lê terreno, bola, mira e vento da memória e
  planeja as tacadas por busca (Dijkstra por
  tacadas) — penalidade de fora proposital, cota de
  3 buracos pelo teclado com vida extra na metade,
  pausa, cota 5, buraco pelo joystick 1 e derrota
  por limite de tacadas:
  - CG6: **86/86**;
  - RG6: **87/87** (checagem extra preto sobre
    branco);
  - SG6: **86/86**.

## Ressalvas

- O smoke prova comportamento e desenho em
  simulação Z80; não prova carga de fita, som,
  teclado/joystick físicos nem temporização em
  hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e
  blocos célula a célula, e o placar vai em blocos.
  O EMU1000 não renderiza SG6; para essa versão,
  use o MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode
  ser necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
