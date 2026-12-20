# Space Panic — CCE MC-1000

Conversão homebrew em implementação original a partir das
descrições públicas do **Space Panic**. A edição ZX81 foi
**confirmada em descrição pública**: *Panic*, listagem da
revista espanhola *MicroHobby* nº 23 (setembro de 1985),
depois adaptada com caracteres redefinidos como *Panic HR*
(ZX81 16K, em catálogo público), é descrita como a
implementação do clássico em que se cavam buracos para os
trabalhadores mutantes caírem e se bate neles repetidas
vezes até caírem e morrerem. O clássico é o arcade
*Space Panic* (Universal, 1980), o primeiro jogo de
plataformas com escadas: cavar buracos nas plataformas,
prender os alienígenas e derrubá-los com a pá; os mais
fortes precisam cair mais andares, com buracos alinhados
na vertical; quem escapa fica mais forte; o oxigênio é
limitado. Nenhuma ROM foi baixada e nenhum código, desenho
ou som do original foi copiado; desenhos e sons foram
criados para o hardware do MC-1000.

Preparado por Marcelo Coelho Silva.

Sequência 26 do conjunto ZX 81 - MC 1000. Não publicado
no GitHub.

## O jogo

Cinco andares ligados por duas escadas em cada vão. O
mineiro anda pelos andares, sobe e desce escadas e usa a
**pá na casa à frente**: cava um buraco no chão, tampa um
buraco vazio ou **bate no alienígena preso** naquele
buraco. Alienígena que pisa num buraco fica **preso por
cerca de 8 segundos**; se escapar, tampa o buraco e fica
**mais forte** (força 1 a 3, a cor muda: amarelo, verde,
vermelho). Batido com a pá, ele cai: **cada andar caído
conta um**, e buracos alinhados nos andares de baixo
fazem a queda continuar. Ele morre se cair andares
**maiores ou iguais à força**; senão pousa e volta a
caçar o mineiro, usando as escadas. O chão do **último
andar não se cava** (nem onde a escada desce). Cair pelo
próprio buraco é um atalho seguro para o andar de baixo.
Encostar num alienígena solto mata, e o **oxigênio**
(barra O2 embaixo) acaba com o tempo — morrer relança o
mesmo nível.

São **3 alienígenas no nível 1**, um a mais por nível até
6, com forças maiores nos níveis altos e caça mais rápida
a partir do nível 3. Pontos: **100 por andar da queda
fatal + 50 por ponto de força acima de 1** (força 2 caindo
dois andares vale 250). São **3 vidas**, com vida extra a
cada 5.000 pontos. Há uma breve trégua ao entrar em cada
nível.

Adaptações declaradas desta conversão: a pá age na casa à
frente (virar-se para o buraco antes de cavar, tampar ou
bater), os valores exatos de pontos, o tempo de prisão, a
duração do oxigênio, pausa, suporte a joystick e as
velocidades por nível. Adaptação de cor: a paleta CSS=0
do MC6847 não tem preto, então a versão colorida usa
**fundo azul, chãos vermelhos, escadas e texto amarelos,
mineiro verde** e alienígenas amarelo/verde/vermelho por
força; na SG6 o fundo é preto e as escadas são verdes.

## As três versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `space-panic.wav/.cas`, `space-panic-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Fiel monocromática** | RG6/HGR 256×192, preto sobre branco, porta `$80=$9E` | `space-panic-mono.wav/.cas`, `space-panic-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |
| **Blocos SG6** | Semigráfico 6, 64×48 blocos, 4 cores (CSS=0) + preto, porta `$80=$60` | `space-panic-sg6.wav/.cas`, `space-panic-sg6-basic.wav/.cas` | `preview-sg6.png`, `preview-title-sg6.png` |

Escolha de vídeo: a **CG6** é a paralela colorida — fundo
azul, chãos vermelhos, escadas amarelas, força do
alienígena pela cor. A **monocromática RG6** é a fiel ao
ZX81, preto sobre branco (a força se lê pelo comportamento,
sem cor). A **SG6** é o jogo em blocos sobre fundo preto,
com HUD em fonte mini 3×3.

