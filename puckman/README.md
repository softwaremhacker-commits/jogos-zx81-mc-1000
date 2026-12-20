# Puckman — CCE MC-1000

**Substituto declarado:** *Lady Bug* (Universal, 1981) não
teve edição ZX81 — as descrições públicas listam arcade,
ColecoVision, Intellivision e Casio PV-1000 (como *Fighting
Bug*), sem ZX81/Timex Sinclair 1000. No lugar entrou um
clássico de labirinto confirmado no ZX81 e ainda não
convertido neste conjunto: **Puckman** (Hewson Consultants,
ZX81), descrito publicamente como o humano preso num
labirinto comendo a comida espalhada, com a energia caindo
ao andar, guardiões que o caçam, morangos mágicos que fazem
os guardiões brilhar — e, brilhantes, eles podem ser
comidos —, poucos labirintos (três na edição ZX81) e becos
sem saída. Conversão homebrew em implementação original a
partir dessas descrições públicas. Nenhuma ROM foi baixada
e nenhum código, desenho ou som do original foi copiado;
labirintos, desenhos e sons foram criados para o hardware
do MC-1000.

Preparado por Marcelo Coelho Silva.

Sequência 27 do conjunto ZX 81 - MC 1000. Não publicado
no GitHub.

## O jogo

O humano está preso no labirinto e precisa **comer toda a
comida** (os pontinhos amarelos) para passar ao próximo
labirinto. São **três labirintos** com becos sem saída, que
se repetem em ciclo com guardiões mais rápidos a cada
nível. **Andar gasta energia** (barra ENERGIA embaixo): cada
casa andada custa 1, cada comida repõe 4 (além de valer
**10 pontos**); parado, a energia não cai. Se a energia
zerar, perde uma vida.

Quatro **guardiões** caçam o humano, cada um com um alvo
próprio (direto, à frente do humano, espelhado e o que
recua para o canto quando chega perto). Encostar num
guardião comum mata. Nos quatro cantos há **morangos
mágicos**: comer um vale **50 pontos**, repõe 60 de energia
e faz os guardiões **brilhar** (piscando amarelo/vermelho;
na monocromática, piscando preto/branco) por alguns
segundos — brilhantes, eles fogem, andam mais devagar e
**podem ser comidos**, valendo **200, 400, 800 e 1.600** em
cadeia no mesmo brilho. Guardião comido renasce no centro
do labirinto após uma pausa. O morango é bônus opcional:
o nível limpa ao comer a última comida, com ou sem
morangos restantes.

São **3 vidas**, com vida extra a cada 10.000 pontos.
Morrer reposiciona humano e guardiões e enche a energia,
mas a comida já comida continua comida. Há uma breve
trégua ao entrar em cada labirinto (os guardiões esperam,
o humano já pode andar). O rumo escolhido persiste até
bater numa parede ou outro rumo ser dado, como no clássico.

Adaptações declaradas desta conversão: os três labirintos
são desenhos originais (15×21 casas, com becos), os valores
exatos de pontos, energia, tempos de brilho e velocidades,
a cadeia 200–1.600, o renascimento no centro após pausa
(em vez de olhos voltando), pausa, suporte a joystick e a
exigência de comer toda a comida para avançar. Adaptação
de cor: a paleta CSS=0 do MC6847 não tem preto, então a
versão colorida usa **fundo azul, paredes verdes vazadas,
comida e texto amarelos, morangos e dois guardiões
vermelhos** (os outros, verde e amarelo) e humano de
cabeça amarela e tronco verde; na SG6 o fundo é preto e as
paredes são azuis sólidas.

## As três versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `puckman.wav/.cas`, `puckman-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Fiel monocromática** | RG6/HGR 256×192, preto sobre branco, porta `$80=$9E` | `puckman-mono.wav/.cas`, `puckman-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |
| **Blocos SG6** | Semigráfico 6, 64×48 blocos, 4 cores (CSS=0) + preto, porta `$80=$60` | `puckman-sg6.wav/.cas`, `puckman-sg6-basic.wav/.cas` | `preview-sg6.png`, `preview-title-sg6.png` |

