# Ecological Chain — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 307 da frente ZX 81 - MC 1000. Monte a fila dos
bichos sem vizinho que coma vizinho: cães longe de gatos,
gatos longe de pássaros, pássaros longe de minhocas — e
nenhum igual encostado no outro.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Kite and the
Pigeons”** (fábula). Não foi localizada edição ZX81/TS1000
confirmada desse título — só a fábula. Pela regra de troca
da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Ecological Chain**, de **Ian Stewart e Robin Jones**,
  type-in **ZX81**;
- livro ***Computer Puzzles for Spectrum & ZX81***
  (**Shiva Publishing, 1982**), capítulo **12**, página
  **33**;
- o corpo da edição confere a mecânica: são três cães,
  três gatos, três pássaros e três minhocas para arranjar
  numa fila de modo que nenhum cão fique ao lado de um
  gato, nenhum gato ao lado de um pássaro, nenhum pássaro
  ao lado de uma minhoca e nenhum par de iguais fique
  junto; no original escolhe-se cada criatura pela inicial
  e o programa avisa o movimento ilegal ou o bicho comido.

Anti-duplicado: slug `ecological-chain`, título e fonte
livro+capítulo+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia `ecologicalchain` e `ecological chain`
— livres. Candidatos descartados da mesma sequência:
Rooks Rampant (capítulo 9) e Shy Ladies (capítulo 10), já
reservados por outros conversores da sequência 307. A
pasta reservada `the-kite-and-the-pigeons/` foi renomeada
para `ecological-chain/` só após confirmar que o destino
não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir da descrição pública, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 filas), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P** escolhe a espécie nos cercados (**C** cão,
  **G** gato, **P** pássaro, **M** minhoca — os pontos sob
  a letra são os que restam) e **M** (ou fogo) põe o
  próximo animal da fila. **A/Z** (ou cima/baixo no
  joystick) devolve o último animal ao cercado. No
  joystick 1, esquerda/direita e fogo fazem o mesmo.
- Vizinhos válidos são só os afastados na cadeia:
  **cão–pássaro**, **cão–minhoca** e **gato–minhoca**.
  Pôr vizinho proibido, espécie esgotada ou repetir o
  começo da fila anterior é **recusado sem gastar toque**
  (“VAI COMER!”, “ACABOU ESSE!”, “COMECE OUTRO!”). Pôr e
  devolver contam um toque cada.
- O nível muda quantos há de cada espécie e o limite de
  toques: **fácil 2 de cada, fila de 8, 18 toques**;
  **normal 3 de cada, fila de 12** (o original), **28
  toques**; **difícil 4 de cada, fila de 16, 38 toques**.
  Da segunda fila em diante, a fila tem de começar por
  espécie diferente da que começou a anterior. Estourar o
  limite de toques custa uma vida e recomeça a fila.
- Animal novo no recorde de comprimento da fila vale
  **10 pontos**. Completar a fila vale **300 pontos**,
  mais **5 por toque** que sobrou do limite.
- **Cota:** 2 filas (padrão) ou 3. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, filas/cota e vidas; as linhas
  de informação mostram o tamanho da fila, a espécie
  escolhida e quantos restam dela, e toques/limite.

## Adaptações declaradas

- Cursor O/P nos cercados com M/fogo pondo o animal e
  A/Z devolvendo o último é o padrão de controle da
  frente; o original escolhe pela inicial digitada e
  encerra no bicho comido — aqui o vizinho proibido é
  recusado sem gastar toque, para a partida continuar.
- Níveis com 2/3/4 de cada espécie, limite de toques,
  começo diferente da fila anterior, cota de filas,
  vidas, pontos e bônus são acréscimos do padrão da
  frente para partida solo curta. Do original vêm as
  quatro espécies, as quantidades iguais, a fila e as
  quatro proibições de vizinhança.
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/ecological-chain.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `ecological-chain.wav` / `ecological-chain.cas` | `ecological-chain-basic.wav` / `ecological-chain-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `ecological-chain-mono.wav` / `ecological-chain-mono.cas` | `ecological-chain-mono-basic.wav` / `ecological-chain-mono-basic.cas` |
| SG6 em blocos | `ecological-chain-sg6.wav` / `ecological-chain-sg6.cas` | `ecological-chain-sg6-basic.wav` / `ecological-chain-sg6-basic.cas` |

Na CG6, fundo azul, cercados e casas da fila vermelhos
(cão e minhoca), amarelos (gato) e verdes (pássaro), com
a letra inicial de cada espécie. Na RG6, desenhos pretos
sobre fundo branco. Na SG6, os mesmos elementos em blocos
sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: ao pôr ou devolver um animal, só a
  casa da fila e o cercado da espécie são redesenhados.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `ecological-chain` | `$2C6B` |
| `ecological-chain-basic` | `$2E49` |
| `ecological-chain-mono` | `$2C6B` |
| `ecological-chain-mono-basic` | `$2E49` |
| `ecological-chain-sg6` | `$2D3D` |
| `ecological-chain-sg6-basic` | `$2F1B` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  monta uma fila válida conhecida (gato–minhoca alternando,
  depois cão–pássaro; na segunda fila, começando por outra
  espécie) — fecha a cota de 2 filas pelo teclado e uma
  fila de 12 pelo joystick 1 no normal, além de vizinho
  proibido recusado, devolver animal, cursor inválido na
  borda, pausa, cota 3 e derrota estourando o limite de
  toques:
  - CG6: **99/99**;
  - RG6: **100/100** (checagem extra preto sobre branco);
  - SG6: **99/99**.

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
