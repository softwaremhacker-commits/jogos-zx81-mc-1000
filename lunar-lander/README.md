# Lunar Lander — CCE MC-1000

Conversão homebrew em implementação 100% original do
**Lunar Lander** (pouso lunar) associado ao Sinclair
ZX81: descer o módulo sobre a plataforma plana do
terreno lunar gastando combustível nos propulsores, com
velocidade vertical e horizontal baixas no toque; tocar
fora da plataforma ou rápido demais destrói o módulo.
Nenhuma ROM foi baixada e nenhum código, desenho ou som
de qualquer edição original foi copiado; terreno,
desenhos e sons foram criados para o hardware do
MC-1000.

**Ressalva de confirmação:** nesta sessão a busca
pública falhou duas vezes e **não foi possível confirmar
em descrições públicas qual edição ZX81 existiu nem
suas regras específicas** (editora, ano, controles e
pontuação do original). As regras implementadas são as
clássicas do gênero de pouso lunar, declaradas abaixo;
antes de publicar, conferir a edição ZX81 e ajustar
este texto (e o jogo, se as regras dela diferirem). Por
isso também não se declara troca de título: o jogo
entregue é o Lunar Lander pedido, com a confirmação
pendente.

**Preparado por Marcelo Coelho Silva.**

Sequência 19 do conjunto ZX 81 - MC 1000. Não publicado
no GitHub.

## O jogo

O módulo parte do alto, do lado oposto ao da
**plataforma** (vermelha na CG6/SG6; barra preta e
branca na monocromática), já com velocidade lateral em
direção ao centro. A gravidade acelera a queda; o
**propulsor principal** freia a descida e os
**propulsores laterais** corrigem a deriva, tudo
gastando **combustível** (900 no nível 1, −40 por
nível, mínimo 520; tanque vazio, só resta cair). O HUD
mostra pontos, nível, vidas, combustível e as
velocidades **VX/VY** (em vermelho quando acima do
limite seguro, nas versões de pixel).

Pouso vale se os pés tocarem **dentro da plataforma**
com **VY ≤ 30** e **|VX| ≤ 18** (unidades de 1/32 px
por quadro). Vale **100 + 25 por nível + combustível
restante/10 + bônus de suavidade (30 − VY) × 2** e
avança de nível: plataforma menor a partir do nível 2
(24 → 16 px), menos combustível e **vento lateral** a
partir do nível 3, alternando de sentido. Tocar fora
da plataforma ou rápido demais perde o módulo e uma
das **3 vidas**, relançando no mesmo nível; sem vidas,
fim de jogo com recorde da sessão. O terreno é gerado
de novo a cada tentativa.

Adaptações declaradas (não conferidas contra uma
edição ZX81 específica, pela ressalva acima):
propulsores laterais diretos em vez de rotação do
módulo, os limites numéricos de pouso, as 3 vidas, os
valores de pontos, o vento, a pausa e o suporte a
joystick.

## As três versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `lunar-lander.wav/.cas`, `lunar-lander-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Fiel monocromática** | RG6/HGR 256×192, preto sobre branco, porta `$80=$9E` | `lunar-lander-mono.wav/.cas`, `lunar-lander-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |
| **Blocos SG6** | Semigráfico 6, 64×48 blocos, 4 cores (CSS=0) + preto, porta `$80=$60` | `lunar-lander-sg6.wav/.cas`, `lunar-lander-sg6-basic.wav/.cas` | `preview-sg6.png`, `preview-title-sg6.png` |

Escolha de vídeo: a **CG6** é a paralela colorida —
céu azul, terreno verde, módulo amarelo, plataforma e
chama vermelhos. A **monocromática RG6** é a fiel ao
ZX81, preto sobre branco, com a plataforma marcada
por barra preta/branca e entalhes no terreno. A **SG6**
é a mesma cena em blocos sobre fundo preto (terreno
verde, plataforma vermelha), com HUD em fonte mini
3×3 (P pontos, N nível, C combustível, V vidas; sem
VX/VY por falta de espaço).

Ressalvas do semigráfico no MC-1000 de fábrica: o A/S é
**global** na porta `$80` — a tela inteira é texto, SG4
ou SG6, **sem misturar texto com blocos**. Por isso
título, ajuda e mensagens da versão SG6 vão em letras
de bloco. O **EMU1000 não renderiza SG6**: a versão foi
testada em harness próprio que decodifica o SG6
(`tests/smoke_z80.py lunar-lander-sg6`) e ainda não foi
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
hardware real pode ser preciso regenerar sem essa
opção pelo `build.sh`.

## Controles

