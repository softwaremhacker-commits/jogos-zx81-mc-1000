# Worms — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 545 da frente ZX 81 - MC 1000. Duelo de rastros:
você é a minhoca `+`, a CPU é a `*`, as duas andam sem
parar deixando rastro — quem bate na borda ou em qualquer
rastro perde a rodada.

## Origem e troca declarada

O cogitado reservado da sequência era **“Hebomen Apprentice
Rat”**. Não foi localizada edição ZX81/TS1000 confirmada
desse título nas buscas. Pela regra de troca da frente, ele
foi substituído por um type-in ZX81 confirmado ainda não
convertido:

- **Worms**, type-in **ZX81** de **Gary Nugent**;
- revista ***ZX Computing***, edição de
  **dezembro de 1983/janeiro de 1984**, página **167**;
- o corpo da edição confere a mecânica: jogo para dois
  jogadores em código de máquina (16K), tela cheia 32×24 com
  borda preta, uma minhoca feita de caracteres `+` e a outra
  de `*`, crescendo ao andar; morre quem bate na parede, no
  rastro do oponente, no próprio rastro ou volta sobre si,
  com placar na tela para os dois.

Anti-duplicado: slug `worms`, título, variantes de grafia
com e sem hífen e fonte revista+edição+página foram
conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/` — livres. Candidatos descartados por já
convertidos ou serem variantes: Giant Worms (outro jogo,
Sinclair Programs, julho de 1983), ZX Mission (= Mission,
ZX Computing, outubro/novembro de 1983, p. 126), Rat Race,
Dodgem Chomp, Enemy Satellites, On Target, Apple Catcher,
Mousetrap e Unvader. A pasta reservada
`cogitado-hebomen-apprentice-rat/` foi renomeada para
`worms/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (3 ou 5 vitórias), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P/A/Z** (ou as direções do joystick 1) guia a minhoca
  `+`; ela anda sozinha, um passo de cada vez, e o rastro
  fica. **M** (ou fogo) acelera o passo enquanto segurado.
- Bater na borda da arena 20×10 ou em qualquer rastro (`+`
  ou `*`, inclusive voltar sobre si) custa uma vida. Se a
  CPU `*` bater primeiro, você vence a rodada: **150 pontos
  mais o comprimento** da sua minhoca. Cada passo vale 2
  pontos (3 no turbo). Cabeças se cruzando ou chegando à
  mesma casa é **empate**: a rodada repete sem perder vida.
- A CPU foge de becos medindo o espaço livre à frente:
  no fácil ela é distraída e lenta, no difícil é rápida e
  enxerga longe — e evita encostar na sua cabeça.
- **Cota:** 3 vitórias (padrão) ou 5. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, vitórias/cota e vidas; as linhas
  de informação mostram os comprimentos (`VOCE+18 CPU*18`) e
  rodada/passos (`ROD 1 PASSOS 16`).

## Adaptações declaradas

- O original é para **dois jogadores** (teclas W/A/S/Z contra
  O/K/L/.); aqui é **solo contra a CPU**, com os controles do
  padrão da frente (O/P/A/Z, M ou joystick 1).
- A arena 32×24 do original virou **20×10** com borda
  desenhada, no formato de cena do conjunto; os rastros `+`
  e `*` e a morte por parede/rastro/volta sobre si vêm do
  original.
- Cota de 3/5 vitórias, níveis, turbo no M/fogo, empate de
  cabeças repetindo a rodada, vidas, pontos e bônus são
  acréscimos do padrão da frente para partida solo curta.
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/worms.c`) gera três versões, cada uma
com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds,
12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `worms.wav` / `worms.cas` | `worms-basic.wav` / `worms-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `worms-mono.wav` / `worms-mono.cas` | `worms-mono-basic.wav` / `worms-mono-basic.cas` |
| SG6 em blocos | `worms-sg6.wav` / `worms-sg6.cas` | `worms-sg6-basic.wav` / `worms-sg6-basic.cas` |

Na CG6, arena azul, sua minhoca e borda amarelas, CPU
vermelha, textos amarelos/vermelhos. Na RG6, desenhos
pretos sobre fundo branco. Na SG6, os mesmos elementos em
blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as células alteradas da arena
  20×10 são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `worms` | `$31EA` |
| `worms-basic` | `$33C8` |
| `worms-mono` | `$31CD` |
| `worms-mono-basic` | `$33AB` |
| `worms-sg6` | `$323A` |
| `worms-sg6-basic` | `$3418` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a
  grade e guia a minhoca pelo maior espaço livre e território
  (fugindo de empate de cabeças) — fecha a cota de 3 vitórias
  pelo teclado e vence uma rodada pelo joystick 1, além de
  Q inerte, turbo, pausa, cota 5 e derrota batendo na borda:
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
