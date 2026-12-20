# Byte-Man — CCE MC-1000

**Substituto declarado de Mr. Do!** O *Mr. Do!* (Universal,
1982) **não teve edição ZX81**: as versões caseiras foram
para ColecoVision, Atari 2600/8-bit, Apple II, MSX, C64 e
outros, e no Sinclair ele só apareceu muito depois, como
homebrew de ZX Spectrum 48K/128K (2019) e clones como
*Magic Meanies* (Spectrum). No lugar dele, um clássico
ZX81 confirmado em descrição pública e ainda não
convertido no conjunto: **Byte-Man** (Mindseye, ZX81 16K,
código de máquina), citado na *Sinclair Programs* de
dezembro de 1983 entre os jogos "previously available
from Mindseye" e em catálogo público como *Byte
Man/Space Fighter/Bomber* e *Byteman* (Mindseye, ZX81
16K) — o come-pontos de labirinto da casa.

Conversão homebrew em implementação original a partir das
regras públicas do gênero: comer todos os pontos do
labirinto fugindo dos fantasmas, energizadores nos cantos
que os deixam assustados e comíveis em cadeia, fruta
bônus e túnel lateral. Nenhuma ROM foi baixada e nenhum
código, desenho ou som do original foi copiado; o
labirinto, os desenhos e os sons foram criados para o
hardware do MC-1000.

Preparado por Marcelo Coelho Silva.

Sequência 27 do conjunto ZX 81 - MC 1000. Não publicado
no GitHub.

## O jogo

Labirinto de **16×20 casas** com **túnel lateral** na
linha do meio (sai de um lado, volta pelo outro — os
fantasmas também usam). São **166 pontos** por nível:
162 comuns de **10 pontos** e 4 **energizadores de 50**
nos cantos. Comer todos limpa o nível. O movimento é
contínuo: a direção pedida entra na próxima esquina
livre, e encostar na parede para.

Quatro **fantasmas** com personalidades: um persegue, um
embosca quatro casas à frente, um flanqueia por trás e
um é tímido (persegue de longe, foge de perto). O
energizador os deixa **assustados por cerca de 7
segundos** (menos nos níveis altos, piscando no fim):
comê-los vale **200, 400, 800 e 1600 em cadeia** no
mesmo energizador, e o comido volta ao centro e renasce
depois de alguns segundos. A **fruta bônus** aparece
perto do centro depois de **70 pontos comidos**, por
cerca de 9 segundos, valendo **100 × nível**. Encostar
num fantasma normal mata e relança o nível **mantendo os
pontos restantes**. São **3 vidas**, com vida extra a
cada 10.000 pontos, trégua breve ao entrar em cada nível
e fantasmas mais rápidos a partir do nível 3.

Adaptações declaradas desta conversão: labirinto próprio
de 16×20 (o do original não foi copiado), valores exatos
de pontos, duração do susto e da fruta, personalidades
dos fantasmas, pausa e suporte a joystick. Adaptação de
cor: a paleta CSS=0 do MC6847 não tem preto, então a
versão colorida usa **fundo azul, paredes verdes, pontos
e jogador amarelos** e fantasmas vermelho/verde/amarelo
(assustados verdes, piscando em amarelo no fim); na SG6
o fundo é preto e as paredes são azuis.

## As três versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `byte-man.wav/.cas`, `byte-man-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Fiel monocromática** | RG6/HGR 256×192, preto sobre branco, porta `$80=$9E` | `byte-man-mono.wav/.cas`, `byte-man-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |
| **Blocos SG6** | Semigráfico 6, 64×48 blocos, 4 cores (CSS=0) + preto, porta `$80=$60` | `byte-man-sg6.wav/.cas`, `byte-man-sg6-basic.wav/.cas` | `preview-sg6.png`, `preview-title-sg6.png` |

Escolha de vídeo: a **CG6** é a paralela colorida — fundo
azul, paredes verdes, fantasmas pela cor. A
**monocromática RG6** é a fiel ao ZX81, preto sobre
branco. A **SG6** é o labirinto em blocos sobre fundo
preto, com HUD em fonte mini 3×3; como a cor do SG6 é
por byte de 2×3 blocos, paredes e pontos vizinhos
dividem a cor do byte e o desenho fica mais áspero que
nas outras duas — é o limite do modo, declarado aqui.

Ressalvas do semigráfico no MC-1000 de fábrica: o A/S é
**global** na porta `$80` — a tela inteira é texto, SG4
ou SG6, **sem misturar texto com blocos**. Por isso
título, ajuda e mensagens da versão SG6 vão em letras de
bloco. O **EMU1000 não renderiza SG6**: a versão foi
testada em harness próprio que decodifica o SG6
(`tests/smoke_z80.py byte-man-sg6`) e ainda não foi
conferida no MAME4droid nem em hardware real.

## Como carregar

Fita principal (gaming, `TLOAD`): copie o `.wav` da versão
escolhida para a pasta `roms`, ao lado de `mc1000.zip`;
inicie a máquina até o prompt do BASIC; monte e rebobine a
fita (Gerenciador de Arquivos → Cassete); digite `TLOAD` e
aperte Play no Controle da Fita. A tela fica parada depois
do `TLOAD` enquanto a máquina escuta — é esperado.

