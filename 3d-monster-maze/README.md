# 3D Monster Maze — MC-1000

Conversão homebrew do clássico do Sinclair ZX81 **3D Monster Maze**
(1981, Malcolm Evans / J.K. Greye), recriada do zero em C para o
**CCE MC-1000** (z88dk, alvo `+mc1000`), a partir das regras
publicamente descritas. Nenhuma ROM foi baixada e nenhum código,
desenho ou som do original foi copiado: labirinto, perspectiva,
T. rex e sons são originais, feitos para o hardware do MC-1000.

**Preparado pelo Dr. Marcelo Coelho Silva, advogado OAB-ES 28266.**

Sequência 01 do conjunto **Jogos ZX81 — MC 1000** (3D Monster Maze,
Mazogs, Krazy Kong e Galaxians), pedido de 2026-12-18.

## O jogo

Labirinto 3D em primeira pessoa: vista em perspectiva com paredes
em blocos, um T. rex caçando você sem parar e a saída para achar
antes de ser pego. Sem arma e sem mapa — só as mensagens de tensão
em inglês, no espírito do original, e o som dos passos do rex,
mais fortes conforme ele se aproxima:

- `FIND THE WAY OUT` — ele está longe;
- `HE IS HUNTING FOR YOU` — ele está a até 7 células;
- `REX IS CLOSE!` — a até 2 células;
- `REX HAS SEEN YOU` — ele está no corredor à sua frente (com
  rugido);
- `RUN - HE IS BEHIND YOU` — ele está perto e atrás de você.

A faixa de baixo mostra ainda as **pegadas** (quanto mais marcas
acesas, mais perto o rex) e o HUD mostra pontos, nível, vidas e a
distância do rex em células.

- Labirinto perfeito de **16×16 células**, gerado aleatoriamente a
  cada nível. Você nasce num canto, a saída fica no canto oposto
  (placa `EXIT` visível quando ela está na linha de visada) e o
  rex nasce no canto restante.
- O rex caça pelo **caminho mais curto** (busca em largura), um
  passo de cada vez, **mais rápido a cada nível**.
- Pontos: **25 por célula nova visitada** e bônus de
  **500 + 100 × nível** por escapar. **3 vidas**; pego, perde uma
  e volta ao início do mesmo labirinto.

## Controles

Quem começa escolhe o modo (não misture no meio do jogo):

- **Teclado** (comece com **M** ou espaço): **Q** avança, **A**
  recua, **O/P** giram para a esquerda/direita.
- **Joystick 1** (comece com o **fogo**): cima avança, baixo
  recua, esquerda/direita giram.

Segurar a tecla repete o movimento. Bater na parede faz um baque
surdo; cada passo seu e cada passo do rex têm som próprio.

## Variantes de vídeo

### Fiel — RG6/HGR monocromático (principal)

256×192, 2 cores, 1 bit por pixel, VRAM em `0x8000`, porta
`0x80 = 0x9E` (CSS=1: preto sobre branco). Combina com o ZX81
preto e branco e dá a perspectiva limpa que o jogo pede: paredes
pretas em blocos com juntas brancas sobre fundo branco.

Fitas: `3d-monster-maze.wav`/`.cas` (TLOAD) e
`3d-monster-maze-basic.wav`/`.cas` (LOAD+RUN).
Prévias: `preview.png` e `preview-title.png`.

### Paralela — CG6 colorida

128×192, 4 cores (CSS=0: verde/amarelo/azul/vermelho), porta
`0x80 = 0x98`. Paredes vermelhas com juntas amarelas, fundo azul,
rex verde com contorno azul, mensagens amarelas sobre vermelho.
A metade da resolução horizontal deixa a perspectiva menos fina,
mas o rex verde se destaca melhor das paredes do que o preto
sobre preto da fiel — clima mantido, legibilidade boa.

Fitas: `3d-monster-maze-color.wav`/`.cas` (TLOAD) e
`3d-monster-maze-color-basic.wav`/`.cas` (LOAD+RUN).
Prévias: `preview-color.png` e `preview-color-title.png`.

### Por que não semigráfico SG4/SG6

