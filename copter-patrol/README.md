# Copter Patrol — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 546 da frente ZX 81 - MC 1000. Patrulha de helicóptero:
as torres de defesa rolam da direita pelo chão e você as explode
a tiros, sem bater nas torres nem no chão.

## Origem e troca declarada

O cogitado da sequência era **Yamhillmen Apprentice Rat**, sem
edição ZX81/TS1000 confirmada nas buscas. Pela regra da frente, foi
convertido um clássico TS1000 confirmado ainda não convertido, com
a troca declarada aqui e no cabeçalho do fonte:

- **Copter Patrol**, jogo da fita **2K Games Pack**, da **Softsync,
  1982**, para TS1000 sem expansão (2K). A descrição pública do
  pacote diz: tiro de rolagem lateral, explodir o sistema de defesa
  inimigo ("Blow out the enemy defense system"). Não é Spectrum
  nem ZX80.
- Anti-duplicado rigoroso de título, slug e variantes com/sem hífen
  (`copter-patrol` livre) e de fonte+edição no `CATALOGO-ZX81.md`,
  no `repo/` e em todas as `sequencia-*/`. Helicopter Landing, já
  convertido, é outro jogo (pouso, Sinclair User, 1982).
- Candidatos descartados por não serem ZX81 no corpo da edição:
  Weights, Thirst e Tank Battle (Sinclair Programs, maio de 1984)
  e Ack-Ack Attack (ZX Computing, junho/julho de 1984) são
  Spectrum. Morse Code Trainer já foi convertido como
  Dot-Dash-Dot; Three-Dimensional Cubes já foi convertido.
- A pasta reservada `cogitado-yamhillmen-apprentice-rat/` foi
  renomeada para `copter-patrol/` só depois de confirmar o destino
  livre, sem colisão com as pastas paralelas da sequência.
- Sem ROM, código, arte ou listagem copiados; a mecânica foi
  recriada a partir da descrição pública, com as adaptações abaixo.

## Como jogar

- Arena de 20x10: o helicóptero voa à esquerda, três torres de
  defesa de alturas variadas rolam da direita pelo chão e novas
  torres entram conforme as anteriores caem ou escapam.
- **O/P/A/Z** move o helicóptero; **M** atira para a direita, na
  altura em que ele estiver. No joystick 1: direções movem e o
  fogo atira. Quem começa escolhe o controle, sem misturar;
  **Q é inerte no teclado** (é o "baixo" do joystick 1).
- Tiro na altura da torre explode a defesa: **50 pontos**. Torre
  que sai pela esquerda escapa sem ponto.
- Bater numa torre ou no chão custa uma vida e o helicóptero
  volta à posição inicial. São 3 vidas.
- **A** no título: nível fácil/normal/difícil — rolagem mais
  rápida e torres mais altas nos níveis altos; no difícil as
  torres também atiram para cima.
- **B** no título: cota de **8 ou 12 defesas**. Na metade da cota
  ganha uma vida extra; cumprir a cota rende bônus de 300 mais
  100 por vida restante.
- **H** ajuda. **ESPAÇO** pausa: ENTER volta, R recomeça, T título.
- Textos em pt-BR sem acentos.

## Adaptações declaradas

Do original só consta a descrição pública do pacote (tiro lateral
contra o sistema de defesa, em 2K). Nesta conversão a arena, as
torres rolando, a cota de 8/12 defesas, os níveis com tiro inimigo
no difícil, vidas, pontos e bônus são adaptações declaradas do
conjunto. Desenho, fonte 3x5 e sons são próprios do conjunto
MC-1000.

## Versões e fitas

Mesmo fonte C (`src/copter-patrol.c`), três versões, cada uma com
build gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas
WAV/CAS, com `.bin` e `.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `copter-patrol` | `copter-patrol-basic` |
| RG6 fiel preto sobre branco (`-DMONO`) | `copter-patrol-mono` | `copter-patrol-mono-basic` |
| SG6 em blocos (`-DSG6`) | `copter-patrol-sg6` | `copter-patrol-sg6-basic` |

## Técnica

- z88dk `+mc1000`, `-Cz--audio -Cz--fast`, máquina de 16 KB.
- Modo de jogo (gaming mode), IRQ própria, matriz de teclado direta
  via AY-3-8910 com registrador 7 reescrito a cada varredura.
- Desenho incremental: a arena só é redesenhada quando algo muda
  (helicóptero, tiro, torres); placar e linhas de informação só
  quando o conteúdo muda. Na SG6 o placar também é em blocos.
- `BSS_END` dos 6 builds, todos abaixo de `$4000`:
  CG6 gaming `$2D19`, CG6 BASIC `$2EF7`, RG6 gaming `$2D3C`,
  RG6 BASIC `$2F1A`, SG6 gaming `$2D84`, SG6 BASIC `$2F62`.

## Previews e smoke

6 previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
`preview-title-mono.png` e `preview-title-sg6.png`.

Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê as torres,
alinha o helicóptero na altura delas e atira, joga pelo teclado
até cumprir a cota, joga pelo joystick, testa queda no chão com
perda de vida até a derrota, pausa ENTER/R/T, Q inerte, vida extra
na metade e bônus:

- CG6: **81/81**
- RG6: **82/82** (checagem extra preto sobre branco)
- SG6: **81/81**

## Ressalvas

- SG6 é tela cheia em blocos; placar e textos são em blocos 3x3,
  legíveis mas grosseiros, como no restante do conjunto.
- As fitas usam `-Cz--fast`; em hardware real, se a carga falhar,
  usar a reserva BASIC ou regravar em velocidade normal.
- Pasta final com 40 itens, sem `__pycache__`.
