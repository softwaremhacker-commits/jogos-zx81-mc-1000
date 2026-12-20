# Sabotage — CCE MC-1000

**Troca declarada.** O título pedido para esta vaga da
sequência 30 era *Earth Defence*, mas as descrições
públicas mostram edição só para **ZX Spectrum** (Artic
Computing, 1983/84, clone de *Missile Command*; a ficha
da época traz "OTHER VERSIONS: None"), sem edição ZX81
confirmável. O substituto é **Sabotage** (Macronics
Systems, **ZX81 16K, 1982**, de Don Priestley), ainda
não convertido no conjunto e confirmado em descrições
públicas: sabotador contra guarda num depósito de
caixas de munição, com o computador jogando o lado não
escolhido. Como sabotador, são **10 cargas** por
partida: plantar, recuar antes de explodir, e a caixa
que detona põe fogo nas que tocam nela, em **reação em
cadeia** — caixa vale **10**, pegar o guarda na
explosão vale **800**, ser pego na própria explosão
custa **500**, e alinhar com o guarda em linha ou
coluna aberta leva **tiro**. Como guarda, é encurralar
o sabotador antes que ele atinja o **alvo principal**:
caixa destruída tira **20** e o fracasso do sabotador
rende **500**, com recordes separados por lado.

Conversão homebrew em implementação original a partir
dessas regras públicas. Nenhuma ROM foi baixada e nenhum
código, desenho ou som do original foi copiado; os
desenhos e sons foram criados para o hardware do
MC-1000.

Preparado por Marcelo Coelho Silva.

Sequência 30 do conjunto ZX 81 - MC 1000. Não publicado
no GitHub.

## O jogo

No título, **M**/espaço/ENTER começam pelo teclado e o
**fogo** do joystick começa no modo joystick; em
seguida a tela **ESCOLHA O LADO** deixa trocar entre
**SABOTADOR** (amarelo) e **GUARDA** (vermelho, de
quepe) com esquerda/direita e confirmar com M/fogo. O
depósito é uma grade de 28×17 células com pilhas de
caixas verdes geradas a cada rodada (agrupamentos
separados, para a cadeia ter começo e fim); caixas são
obstáculo para os dois lados. O alvo principal é a
caixa **vermelha** perto do centro (só no lado guarda).

