# Robots — CCE MC-1000

**Troca declarada.** O título pedido, *Robot* (singular),
**não se confirmou como edição ZX81** em descrições
públicas: o catálogo Sinclair Library lista "Robot"
apenas para ZX Spectrum (16K/48K), sem edição ZX81. O
substituto é **Robots**, de Michael Orwin, da *Cassette
One* — onze programas de 1K para o ZX81 (código de
máquina: React, Invaders, Phantom Aliens, Maze of Death,
Planet Lander, Bouncing Letters, Bug Splat; BASIC:
I Ching, Mastermind, **Robots**, Basic Hangman) —
anunciada em *Sinclair User* (novembro de 1982) e em
*Popular Computing Weekly* (28/10/1982), conforme os
textos públicos dessas revistas no archive.org. Não
havia pasta `robots` entre os 132 jogos já convertidos
(sequências 01–33), conferido em
`jogos-zx81-mc1000-github/repo/`.

As regras do gênero foram confirmadas na descrição
pública de *Killer Robots* (Timex/Sinclair Computers,
conversão do clássico de David Ahl para Sinclair BASIC):
arena em grade, robôs perseguem o jogador **um passo
por turno** rumo a ele, o objetivo é atrair os robôs
para as **paredes eletrificadas marcadas com X**, e os
movimentos especiais são o **teleporte aleatório** e
**esperar no lugar**. A colisão entre robôs virando
monte de sucata que também destrói robôs é a regra
clássica desse jogo.

Conversão homebrew em implementação original a partir
dessas descrições públicas. Nenhuma ROM foi baixada e
nenhum código, desenho ou som do original foi copiado;
os desenhos e sons foram criados para o hardware do
MC-1000.

Preparado por Marcelo Coelho Silva.

Sequência 34 do conjunto ZX 81 - MC 1000. Não publicado
no GitHub.

## O jogo

No título, **F**/**N**/**D** escolhem o nível (fácil,
normal, difícil), **H** abre a ajuda, **M**/espaço/ENTER
começam pelo teclado e o **fogo** do joystick começa no
modo joystick. A arena é uma grade de 16×11 casas com
paredes eletrificadas (X vermelhos) espalhadas. A cada
turno você anda uma casa (inclusive na diagonal,
combinando duas direções), espera no lugar ou teleporta;
em seguida **cada robô dá um passo rumo a você**,
também na diagonal. Robô que entra numa parede X, num
monte de sucata ou em outro robô é destruído (10
pontos); a colisão de dois robôs deixa um monte de
sucata na casa. Limpar a arena vale bônus de
50 + 10×nível e sobe de nível, com mais robôs (até 14).
Se um robô alcançar você, perde uma vida e renasce no
centro, com os robôs restantes onde estão; sem vidas, o
jogo acaba. Recorde guardado só na sessão.

Níveis: **fácil** — 5 robôs e 6 paredes X no nível 1;
**normal** — 8 robôs e 8 paredes; **difícil** — 11 robôs
e 10 paredes. A cada nível, +2 robôs (teto de 14) e o
teleporte seguro repõe para 3.

Adaptações declaradas desta conversão: as descrições
públicas confirmam as regras acima, mas não os números
da edição de 1K do Orwin — grade 16×11 (a de *Killer
Robots* é 10×20), 3 vidas com renascimento no centro
(no clássico, ser pego encerra), **teleporte seguro
limitado a 3 por nível** (pousa longe de robô; o
aleatório continua ilimitado e arriscado, como no
original), movimento diagonal do jogador combinando
direções, casa bloqueada não gastando turno, pontos e
progressão de níveis são leitura jogável do tema
descrito. Pausa e suporte a joystick são do padrão do
conjunto.

## As três versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `robots.wav/.cas`, `robots-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Fiel monocromática** | RG6/HGR 256×192, preto sobre branco, porta `$80=$9E` | `robots-mono.wav/.cas`, `robots-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |
| **Blocos SG6** | Semigráfico 6, 64×48 blocos, 4 cores (CSS=0) + preto, porta `$80=$60` | `robots-sg6.wav/.cas`, `robots-sg6-basic.wav/.cas` | `preview-sg6.png`, `preview-title-sg6.png` |

Escolha de vídeo: a **CG6** é a paralela colorida —
arena xadrez verde/azul, robôs vermelhos de olhos
amarelos, paredes X vermelhas, jogador amarelo. A
**monocromática RG6** é a fiel ao ZX81, preto sobre
branco: robôs, X e jogador em silhueta preta. A **SG6**
desenha a arena em elementos de bloco (xadrez
preto/azul, robôs vermelhos, jogador e sucata amarelos);
HUD em fonte mini 3×3 e mensagens em letras de bloco.
Como a cor do SG6 é por byte de 2×3 blocos, casas
vizinhas podem dividir a cor do byte e os desenhos se
fundem um pouco — é o limite do modo, declarado aqui.

Ressalvas do semigráfico no MC-1000 de fábrica: o A/S é
**global** na porta `$80` — a tela inteira é texto, SG4
ou SG6, **sem misturar texto com blocos**. Por isso
título, ajuda, placar e mensagens da versão SG6 vão em
letras de bloco. O **EMU1000 não renderiza SG6**: a
versão foi testada em harness próprio que decodifica o
SG6 (`tests/smoke_z80.py robots-sg6`) e ainda não foi
conferida no MAME4droid nem em hardware real.

## Como carregar

Fita principal (gaming, `TLOAD`): copie o `.wav` da
versão escolhida para a pasta `roms`, ao lado de
`mc1000.zip`; inicie a máquina até o prompt do BASIC;
monte e rebobine a fita (Gerenciador de Arquivos →
Cassete); digite `TLOAD` e aperte Play no Controle da
Fita. A tela fica parada depois do `TLOAD` enquanto a
máquina escuta — é esperado.

