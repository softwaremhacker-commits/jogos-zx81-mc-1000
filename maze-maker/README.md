# Maze Maker — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 437 da frente ZX 81 - MC 1000. Um labirinto
aleatório novo a cada rodada: entre pelo topo, ache a
saída na base antes de o tempo acabar e, se der, pegue
os tesouros pelo caminho.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Swimmers
Apprentice and the Rat”**. Não foi localizada edição
ZX81/TS1000 confirmada desse título. Pela regra de troca
da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Maze Maker**, type-in **ZX81 16K** de **J D Webster**,
  de Wetherby, West Yorkshire;
- revista ***Sinclair Programs***, edição de **julho de
  1983**, página **50**;
- o corpo da edição confere a mecânica: ao rodar, o
  programa produz um labirinto aleatório, com uma rota
  possível de A$(2,15) até o fundo da tela; a rotina
  poderia ser somada a muitos jogos e levava dois
  minutos para gerar o labirinto.

Anti-duplicado: slug `maze-maker`, título e fonte
revista+ano+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com hífen, com espaço e tudo junto
(`mazemaker`) — livres. A pasta reservada
`cogitado-swimmers-apprentice-rat/` foi renomeada para
`maze-maker/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (4 ou 6 saídas), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P** anda para a esquerda/direita e **A/Z** para
  cima/baixo — ou as direções do joystick 1. **M** (ou
  fogo) põe ou tira uma marca no chão, para não se
  perder nos cruzamentos.
- O jogador entra pelo topo, na coluna central, e a
  **saída fica na base**, em coluna sorteada. A rota
  sempre existe. Cada passo vale 1 ponto.
- **3 tesouros** por labirinto, **+50** cada um. Sair
  vale **+200** mais **2 por segundo** restante.
- **Tempo por nível:** fácil 90 s, normal 60 s, difícil
  40 s. O nível também muda os atalhos abertos nas
  paredes: 25 no fácil, 15 no normal, 8 no difícil.
  Estourar o tempo custa uma vida.
- **Cota:** 4 saídas (padrão) ou 6. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, saídas/cota e vidas; as linhas
  de informação mostram o labirinto e o tempo
  (`LABIRINTO 1 T90`) e tesouros e passos
  (`TESOURO 0/3 P2`).

## Adaptações declaradas

- O original só gerava o labirinto, em dois minutos, como
  rotina para outros jogos. Aqui a geração é instantânea
  (salas ligadas por árvore geradora aleatória, com
  atalhos conforme o nível) e virou o jogo: jogador,
  saída na base, tesouros, marca de caminho, tempo,
  níveis, vidas, cota, pontos e bônus são acréscimos do
  padrão da frente para partida solo curta. Do original
  vêm o labirinto aleatório novo a cada rodada e a rota
  garantida do topo até o fundo da tela.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/maze-maker.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `maze-maker.wav` / `maze-maker.cas` | `maze-maker-basic.wav` / `maze-maker-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `maze-maker-mono.wav` / `maze-maker-mono.cas` | `maze-maker-mono-basic.wav` / `maze-maker-mono-basic.cas` |
| SG6 em blocos | `maze-maker-sg6.wav` / `maze-maker-sg6.cas` | `maze-maker-sg6-basic.wav` / `maze-maker-sg6-basic.cas` |

Na CG6, paredes vermelhas sobre fundo azul, jogador e
tesouros amarelos, entrada e saída verdes. Na RG6,
desenhos pretos sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar
também em blocos.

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
| `maze-maker` | `$3723` |
| `maze-maker-basic` | `$3901` |
| `maze-maker-mono` | `$36F4` |
| `maze-maker-mono-basic` | `$38D2` |
| `maze-maker-sg6` | `$373F` |
| `maze-maker-sg6-basic` | `$391D` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  lê a grade, traça a rota por busca em largura e sai do
  labirinto passo a passo — fecha a cota de 4 saídas pelo
  teclado e uma saída pelo joystick 1, além de marca de
  caminho, pausa, cota 6 e derrota por tempo esgotado:
  - CG6: **83/83**;
  - RG6: **84/84** (checagem extra preto sobre branco);
  - SG6: **83/83**.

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
