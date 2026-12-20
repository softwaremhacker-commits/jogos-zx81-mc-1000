# Dodge City — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 300 da frente ZX 81 - MC 1000. No topo da rua
de Dodge City, guie o cavalo desviando dos barris e
carroções que sobem rumo a você, laçando barril quando
não der para sair da frente.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Camel and
the Elephant”** (fábula de Esopo). Não foi localizada
edição ZX81/TS1000 confirmada desse título — só a
fábula. Pela regra de troca da frente, ele foi
substituído por uma listagem ZX81 confirmada ainda não
convertida:

- **Dodge City**, listagem ZX81 de **Tim Hartnell**;
- livro ***Getting Acquainted With Your ZX81***
  (Creative Computing Press, 1982; copyright UK 1981),
  página **109**, na seção de jogos extras de 1K;
- o corpo da edição confere a mecânica: com as teclas
  **1 e 4**, desviar dos obstáculos pretos que se movem
  tela acima rumo ao jogador, com placar de distância.

Anti-duplicado: slug `dodge-city`, título e fonte
livro+página foram conferidos no catálogo, em `repo/` e
em todas as pastas `sequencia-*/`, incluindo variantes
com e sem hífen — livres. Dodge-it, Dodger, Dodgems,
Dodgem Chomp e Star Dodge são outros jogos, já
convertidos. Candidato descartado: Zombies, do mesmo
livro (p. 55), já convertido em outra edição. A pasta
reservada `the-camel-and-the-elephant/` foi renomeada
para `dodge-city/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (2 ou 3 travessias),
  **H** abre a ajuda e **ENTER** começa no teclado.
  Começar pelo joystick 1 também é possível — quem
  começa escolhe o controle, sem misturar.
- **O/P** desvia o cavalo para os lados (segurar
  repete), **A/Z** ajusta o galope (0, 1 ou 2) e **M**
  (ou fogo) joga o **laço**: quebra o barril mais perto
  abaixo, na mesma coluna, gastando **3 de fôlego**.
  Carroção não quebra — desvie dele. No joystick 1, as
  direções e o fogo fazem o mesmo.
- **Barris e carroções sobem a rua** rumo ao cavaleiro,
  como no original. Obstáculo que passa vale pontos;
  colisão custa uma vida. **Cantil** que sobe na sua
  coluna devolve **+12 de fôlego**.
- O **fôlego** drena com a distância; zerar também
  custa uma vida. Galope alto rola a rua mais depressa
  e rende mais por desvio.
- **Travessia:** distância de **30/42/54** passos
  conforme o nível. **Cota:** 2 travessias (padrão) ou
  3. São 3 vidas; na metade da cota ganha-se uma vida
  extra. Cumprir a cota dá bônus de 300 mais 100 por
  vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado, pois
  é o “baixo” do joystick 1.
- O placar mostra pontos, travessias/cota e vidas; as
  linhas de informação mostram rua e distância
  (`RUA1 DIST 10/30`) e fôlego/galope
  (`FOLEGO 52 GAL 1`).

## Adaptações declaradas

- Os obstáculos pretos do original viraram **barris**
  (quebráveis no laço) e **carroções** (inquebráveis);
  entraram o cavaleiro a cavalo no topo da rua, o
  cantil, o fôlego, o galope ajustável, níveis, cota de
  travessias, vidas, pontos e bônus — acréscimos do
  padrão da frente para partida solo curta. Do original
  vêm o desvio lateral e os obstáculos subindo a tela
  rumo ao jogador, com distância como medida.
- Controles do MC-1000 (O/P, A/Z, M ou joystick 1) no
  lugar das teclas 1 e 4 do original.
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/dodge-city.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `dodge-city.wav` / `dodge-city.cas` | `dodge-city-basic.wav` / `dodge-city-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `dodge-city-mono.wav` / `dodge-city-mono.cas` | `dodge-city-mono-basic.wav` / `dodge-city-mono-basic.cas` |
| SG6 em blocos | `dodge-city-sg6.wav` / `dodge-city-sg6.cas` | `dodge-city-sg6-basic.wav` / `dodge-city-sg6-basic.cas` |

Na CG6, rua de areia amarela, cercas e poeira verdes,
barris e cavalo vermelhos, cavaleiro, cantis e
carroções azuis. Na RG6, desenhos pretos sobre fundo
branco. Na SG6, os mesmos elementos em blocos sobre
fundo preto, com o placar também em blocos.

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
| `dodge-city` | `$37E5` |
| `dodge-city-basic` | `$39C3` |
| `dodge-city-mono` | `$378C` |
| `dodge-city-mono-basic` | `$396A` |
| `dodge-city-sg6` | `$369F` |
| `dodge-city-sg6-basic` | `$387D` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  lê as entidades, desvia dos obstáculos que sobem e
  busca o cantil — fecha a cota de 2 travessias pelo
  teclado e uma travessia pelo joystick 1, além de
  laço, galope, pausa, cota 3 e derrota por colisões:
  - CG6: **86/86**;
  - RG6: **87/87** (checagem extra preto sobre branco);
  - SG6: **86/86**.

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
- Nada foi publicado no GitHub e nada foi tocado em
  catálogo, `repo/` ou anexos — só esta pasta, completa
  com 40 itens.
