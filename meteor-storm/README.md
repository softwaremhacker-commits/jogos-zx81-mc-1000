# Meteor Storm — CCE MC-1000

**Edição ZX81 confirmada em descrições públicas**: a
lista de jogos do ZX81 traz *Meteor Storm* (1982,
**DK'Tronics**) e as descrições do jogo (The End Wiki e
Grouvee, com o mesmo texto) dizem: você controla uma
**base no rodapé** da tela, movendo-se para a esquerda e
para a direita, e precisa **destruir com o laser ou
desviar dos meteoros que caem**, ao longo de **cinco
ondas**; há um **botão de pânico** que remove todos os
meteoros da tela, mas usá-lo **reduz o bônus**; a onda
termina quando a base é atingida e a seguinte vem com os
meteoros caindo mais rápido; antes de começar, escolhem-se
três níveis de dificuldade, **Slow, Fast e Expert**. Não
confundir com o *Meteor Storm* do ZX Spectrum (Quicksilva,
1982, clone de Asteroids): este é o do ZX81.

Conversão homebrew em implementação original a partir
dessas descrições públicas. Nenhuma ROM foi baixada e
nenhum código, desenho ou som do original foi copiado;
desenhos e sons foram criados para o hardware do MC-1000.

Preparado por Marcelo Coelho Silva.

Sequência 29 do conjunto ZX 81 - MC 1000. Não publicado
no GitHub.

## O jogo

A base desliza pelo rodapé sob a chuva de meteoros
(alguns derivam de lado enquanto caem). O **laser** é um
feixe vertical instantâneo: destrói o meteoro mais baixo
alinhado com a base, com recarga curta entre disparos.
São **cinco ondas**: cada onda só termina quando um
meteoro **atinge a base** — aí o **bônus** que restou é
pago e a onda seguinte cai mais rápido e mais densa. O
bônus de cada onda começa em **500** e **decai com o
tempo**; o **botão de pânico** limpa todos os meteoros da
tela de uma vez, custando **100 do bônus** (sem pontos por
eles). Meteoro destruído vale **20**; meteoro que bate no
chão sem acertar a base (desviado) vale **5**. No título,
**O/P** escolhe o nível — **LENTO, RÁPIDO ou EXPERT**
(Slow/Fast/Expert) — que define a velocidade de queda e a
densidade desde a primeira onda.

Adaptações declaradas desta conversão: as descrições
públicas não trazem a tabela de pontos nem as taxas, então
os valores (20/5, bônus de 500 decaindo, pânico a −100,
teto de 30000 pontos), a deriva lateral de parte dos
meteoros, a recarga do laser, a pausa e o suporte a
joystick são desta versão. Adaptação de cor: a paleta
CSS=0 do MC6847 não tem preto, então a versão colorida usa
**fundo azul, meteoros vermelhos com amarelo, base verde/
amarela/vermelha sobre solo verde e laser amarelo**.

## As três versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `meteor-storm.wav/.cas`, `meteor-storm-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Fiel monocromática** | RG6/HGR 256×192, preto sobre branco, porta `$80=$9E` | `meteor-storm-mono.wav/.cas`, `meteor-storm-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |
| **Blocos SG6** | Semigráfico 6, 64×48 blocos, 4 cores (CSS=0) + preto, porta `$80=$60` | `meteor-storm-sg6.wav/.cas`, `meteor-storm-sg6-basic.wav/.cas` | `preview-sg6.png`, `preview-title-sg6.png` |

Escolha de vídeo: a **CG6** é a paralela colorida —
fundo azul, meteoros vermelhos. A **monocromática RG6** é
a fiel ao ZX81, preto sobre branco. A **SG6** é o jogo em
blocos sobre fundo preto, com HUD em fonte mini 3×3.

Ressalvas do semigráfico no MC-1000 de fábrica: o A/S é
**global** na porta `$80` — a tela inteira é texto, SG4
ou SG6, **sem misturar texto com blocos**. Por isso
título, ajuda e mensagens da versão SG6 vão em letras de
bloco. O **EMU1000 não renderiza SG6**: a versão foi
testada em harness próprio que decodifica o SG6
(`tests/smoke_z80.py meteor-storm-sg6`) e ainda não foi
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

