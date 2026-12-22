# Maps and the ZX80/81 — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 563 da frente ZX 81 - MC 1000. Pôr mapas no ZX81
vira partida de cartografia: diante de uma tarefa de mapa ou
labirinto sorteada, escolhe-se, entre quatro cartões, a
resposta certa, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"Nyssamen Apprentice
Rat"** (série Apprentice Rat). Não foi localizada edição
ZX81/TS1000 confirmada desse título nas buscas — sem jogo ZX81
localizado com esse título. Pela regra de troca da frente, ele
foi substituído por um type-in ZX81 confirmado ainda não
convertido:

- **Maps and the ZX80/81**, de **Harry Doakes**, type-in
  **ZX80/ZX81/TS1000**, revista ***SYNC***, **vol. 2 nº 5**,
  **setembro/outubro de 1982**, **pp. 42-47**;
- o corpo da edição confere: o artigo examina maneiras de pôr
  mapas no ZX80 ou ZX81 e como a máquina pode gerar mapas
  complexos sozinha ("Rethinking maps and mazes", com contorno
  dos Estados Unidos) — não é Spectrum nem só ZX80.

Anti-duplicado: slug `maps-and-the-zx80-81`, título e fonte
revista+edição+página (SYNC, vol. 2 nº 5, set/out 1982,
pp. 42-47) foram conferidos nos três catálogos
(`CATALOGO-ZX81.md`, `catalogo-faixa-b.md`,
`catalogo-faixa-c.md`), em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes `maps`/`mapa` e as pastas
paralelas da sequência 563 — livres (Mini Map, Map of Great
Britain, Star Map e UK Map são outros jogos/fontes).
Candidatos descartados da mesma edição: Mouthful (já
convertido, pp. 85-87), Chase, Elimination, BOLEX, Arithmetic
Series Quiz, Degrees/Grads/Radians, Arithmetic with a Smile,
Block Transfers, How Many Blocks e List Learning with the
Sinclair (já convertidos) e House of Horrors (só ZX80 no
índice). A pasta reservada
`cogitado-nyssamen-apprentice-rat/` foi renomeada para
`maps-and-the-zx80-81/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil), **B**
  alterna a cota (6 ou 10 acertos), **H** abre a ajuda com as 7
  tarefas e **ENTER** começa no teclado. Começar pelo joystick
  1 também é possível — quem começa escolhe o controle, sem
  misturar.
- Cada rodada gira por uma das **7 tarefas**, em ciclo, com
  valores sorteados: **QUADRANTE?** (pino X/Y no mapa de
  centro 5/5: NE, NO, SE ou SO), **DISTANCIA?** (passos X+Y de
  A até B), **DIRECAO?** (alvo a partir do centro: NORTE, SUL,
  LESTE ou OESTE), **ESCALA KM?** (1 casa vale tantos km, rota
  de tantas casas), **ROTA FINAL?** (início X/Y mais o
  deslocamento), **SAIDAS?** (sala do labirinto com N/E/S/O,
  ponto é saída aberta e traço é parede) e **CASAS MAPA?**
  (largura vezes altura da grade).
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor `>`
  entre os **4 cartões** em 2×2, com a resposta embaralhada e
  distratores vizinhos da própria tarefa; **M** (ou fogo)
  confirma. Erro ou tempo esgotado custa uma vida, e a
  mensagem mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e difícil
  10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante e 10 por
  acerto da sequência. **Cota:** 6 acertos (padrão) ou 10. São
  3 vidas; na metade da cota ganha-se uma vida extra. Cumprir a
  cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o "baixo"
  do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha de
  informação mostra rodada, tempo e sequência (`ROD2 T19 SEQ1`).
  Coordenadas aparecem como `X/Y`, pois a fonte do jogo não tem
  o glifo da vírgula.

## Adaptações declaradas

- O original é um artigo sobre mapas e labirintos no ZX80/81;
  virou partida solo curta: 7 tarefas de cartografia sorteadas
  (quadrante, distância, direção, escala, rota, saídas e
  casas), com distratores vizinhos, níveis, tempo, vidas,
  cota, pontos e bônus do padrão da frente. Do original vêm o
  tema e o título.
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/maps-and-the-zx80-81.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de
cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `maps-and-the-zx80-81.wav` / `.cas` | `maps-and-the-zx80-81-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `maps-and-the-zx80-81-mono.wav` / `.cas` | `maps-and-the-zx80-81-mono-basic.wav` / `.cas` |
| SG6 em blocos | `maps-and-the-zx80-81-sg6.wav` / `.cas` | `maps-and-the-zx80-81-sg6-basic.wav` / `.cas` |

Na CG6, fundo verde, textos amarelos e destaques vermelhos. Na
RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar também em
blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (tarefa,
  cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `maps-and-the-zx80-81` | `$3BFD` |
| `maps-and-the-zx80-81-basic` | `$3DDB` |
| `maps-and-the-zx80-81-mono` | `$3C20` |
| `maps-and-the-zx80-81-mono-basic` | `$3DFE` |
| `maps-and-the-zx80-81-sg6` | `$3DA1` |
| `maps-and-the-zx80-81-sg6-basic` | `$3F7F` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a
  tarefa da memória, recalcula a resposta certa (quadrante,
  distância, direção, escala, rota, saídas, casas), confere
  cartões distintos e resposta única, move o cursor 2×2 nos
  quatro sentidos, confirma o certo até fechar a cota de 6 pelo
  teclado e um acerto pelo joystick 1, além de Q inerte, pausa,
  cota 10 e derrota por erros:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre branco);
  - SG6: **93/93**.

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
