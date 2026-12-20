# Mirror, Mirror — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 300 da frente ZX 81 - MC 1000. Um número de
cinco dígitos aparece no espelho mágico, some, e você
precisa lembrar dele entre quatro cartões — enquanto o
brilho cruza o vidro e a névoa atravessa a sanefa para
roubar seu tempo.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Crane and
the Peacock”** (fábula de Esopo). Não foi localizada
edição ZX81/TS1000 confirmada desse título — só a fábula
(a variante “The Peacock and the Crane” também já rendeu
troca declarada nesta frente). Pela regra de troca da
frente, ele foi substituído por um clássico ZX81
confirmado ainda não convertido:

- **Mirror, Mirror**, listagem ZX81 de **Tim Hartnell**
  em ***Getting Acquainted With Your ZX81*** (Creative
  Computing Press, **1982**), **pp. 71–72**;
- o corpo do livro confere a mecânica: programa de 1K,
  parente do Echo Chamber, que apresenta uma **série de
  números de cinco dígitos** para memorizar; o **tempo de
  vista encolhe** a cada rodada e o **descanso entre
  rodadas também encolhe**, com palavras piscando na tela
  durante a espera; a nota é **sete vezes o número de
  acertos**. Há ainda uma versão longa de dez tentativas.

Anti-duplicado: slug `mirror-mirror`, título e fonte
foram conferidos no catálogo, em `repo/` e em todas as
pastas `sequencia-*/`, incluindo variantes com e sem
hífen — livres. É distinto do **Echo Chamber** (do mesmo
autor, já convertido na sequência 293), do qual o próprio
livro o diferencia. A pasta reservada
`the-crane-and-the-peacock/` foi renomeada para
`mirror-mirror/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir da descrição pública do
livro, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 números), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- Cada rodada mostra **“LEMBRE nnnnn”** por alguns segundos
  diante do espelho oval, com cortinas, velas e o brilho
  cruzando o vidro. Depois o número some (“QUAL O
  NUMERO?”) e surgem **quatro cartões**: o certo e três
  vizinhos. **O/P** e **A/Z** movem o cursor entre os
  cartões e **M** (ou fogo) confirma. No joystick 1, as
  direções e o fogo fazem o mesmo.
- O nível muda os vizinhos e o relógio: **fácil** muda o
  início do número (30 s para responder), **normal** muda
  o meio (25 s) e **difícil** muda o fim ou transpõe os
  dois últimos dígitos (20 s, centro do espelho piscando).
- A **vista encolhe a cada rodada** e o **descanso entre
  rodadas também**, com “AGUARDE.../ESPELHO...” piscando —
  os dois apertos do original.
- A **nota** é sete vezes os acertos, como no original, e
  aparece no placar (`OLHAR T25 N14`) e no fim da partida.
  O título sobe com os acertos — **OLHAR, MEMORIA,
  ESPELHO, CRISTAL**.
- Acertar vale **50 + 25 por nível + segundos restantes**;
  errar ou deixar o tempo acabar custa uma vida e mostra o
  número certo (“ERA …”).
- A **névoa** cruza a sanefa de tempos em tempos (aviso
  “NEVOA VEM!”); se atravessar antes da sua resposta, rouba
  **5 s** do relógio.
- **Cota:** 6 números (padrão) ou 10, como as dez
  tentativas da versão longa do livro. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas, o número a
  lembrar ou a pergunta, e título, tempo e nota.

## Adaptações declaradas

- Do original vêm a série de números de cinco dígitos, a
  vista que encolhe, o descanso que encolhe com palavras
  piscando e a nota de sete vezes os acertos. Aqui a
  resposta é por cartões em vez de digitada, e os
  distratores seguem o nível (início/meio/fim).
- O espelho oval com moldura, cortinas, velas,
  penteadeira, brilho e a névoa que rouba tempo, o relógio
  por rodada, pontos, vidas, cota e bônus são acréscimos
  do padrão da frente. Desenhos próprios.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/mirror-mirror.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada
build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `mirror-mirror.wav` / `mirror-mirror.cas` | `mirror-mirror-basic.wav` / `mirror-mirror-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `mirror-mirror-mono.wav` / `mirror-mirror-mono.cas` | `mirror-mirror-mono-basic.wav` / `mirror-mirror-mono-basic.cas` |
| SG6 em blocos | `mirror-mirror-sg6.wav` / `mirror-mirror-sg6.cas` | `mirror-mirror-sg6-basic.wav` / `mirror-mirror-sg6-basic.cas` |

Na CG6, salão azul, moldura e cartões amarelos, vidro e
penteadeira verdes, cortinas e centro do espelho
vermelhos. Na RG6, desenhos pretos sobre fundo branco.
Na SG6, os mesmos elementos em blocos sobre fundo preto,
com o placar também em blocos e os cartões em fonte de
blocos 3×5.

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
| `mirror-mirror` | `$3798` |
| `mirror-mirror-basic` | `$3976` |
| `mirror-mirror-mono` | `$372D` |
| `mirror-mirror-mono-basic` | `$390B` |
| `mirror-mirror-sg6` | `$377F` |
| `mirror-mirror-sg6-basic` | `$395D` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor/cartão certo, espera a vista do número e a névoa
  cruzar e roubar tempo, acerta e erra de propósito, fecha
  a cota de 6 números pelo teclado, deixa o tempo esgotar,
  além de pausa, cota 10, nível difícil e derrota pelo
  joystick 1:
  - CG6: **100/100**;
  - RG6: **101/101** (checagem extra preto sobre branco);
  - SG6: **100/100**.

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
- Nada foi publicado no GitHub e nada foi tocado em
  catálogo, `repo/` ou anexos — só esta pasta, completa
  com 40 itens.
