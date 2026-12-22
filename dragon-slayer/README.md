# Dragon Slayer — TS1000 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 560 da frente ZX 81 - MC 1000. Você é o dragão
na caverna: recolha as pilhas de ouro fugindo dos
caçadores que perseguem você, sem deixar o fôlego acabar.

## Origem e troca declarada

O cogitado reservado da sequência era **“Pendletonmen
Apprentice Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título nas buscas. Pela regra de troca da
frente, ele foi substituído por um jogo TS1000 confirmado
ainda não convertido:

- **Dragon Slayer**, jogo da fita **2K Games Pack**,
  **Softsync, 1982**, para **TS1000 sem expansão** (2K):
  seis jogos numa fita, todos em gráficos de blocos e
  cabendo sem RAM pack;
- a descrição pública da fita diz que neste jogo é preciso
  escapar do caçador, movido por INPUT (os outros cinco
  são Copter Patrol, Astrowalk, Killer Whale e Monster
  Masher, já convertidos na frente, e Star Blaster, livre
  e não usado aqui; Starblasters, já convertido, é outro
  jogo, de outra fonte).

Anti-duplicado: slug `dragon-slayer`, título, variante sem
hífen (`dragonslayer`) e fonte fita+edição foram conferidos
no catálogo, nos catálogos das faixas B e C, em `repo/` e
em todas as pastas `sequencia-*/`, incluindo as paralelas
da sequência 560 — livres (Dragon Maze, Dragon's Gold,
Dragon Crunch e Trojan Dragon, já convertidos, são outros
jogos). A pasta reservada
`cogitado-pendletonmen-apprentice-rat/` foi renomeada para
`dragon-slayer/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 ouros), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P/A/Z** move o dragão na caverna 20×10 (ou direções
  do joystick 1); encoste na pilha de ouro para recolhê-la
  (**50 pontos** e fôlego reposto) e uma nova pilha surge
  em outro ponto. **M** (ou fogo) sopra fogo e afasta o
  caçador mais perto a até 2 casas na horizontal e 1 na
  vertical (**10 pontos**).
- Os caçadores perseguem o dragão, alternando o eixo a
  cada passo. Caçador que encosta ou fôlego zerado custa
  uma vida. O **fôlego** (40) drena sempre e só repõe
  pegando ouro (+8, até o teto).
- **Nível:** fácil/normal/difícil muda a velocidade dos
  caçadores e do dreno do fôlego; no difícil são
  **4 caçadores** em campo (3 nos demais).
- **Cota:** 6 ouros (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, ouros/cota e vidas; as linhas de
  informação mostram ouros e fôlego/quedas.

## Adaptações declaradas

- Da descrição pública vêm o título, o contexto da fita
  (TS1000 sem expansão, gráficos de blocos) e a fuga do
  caçador. O jogador como dragão, a caverna 20×10, as
  pilhas de ouro, o sopro que afasta, o fôlego que drena e
  repõe no ouro, os 3/4 caçadores em campo, a cota de
  6/10, os níveis, as vidas, os pontos e o bônus são
  acréscimos do padrão da frente para partida solo curta.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1) no lugar
  do INPUT do original.
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/dragon-slayer.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada
build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `dragon-slayer.wav` / `dragon-slayer.cas` | `dragon-slayer-basic.wav` / `dragon-slayer-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `dragon-slayer-mono.wav` / `dragon-slayer-mono.cas` | `dragon-slayer-mono-basic.wav` / `dragon-slayer-mono-basic.cas` |
| SG6 em blocos | `dragon-slayer-sg6.wav` / `dragon-slayer-sg6.cas` | `dragon-slayer-sg6-basic.wav` / `dragon-slayer-sg6-basic.cas` |

Na CG6, caverna azul, estalactites e chão verdes, dragão
vermelho de asas, ouro e textos amarelos, caçadores de
elmo amarelo. Na RG6, desenhos pretos sobre fundo branco.
Na SG6, os mesmos elementos em blocos sobre fundo preto,
com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: a cena 20×10 só é redesenhada
  quando algo muda.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `dragon-slayer` | `$328F` |
| `dragon-slayer-basic` | `$346D` |
| `dragon-slayer-mono` | `$32B8` |
| `dragon-slayer-mono-basic` | `$3496` |
| `dragon-slayer-sg6` | `$31CD` |
| `dragon-slayer-sg6-basic` | `$33AB` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  dragão/ouro e vai até a pilha — fecha a cota de 6 pelo
  teclado e pega ouro pelo joystick 1, além de fôlego
  drenando, Q inerte, pausa, cota 10 e derrota por vidas
  zeradas:
  - CG6: **84/84**;
  - RG6: **85/85** (checagem extra preto sobre branco);
  - SG6: **84/84**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos
  nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid ou
  hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
