# League Tables — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 316 da frente ZX 81 - MC 1000. Comande o time do
Pombo num campeonato de 8 times e 7 rodadas: leia o estilo
do rival, escolha a tática que o vence e feche a temporada
no topo da tabela.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Pigeon and the
Crow”** (fábula clássica). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **League Tables**, type-in ZX81 de **Stephen Cowlishaw**,
  de Nottingham (vice-campeão de concurso da *Sinclair User*);
- revista ***Sinclair Programs***, edição de
  **julho/agosto de 1982**, páginas **35–36**;
- o corpo da edição confere a mecânica: programa para guardar
  tabelas de liga, como no futebol ou no críquete; entram os
  times e o sistema de pontos de vitória, empate e derrota,
  entram os resultados e a tabela se atualiza automaticamente,
  ordenada por pontos, saldo de gols e gols marcados; o
  sistema da listagem é o do futebol inglês, com valores
  ajustáveis, menu de opções e gravação da tabela em fita.

Anti-duplicado: slug `league-tables`, título, variantes com e
sem hífen e fonte revista+edição+página foram conferidos no
catálogo, em `repo/` e em todas as pastas `sequencia-*/` —
livres. Candidatos descartados: Pigeon Race (já convertido,
mesma edição, p. 38), Golf (já convertido), Cribboard
(cribbage já convertido), Ol' Faithful (ZX80) e Cover the
Box (é o Shut the Box, já convertido). A pasta reservada
`cogitado-pigeon-crow/` foi renomeada para `league-tables/`
só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do corpo da edição, com as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 títulos), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **8 times:** você é o **Pombo**; os rivais são Corvo,
  Águia, Falcão, Lobo, Tigre, Urso e Raposa. Cada temporada
  tem **7 rodadas**, uma contra cada rival.
- A linha de informação mostra rodada, rival e o **estilo**
  dele (ATAQUE, DEFESA ou EQUILIBRIO), além da sua posição,
  pontos e saldo. **O/P** (ou A/Z; no joystick 1, as
  direções) escolhe a **tática** e **M** (ou fogo) joga a
  partida.
- A tática que vence o estilo ganha o jogo: **DEFESA vence
  ATAQUE**, **ATAQUE vence EQUILIBRIO** e **EQUILIBRIO vence
  DEFESA**. Tática igual ao estilo empata; a errada perde.
- Os outros 3 jogos da rodada são sorteados e a **tabela se
  ordena por pontos, saldo de gols e gols marcados**, como no
  original: 3 pontos por vitória, 1 por empate.
- **Placares por nível:** fácil 3–0/1–1/0–1, normal
  2–0/1–1/0–2, difícil 1–0/0–0/0–3 (vitória/empate/
  derrota). No fácil, o título também vem empatado em pontos
  com o líder; nos demais, só o 1º lugar da tabela completa.
- **Campeão da temporada vale um título** (+500 mais 10 por
  ponto na tabela); temporada sem título custa uma vida.
  Vitória vale 50 pontos, empate 20 e cada gol marcado 10.
- **Cota:** 2 títulos (padrão) ou 3. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, títulos/cota e vidas.

## Adaptações declaradas

- O utilitário de tabelas do original virou **jogo de
  campeonato solo**: times de animais (o Pombo do jogador em
  homenagem ao cogitado), estilo do rival, táticas que se
  vencem em ciclo, resultados sorteados dos outros jogos,
  níveis, vidas, cota de títulos, pontos e bônus — acréscimos
  do padrão da frente para partida solo curta. Do original
  vêm a tabela que se atualiza a cada resultado e a ordenação
  por pontos, saldo e gols marcados.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/league-tables.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `league-tables.wav` / `league-tables.cas` | `league-tables-basic.wav` / `league-tables-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `league-tables-mono.wav` / `league-tables-mono.cas` | `league-tables-mono-basic.wav` / `league-tables-mono-basic.cas` |
| SG6 em blocos | `league-tables-sg6.wav` / `league-tables-sg6.cas` | `league-tables-sg6-basic.wav` / `league-tables-sg6-basic.cas` |

Na CG6, céu azul, gramado verde, arquibancada vermelha,
traves, bola, linha de meio-campo e textos amarelos. Na RG6,
desenhos pretos sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar também
em blocos.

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
| `league-tables` | `$3921` |
| `league-tables-basic` | `$3AFF` |
| `league-tables-mono` | `$38BE` |
| `league-tables-mono-basic` | `$3A9C` |
| `league-tables-sg6` | `$38B3` |
| `league-tables-sg6-basic` | `$3A91` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê o
  estilo do rival e joga sempre a tática que o vence — fecha
  a cota de 2 títulos pelo teclado e um título pelo joystick
  1, além de empate com tática igual, derrota com tática
  errada, pausa, cota 3 e derrota por temporadas sem título:
  - CG6: **92/92**;
  - RG6: **93/93** (checagem extra preto sobre branco);
  - SG6: **92/92**.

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
