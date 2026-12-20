# Roller-Ball — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 295 da frente ZX 81 - MC 1000. A bola rola pista
abaixo: desvie das barreiras ou pule por cima, pegue as
estrelas, fuja do óleo que gira os controles e cumpra a
cota antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Raven and the
Pitcher”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula (a
variante “The Crow and the Pitcher” já foi troca declarada
antes, para Danger UXB). Pela regra de troca da frente, ele
foi substituído por um type-in ZX81 confirmado ainda não
convertido:

- **Roller-Ball**, de **Tim Hartnell**, listagem ZX81 em
  ***Getting Acquainted With Your ZX81*** (Creative
  Computing Press, 1982), **página 43**, no sumário do
  livro.

Anti-duplicado: slug `roller-ball`, título e fonte
livro+página foram conferidos no catálogo, em `repo/` e em
todas as pastas `sequencia-*/`, incluindo variantes de
grafia com e sem hífen — livres (nenhum `roller*`
convertido). A pasta reservada
`the-raven-and-the-pitcher/` foi renomeada para
`roller-ball/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (12 ou 20 estrelas), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- **O/P** move a bola na pista, **M** (ou fogo) pula,
  **A** freia e **Z** dá turbo. No joystick 1, esquerda/
  direita movem, cima freia, baixo dá turbo e o fogo pula.
- **Estrela** vale 50 pontos mais 25 por nível e dá **+5
  segundos**; a **dourada**, que aparece de tempos em
  tempos, vale 100 mais 25 por nível e também dá +5
  segundos. A distância rolada vale 2 pontos por passo.
- **Barreira:** desviar vale +10 ao passar, pular por cima
  vale +15 e bater custa uma vida. **Óleo** gira a bola:
  os controles ficam invertidos por 3 segundos, a bola
  escorrega para o lado e perde 20 pontos.
- O **tempo** é de 90 segundos; esgotar custa uma vida e
  renova o relógio. O nível muda a velocidade da pista e o
  ritmo dos objetos; frear e turbo ajustam o passo na hora,
  e a barra sob a pista mostra a velocidade.
- **Cota:** 12 estrelas (padrão) ou 20. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, estrelas/cota e vidas; as linhas
  de informação mostram distância e velocidade, e os
  marcadores sob a pista contam as estrelas da cota.

## Adaptações declaradas

- Do título vêm a bola rolando e a pista; estrelas e
  douradas com tempo bônus, barreiras com pulo, óleo que
  inverte os controles, freio/turbo, relógio de 90
  segundos, níveis, vidas, pontos, cota e bônus são
  acréscimos do padrão da frente para partida solo curta,
  recriados sem copiar a listagem do livro.
- Controles do MC-1000 (O/P, A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/roller-ball.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `roller-ball.wav` / `roller-ball.cas` | `roller-ball-basic.wav` / `roller-ball-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `roller-ball-mono.wav` / `roller-ball-mono.cas` | `roller-ball-mono-basic.wav` / `roller-ball-mono-basic.cas` |
| SG6 em blocos | `roller-ball-sg6.wav` / `roller-ball-sg6.cas` | `roller-ball-sg6-basic.wav` / `roller-ball-sg6-basic.cas` |

Na CG6, pista azul com faixas e estrelas amarelas, bola e
barreiras vermelhas, grama e óleo verdes. Na RG6, desenhos
pretos sobre fundo branco. Na SG6, os mesmos elementos em
blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena
  20×10 são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `roller-ball` | `$35CF` |
| `roller-ball-basic` | `$37AD` |
| `roller-ball-mono` | `$3561` |
| `roller-ball-mono-basic` | `$373F` |
| `roller-ball-sg6` | `$33FB` |
| `roller-ball-sg6-basic` | `$35D9` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  a grade e guia a bola até as estrelas pulando as
  barreiras — fecha a cota de 12 pelo teclado, confere
  pulo, freio e turbo, óleo que gira, derrota por três
  batidas, pausa, cota 20, nível difícil e uma estrela
  pelo joystick 1:
  - CG6: **102/102**;
  - RG6: **103/103** (checagem extra preto sobre branco);
  - SG6: **102/102**.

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