Ressalvas do semigráfico no MC-1000 de fábrica: o A/S é
**global** na porta `$80` — a tela inteira é texto, SG4
ou SG6, **sem misturar texto com blocos**. Por isso
título, ajuda e mensagens da versão SG6 vão em letras de
bloco. O **EMU1000 não renderiza SG6**: a versão foi
testada em harness próprio que decodifica o SG6
(`tests/smoke_z80.py space-panic-sg6`) e ainda não foi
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
- **I** sobe e **Q** desce escadas (também **7**/**6**);
  no joystick, cima/baixo. É preciso estar na coluna da
  escada.
- **M** ou **espaço** usa a pá na casa à frente — cava,
  tampa ou bate no preso (teclado); **fogo** usa a pá
  (joystick).
- **ENTER** pausa e retoma.
- **T** abandona e volta ao título. No fim, **M**/fogo
  volta ao título.

## Construção e testes

Fonte único em `src/space-panic.c` (as três versões saem de
`-DMONO` e `-DSG6`), compilado com z88dk `+mc1000`, modo
de jogo do MC-1000 (IRQ da ROM não encadeada, tick próprio
de 368 Hz, matriz lida direto pelo AY-3-8910 com o reg7
reescrito a cada varredura, desenho incremental do
mineiro, dos alienígenas, dos trechos de chão e escada
apagados e do HUD). `./build.sh` recompila as três versões
nas duas fitas e confere BSS < `$4000`. Sem soma de
comparações booleanas no fonte (o sccz80 miscompila esse
padrão).

Tamanhos (binário / fim do BSS, limite de 16 KB com BSS <
`$4000`): CG6 gaming 14084 bytes / `$3804`, CG6 BASIC
13837 / `$39E2`; mono gaming 14086 / `$3806`, mono BASIC
13839 / `$39E4`; SG6 gaming 14046 / `$37DE`, SG6 BASIC
13799 / `$39BC`.

Smoke tests em emulador Z80 genérico
(`tests/smoke_z80.py`, mesmo roteiro nas três versões,
com o módulo `z80` no `PYTHONPATH`), jogados de verdade
na matriz simulada: título, ajuda e volta, início pelo
teclado no nível 1 com 3 alienígenas, movimentos O/P,
escada sobe e desce, cavar e tampar buraco, último chão
incavável, alienígena que cai no buraco e fica preso,
pancada que mata força 1 por 100, força 2 que sobrevive à
queda de um andar, buracos alinhados que matam força 2
por 250, preso que escapa mais forte tampando o buraco,
queda do mineiro pelo buraco, contato que mata, oxigênio
que acaba e mata, nível limpo avançando para o nível 2
com 4 alienígenas, pausa e retomada com ENTER, fim de
jogo ao perder a última vida com recorde, abandono com T
e, em máquina fresca, joystick (fogo começa, esquerda,
direita, sobe e desce escada e fogo cava). **36/36
verificações em cada versão** (CG6, mono RG6 e SG6). As
prévias saem do framebuffer desse teste e foram
conferidas visualmente.

O que os testes não provam: carga por fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso só
o teste no MAME4droid do Marcelo confirma (e, para o SG6,
se o driver do MAME renderiza o modo). Se algo sair
errado, uma foto da tela ajuda a diagnosticar.

## Arquivos

- `src/space-panic.c` — código-fonte completo e original
  (as três versões por `-DMONO`/`-DSG6`).
- `space-panic.bin` / `.cas` / `.wav` — colorida principal
  (modo de jogo/TLOAD; BSS até `$3804`).
- `space-panic-basic.bin` / `.cas` / `.wav` — colorida
  reserva `LOAD` + `RUN` (BSS até `$39E2`).
- `space-panic-mono.bin` / `.cas` / `.wav` — fiel
  monocromática principal (TLOAD; BSS até `$3806`).
- `space-panic-mono-basic.bin` / `.cas` / `.wav` — fiel
  reserva (BSS até `$39E4`).
- `space-panic-sg6.bin` / `.cas` / `.wav` — blocos SG6
  principal (TLOAD; BSS até `$37DE`).
- `space-panic-sg6-basic.bin` / `.cas` / `.wav` — SG6
  reserva (BSS até `$39BC`).
- `space-panic*.map` — símbolos dos builds (o smoke lê as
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
