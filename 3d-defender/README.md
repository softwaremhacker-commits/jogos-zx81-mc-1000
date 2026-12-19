# 3D Defender — MC-1000

Conversão homebrew do clássico do Sinclair ZX81 **3D Defender**
(Malcolm Evans / J.K. Greye), recriada do zero em C para o
**CCE MC-1000** (z88dk, alvo `+mc1000`), a partir das regras
publicamente descritas. Nenhuma ROM foi baixada e nenhum código,
desenho ou som do original foi copiado: perspectiva, OVNIs,
cidades, mira e sons são originais, feitos para o hardware do
MC-1000.

**Preparado pelo Dr. Marcelo Coelho Silva, advogado OAB-ES 28266.**

Sequência 02 do conjunto **ZX 81 - MC 1000** (repositório
principal único `zx-81-mc-1000`), pedido de 2026-12-18.

## O jogo

Defesa em primeira pessoa: da sua base, no centro da tela, você
vê o horizonte, as montanhas, o campo em perspectiva e, embaixo,
**4 cidades** para proteger. Os OVNIs surgem pequenos perto do
horizonte e vêm **crescendo e descendo** rumo à cidade (ou à
base) que escolheram como alvo, balançando um pouco no caminho.
Mire e atire antes que cheguem:

- **Abate**: vale mais de longe — de **150 pontos** no horizonte
  a **50** em cima da cidade. O tiro é instantâneo (traçante da
  base até a mira), com recarga curta entre disparos.
- **OVNI que chega** bombardeia o alvo: a cidade perde 1 de 2
  pontos de estrutura (avariada, depois ruína); a base perde 1
  de **3 de escudo**. Fim de jogo quando o escudo acaba **ou**
  as 4 cidades caem.
- **Ondas crescentes**: a onda 1 traz 8 OVNIs; cada onda soma
  +2 OVNIs, eles surgem mais depressa, em maior número ao mesmo
  tempo (até 6) e aproximam mais rápido. Limpar a onda rende
  **bônus de 100 por cidade de pé**; a cada 5.000 pontos, +1 de
  escudo (máx. 6).
- Cerca de 1 em cada 4 OVNIs mira a base; os demais, uma cidade
  ainda de pé. HUD com pontos, onda e escudo da base.

## Controles

Quem começa escolhe o modo (não misture no meio do jogo):

- **Teclado** (comece com **M** ou espaço): **O/P** miram para
  esquerda/direita, **Q/A** para cima/baixo, **M**/espaço atira.
- **Joystick 1** (comece com o **fogo**): direções movem a mira,
  fogo atira.

## Variantes de vídeo

### Fiel — RG6/HGR monocromática (principal)

256×192, 2 cores, porta `0x80 = 0x9E` (CSS=1: branco sobre
preto), coordenadas lógicas 128×192 com cada pixel lógico
valendo 2 px RG6. Combina com o ZX81 preto e branco: OVNIs e
cidades brancos com detalhe preto, horizonte e raios de
perspectiva pontilhados em branco.

Fitas: `3d-defender-rg6.wav`/`.cas` (TLOAD) e
`3d-defender-rg6-basic.wav`/`.cas` (LOAD+RUN).
Prévias: `preview-rg6.png` (= `preview.png`) e
`preview-title-rg6.png` (= `preview-title.png`).

### Paralela — CG6 colorida

128×192, 4 cores (CSS=0: verde/amarelo/azul/vermelho), porta
`0x80 = 0x98`. Céu azul, campo verde, cidades e base amarelas,
OVNIs de cúpula vermelha e disco amarelo com luzes vermelhas,
mira vermelha. A cor acrescenta aqui: o OVNI se destaca do céu
e do campo em qualquer distância, e cidade avariada/ruína se lê
de relance — legibilidade mantida, metade da resolução
horizontal da fiel.

Fitas: `3d-defender-cg6.wav`/`.cas` (TLOAD) e
`3d-defender-cg6-basic.wav`/`.cas` (LOAD+RUN).
Prévias: `preview-cg6.png` e `preview-title-cg6.png`.

