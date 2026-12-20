# Berzerk — CCE MC-1000

Conversão homebrew em implementação original a partir das
descrições públicas do **Berzerk**. A edição ZX81 foi
**confirmada em descrição pública**: uma fita de seis jogos
para o ZX81 16K resenhada no *Sinclair User* nº 20 traz
Berzerk descrito como escapar de robôs, e o clone
*Berzxerk* (2018) consta de catálogo público como jogo
ZX81 16K. As regras seguem as descrições públicas do
clássico: labirinto de **paredes eletrificadas** (tocar
mata), robôs que perseguem e atiram, **50 pontos por robô
destruído** — por tiro, parede, colisão entre robôs, tiro
de outro robô ou pelo Otto —, **bônus de 10 pontos por
robô ao limpar o labirinto**, saídas no meio dos quatro
lados e o **Otto invencível**, que entra pela mesma porta
do jogador e o persegue quicando através das paredes.
Nenhuma ROM foi baixada e nenhum código, desenho,
labirinto ou som do original foi copiado; labirintos,
desenhos e sons foram criados para o hardware do MC-1000.

Preparado por Marcelo Coelho Silva.

Sequência 24 do conjunto ZX 81 - MC 1000. Não publicado
no GitHub.

## O jogo

O jogador entra por uma das quatro portas do labirinto
(16×15 células) e precisa **sair por qualquer lado** para
avançar ao próximo labirinto, entrando pelo lado oposto.
Os robôs perseguem o jogador — tentam contornar as
paredes pelo outro eixo e, encurralados nelas, explodem —
e a partir do 2º labirinto **atiram em 8 direções** quando
têm linha de tiro livre. O jogador **não corre e atira ao
mesmo tempo**: com o fogo apertado ele para e atira na
direção indicada, diagonais incluídas. Tocar parede,
robô, tiro de robô ou o Otto custa uma das **3 vidas** e
relança o mesmo labirinto pela mesma porta; vida extra a
cada 5.000 pontos. Depois de um tempo — menor com poucos
robôs e nos níveis altos — o **Otto** entra pela porta do
jogador, atravessa as paredes quicando, mata robôs no
caminho e é **invencível**: só resta fugir para a saída.

Três labirintos originais se alternam em ciclo. Robôs:
4 no nível 1, +1 por nível até 8; do nível 5 andam mais
rápido, do nível 6 o Otto anda o dobro, e os tiros dos
robôs ficam mais frequentes (e mais rápidos do nível 6).
Há uma breve trégua ao entrar em cada labirinto, para
avaliar a sala antes de os robôs partirem.

Acrescentados e declarados (adaptações desta conversão):
a trégua inicial, os robôs tentando contornar a parede
antes de morrer nela, pausa, suporte a joystick e os
valores exatos de tempo do Otto e de velocidade por
nível. Adaptação de cor: a paleta CSS=0 do MC6847 não tem
preto, então a versão colorida usa **fundo azul, paredes
amarelas, jogador verde, robôs vermelhos e Otto amarelo**;
na SG6 o fundo é preto, como no clássico.

## As três versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `berzerk.wav/.cas`, `berzerk-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Fiel monocromática** | RG6/HGR 256×192, preto sobre branco, porta `$80=$9E` | `berzerk-mono.wav/.cas`, `berzerk-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |
| **Blocos SG6** | Semigráfico 6, 64×48 blocos, 4 cores (CSS=0) + preto, porta `$80=$60` | `berzerk-sg6.wav/.cas`, `berzerk-sg6-basic.wav/.cas` | `preview-sg6.png`, `preview-title-sg6.png` |

Escolha de vídeo: a **CG6** é a paralela colorida — fundo
azul, paredes amarelas eletrificadas, jogador verde,
robôs vermelhos e Otto amarelo sorridente. A
**monocromática RG6** é a fiel ao ZX81, preto sobre
branco. A **SG6** é o labirinto em blocos sobre fundo
preto (paredes azuis, jogador verde, robôs vermelhos,
Otto amarelo), com HUD em fonte mini 3×3.

