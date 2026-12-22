# Platform Jack — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 552 da frente ZX 81 - MC 1000. Jack sobe as
plataformas pulando de viga em viga: pegue a chave, junte
as moedas e saia pela porta do topo — sem cair no fosso e
sem deixar o guarda encostar.

## Origem e troca declarada

O cogitado reservado da sequência era **“Canbymen
Apprentice Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título nas buscas — é variante de
conto/fábula, sem jogo ZX81 localizado. Pela regra de troca
da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Platform Jack**, de **John Silvera**, type-in **ZX81**
  em BASIC;
- revista ***ZX Computing***, edição de **abril/maio de
  1985**, página **62**;
- o índice de type-ins da revista o classifica como jogo
  ZX81 em BASIC (não Spectrum nem ZX80).

Anti-duplicado: slug `platform-jack`, título, variantes com
e sem hífen (`platformjack`) e fonte revista+edição+página
foram conferidos no catálogo, em `repo/` e em todas as
pastas `sequencia-*/`, incluindo as paralelas da sequência
552 (Gladstonemen, Oregoncitymen e Auroramen Apprentice
Rat) — livres; não há outro título de plataforma já
convertido. Candidatos descartados: **Mars Landing**
(ZX Computing, agosto/setembro de 1982, p. 64) é ZX80 no
índice de type-ins, não ZX81; **Pontoons** colide com o
**Pontoon** já convertido; **Alley Driver** da mesma
revista já foi convertido de outra fonte. A pasta reservada
`cogitado-canbymen-apprentice-rat/` foi renomeada para
`platform-jack/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título, com as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (4 ou 6 telas), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P** anda, **A** (ou **M**) pula; no joystick 1, as
  direções andam e o fogo (ou cima) pula. O pulo sobe duas
  fileiras: pule andando para pousar na plataforma de cima.
- Cada tela tem quatro andares de plataformas sobre o chão,
  que tem um **fosso** — cair nele custa uma vida. A
  **chave** fica num andar alto, a **porta** no topo: sem a
  chave a porta não abre. Três **moedas** por tela valem
  25 pontos cada; a chave vale 50 e sair pela porta vale
  100 mais 2 por segundo restante.
- Um **guarda** patrulha uma das plataformas; encostar nele
  custa uma vida. As telas pares são o espelho das ímpares.
- **Nível fácil:** 40 s por tela e guarda lento.
  **Normal:** 35 s. **Difícil:** 25 s e guarda rápido.
  O tempo esgotado também custa uma vida.
- **Cota:** 4 telas (padrão) ou 6. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, telas/cota e vidas, o objetivo
  (“PEGUE A CHAVE” ou “VA PARA A PORTA”) e o tempo com as
  moedas (`TEMPO 35 MOEDA 1`).

## Adaptações declaradas

- Do original vêm o título e a ideia de um personagem
  subindo plataformas; o desenho da tela (quatro andares,
  fosso, chave, porta, moedas e guarda patrulhando),
  telas espelhadas, relógio por tela, pontos, vidas, cota
  e bônus são acréscimos do padrão da frente.
- Controles do MC-1000 (O/P/A/M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/platform-jack.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `platform-jack.wav` / `platform-jack.cas` | `platform-jack-basic.wav` / `platform-jack-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `platform-jack-mono.wav` / `platform-jack-mono.cas` | `platform-jack-mono-basic.wav` / `platform-jack-mono-basic.cas` |
| SG6 em blocos | `platform-jack-sg6.wav` / `platform-jack-sg6.cas` | `platform-jack-sg6-basic.wav` / `platform-jack-sg6-basic.cas` |

Na CG6, céu azul, plataformas e moedas amarelas, chão
verde, Jack, guarda e porta vermelhos. Na RG6, desenhos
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
| `platform-jack` | `$35A8` |
| `platform-jack-basic` | `$3786` |
| `platform-jack-mono` | `$355B` |
| `platform-jack-mono-basic` | `$3739` |
| `platform-jack-sg6` | `$3318` |
| `platform-jack-sg6-basic` | `$34F6` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  coleta a moeda do chão, sobe pulando as plataformas,
  pega a chave e vence as 4 telas da cota pelo teclado
  (incluindo as espelhadas), deixa o tempo esgotar, além
  de pausa, cota 6, nível difícil, tela vencida pelo
  joystick 1 e derrota caindo no fosso:
  - CG6: **101/101**;
  - RG6: **102/102** (checagem extra preto sobre branco);
  - SG6: **101/101**.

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