Alternativa (BASIC): monte o `.wav` com `-basic` no nome,
digite `LOAD`, aperte Play e depois `RUN`. Rebobine antes
de tentar de novo.

As fitas foram geradas com `--fast` (para emulador); em
hardware real pode ser preciso regenerar sem essa opção
pelo `build.sh`.

## Controles

No título: **H** abre a ajuda, **M**/espaço/ENTER começam
pelo teclado e o **fogo** do joystick começa no modo
joystick. Quem abre pelo fogo dirige de joystick (não
misture os dispositivos no meio da partida: o **Q** do
teclado é a mesma linha do "baixo" do joystick 1, e quem
começa escolhe o dispositivo).

Na partida:

- **O** esquerda, **P** direita (também **5** esquerda e
  **8** direita); no joystick, esquerda/direita.
- **I** sobe e **Q** desce (também **7**/**6**); no
  joystick, cima/baixo. A direção pedida entra na
  próxima esquina livre.
- **ENTER**, **M**/espaço (teclado) ou **fogo**
  (joystick) pausam e retomam.
- **T** abandona e volta ao título. No fim, **M**/fogo
  volta ao título.

## Construção e testes

Fonte único em `src/byte-man.c` (as três versões saem de
`-DMONO` e `-DSG6`), compilado com z88dk `+mc1000`, modo
de jogo do MC-1000 (IRQ da ROM não encadeada, tick próprio
de 368 Hz, matriz lida direto pelo AY-3-8910 com o reg7
reescrito a cada varredura, desenho incremental do
jogador, dos fantasmas, das casas do labirinto apagadas
e do HUD). `./build.sh` recompila as três versões nas
duas fitas e confere BSS < `$4000`. Sem soma de
comparações booleanas no fonte (o sccz80 miscompila esse
padrão).

Tamanhos (binário / fim do BSS, limite de 16 KB com BSS <
`$4000`): CG6 gaming 14063 bytes / `$37EF`, CG6 BASIC
13816 / `$39CD`; mono gaming 14010 / `$37BA`, mono BASIC
13763 / `$3998`; SG6 gaming 14111 / `$381F`, SG6 BASIC
13864 / `$39FD`.

Smoke tests em emulador Z80 genérico
(`tests/smoke_z80.py`, mesmo roteiro nas três versões,
com o módulo `z80` no `PYTHONPATH`), jogados de verdade
na matriz simulada: título, ajuda e volta, início pelo
teclado no nível 1 com 166 pontos, movimentos O/P/I/Q,
parede que bloqueia, ponto comum de 10, energizador de
50 que assusta os fantasmas, fantasma comido por 200 e
cadeia de 400, susto que acaba, fruta que aparece após
70 pontos e vale 100, túnel lateral atravessando a tela,
contato que mata e relança mantendo os pontos restantes,
nível limpo avançando para o nível 2 com pontos novos,
pausa e retomada com ENTER, fim de jogo ao perder a
última vida com recorde, abandono com T e, em máquina
fresca, joystick (fogo começa, esquerda, direita, sobe,
desce e fogo pausa/retoma). **36/36 verificações em cada
versão** (CG6, mono RG6 e SG6). As prévias saem do
framebuffer desse teste e foram conferidas visualmente.

O que os testes não provam: carga por fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso só
o teste no MAME4droid do Marcelo confirma (e, para o SG6,
se o driver do MAME renderiza o modo). Se algo sair
errado, uma foto da tela ajuda a diagnosticar.

## Arquivos

- `src/byte-man.c` — código-fonte completo e original
  (as três versões por `-DMONO`/`-DSG6`).
- `byte-man.bin` / `.cas` / `.wav` — colorida principal
  (modo de jogo/TLOAD; BSS até `$37EF`).
- `byte-man-basic.bin` / `.cas` / `.wav` — colorida
  reserva `LOAD` + `RUN` (BSS até `$39CD`).
- `byte-man-mono.bin` / `.cas` / `.wav` — fiel
  monocromática principal (TLOAD; BSS até `$37BA`).
- `byte-man-mono-basic.bin` / `.cas` / `.wav` — fiel
  reserva (BSS até `$3998`).
- `byte-man-sg6.bin` / `.cas` / `.wav` — blocos SG6
  principal (TLOAD; BSS até `$381F`).
- `byte-man-sg6-basic.bin` / `.cas` / `.wav` — SG6
  reserva (BSS até `$39FD`).
- `byte-man*.map` — símbolos dos builds (o smoke lê as
  variáveis por eles).
- `build.sh` — recompila as seis variantes com o z88dk
  local do projeto do Freeway e confere BSS < `$4000`.
- `tests/smoke_z80.py` — smoke test em emulador Z80
  genérico, parametrizado pelo nome do binário.
- `preview.png` / `preview-title.png` — prévia do jogo e
  do título da colorida (framebuffer do smoke, ×4).
- `preview-mono.png` / `preview-title-mono.png` — idem, da
  fiel monocromática.
- `preview-sg6.png` / `preview-title-sg6.png` — idem, da
  versão em blocos SG6.

Preparado por Marcelo Coelho Silva.