Alternativa (BASIC): monte o `.wav` com `-basic` no
nome, digite `LOAD`, aperte Play e depois `RUN`.
Rebobine antes de tentar de novo.

As fitas foram geradas com `--fast` (para emulador); em
hardware real pode ser preciso regenerar sem essa opção
pelo `build.sh`.

## Controles

No título: **F** fácil, **N** normal, **D** difícil,
**H** ajuda, **M**/espaço/ENTER começam pelo teclado e o
**fogo** do joystick começa no modo joystick. Quem abre
pelo fogo dirige de joystick (não misture os dispositivos
no meio da partida: o **Q** do teclado é a mesma linha do
"baixo" do joystick 1, e quem começa escolhe o
dispositivo).

Na partida:

- **7** sobe, **6** desce, **5** esquerda, **8** direita
  (também **O** esquerda e **P** direita); combine duas
  para andar na diagonal. No joystick, as quatro
  direções (diagonal combinando). Casa com parede X,
  sucata ou robô bloqueia sem gastar o turno.
- **M**/espaço (teclado) ou **fogo** (joystick): espera
  um turno no lugar — os robôs andam.
- **T**: teleporte aleatório (ilimitado, pode pousar ao
  lado de um robô). No joystick, **fogo + direção**.
- **S**: teleporte seguro (3 por nível, pousa longe de
  robô). Só no teclado.
- **ENTER** pausa e retoma (também no modo joystick).
- **X** abandona e volta ao título. No fim, **M**/fogo
  volta ao título.

## Construção e testes

Fonte único em `src/robots.c` (as três versões saem de
`-DMONO` e `-DSG6`), compilado com z88dk `+mc1000`, modo
de jogo do MC-1000 (IRQ da ROM não encadeada, tick
próprio de 368 Hz, matriz lida direto pelo AY-3-8910 com
o reg7 reescrito a cada varredura, desenho incremental:
só as casas que mudam são redesenhadas). `./build.sh`
recompila as três versões nas duas fitas e confere
BSS < `$4000`. Sem soma de comparações booleanas no
fonte (o sccz80 miscompila esse padrão).

Tamanhos (binário / fim do BSS, limite de 16 KB com
BSS < `$4000`): CG6 gaming 11520 bytes / `$2E00`, CG6
BASIC 11273 / `$2FDE`; mono gaming 11558 / `$2E26`, mono
BASIC 11311 / `$3004`; SG6 gaming 11440 / `$2DB0`, SG6
BASIC 11193 / `$2F8E`.

Smoke tests em emulador Z80 genérico
(`tests/smoke_z80.py`, mesmo roteiro nas três versões,
com o módulo `z80` no `PYTHONPATH`), jogados de verdade
na matriz simulada: título, dificuldades F/N/D, ajuda e
volta, início pelo teclado no normal (nível 1, 3 vidas,
8 robôs, 3 teleportes), movimento 8/5/7/6 com o robô
perseguindo, parede bloqueando sem gastar turno, espera
com M, robô destruído na parede X, colisão de dois
robôs virando sucata, sucata destruindo robô, teleporte
aleatório T, teleporte seguro S gastando um e sem
estoque não usando, captura perdendo vida e renascendo
no centro, arena limpa subindo de nível com mais robôs
e teleportes repostos, pausa e retomada com ENTER,
última vida encerrando, abandono com X e, em máquina
fresca, joystick (fogo começa, quatro direções com Q
descendo, fogo espera um turno, fogo+direção teleporta,
ENTER pausa/retoma). **40/40 verificações em cada
versão** (CG6, mono RG6 e SG6). As prévias saem do
framebuffer desse teste e foram conferidas visualmente.

O que os testes não provam: carga por fita, cores
exatas, ritmo e leitura de teclado/joystick no aparelho
— isso só o teste no MAME4droid do Marcelo confirma (e,
para o SG6, se o driver do MAME renderiza o modo). Se
algo sair errado, uma foto da tela ajuda a diagnosticar.

## Arquivos

- `src/robots.c` — código-fonte completo e original (as
  três versões por `-DMONO`/`-DSG6`).
- `robots.bin` / `.cas` / `.wav` — colorida principal
  (modo de jogo/TLOAD; BSS até `$2E00`).
- `robots-basic.bin` / `.cas` / `.wav` — colorida reserva
  `LOAD` + `RUN` (BSS até `$2FDE`).
- `robots-mono.bin` / `.cas` / `.wav` — fiel
  monocromática principal (TLOAD; BSS até `$2E26`).
- `robots-mono-basic.bin` / `.cas` / `.wav` — fiel
  reserva (BSS até `$3004`).
- `robots-sg6.bin` / `.cas` / `.wav` — blocos SG6
  principal (TLOAD; BSS até `$2DB0`).
- `robots-sg6-basic.bin` / `.cas` / `.wav` — SG6 reserva
  (BSS até `$2F8E`).
- `robots*.map` — símbolos dos builds (o smoke lê as
  variáveis por eles).
- `build.sh` — recompila as seis variantes com o z88dk
  local do projeto do Freeway e confere BSS < `$4000`.
- `tests/smoke_z80.py` — smoke test em emulador Z80
  genérico, parametrizado pelo nome do binário.
- `preview.png` / `preview-title.png` — prévia do jogo e
  do título da colorida (framebuffer do smoke, ×4).
- `preview-mono.png` / `preview-title-mono.png` — idem,
  da fiel monocromática.
- `preview-sg6.png` / `preview-title-sg6.png` — idem, da
  versão em blocos SG6.

Preparado por Marcelo Coelho Silva.