### Por que não semigráfico SG4/SG6

Avaliado e descartado para este título. No MC-1000 de fábrica o
bit A/S da porta `$80` é **global**: semigráfico **não mistura
texto com blocos** (isso é fiação CoCo/Dragon), e o HUD/título
pedem texto. Além disso a grade de blocos (SG6 64×48, SG4
64×32) achataria justamente o que o jogo é — o crescimento
suave do OVNI em perspectiva e a mira fina. (O EMU1000, aliás,
só renderiza SG4.) RG6/CG6 dão perspectiva e texto diretos.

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

Mesmo padrão da sequência 01 (Galaxians/3D Monster Maze):

- **Modo de jogo do MC-1000**: fita principal `-subtype=gaming`
  (TLOAD, origem `0x0100`, entrada `0x0200`), página de variáveis
  `0x0100`–`0x01FF` reinicializada na partida, placar espelhado
  em `MC_SCOREA`/`MC_SCOREB`, IRQ da ROM **não** encadeada.
- **IRQ própria de 368 Hz** só contando ticks; quadro de ~30 fps
  com compensação de atraso (até 5 passos de lógica).
- **Desenho incremental**: OVNIs, mira e traçante são apagados
  nas suas caixas; horizonte e chão (montanhas, raios, cidades,
  base) só redesenham quando uma caixa apagada encosta neles.
  `plot`/`rect_fast` em assembly nas duas versões — no RG6 o
  wrapper mapeia as cores para 0/3, pois cada pixel lógico são
  2 bits iguais, o mesmo formato do CG6.
- **Perspectiva sem overflow**: a interpolação nascimento→alvo
  usa t/16 (0..100), para o produto caber no `int` de 16 bits
  do sccz80.
- **Teclado direto pela matriz via AY-3-8910**, reg7 reescrito a
  cada varredura. O joystick 1 compartilha a linha Y1 com
  I/Q/Y/1/9 — daí o modo de entrada ser escolhido por quem
  começa (fogo = joystick, M/espaço = teclado).
- Binários de ~11,8 KB; BSS até `0x2F4F` (RG6) / `0x2F33` (CG6):
  cabem na RAM de 16 KB.

## Testes

Smoke tests em emulador Z80 genérico (sem BIOS), simulando AY,
porta `0x80`, IRQ de 368 Hz e início por teclado e por fogo:

- Fiel RG6: **28/28 verificações** —
  `/tmp/mc1000-venv/bin/python tests/smoke_z80.py 3d-defender-rg6 /tmp/3d-defender-rg6.ppm rg6`
- Colorida CG6: **28/28 verificações** —
  `/tmp/mc1000-venv/bin/python tests/smoke_z80.py 3d-defender-cg6 /tmp/3d-defender-cg6.ppm cg6`

Cobrem título, início por teclado e por fogo, OVNI surgindo e
aproximando em perspectiva (z cai, y desce), mira nos quatro
sentidos nos dois modos de controle, tiro que abate e pontua,
OVNI que chega e bombardeia a cidade-alvo, onda limpa com bônus
e virada de onda, fim de jogo por escudo zerado e por todas as
cidades destruídas, e volta ao título. As prévias PNG saem dos
próprios testes.

Recompilar: `./build.sh` (usa o z88dk local do projeto do
Freeway, se existir).

## Limites honestos

- O OVNI **não atira** em você durante a aproximação: a ameaça é
  ele chegar ao alvo. E não há reparo de cidades entre ondas —
  o bônus premia mantê-las de pé, mas o dano é permanente.
- Estrelas apagadas pela passagem de um OVNI/mira não voltam até
  a próxima onda (o céu não é redesenhado por quadro, para não
  piscar nem pesar).
- As fitas foram geradas com `-Cz--fast` (timing rápido, para
  emulador). Para hardware real, recompilar sem esse flag.
- Carga por fita, cores exatas, ritmo e leitura de teclado ainda
  não foram testados no MAME4droid do Marcelo — se algo sair
  estranho, uma foto da tela resolve o diagnóstico.
