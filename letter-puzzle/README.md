# Letter Puzzle — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 371 da frente ZX 81 - MC 1000. Sobre a mesa
de cartas, as letras de uma palavra chegam
embaralhadas em fichas coloridas: desembaralhe e
escolha o cartão com a palavra certa antes que o
relógio acabe — e sem deixar o vento roubar seu
tempo.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Lion and
the Rat”** (fábula). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula de
La Fontaine/Esopo. Pela regra de troca da frente, ele
foi substituído por um type-in ZX81 confirmado ainda
não convertido:

- **Letter Puzzle**, de **Joao Campos**, type-in ZX81;
- revista ***ZX Computing***, edição de
  **fevereiro/março de 1986**, página **118**;
- o sumário de type-ins da revista marca o programa
  como jogo ZX81 em BASIC (código de computador “1”,
  distinto de Spectrum/ZX80 na mesma lista). A
  Alphanumerics da p. 116 da mesma edição já foi
  convertida e é outro jogo.

Anti-duplicado: slug `letter-puzzle`, título, variantes
(`letterpuzzle`, `letter-puzzles`, com/sem hífen) e
fonte revista+edição+página foram conferidos no
catálogo, em `repo/` e em todas as pastas
`sequencia-*/` — livres. A pasta reservada
`cogitado-lion-rat/` foi renomeada para
`letter-puzzle/` só após confirmar que o destino não
existia e que nenhum outro conversor da sequência 371
reivindicava o mesmo substituto.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (6 ou 10 palavras),
  **H** abre a ajuda e **ENTER** começa no teclado.
  Começar pelo joystick 1 também é possível — quem
  começa escolhe o controle, sem misturar.
- As letras embaralhadas aparecem em fichas sobre a
  mesa e também na linha `LETRAS ...`, com a categoria
  (`CAT ANIMAL`, por exemplo) e o tempo ao lado.
  **O/P** e **A/Z** movem o cursor entre os 4 cartões
  de palavra (os errados trocam ou giram letras da
  certa) e **M** (ou fogo) confirma. No joystick 1, as
  direções e o fogo fazem o mesmo. O cartão do cursor
  fica vermelho e sublinhado.
- São **2 tentativas** por palavra: cartão errado vira
  `X` e rouba 5 s; o segundo erro rasga a carta e custa
  uma vida. Acerto vale 50 pontos, mais 25 por nível,
  mais os segundos restantes. Tempo esgotado também
  custa uma vida. O **vento** cruza o topo da cena de
  tempos em tempos e rouba mais 5 s; um passarinho
  oscila acima das fichas.
- **Níveis:** fácil, palavra de 5 letras com dica de
  categoria e 40 s; normal, 6 letras com categoria e
  35 s; difícil, 7 letras sem dica (`SEM DICA`) e 25 s.
  As palavras são em português, sem acentos (ZEBRA,
  CAVALO, MORANGO etc.).
- **Cota:** 6 palavras desembaralhadas (padrão) ou 10.
  São 3 vidas; na metade da cota ganha-se uma vida
  extra. Cumprir a cota dá bônus de 300 mais 100 por
  vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado, pois
  é o “baixo” do joystick 1.
- O placar mostra pontos, palavras/cota e vidas; as
  linhas de informação mostram as letras, a categoria
  e o tempo.

## Adaptações declaradas

- Do original vêm o título, o autor e a fonte. A mesa
  de cartas com fichas e cartões de palavra, as
  palavras em português por categoria, as 2 tentativas,
  o erro e o vento roubando 5 s, os níveis por tamanho
  de palavra e tempo, vidas, pontos e cota de 6/10
  palavras são acréscimos do padrão da frente para
  partida solo curta.
- Controles do MC-1000 (O/P, A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/letter-puzzle.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva
BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com
`.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `letter-puzzle.wav` / `letter-puzzle.cas` | `letter-puzzle-basic.wav` / `letter-puzzle-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `letter-puzzle-mono.wav` / `letter-puzzle-mono.cas` | `letter-puzzle-mono-basic.wav` / `letter-puzzle-mono-basic.cas` |
| SG6 em blocos | `letter-puzzle-sg6.wav` / `letter-puzzle-sg6.cas` | `letter-puzzle-sg6-basic.wav` / `letter-puzzle-sg6-basic.cas` |

Na CG6, fundo azul de mesa de cartas, fichas vermelhas
e verdes com letras amarelas, envelope e mesa verdes e
destaques em vermelho. Na RG6, desenhos pretos sobre
fundo branco, com as letras das fichas em branco sobre
o bloco preto. Na SG6, os mesmos elementos em blocos
sobre fundo preto, com o placar também em blocos.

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
| `letter-puzzle` | `$3D3B` |
| `letter-puzzle-basic` | `$3F19` |
| `letter-puzzle-mono` | `$3CEA` |
| `letter-puzzle-mono-basic` | `$3EC8` |
| `letter-puzzle-sg6` | `$3C7F` |
| `letter-puzzle-sg6-basic` | `$3E5D` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  lê o cartão certo, desembaralha 6 palavras pelo
  teclado e acerta pelo joystick 1, além de cartão
  errado roubando 5 s, vento roubando 5 s, tempo
  esgotado, pausa, cota 10, nível difícil e derrota:
  - CG6: **103/103**;
  - RG6: **104/104** (checagem extra preto sobre
    branco);
  - SG6: **103/103**.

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