Ressalvas do semigráfico no MC-1000 de fábrica: o A/S é
**global** na porta `$80` — a tela inteira é texto, SG4
ou SG6, **sem misturar texto com blocos**. Por isso
título, ajuda e mensagens da versão SG6 vão em letras de
bloco. O **EMU1000 não renderiza SG6**: a versão foi
testada em harness próprio que decodifica o SG6
(`tests/smoke_z80.py berzerk-sg6`) e ainda não foi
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

No labirinto:

- **Q** cima, **A** baixo, **O** esquerda, **P** direita
  (também **5** esquerda, **6** baixo, **7** cima, **8**
  direita). Combinações valem: o movimento e a mira são
  em **8 direções**, diagonais incluídas.
- **M** ou **espaço** atira (teclado); **fogo** atira
  (joystick). Com o fogo apertado o jogador para e atira
  na direção indicada.
- **ENTER** pausa e retoma.
- **T** abandona e volta ao título. No fim, **M**/fogo
  volta ao título.

## Construção e testes

Fonte único em `src/berzerk.c` (as três versões saem de
`-DMONO` e `-DSG6`), compilado com z88dk `+mc1000`, modo
de jogo do MC-1000 (IRQ da ROM não encadeada, tick próprio
de 368 Hz, matriz lida direto pelo AY-3-8910 com o reg7
reescrito a cada varredura, desenho incremental do
jogador, dos robôs, do Otto, dos tiros e do HUD).
`./build.sh` recompila as três versões nas duas fitas e
confere BSS < `$4000`. Sem soma de comparações booleanas
no fonte (o sccz80 miscompila esse padrão).

Tamanhos (binário / fim do BSS, limite de 16 KB com BSS <
`$4000`): CG6 gaming 15546 bytes / `$3DBA`, CG6 BASIC
15299 / `$3F98`; mono gaming 15580 / `$3DDC`, mono BASIC
15333 / `$3FBA`; SG6 gaming 15199 / `$3C5F`, SG6 BASIC
14952 / `$3E3D`.

Smoke tests em emulador Z80 genérico
(`tests/smoke_z80.py`, mesmo roteiro nas três versões,
com o módulo `z80` no `PYTHONPATH`), jogados de verdade
na matriz simulada: título, ajuda e volta, início pelo
teclado com 4 robôs na porta esquerda, movimentos
Q/A/O/P e diagonal, tiro que abate robô por 50 com o
jogador parado ao atirar, robô que morre encurralado na
parede eletrificada, colisão robô × robô explodindo os
dois, bônus de limpar o labirinto (50 + 10 por robô),
parede que mata o jogador e relança na porta, tiro de
robô no nível 2, Otto que entra pela porta, mata robô no
caminho, resiste ao tiro e mata no contato, saída pela
direita avançando de nível e entrando pela esquerda,
pausa e retomada com ENTER, fim de jogo ao perder a
última vida com recorde, abandono com T e, em máquina
fresca, joystick (fogo começa, quatro direções, diagonal
e tiro). **35/35 verificações em cada versão** (CG6, mono
RG6 e SG6). As prévias saem do framebuffer desse teste e
foram conferidas visualmente.

O que os testes não provam: carga por fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso só
o teste no MAME4droid do Marcelo confirma (e, para o SG6,
se o driver do MAME renderiza o modo). Se algo sair
errado, uma foto da tela ajuda a diagnosticar.

## Arquivos

- `src/berzerk.c` — código-fonte completo e original
  (as três versões por `-DMONO`/`-DSG6`).
- `berzerk.bin` / `.cas` / `.wav` — colorida principal
  (modo de jogo/TLOAD; BSS até `$3DBA`).
- `berzerk-basic.bin` / `.cas` / `.wav` — colorida
  reserva `LOAD` + `RUN` (BSS até `$3F98`).
- `berzerk-mono.bin` / `.cas` / `.wav` — fiel
  monocromática principal (TLOAD; BSS até `$3DDC`).
- `berzerk-mono-basic.bin` / `.cas` / `.wav` — fiel
  reserva (BSS até `$3FBA`).
- `berzerk-sg6.bin` / `.cas` / `.wav` — blocos SG6
  principal (TLOAD; BSS até `$3C5F`).
- `berzerk-sg6-basic.bin` / `.cas` / `.wav` — SG6
  reserva (BSS até `$3E3D`).
- `berzerk*.map` — símbolos dos builds (o smoke lê as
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
