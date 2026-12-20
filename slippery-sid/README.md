# Slippery Sid — CCE MC-1000

Conversão homebrew em implementação original do
**Slippery Sid**, o clássico jogo da cobra do Sinclair
ZX81: Sid desliza sem parar pelo campo e o jogador só
muda o rumo dele para comer as maçãs; cada maçã faz Sid
**crescer** e o jogo **acelerar**; bater na parede ou no
próprio corpo custa uma vida. Nenhuma ROM foi baixada e
nenhum código, desenho ou som do original foi copiado;
campo, desenhos e sons foram criados para o hardware do
MC-1000.

**Preparado por Marcelo Coelho Silva.**

Sequência 19 do conjunto ZX 81 - MC 1000. Não publicado
no GitHub.

## O jogo

Sid parte do centro do campo (28×20 células) andando
para a direita, com 5 segmentos. Ele **não para**: o
jogador só vira o rumo, e a meia-volta direta é
recusada (seria bater no próprio pescoço). Cada **maçã**
vale **10 pontos** e aumenta Sid em 1 segmento. A cada
5 maçãs aparece uma **maçã dourada** temporária e
piscante: **50 pontos** e +3 de comprimento, se Sid
chegar antes de ela sumir. A cada **8 maçãs** sobe o
nível: Sid acelera e surgem **blocos** no campo (barras
laterais no nível 2, mais duas no 3, barras horizontais
no 4 e uma coluna central no 5 em diante). Parede,
bloco ou o próprio corpo custam uma das **3 vidas** e
relançam Sid no centro, mantendo pontos e nível; sem
vidas, fim de jogo com recorde da sessão.

Acrescentados e declarados (adaptações desta conversão,
não regras confirmadas do original): as 3 vidas, os
valores de pontos, a maçã dourada temporária, os níveis
com blocos e aceleração nos moldes acima, pausa e
suporte a joystick.

## As três versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `slippery-sid.wav/.cas`, `slippery-sid-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Fiel monocromática** | RG6/HGR 256×192, preto sobre branco, porta `$80=$9E` | `slippery-sid-mono.wav/.cas`, `slippery-sid-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |
| **Blocos SG6** | Semigráfico 6, 64×48 blocos, 4 cores (CSS=0) + preto, porta `$80=$60` | `slippery-sid-sg6.wav/.cas`, `slippery-sid-sg6-basic.wav/.cas` | `preview-sg6.png`, `preview-title-sg6.png` |

Escolha de vídeo: a **CG6** é a paralela colorida —
campo verde, paredes e blocos azuis, Sid amarelo de
cabeça vermelha, maçã vermelha e dourada amarela. A
**monocromática RG6** é a fiel ao ZX81, preto sobre
branco. A **SG6** é o campo em blocos sobre fundo preto
(Sid verde de cabeça amarela, paredes azuis, maçã
vermelha), com HUD em fonte mini 3×3; cada célula do
campo é 2×2 elementos.

Ressalvas do semigráfico no MC-1000 de fábrica: o A/S é
**global** na porta `$80` — a tela inteira é texto, SG4
ou SG6, **sem misturar texto com blocos**. Por isso
título, ajuda e mensagens da versão SG6 vão em letras de
bloco. O **EMU1000 não renderiza SG6**: a versão foi
testada em harness próprio que decodifica o SG6
(`tests/smoke_z80.py slippery-sid-sg6`) e ainda não foi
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

No campo (Sid anda sozinho; você só vira o rumo):

- **Q** cima, **A** baixo, **O** esquerda, **P** direita
  (também **5** esquerda, **6** baixo, **7** cima, **8**
  direita), ou as quatro direções do joystick.
- **ENTER** pausa e retoma.
- **T** abandona e volta ao título. No fim, **M**/fogo
  volta ao título.

## Construção e testes

Fonte único em `src/slippery-sid.c` (as três versões saem
de `-DMONO` e `-DSG6`), compilado com z88dk `+mc1000`,
modo de jogo do MC-1000 (IRQ da ROM não encadeada, tick
próprio de 368 Hz, matriz lida direto pelo AY-3-8910 com
o reg7 reescrito a cada varredura, desenho incremental:
cabeça nova entra e só a cauda é apagada). `./build.sh`
recompila as três versões nas duas fitas e confere BSS <
`$4000`. Sem soma de comparações booleanas no fonte (o
sccz80 miscompila esse padrão).

Tamanhos (binário / fim do BSS, limite de 16 KB com BSS <
`$4000`): CG6 gaming 10007 bytes / `$2817`, CG6 BASIC
9760 / `$29F5`; mono gaming 10046 / `$283E`, mono BASIC
9799 / `$2A1C`; SG6 gaming 9978 / `$27FA`, SG6 BASIC
9731 / `$29D8`.

Smoke tests em emulador Z80 genérico
(`tests/smoke_z80.py`, mesmo roteiro nas três versões,
com o módulo `z80` no `PYTHONPATH`), jogados de verdade
na matriz simulada: título, ajuda e volta, início pelo
teclado, rumos Q/O/A/P em quadrado, meia-volta recusada,
maçã comida com crescimento, maçã dourada valendo 50,
parede matando e relançando, próprio corpo matando,
nível subindo na oitava maçã com aceleração, bloco do
nível 2 matando, pausa e retomada com ENTER, fim de
jogo ao perder a última vida com recorde, abandono com T
e, em máquina fresca, joystick (fogo começa, quatro
direções e meia-volta recusada). **30/30 verificações em
cada versão** (CG6, mono RG6 e SG6). As prévias saem do
framebuffer desse teste e foram conferidas visualmente.

O que os testes não provam: carga por fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso só
o teste no MAME4droid do Marcelo confirma (e, para o SG6,
se o driver do MAME renderiza o modo). Se algo sair
errado, uma foto da tela ajuda a diagnosticar.

## Arquivos

- `src/slippery-sid.c` — código-fonte completo e original
  (as três versões por `-DMONO`/`-DSG6`).
- `slippery-sid.bin` / `.cas` / `.wav` — colorida principal
  (modo de jogo/TLOAD; BSS até `$2817`).
- `slippery-sid-basic.bin` / `.cas` / `.wav` — colorida
  reserva `LOAD` + `RUN` (BSS até `$29F5`).
- `slippery-sid-mono.bin` / `.cas` / `.wav` — fiel
  monocromática principal (TLOAD; BSS até `$283E`).
- `slippery-sid-mono-basic.bin` / `.cas` / `.wav` — fiel
  reserva (BSS até `$2A1C`).
- `slippery-sid-sg6.bin` / `.cas` / `.wav` — blocos SG6
  principal (TLOAD; BSS até `$27FA`).
- `slippery-sid-sg6-basic.bin` / `.cas` / `.wav` — SG6
  reserva (BSS até `$29D8`).
- `slippery-sid*.map` — símbolos dos builds (o smoke lê as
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
