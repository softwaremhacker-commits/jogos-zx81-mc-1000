# Ball and Bucket — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Troca declarada: Sardines → Ball and Bucket

O cogitado era **Sardines** (o esconde-esconde ao contrário: um se
esconde e quem acha se junta a ele). Não se confirmou edição
ZX81/TS1000 nas buscas (NVG/WOS, Sinclair Library, Timex/Sinclair
Computers, zx81stuff): só a brincadeira infantil e jogos modernos.
Hide and Seek já foi convertido neste conjunto.

Substituto: **Ball & Bucket**, listagem ZX81 de *The ZX81 Pocket
Book* (Trevor Toms, Phipps Associates, 1981, p. 32; índice do livro
conferido no archive.org). O slug `ball-and-bucket` estava livre no
catálogo, no `repo/` e na sequência 136 — conferido antes de fixar
o substituto e de novo antes de escrever.

Recriação original em C a partir da ideia pública do título
(acertar bolas dentro do balde), com textos pt-BR próprios: sem
ROM, código, arte ou listagem copiados.

## O jogo e as adaptações

Você arremessa bolas tentando fazê-las cair dentro do balde, numa
série de 10, 15 ou 20 bolas (opção A no título). A distância do
balde é opcional (opção B: PERTO, NORMAL ou LONGE) e vale 10, 15
ou 20 pontos por acerto. A meta é acertar mais da metade da série.

Adaptações declaradas: mira em 9 ângulos (40° a 80°) e força
carregada segurando o botão, com arco de projétil e ricochete nas
bordas e no corpo do balde; vento de -2 a +2 que muda a cada bola
(sem vento na primeira) e empurra a bola no voo — olhe o "V" no
placar; a cada 4 acertos sobe o nível e, do nível 2 em diante, o
balde desliza de um lado para o outro. A posição de arremesso muda
a cada bola e pode ser ajustada andando.

## Controles

- Teclado: O/P anda, A/Z mira, segure M para a força e solte para
  arremessar, T pausa, R recomeça a série. Q é inerte no teclado
  (é o "baixo" do joystick 1).
- Joystick 1: esquerda/direita anda, cima/baixo mira, fogo segura
  a força e solta arremessa.
- Quem começa escolhe o controle (M/ENTER = teclado; fogo ou
  direção do joystick = joystick). Não misture os dois no meio da
  partida. No MAME4droid, o joystick só entra na matriz com a
  opção JOYSTICK A ligada nas configurações da máquina.
- No título: A troca o número de bolas, B a distância do balde,
  H mostra a ajuda.

## Versões e fitas

Três versões, cada uma com a fita principal (modo de jogo, `TLOAD`)
e a reserva BASIC (`LOAD` + `RUN`): 6 builds, 12 fitas WAV/CAS.

- CG6 colorida: `ball-and-bucket` / `ball-and-bucket-basic`
- RG6 fiel monocromática (preto sobre branco):
  `ball-and-bucket-mono` / `ball-and-bucket-mono-basic`
- SG6 em blocos (tela toda em blocos; no MC-1000 o SG4/SG6 é
  global pela porta $80, sem mistura texto+blocos célula a
  célula, então o placar também é desenhado em blocos):
  `ball-and-bucket-sg6` / `ball-and-bucket-sg6-basic`

Para carregar: copie o WAV para a pasta `roms`, ao lado do
`mc1000.zip`; inicie a máquina até o prompt do BASIC; monte e
rebobine a fita no Gerenciador de Arquivos → Cassette; digite
`TLOAD` e aperte Play no Controle da Fita (a tela fica parada
enquanto a máquina escuta — é o esperado). Reserva: monte o WAV
`-basic`, digite `LOAD`, Play, depois `RUN`; rebobine antes de
tentar de novo.

Previews: `preview.png`, `preview-mono.png`, `preview-sg6.png` e
os de título `preview-title*.png`.

## Build

`./build.sh` recompila os 6 builds com o z88dk local do projeto do
Freeway (`+mc1000`, `-subtype=gaming` na fita principal) e confere
BSS < $4000 (16 KB) em todos:

- `ball-and-bucket.bin` BSS_END=$2A3C
- `ball-and-bucket-basic.bin` BSS_END=$2C1A
- `ball-and-bucket-mono.bin` BSS_END=$2A65
- `ball-and-bucket-mono-basic.bin` BSS_END=$2C43
- `ball-and-bucket-sg6.bin` BSS_END=$2BA2
- `ball-and-bucket-sg6-basic.bin` BSS_END=$2D80

Modo de jogo com IRQ própria de tick, teclado lido direto da
matriz pelo AY-3-8910 (registrador 7 reescrito a cada varredura),
desenho incremental sem apagar a cena inteira. Fonte única
`src/ball-and-bucket.c` (`-DMONO` / `-DSG6`).

## Smoke

`tests/smoke_z80.py` roda o binário num emulador Z80 genérico, sem
pokes (só leitura de variáveis), o mesmo roteiro nas 3 versões:
opções do título, ajuda, Q inerte no teclado, andar/mirar, pausa,
recomeço, acerto no balde com força medida, arremesso fraco,
joystick (começa, anda, mira com baixo/cima, arremessa) e AY
reg7 sem violação. Resultado: **38/38 verificações em cada versão**
(CG6, RG6 e SG6).

O que o smoke **não** prova: carregamento da fita, cores exatas,
ritmo e leitura de teclado/joystick no MAME4droid real são teste
de Marcelo no aparelho. A versão SG6 não tem hardware de referência
neste projeto e o EMU1000 não renderiza SG6; o preview SG6 vem do
emulador Z80 do smoke.
