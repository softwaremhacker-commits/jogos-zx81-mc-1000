# Death Run — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 311 da frente ZX 81 - MC 1000. A velocidade sobe
sozinha: acima de 80 mph o placar sobe, acima de 90 cada
trecho conta para a chegada — mas mancha de óleo na pista
acima de 90 é batida. Freie na hora certa ou desvie.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Lion, the Fox
and the Ass”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Death Run**, de **Darren Fleming**, type-in **ZX81 1K**;
- revista ***Sinclair Programs***, edição de
  **janeiro/fevereiro de 1983**, página **35**;
- o corpo da edição confere a mecânica: a velocidade é
  mostrada em mph, começa em zero e sobe de 10 em 10; ao
  passar de 80 o placar sobe de 10 em 10; acima de 90 com
  “OILY ROAD” no canto superior esquerdo o acidente é muito
  provável, e freia-se com a tecla 1 (acelera-se com 0);
  cada trecho acima de 90 soma 1 à variável Q e aos 40 o
  percurso termina, mostrando placar, recorde e velocidade
  máxima; a habilidade é ficar entre 80 e 90 mph.

Anti-duplicado: slug `death-run`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres (Death Race,
Death Maze, Death Duel e Deathrider são outros jogos). A
pasta reservada `the-lion-the-fox-and-the-ass/` foi renomeada
para `death-run/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do corpo da edição, com as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 chegadas), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P** desvia entre as 5 faixas, **A** acelera, **Z**
  freia e **M** é o freio forte. No joystick 1, esquerda/
  direita desviam, cima acelera, baixo freia e o fogo é o
  freio forte.
- A velocidade sobe sozinha, 5 mph por trecho, até 115.
  Acima de **80 mph** cada trecho vale **10 pontos**; na
  faixa **81–90** vale **20** (o dobro). Cada trecho acima
  de **90** soma 1 ao contador **Q**; aos **40** o percurso
  termina e conta uma chegada (+300 pontos).
- **Manchas de óleo** descem pela pista: passar nelas acima
  de 90 mph é **batida** e custa uma vida; a 90 ou menos,
  vale **+25 pontos**. Desviar também resolve. A barra
  vermelha embaixo é o velocímetro, com o marcador nos 90.
- **Níveis:** fácil tem 1 mancha por vez, trechos mais
  lentos e 70 segundos por percurso; normal, 2 manchas e
  60 segundos; difícil, 2 manchas, trechos rápidos e 50
  segundos. Estourar o tempo custa uma vida.
- **Cota:** 2 chegadas (padrão) ou 3. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, chegadas/cota, vidas e tempo; as
  linhas de informação mostram velocidade e Q (`VEL115
  Q12/40`) e o aviso da faixa (`FAIXA 80-90`, `ACIMA DE
  90!`, `OLEO! FREIE`).

## Adaptações declaradas

- O aviso “OILY ROAD” do original virou **manchas de óleo
  visíveis** descendo nas 5 faixas de uma pista vista de
  trás, com desvio lateral — no original só havia o aviso
  de texto e o risco aleatório acima de 90.
- A faixa 81–90 pontuar em dobro, o +25 ao passar no óleo
  devagar, o tempo limite por percurso, os níveis, as vidas,
  a cota de chegadas e os bônus são acréscimos do padrão da
  frente para partida solo curta. Do original vêm a
  velocidade que sobe sozinha, os 10 pontos por trecho
  acima de 80, o Q que conta trechos acima de 90 até os 40
  da chegada, o óleo mortal acima de 90 e a habilidade de
  ficar entre 80 e 90.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1) no lugar
  das teclas 1/0 do original.
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/death-run.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `death-run.wav` / `death-run.cas` | `death-run-basic.wav` / `death-run-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `death-run-mono.wav` / `death-run-mono.cas` | `death-run-mono-basic.wav` / `death-run-mono-basic.cas` |
| SG6 em blocos | `death-run-sg6.wav` / `death-run-sg6.cas` | `death-run-sg6-basic.wav` / `death-run-sg6-basic.cas` |

Na CG6, céu e asfalto azuis, faixas e textos amarelos, carro
e velocímetro vermelhos, grama e óleo verdes. Na RG6,
desenhos pretos sobre fundo branco, com a pista branca entre
os acostamentos pretos. Na SG6, os mesmos elementos em blocos
sobre fundo preto, com o placar também em blocos.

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
| `death-run` | `$354C` |
| `death-run-basic` | `$372A` |
| `death-run-mono` | `$3486` |
| `death-run-mono-basic` | `$3664` |
| `death-run-sg6` | `$352A` |
| `death-run-sg6-basic` | `$3708` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  acelera desviando das manchas até fechar a cota de 2
  chegadas pelo teclado e uma chegada pelo joystick 1, além
  de freios Z/M, Q inerte, pausa, cota 3 e derrota batendo
  de propósito no óleo acima de 90:
  - CG6: **90/90**;
  - RG6: **91/91** (checagem extra preto sobre branco);
  - SG6: **90/90**.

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
