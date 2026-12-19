# 3D Combat Zone — MC-1000

Conversão homebrew do clássico do Sinclair ZX81 **3D Combat
Zone**, recriada do zero em C para o **CCE MC-1000** (z88dk,
alvo `+mc1000`), a partir da descrição pública do jogo:
batalha de tanque em primeira pessoa. Nenhuma ROM foi baixada
e nenhum código, desenho ou som do original foi copiado:
perspectiva, tanques, projéteis, mira e sons são originais,
feitos para o hardware do MC-1000.

**Preparado pelo Dr. Marcelo Coelho Silva, advogado OAB-ES 28266.**

Sequência 07 do conjunto **ZX 81 - MC 1000** (repositório
principal único `zx-81-mc-1000`). Não publicado ainda —
entrega local, aguardando a sincronização do conjunto.

## O jogo

Da torre do seu tanque, embaixo no centro da tela, você vê o
horizonte, as colinas e o campo em perspectiva. Os **tanques
inimigos** surgem pequenos no horizonte e vêm **crescendo e
descendo** em sua direção, derivando de lado. Mire e atire
antes que cheguem — e cuidado: eles **atiram de volta**.

- **Abate**: vale mais de longe — de **150 pontos** no
  horizonte a **50** em cima de você. O tiro é instantâneo
  (traçante do cano até a mira), com recarga curta.
- **Projétil inimigo**: a partir de meia distância, cada
  tanque dispara projéteis que crescem voando rumo à sua
  torre. Se um acertar, o **casco perde 1 de 5** (clarão
  vermelho nas bordas). Dá para **interceptar o projétil no
  ar** com um tiro na mira: **+25 pontos**.
- **Tanque que chega** dispara a queima-roupa: **−2 de casco**
  (ele explode junto). Casco zerado = fim de jogo.
- **Ondas crescentes**: a onda 1 traz 8 tanques; cada onda
  soma +2, eles surgem mais depressa, em maior número ao
  mesmo tempo (até 4), avançam mais rápido e atiram com mais
  frequência. Limpar a onda rende **bônus de 100 × onda** e
  **reparo de +1 de casco** (máx. 6); a cada 5.000 pontos,
  +1 de casco (máx. 8).
- HUD com pontos, onda e casco.

## Controles

Quem começa escolhe o modo (não misture no meio do jogo):

- **Teclado** (comece com **M** ou espaço): **O/P** miram para
  esquerda/direita, **Q/A** para cima/baixo, **M**/espaço atira.
- **Joystick 1** (comece com o **fogo**): direções movem a
  mira, fogo atira.

## Variantes de vídeo

### Fiel — RG6/HGR monocromática (principal)

256×192, 2 cores, porta `0x80 = 0x9E` (CSS=1: branco sobre
preto), coordenadas lógicas 128×192 com cada pixel lógico
valendo 2 px RG6. Combina com o ZX81 preto e branco: tanques
e torre brancos com detalhe preto, colinas, faixas e raios de
perspectiva em branco.

Fitas: `3d-combat-zone-rg6.wav`/`.cas` (TLOAD) e
`3d-combat-zone-rg6-basic.wav`/`.cas` (LOAD+RUN).
Prévias: `preview-rg6.png` (= `preview.png`) e
`preview-title-rg6.png` (= `preview-title.png`).

### Paralela — CG6 colorida

128×192, 4 cores (CSS=0: verde/amarelo/azul/vermelho), porta
`0x80 = 0x98`. Céu azul, campo verde, colinas vermelhas,
tanques de casco amarelo, torre azul, lagartas e cano
vermelhos, projéteis amarelo/vermelhos, mira vermelha. A cor
acrescenta aqui: o tanque se destaca do campo em qualquer
distância e o projétil inimigo se lê de relance — legibilidade
mantida, metade da resolução horizontal da fiel.

Fitas: `3d-combat-zone-cg6.wav`/`.cas` (TLOAD) e
`3d-combat-zone-cg6-basic.wav`/`.cas` (LOAD+RUN).
Prévias: `preview-cg6.png` e `preview-title-cg6.png`.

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