Escolha de vídeo: a **CG6** é a paralela colorida — fundo
azul, paredes verdes, morango e brilho pela cor. A
**monocromática RG6** é a fiel ao ZX81, preto sobre branco
(o brilho se lê pelo piscar). A **SG6** é o labirinto em
blocos sobre fundo preto, com HUD em fonte mini 3×3.

Ressalvas do semigráfico no MC-1000 de fábrica: o A/S é
**global** na porta `$80` — a tela inteira é texto, SG4
ou SG6, **sem misturar texto com blocos**. Por isso
título, ajuda e mensagens da versão SG6 vão em letras de
bloco. O **EMU1000 não renderiza SG6**: a versão foi
testada em harness próprio que decodifica o SG6
(`tests/smoke_z80.py puckman-sg6`) e ainda não foi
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

- **O** esquerda, **P** direita, **I** cima, **Q** baixo
  (também **5**/**8**/**7**/**6**); no joystick, os quatro
  rumos. O rumo persiste até a parede ou novo rumo.
- **ENTER** pausa e retoma.
- **T** abandona e volta ao título. No fim, **M**/fogo
  volta ao título.

## Construção e testes

Fonte único em `src/puckman.c` (as três versões saem de
`-DMONO` e `-DSG6`), compilado com z88dk `+mc1000`, modo
de jogo do MC-1000 (IRQ da ROM não encadeada, tick próprio
de 368 Hz, matriz lida direto pelo AY-3-8910 com o reg7
reescrito a cada varredura, desenho incremental só das
casas que mudam e do HUD). `./build.sh` recompila as três
versões nas duas fitas e confere BSS < `$4000`. Sem soma de
comparações booleanas no fonte (o sccz80 miscompila esse
padrão).

Tamanhos (binário / fim do BSS, limite de 16 KB com BSS <
`$4000`): CG6 gaming 13605 bytes / `$3625`, CG6 BASIC
13358 / `$3803`; mono gaming 13595 / `$361B`, mono BASIC
13348 / `$37F9`; SG6 gaming 13187 / `$3483`, SG6 BASIC
12940 / `$3661`.

Smoke tests em emulador Z80 genérico
(`tests/smoke_z80.py`, mesmo roteiro nas três versões,
com o módulo `z80` no `PYTHONPATH`), jogados de verdade
na matriz simulada: título, ajuda e volta, início pelo
teclado no labirinto 1 com 159 comidas, movimentos
O/P/I/Q comendo comida, parede que bloqueia sem gastar
energia, andar gastando energia em casa vazia, comida
repondo energia e pontuando, morango que faz brilhar,
comer guardião brilhante por 200 e o segundo por 400 em
cadeia, renascimento no centro, brilho que acaba,
guardião se movendo na caça, contato que mata e
reposiciona, energia zerada que mata, última comida que
limpa o labirinto e avança para o nível 2 no labirinto 2
(154 comidas), pausa e retomada com ENTER, fim de jogo ao
perder a última vida com recorde, abandono com T e, em
máquina fresca, joystick (fogo começa e os quatro rumos).
**35/35 verificações em cada versão** (CG6, mono RG6 e
SG6). As prévias saem do framebuffer desse teste e foram
conferidas visualmente.

O que os testes não provam: carga por fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso só
o teste no MAME4droid do Marcelo confirma (e, para o SG6,
se o driver do MAME renderiza o modo). Se algo sair
errado, uma foto da tela ajuda a diagnosticar.

## Arquivos

- `src/puckman.c` — código-fonte completo e original
  (as três versões por `-DMONO`/`-DSG6`).
- `puckman.bin` / `.cas` / `.wav` — colorida principal
  (modo de jogo/TLOAD; BSS até `$3625`).
- `puckman-basic.bin` / `.cas` / `.wav` — colorida
  reserva `LOAD` + `RUN` (BSS até `$3803`).
- `puckman-mono.bin` / `.cas` / `.wav` — fiel
  monocromática principal (TLOAD; BSS até `$361B`).
- `puckman-mono-basic.bin` / `.cas` / `.wav` — fiel
  reserva (BSS até `$37F9`).
- `puckman-sg6.bin` / `.cas` / `.wav` — blocos SG6
  principal (TLOAD; BSS até `$3483`).
- `puckman-sg6-basic.bin` / `.cas` / `.wav` — SG6
  reserva (BSS até `$3661`).
- `puckman*.map` — símbolos dos builds (o smoke lê as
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
