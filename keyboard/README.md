# Keyboard — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 316 da frente ZX 81 - MC 1000. Uma letra corre
pela pista em direção ao bloco inverso da esquerda:
acerte a tecla certa antes que ela se apague.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Poulterer
and the Lark”** (fábula de Esopo). Não foi localizada
edição ZX81/TS1000 confirmada desse título — só a fábula.
Pela regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Keyboard**, type-in **ZX81 1K**, submitted por
  **Graham Woods**, de Redhill, Surrey;
- revista ***Sinclair Programs***, edição de
  **novembro/dezembro de 1982**, página **7**;
- o corpo da edição confere a mecânica: uma letra aparece
  na tela correndo a toda para se apagar num espaço
  inverso à esquerda, e a tarefa é acertar a tecla
  apropriada antes que a letra se autodestrua; o programa
  pede o nível 1 (difícil) ou 2 (mais fácil), roda 10
  letras e mostra o placar de acertos.

Anti-duplicado: slug `keyboard`, título, variantes com e
sem hífen e a fonte revista+edição+página foram conferidos
no catálogo, em `repo/` e em todas as pastas
`sequencia-*/` — livres. Candidato descartado na mesma
edição: Music Machine (p. 32), por lembrar o Music já
convertido na sequência 151; os demais programas da
edição já estavam convertidos ou eram de Spectrum/ZX80 no
corpo da edição. A pasta reservada `cogitado-poulterer/`
foi renomeada para `keyboard/` só após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 séries), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **Teclado:** aperte a **tecla da letra** que corre pela
  pista antes que ela chegue ao bloco da esquerda. A tecla
  alvo aparece destacada no teclado desenhado na tela.
  **Q** nunca é alvo e é inerte no teclado, pois é o
  “baixo” do joystick 1.
- **Joystick 1:** quatro letras candidatas aparecem na
  linha de informação (`C:` cima, `B:` baixo, `E:`
  esquerda, `D:` direita); empurre a direção da letra
  certa antes que ela se apague.
- Cada **série tem 10 letras**. Tecla errada ou atraso
  perde a letra. Acerto vale **10 pontos mais a coluna**
  em que a letra foi pega (quanto antes, mais pontos).
- **Meta da série por nível:** 6 acertos no fácil, 7 no
  normal e 8 no difícil; a letra também corre mais rápido
  nos níveis altos e um pouco mais a cada série. Vencer a
  série vale 100 mais 10 por acerto; série abaixo da meta
  custa uma vida.
- **Cota:** 2 séries vencidas (padrão) ou 3. São 3 vidas;
  na metade da cota ganha-se uma vida extra. Cumprir a
  cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título.
- O placar mostra pontos, séries/cota e vidas; as linhas
  de informação mostram a letra e o progresso (`LETRA C
  2/10`) e os acertos e a meta (`ACERTO 0 META 6`), ou as
  quatro candidatas no joystick.

## Adaptações declaradas

- O nível 1/2 do original virou **fácil/normal/difícil**
  (A), com meta de acertos e velocidade da letra por nível
  e por série; a partida única de 10 letras virou **série**
  dentro da cota de 2/3 séries (B), com vidas, vida extra
  na metade da cota, pontos e bônus — acréscimos do padrão
  da frente para partida solo curta.
- No joystick 1, em vez de digitar, o jogador escolhe
  entre **quatro letras candidatas** pela direção; por
  isso o **Q não entra no sorteio** de letras.
- Do original vêm a letra em fuga para o espaço inverso à
  esquerda, o acerto pela tecla certa antes da
  autodestruição, os dois ritmos de dificuldade, as 10
  letras e o placar de acertos.
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/keyboard.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `keyboard.wav` / `keyboard.cas` | `keyboard-basic.wav` / `keyboard-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `keyboard-mono.wav` / `keyboard-mono.cas` | `keyboard-mono-basic.wav` / `keyboard-mono-basic.cas` |
| SG6 em blocos | `keyboard-sg6.wav` / `keyboard-sg6.cas` | `keyboard-sg6-basic.wav` / `keyboard-sg6-basic.cas` |

Na CG6, fundo azul, teclas vermelhas com letras amarelas,
tecla alvo e letra em fuga amarelas, pista e base verdes.
Na RG6, desenhos pretos sobre fundo branco. Na SG6, os
mesmos elementos em blocos sobre fundo preto, com o
placar também em blocos.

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
| `keyboard` | `$3663` |
| `keyboard-basic` | `$3841` |
| `keyboard-mono` | `$35D5` |
| `keyboard-mono-basic` | `$37B3` |
| `keyboard-sg6` | `$3561` |
| `keyboard-sg6-basic` | `$373F` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  a letra alvo e acerta a tecla (ou a direção da candidata
  certa no joystick 1) — fecha a cota de 2 séries pelo
  teclado, incluindo uma letra perdida por atraso e outra
  por tecla errada, Q inerte, pausa, cota 3, uma série
  pelo joystick 1 e a derrota perdendo séries até zerar
  as vidas:
  - CG6: **85/85**;
  - RG6: **86/86** (checagem extra preto sobre branco);
  - SG6: **85/85**.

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
- Pasta completa com 40 itens.