No título: **O/P** escolhe o nível (LENTO/RÁPIDO/EXPERT),
**H** abre a ajuda, **M**/espaço/ENTER começam pelo
teclado e o **fogo** do joystick começa no modo joystick.
Quem abre pelo fogo dirige de joystick (não misture os
dispositivos no meio da partida: o **Q** do teclado é a
mesma linha do "baixo" do joystick 1, e quem começa
escolhe o dispositivo).

Na partida:

- **O** esquerda, **P** direita (também **5** esquerda e
  **8** direita); no joystick, esquerda/direita.
- **M**/espaço (teclado) ou **fogo** (joystick): laser.
- **B** (teclado) ou **cima** (joystick): botão de pânico
  — limpa os meteoros, −100 do bônus.
- **ENTER** pausa e retoma.
- **T** abandona e volta ao título. No fim, **M**/fogo
  volta ao título.

## Construção e testes

Fonte único em `src/meteor-storm.c` (as três versões saem
de `-DMONO` e `-DSG6`), compilado com z88dk `+mc1000`,
modo de jogo do MC-1000 (IRQ da ROM não encadeada, tick
próprio de 368 Hz, matriz lida direto pelo AY-3-8910 com o
reg7 reescrito a cada varredura, desenho incremental da
base, dos meteoros e do feixe, com apagamento só da área
exposta). `./build.sh` recompila as três versões nas duas
fitas e confere BSS < `$4000`. Sem soma de comparações
booleanas no fonte (o sccz80 miscompila esse padrão).

Tamanhos (binário / fim do BSS, limite de 16 KB com BSS <
`$4000`): CG6 gaming 9160 bytes / `$24C8`, CG6 BASIC
8913 / `$26A6`; mono gaming 9193 / `$24E9`, mono BASIC
8946 / `$26C7`; SG6 gaming 9327 / `$256F`, SG6 BASIC
9080 / `$274D`.

Smoke tests em emulador Z80 genérico
(`tests/smoke_z80.py`, mesmo roteiro nas três versões,
com o módulo `z80`), jogados de verdade na matriz
simulada: título no nível lento, O/P ciclando
LENTO→RÁPIDO→EXPERT→RÁPIDO, ajuda e volta, início pelo
teclado na onda 1 com bônus 500, meteoros surgindo,
movimentos O/P, laser destruindo o alinhado por 20 e
errando o desalinhado, pânico com B limpando a tela e
custando 100 do bônus sem pontos, desvio no chão valendo
5, bônus decaindo, acerto fechando a onda e pagando o
bônus, onda 2 abrindo com bônus novo, pausa e retomada
com ENTER, acertos nas ondas 3, 4 e 5, fim de jogo após a
quinta onda com recorde, volta ao título, abandono com T
e, em máquina fresca, joystick (fogo começa, esquerda,
direita, fogo atira e cima é o pânico).
**33/33 verificações em cada versão** (CG6, mono RG6 e
SG6). As prévias saem do framebuffer desse teste e foram
conferidas visualmente.

O que os testes não provam: carga por fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso só
o teste no MAME4droid do Marcelo confirma (e, para o SG6,
se o driver do MAME renderiza o modo). Se algo sair
errado, uma foto da tela ajuda a diagnosticar.

## Arquivos

- `src/meteor-storm.c` — código-fonte completo e original
  (as três versões por `-DMONO`/`-DSG6`).
- `meteor-storm.bin` / `.cas` / `.wav` — colorida principal
  (modo de jogo/TLOAD; BSS até `$24C8`).
- `meteor-storm-basic.bin` / `.cas` / `.wav` — colorida
  reserva `LOAD` + `RUN` (BSS até `$26A6`).
- `meteor-storm-mono.bin` / `.cas` / `.wav` — fiel
  monocromática principal (TLOAD; BSS até `$24E9`).
- `meteor-storm-mono-basic.bin` / `.cas` / `.wav` — fiel
  reserva (BSS até `$26C7`).
- `meteor-storm-sg6.bin` / `.cas` / `.wav` — blocos SG6
  principal (TLOAD; BSS até `$256F`).
- `meteor-storm-sg6-basic.bin` / `.cas` / `.wav` — SG6
  reserva (BSS até `$274D`).
- `meteor-storm*.map` — símbolos dos builds (o smoke lê as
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