Mesmo padrão das sequências 01–06 (3D Defender/3D Monster
Maze como referência 3D):

- **Modo de jogo do MC-1000**: fita principal `-subtype=gaming`
  (TLOAD, origem `0x0100`, entrada `0x0200`), página de variáveis
  `0x0100`–`0x01FF` reinicializada na partida, placar espelhado
  em `MC_SCOREA`/`MC_SCOREB`, IRQ da ROM **não** encadeada.
- **IRQ própria de 368 Hz** só contando ticks; quadro de ~30 fps
  com compensação de atraso (até 5 passos de lógica).
- **Desenho incremental**: tanques, projéteis, mira e traçante
  são apagados nas suas caixas; horizonte e campo só redesenham
  quando uma caixa apagada encosta neles. Faixas e raios de
  perspectiva são escritos direto na VRAM (o redesenho do campo
  roda quase todo quadro, pois a mira vive sobre ele).
  `plot`/`rect_fast` em assembly nas duas versões — no RG6 o
  wrapper mapeia as cores para 0/3, pois cada pixel lógico são
  2 bits iguais, o mesmo formato do CG6.
- **Perspectiva sem overflow**: escala e posição usam t/16
  (0..100), para o produto caber no `int` de 16 bits do sccz80.
- **Teclado direto pela matriz via AY-3-8910**, reg7 reescrito a
  cada varredura. O joystick 1 compartilha a linha Y1 com
  I/Q/Y/1/9 — daí o modo de entrada ser escolhido por quem
  começa (fogo = joystick, M/espaço = teclado).
- **Limite duro de 16 KB respeitado**: binários gaming de
  13.115 bytes (RG6) e 13.089 bytes (CG6); `-basic` de 12.868
  e 12.842 bytes. BSS até `0x343B` (RG6 gaming), `0x3421`
  (CG6 gaming), `0x3619`/`0x35FF` (basic) — tudo abaixo de
  `0x4000`, cabe na RAM de 16 KB.

## Testes

Smoke tests em emulador Z80 genérico (sem BIOS), simulando AY,
porta `0x80`, IRQ de 368 Hz e início por teclado e por fogo:

- Fiel RG6: **28/28 verificações** —
  `python3 tests/smoke_z80.py 3d-combat-zone-rg6 /tmp/3d-combat-zone-rg6.ppm rg6`
- Colorida CG6: **28/28 verificações** —
  `python3 tests/smoke_z80.py 3d-combat-zone-cg6 /tmp/3d-combat-zone-cg6.ppm cg6`

Cobrem título, início por teclado e por fogo, tanque surgindo
e avançando em perspectiva (z cai, y desce), mira nos quatro
sentidos nos dois modos de controle, tiro que destrói e
pontua, interceptação de projétil inimigo (+25), projétil que
chega e danifica o casco, onda limpa com bônus/reparo e
virada de onda, fim de jogo por tanque que chega com casco 2
e volta ao título. As prévias PNG saem dos próprios testes.

Recompilar: `./build.sh` (usa o z88dk local do projeto do
Freeway, se existir).

## Limites honestos (cortes de escopo declarados)

- **Sem pilotagem livre**: sua posição é fixa (torre no centro,
  embaixo) e só a mira se move — nada de girar o tanque, andar
  pelo campo ou terreno com obstáculos/minas. É o recorte que
  cabe nos 16 KB com as duas versões de vídeo.
- No máximo **4 tanques e 4 projéteis** simultâneos; o tiro do
  jogador é instantâneo (sem tempo de voo do projétil próprio).
- As fitas foram geradas com `-Cz--fast` (timing rápido, para
  emulador). Para hardware real, recompilar sem esse flag.
- Carga por fita, cores exatas, ritmo e leitura de teclado ainda
  não foram testados no MAME4droid do Marcelo — se algo sair
  estranho, uma foto da tela resolve o diagnóstico.