No título: **H** abre a ajuda, **M**/espaço/ENTER
começam pelo teclado e o **fogo** do joystick começa
no modo joystick. Quem abre pelo fogo pilota de
joystick (não misture os dispositivos no meio da
partida: o **Q** do teclado é a mesma linha do
"baixo" do joystick 1, e quem começa escolhe o
dispositivo).

Pilotando:

- **M** ou **espaço** (segurar): propulsor principal
  (teclado); **Q** também sobe. No joystick, **fogo**
  ou **cima** são o propulsor.
- **O**/**P** (também **5**/**8**): propulsores
  laterais; no joystick, **esquerda**/**direita**.
- **ENTER** pausa e retoma. **T** abandona e volta ao
  título. No fim, **M**/fogo volta ao título.

## Construção e testes

Fonte único em `src/lunar-lander.c` (as três versões
saem de `-DMONO` e `-DSG6`), compilado com z88dk
`+mc1000`, modo de jogo do MC-1000 (IRQ da ROM não
encadeada, tick próprio de 368 Hz, matriz lida direto
pelo AY-3-8910 com o reg7 reescrito a cada varredura,
desenho incremental do módulo e do HUD). `./build.sh`
recompila as três versões nas duas fitas e confere BSS
< `$4000`. Sem soma de comparações booleanas no fonte
(o sccz80 miscompila esse padrão).

Tamanhos (binário / fim do BSS, limite de 16 KB com
BSS < `$4000`): CG6 gaming 10202 bytes / `$28DA`, CG6
BASIC 9955 / `$2AB8`; mono gaming 10267 / `$291B`,
mono BASIC 10020 / `$2AF9`; SG6 gaming 10234 /
`$28FA`, SG6 BASIC 9987 / `$2AD8`.

Smoke tests em emulador Z80 genérico
(`tests/smoke_z80.py`, mesmo roteiro nas três versões,
com o módulo `z80` no `PYTHONPATH`), jogados de
verdade na matriz simulada: título, ajuda e volta,
início pelo teclado, gravidade acelerando a queda,
propulsor M/Q freando e gastando combustível,
laterais O/P, pausa e retomada com ENTER, **pouso
bem-sucedido** na plataforma pontuando e avançando ao
nível 2 (plataforma menor, combustível 860), **acidente**
por toque rápido com relançamento no mesmo nível,
tanque vazio sem propulsor, acidente fora da base com
a última vida, fim de jogo com recorde, abandono com
T e, em máquina fresca, joystick (fogo começa e é o
propulsor, esquerda/direita/cima e pouso).
**30/30 verificações em cada versão** (CG6, mono RG6
e SG6). As prévias saem do framebuffer desse teste e
foram conferidas visualmente.

O que os testes não provam: carga por fita, cores
exatas, ritmo e leitura de teclado/joystick no
aparelho — isso só o teste no MAME4droid do Marcelo
confirma (e, para o SG6, se o driver do MAME renderiza
o modo). Se algo sair errado, uma foto da tela ajuda a
diagnosticar.

## Arquivos

- `src/lunar-lander.c` — código-fonte completo e
  original (as três versões por `-DMONO`/`-DSG6`).
- `lunar-lander.bin` / `.cas` / `.wav` — colorida
  principal (modo de jogo/TLOAD; BSS até `$28DA`).
- `lunar-lander-basic.bin` / `.cas` / `.wav` —
  colorida reserva `LOAD` + `RUN` (BSS até `$2AB8`).
- `lunar-lander-mono.bin` / `.cas` / `.wav` — fiel
  monocromática principal (TLOAD; BSS até `$291B`).
- `lunar-lander-mono-basic.bin` / `.cas` / `.wav` —
  fiel reserva (BSS até `$2AF9`).
- `lunar-lander-sg6.bin` / `.cas` / `.wav` — blocos
  SG6 principal (TLOAD; BSS até `$28FA`).
- `lunar-lander-sg6-basic.bin` / `.cas` / `.wav` —
  SG6 reserva (BSS até `$2AD8`).
- `lunar-lander*.map` — símbolos dos builds (o smoke
  lê as variáveis por eles).
- `build.sh` — recompila as seis variantes com o
  z88dk local do projeto do Freeway e confere BSS <
  `$4000`.
- `tests/smoke_z80.py` — smoke test em emulador Z80
  genérico, parametrizado pelo nome do binário.
- `preview.png` / `preview-title.png` — prévia do jogo
  e do título da colorida (framebuffer do smoke, ×4).
- `preview-mono.png` / `preview-title-mono.png` —
  idem, da fiel monocromática.
- `preview-sg6.png` / `preview-title-sg6.png` — idem,
  da versão em blocos SG6.