Avaliado e descartado para este título. No MC-1000 de fábrica o
bit A/S da porta `$80` é **global**: SG4 (64×32, 8 cores) **não
mistura texto com blocos** — essa mistura é fiação CoCo/Dragon.
As mensagens de tensão pedem texto de verdade, que RG6/CG6 dão
direto; em SG4/SG6 o texto teria de ser desenhado em blocos
semigráficos, e a grade de blocos (64×32 ou 64×48) achataria a
perspectiva e o rex, perdendo clima e legibilidade. (O EMU1000,
aliás, só renderiza SG4.) Semigráfico pode servir a outros
títulos da sequência, não a este.

## Como carregar (MAME4droid)

1. Copie o `.wav` escolhido para a pasta `roms`, ao lado do
   `mc1000.zip` (nomes em minúsculas, sem sufixo `(1)`).
2. Inicie a máquina vazia até o prompt do BASIC.
3. Abra o menu da máquina em execução (START+COIN), monte e
   rebobine a fita em Gerenciador de Arquivos → Cassette.
4. Digite `TLOAD`, depois aperte Play em Controle da Fita e
   aguarde. A tela parada depois do `TLOAD`, antes do Play, é o
   esperado: a máquina está escutando a fita.
5. Reserva: monte o `.wav` `-basic`, digite `LOAD`, aperte Play,
   depois digite `RUN`. Rebobine antes de qualquer nova tentativa.

O joystick só entra na matriz com a opção de mapeamento
JOYSTICK A ligada nas configurações da máquina no emulador.

## Motor

Mesmo padrão dos portes provados do Marcelo (Freeway/H.E.R.O./
Missile Command/Canyon Climber):

- **Modo de jogo do MC-1000**: fita principal `-subtype=gaming`
  (TLOAD, origem `0x0100`, entrada `0x0200`), página de variáveis
  `0x0100`–`0x01FF` reinicializada na partida, placar espelhado
  em `MC_SCOREA`/`MC_SCOREB`, IRQ da ROM **não** encadeada.
- **IRQ própria de 368 Hz** só contando ticks; quadro de ~30 fps.
- **Desenho incremental**: a vista só redesenha quando algo muda
  (passo, giro, passo do rex, mensagem nova); parada, a tela não
  pisca. `plot`/`hline`/`rect_fill`/`draw_line` em assembly no
  formato de cada variante.
- **Teclado direto pela matriz via AY-3-8910**, reg7 reescrito a
  cada varredura. O joystick 1 compartilha a linha Y1 com
  I/Q/Y/1/9 — daí o modo de entrada ser escolhido por quem
  começa (fogo = joystick, M/espaço = teclado), para o Q não
  gerar avança+recua e cancelar.
- Binários cabem na RAM de 16 KB (BSS até `0x3FDA` na fiel e
  `0x3E45` na colorida).

## Testes

Smoke tests em emulador Z80 genérico (sem BIOS), simulando AY,
porta `0x80`, IRQ de 368 Hz e início por teclado e por fogo:

- Fiel RG6: **31/31 verificações** —
  `/tmp/mc1000-venv/bin/python tests/smoke_z80.py 3d-monster-maze`
- Colorida CG6: **27/27 verificações** —
  `/tmp/mc1000-venv/bin/python tests/smoke_z80.py --color 3d-monster-maze-color`

Cobrem título, labirinto perfeito (256 células alcançáveis,
bordas fechadas), avançar/girar/recuar nos dois modos de
controle, caça do rex (distância cai), mensagens de avistamento
e de "atrás de você", ser pego e renascer, escapar e subir de
nível, fim de jogo e recomeço. As prévias PNG saem dos próprios
testes.

Recompilar: `./build.sh` (usa o z88dk local do projeto do
Freeway, se existir).

## Limites honestos

- **Redesenho da vista é lento** (~1 s por passo/giro/passo do
  rex no emulador de teste): o sccz80 gasta muito em chamadas e
  laços em C. O ritmo fica parecido com o do ZX81 original, mas
  não é os 30 fps dos outros portes. Segurar a tecla até o
  movimento aparecer é o jeito de jogar.
- O rex só é **desenhado** quando está no corredor à frente;
  numa abertura lateral ele não aparece de relance — quem avisa
  é a mensagem e o volume dos passos.
- A distância no HUD é exata (em células), um auxílio que o
  original não tinha; as pegadas são a versão "de clima" dela.
- As fitas foram geradas com `-Cz--fast` (timing rápido, para
  emulador). Para hardware real, recompilar sem esse flag.
- Carga por fita, cores exatas, ritmo e leitura de teclado ainda
  não foram testados no MAME4droid do Marcelo — se algo sair
  estranho, uma foto da tela resolve o diagnóstico.