**Como sabotador:** plante a carga com M/fogo na sua
célula — o pavio dura cerca de 3 segundos e a carga
pisca; corra para fora do raio (a explosão pega o 3×3
ao redor da carga e toda caixa que tocar, lado a lado,
numa caixa acesa). Caixa destruída vale **10**; se o
guarda estiver no raio, **+800** e ele volta atordoado
ao canto dele. Ser pego na própria explosão custa
**500** e uma das **3 vidas**. O guarda persegue você,
foge da carga no fim do pavio, captura por contato e
**atira** se você ficar alinhado com ele em linha ou
coluna aberta por cerca de um segundo (aviso "GUARDA
NA MIRA!"). Destruir todas as caixas rende **+500** e
abre o nível seguinte; gastar as 10 cargas encerra a
missão com o placar que tiver.

**Como guarda:** o placar começa em **1000** e cai com
o tempo; o sabotador do computador procura caixas,
planta as 10 cargas dele, foge da explosão e de vez em
quando mira o **alvo principal** — se ele cair, a
partida acaba. Caixa destruída tira **20**. Capture
encostando nele ou **atirando** (M/fogo) alinhado em
linha/coluna aberta a até 12 células: **+500** e nível
seguinte. Se ele gastar as cargas sem atingir o alvo,
ou for pego na própria explosão, também é **+500**.
Ser pego na explosão dele custa uma vida. A cada nível
o adversário anda mais rápido; vencer a rodada devolve
uma vida (máximo 3).

Adaptações declaradas desta conversão: as descrições
públicas não detalham tamanho do depósito, pavio nem
ritmo, então grade 28×17, cerca de 60–90 caixas em
agrupamentos, pavio de ~3 s, raio 3×3 com cadeia por
contato lateral, 3 vidas com reposição nos cantos,
tiro do guarda após ~1 s de alinhamento, placar do
guarda começando em 1000 caindo com o tempo, alvo
principal marcado em vermelho e níveis progressivos são
leitura jogável das regras descritas (o original tinha
200 caixas no lado sabotador e 85 no lado guarda, em
grade maior). Recordes separados por lado, guardados
só na sessão. Pausa e suporte a joystick são do padrão
do conjunto.

## As três versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `sabotage.wav/.cas`, `sabotage-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Fiel monocromática** | RG6/HGR 256×192, preto sobre branco, porta `$80=$9E` | `sabotage-mono.wav/.cas`, `sabotage-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |
| **Blocos SG6** | Semigráfico 6, 64×48 blocos, 4 cores (CSS=0) + preto, porta `$80=$60` | `sabotage-sg6.wav/.cas`, `sabotage-sg6-basic.wav/.cas` | `preview-sg6.png`, `preview-title-sg6.png` |

Escolha de vídeo: a **CG6** é a paralela colorida —
fundo azul, caixas verdes, sabotador amarelo, guarda e
alvo principal vermelhos. A **monocromática RG6** é a
fiel ao ZX81, preto sobre branco (os lados se distinguem
pela silhueta: quepe e corpo largo no guarda). A **SG6**
é o depósito em blocos sobre fundo preto, cada célula
com 2×2 blocos e HUD em fonte mini 3×3; como a cor do
SG6 é por byte de 2×3 blocos, células vizinhas dividem
a cor do byte — o alvo principal é desenhado por último
para ficar vermelho, ao custo de tingir parte da caixa
vizinha; é o limite do modo, declarado aqui.

Ressalvas do semigráfico no MC-1000 de fábrica: o A/S é
**global** na porta `$80` — a tela inteira é texto, SG4
ou SG6, **sem misturar texto com blocos**. Por isso
título, ajuda, placar e mensagens da versão SG6 vão em
letras de bloco. O **EMU1000 não renderiza SG6**: a
versão foi testada em harness próprio que decodifica o
SG6 (`tests/smoke_z80.py sabotage-sg6`) e ainda não foi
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

No título: **H** abre a ajuda, **M**/espaço/ENTER
começam pelo teclado e o **fogo** do joystick começa no
modo joystick. Na escolha do lado, esquerda/direita
trocam sabotador/guarda e M/fogo confirma. Quem abre
pelo fogo dirige de joystick (não misture os
dispositivos no meio da partida: o **Q** do teclado é a
mesma linha do "baixo" do joystick 1, e quem começa
escolhe o dispositivo).

Na partida:

- **7** sobe, **6** desce, **5** esquerda, **8** direita
  (também **O** esquerda e **P** direita); no joystick,
  as quatro direções. O passo é célula a célula e caixa
  bloqueia.
- **M**/espaço (teclado) ou **fogo** (joystick): como
  sabotador, **planta a carga**; como guarda, **atira**
  (só acerta alinhado, em linha/coluna aberta).
- **ENTER** pausa e retoma (também no modo joystick).
- **T** abandona e volta ao título. No fim, **M**/fogo
  volta ao título.

## Construção e testes

Fonte único em `src/sabotage.c` (as três versões saem
de `-DMONO` e `-DSG6`), compilado com z88dk `+mc1000`,
modo de jogo do MC-1000 (IRQ da ROM não encadeada, tick
próprio de 368 Hz, matriz lida direto pelo AY-3-8910
com o reg7 reescrito a cada varredura, desenho
incremental: só as células que mudam são redesenhadas).
`./build.sh` recompila as três versões nas duas fitas e
confere BSS < `$4000`. Sem soma de comparações booleanas
no fonte (o sccz80 miscompila esse padrão).

Tamanhos (binário / fim do BSS, limite de 16 KB com BSS <
`$4000`): CG6 gaming 15246 bytes / `$3C8E`, CG6 BASIC
14999 / `$3E6C`; mono gaming 15274 / `$3CAA`, mono BASIC
15027 / `$3E88`; SG6 gaming 14624 / `$3A20`, SG6 BASIC
14377 / `$3BFE`.

Smoke tests em emulador Z80 genérico
(`tests/smoke_z80.py`, mesmo roteiro nas três versões,
com o módulo `z80` no `PYTHONPATH`), jogados de verdade
na matriz simulada: título, ajuda e volta, início pelo
teclado com escolha do lado (8 guarda, 5 sabotador),
sabotador com 10 cargas/3 vidas/caixas, movimentos
5/8/7/6, caixa bloqueando, plantar carga e explosão em
cadeia detonando 3 caixas em fila (+30), guarda pego na
explosão (+800), pego na própria explosão (−500 e
vida), tiro do guarda alinhado, captura por contato,
cargas esgotadas encerrando a missão, lado guarda com
placar 1000 e alvo principal marcado, caixa destruída
tirando 20, tiro capturando o sabotador (+500 e nível
seguinte), alvo principal destruído encerrando, pausa e
retomada com ENTER, abandono com T e, em máquina
fresca, joystick (fogo começa, direita escolhe guarda,
quatro direções com Q descendo, fogo atira e captura,
ENTER pausa/retoma). **41/41 verificações em cada
versão** (CG6, mono RG6 e SG6). As prévias saem do
framebuffer desse teste e foram conferidas visualmente.

O que os testes não provam: carga por fita, cores
exatas, ritmo e leitura de teclado/joystick no aparelho
— isso só o teste no MAME4droid do Marcelo confirma (e,
para o SG6, se o driver do MAME renderiza o modo). Se
algo sair errado, uma foto da tela ajuda a diagnosticar.

## Arquivos

- `src/sabotage.c` — código-fonte completo e original
  (as três versões por `-DMONO`/`-DSG6`).
- `sabotage.bin` / `.cas` / `.wav` — colorida principal
  (modo de jogo/TLOAD; BSS até `$3C8E`).
- `sabotage-basic.bin` / `.cas` / `.wav` — colorida
  reserva `LOAD` + `RUN` (BSS até `$3E6C`).
- `sabotage-mono.bin` / `.cas` / `.wav` — fiel
  monocromática principal (TLOAD; BSS até `$3CAA`).
- `sabotage-mono-basic.bin` / `.cas` / `.wav` — fiel
  reserva (BSS até `$3E88`).
- `sabotage-sg6.bin` / `.cas` / `.wav` — blocos SG6
  principal (TLOAD; BSS até `$3A20`).
- `sabotage-sg6-basic.bin` / `.cas` / `.wav` — SG6
  reserva (BSS até `$3BFE`).
- `sabotage*.map` — símbolos dos builds (o smoke lê as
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
