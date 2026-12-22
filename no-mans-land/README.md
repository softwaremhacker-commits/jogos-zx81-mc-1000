# No Man's Land — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 379 da frente ZX 81 - MC 1000. Você comanda um
navio de patrulha em terra de ninguém: o inimigo está atrás
de você. Mova-se pela arena, vire a proa para o rumo do tiro
e afunde o alvo de cada patrulha antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"The Blacksmith and
the Rat"** (conto/fábula). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só o conto. Pela regra
de troca da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **No Man's Land**, de **Mark Emery**, type-in **ZX81**;
- publicado na ***ZX Computing***, **junho/julho de 1983**,
  **p. 114**;
- o sumário da edição confere: "você está num navio de
  patrulha em terra de ninguém, e o inimigo está atrás de
  você", com BASIC e código de máquina combinados; o índice
  de type-ins da revista marca o programa como jogo para
  ZX81 (`[G/1/D]`).

Anti-duplicado: slug `no-mans-land`, título e fonte
(revista + edição + página) foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo as
variantes com/sem hífen e tudo junto — livres (**No Man's
Land** como editora de *Snake Kink* e *Daytona*, já
convertidos, é outro uso do nome, não este jogo). Candidatos
descartados na conferência: **Cover the Box** (é o *Shut the
Box* já convertido), **Maths Maze** (variante do *Math Maze*
já convertido), **Money Grabber** (variante de
*Moneygrabber*/*Money Grabba*), **Muncher 2** e **Horserace**
(variante de *Horse Race*). A pasta reservada
`cogitado-blacksmith-rat/` foi renomeada para `no-mans-land/`
só após confirmar que o destino não existia; os irmãos da
sequência 379 reivindicaram `drawing-pictures` e
`number-base-conversion`, não este substituto.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública da edição, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 patrulhas), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo joystick
  1 também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P** move para esquerda/direita, **A/Z** para
  cima/baixo; a última direção vira a **proa** do navio.
  **M** (ou fogo) atira no rumo da proa. No joystick 1, as
  direções e o fogo fazem o mesmo.
- Arena de 20×10 com margem e **rochas** que bloqueiam o
  navio e o tiro — inimigo atrás de rocha não é atingido, e
  ele contorna a rocha atrás de você.
- **Alvo da patrulha:** afundar **3/4/5** inimigos conforme
  o nível (fácil/normal/difícil), com **2/3/4** inimigos por
  vez perseguindo você. Cada afundamento vale **100 pontos**
  e deixa uma **boia** que vale **+50 pontos e +5 segundos**
  ao passar por ela.
- No **normal e no difícil** o inimigo alinhado também
  **atira**. Ser abalroado, ser atingido ou deixar o tempo
  (**90/60/45 segundos** conforme o nível) esgotar custa uma
  vida.
- Fechar a patrulha vale **200 pontos + 5 por segundo
  restante**. São **3 vidas**; na metade da cota ganha-se uma
  vida extra. Cumprir a cota dá bônus de **300 mais 100 por
  vida restante**.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  "baixo" do joystick 1.
- O placar mostra pontos, patrulhas/cota e vidas; as linhas
  de informação mostram a patrulha e quantos faltam afundar
  (`PATRULHA 1 F3`) e o tempo restante (`TEMPO 89`).

## Adaptações declaradas

- Do original vêm o navio de patrulha em terra de ninguém e
  o inimigo atrás do jogador. Arena com rochas e margem,
  proa nas quatro direções, tiro, perseguição com contorno
  de rocha, tiro inimigo no normal/difícil, boia, alvo por
  patrulha, tempo, cota de 6/10 patrulhas, níveis, vidas,
  pontos e bônus são acréscimos do padrão da frente para
  partida solo curta.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/no-mans-land.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `no-mans-land.wav` / `no-mans-land.cas` | `no-mans-land-basic.wav` / `no-mans-land-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `no-mans-land-mono.wav` / `no-mans-land-mono.cas` | `no-mans-land-mono-basic.wav` / `no-mans-land-mono-basic.cas` |
| SG6 em blocos | `no-mans-land-sg6.wav` / `no-mans-land-sg6.cas` | `no-mans-land-sg6-basic.wav` / `no-mans-land-sg6-basic.cas` |

Na CG6, mar azul, patrulha, ondas e textos amarelos,
inimigos vermelhos, rochas e margem verdes. Na RG6, desenhos
pretos sobre fundo branco. Na SG6, os mesmos elementos em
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
| `no-mans-land` | `$3D81` |
| `no-mans-land-basic` | `$3F5F` |
| `no-mans-land-mono` | `$3D1F` |
| `no-mans-land-mono-basic` | `$3EFD` |
| `no-mans-land-sg6` | `$3D5C` |
| `no-mans-land-sg6-basic` | `$3F3A` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  posição, proa e inimigos, mantém distância, alinha na
  linha/coluna com linha de tiro livre de rochas e atira —
  fecha a cota de 6 patrulhas pelo teclado e uma patrulha
  pelo joystick 1, além de movimento nas quatro direções,
  Q inerte, pausa, cota 10 e derrota por abalroamento/tempo:
  - CG6: **80/80**;
  - RG6: **81/81** (checagem extra preto sobre branco);
  - SG6: **80/80**.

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
