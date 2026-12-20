# Carnival — CCE MC-1000

Conversão homebrew em implementação original a partir das
descrições públicas do **Carnival**. A edição ZX81 foi
**confirmada em catálogo público**: a Sinclair Library
lista *Carnival* para **ZX81 16K** (editora não
registrada), ao lado da edição Spectrum 48K da Eclipse
(1984) e do arcade de 1980. As regras seguem as
descrições públicas do clássico: galeria de tiro de
parque de diversões com três fileiras de alvos, rifle na
base com balas contadas, roda de cachimbos, painel
especial, letras B-O-N-U-S, patos que comem balas e fase
bônus do urso. Nenhuma ROM foi baixada e nenhum código,
desenho ou som do original foi copiado; desenhos e sons
foram criados para o hardware do MC-1000.

Preparado por Marcelo Coelho Silva.

Sequência 26 do conjunto ZX 81 - MC 1000. Não publicado
no GitHub.

## O jogo

Você comanda o **rifle** na base da galeria e atira para
cima, **um tiro por vez**, com **balas contadas**: 65 na
primeira galeria, 55 nas seguintes. Acabar as balas com
alvos ou cachimbos de pé encerra o jogo — não erre à toa.

- **Três fileiras de alvos** correm em sentidos
  alternados (topo esquerda→direita, meio ao contrário,
  baixo esquerda→direita); quem sai de uma fileira desce
  para a seguinte e quem sai da de baixo volta ao topo.
  São 24 alvos: **corujas e coelhos** valem **50/30/10**
  conforme a fileira (topo/meio/baixo, +10 por galeria),
  **placas "5" e "10"** dão balas extras e as **letras
  B-O-N-U-S** estão espalhadas pelas fileiras.
- **Letras BONUS**: acerte na ordem para ganhar o bônus.
  O valor é fixado ao acertar o **B** (200 + 20 por alvo
  já derrubado: derrube o resto antes do B para valer
  mais) e pago ao acertar o **S**. Letra fora de ordem
  cancela o bônus da galeria.
- **Patos**: patos novos entram com o tempo, e o pato que
  escapa da fileira de baixo **voa até a fileira de
  balas e come 10 balas**. Pato em voo abatido vale **0**
  — atire mesmo assim, antes que ele coma.
- **Roda de cachimbos**: 8 cachimbos giram no topo. O
  valor (começa em 90) cai 1 a cada tiro que não acerta
  cachimbo; **dois cachimbos da mesma cor em tiros
  seguidos valem 4×** o valor no segundo.
- **Painel especial** à esquerda: aparece de vez em
  quando com **+ ou − pontos ou balas**; o valor positivo
  cai com o tempo, o negativo fica parado até sumir.
  Atire só se valer a pena.
- **Nota musical** à direita: atire nela para
  ligar/desligar a valsa de fundo.
- **Fase do urso**: limpar todos os alvos e cachimbos
  paga **50 por bala que sobrou** e abre a fase bônus —
  de 1 a 4 ursos (um por galeria, até 4) atravessam em
  andares; cada acerto vale **50**, inverte o rumo do
  urso e o acelera, com munição livre. Quando os ursos
  saem de cena, começa a galeria seguinte, mais rápida.

Adaptações declaradas desta conversão: os valores exatos
de pontos e de balas, a fórmula do bônus, o piso de 10
no valor do cachimbo, o teto de patos novos por galeria,
a munição livre na fase do urso, pausa e suporte a
joystick. Adaptação de cor: a paleta CSS=0 do MC6847 não
tem preto, então a versão colorida usa **fundo azul,
corujas e cachimbos vermelhos, coelhos e rifle verdes,
patos e letras amarelos**; o quarto par de cachimbos é
azul com miolo amarelo na CG6 (azul puro na SG6, de fundo
preto) e, na monocromática, os pares se distinguem pela
posição na roda.

## As três versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `carnival.wav/.cas`, `carnival-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Fiel monocromática** | RG6/HGR 256×192, preto sobre branco, porta `$80=$9E` | `carnival-mono.wav/.cas`, `carnival-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |
| **Blocos SG6** | Semigráfico 6, 64×48 blocos, 4 cores (CSS=0) + preto, porta `$80=$60` | `carnival-sg6.wav/.cas`, `carnival-sg6-basic.wav/.cas` | `preview-sg6.png`, `preview-title-sg6.png` |

Escolha de vídeo: a **CG6** é a paralela colorida — fundo
azul, corujas vermelhas, coelhos verdes, patos amarelos.
A **monocromática RG6** é a fiel ao ZX81, preto sobre
branco. A **SG6** é o jogo em blocos sobre fundo preto,
com HUD em fonte mini 3×3.

Ressalvas do semigráfico no MC-1000 de fábrica: o A/S é
**global** na porta `$80` — a tela inteira é texto, SG4
ou SG6, **sem misturar texto com blocos**. Por isso
título, ajuda e mensagens da versão SG6 vão em letras de
bloco. O **EMU1000 não renderiza SG6**: a versão foi
testada em harness próprio que decodifica o SG6
(`tests/smoke_z80.py carnival-sg6`) e ainda não foi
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
- **M** atira (teclado); **fogo** atira (joystick). Um
  tiro por vez, e cada tiro gasta uma bala na galeria.
- **ENTER** pausa e retoma.
- **T** abandona e volta ao título. No fim, **M**/fogo
  volta ao título.

## Construção e testes

Fonte único em `src/carnival.c` (as três versões saem de
`-DMONO` e `-DSG6`), compilado com z88dk `+mc1000`, modo
de jogo do MC-1000 (IRQ da ROM não encadeada, tick próprio
de 368 Hz, matriz lida direto pelo AY-3-8910 com o reg7
reescrito a cada varredura, desenho incremental do rifle,
dos alvos, dos cachimbos, do tiro, dos ursos e do HUD;
alvos se movem em grupos escalonados para caber no
quadro). `./build.sh` recompila as três versões nas duas
fitas e confere BSS < `$4000`. Sem soma de comparações
booleanas no fonte (o sccz80 miscompila esse padrão).

Tamanhos (binário / fim do BSS, limite de 16 KB com BSS <
`$4000`): CG6 gaming 15427 bytes / `$3D43`, CG6 BASIC
15180 / `$3F21`; mono gaming 15472 / `$3D70`, mono BASIC
15225 / `$3F4E`; SG6 gaming 15475 / `$3D73`, SG6 BASIC
15228 / `$3F51`.

Smoke tests em emulador Z80 genérico
(`tests/smoke_z80.py`, mesmo roteiro nas três versões,
com o módulo `z80` no `PYTHONPATH`), jogados de verdade
na matriz simulada: título, ajuda e volta, início pelo
teclado na galeria 1 com 24 alvos e 65 balas, movimentos
O/P, coruja do topo por 50 gastando bala, coelho de baixo
por 10, placa de +5 balas, letras B-O-N-U-S na ordem com
valor fixado no B e bônus pago no S, letra fora de ordem
cancelando, cachimbo pelo valor e par da mesma cor em
tiros seguidos por 4×, erro derrubando o valor do
cachimbo, painel especial tirando pontos e dando balas,
nota desligando e religando a música, pato em voo comendo
10 balas, pato em voo abatido por 0, pato escapando da
fileira de baixo, galeria limpa pagando a sobra de balas
a 50 cada, fase do urso com acerto por 50 invertendo o
rumo sem gastar bala, urso saindo e galeria 2 com 55
balas, pausa e retomada com ENTER, fim de jogo ao errar a
última bala com recorde, abandono com T e, em máquina
fresca, joystick (fogo começa, esquerda, direita e fogo
atira gastando bala). **41/41 verificações em cada
versão** (CG6, mono RG6 e SG6). As prévias saem do
framebuffer desse teste e foram conferidas visualmente.

O que os testes não provam: carga por fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso só
o teste no MAME4droid do Marcelo confirma (e, para o SG6,
se o driver do MAME renderiza o modo). Se algo sair
errado, uma foto da tela ajuda a diagnosticar.

## Arquivos

- `src/carnival.c` — código-fonte completo e original
  (as três versões por `-DMONO`/`-DSG6`).
- `carnival.bin` / `.cas` / `.wav` — colorida principal
  (modo de jogo/TLOAD; BSS até `$3D43`).
- `carnival-basic.bin` / `.cas` / `.wav` — colorida
  reserva `LOAD` + `RUN` (BSS até `$3F21`).
- `carnival-mono.bin` / `.cas` / `.wav` — fiel
  monocromática principal (TLOAD; BSS até `$3D70`).
- `carnival-mono-basic.bin` / `.cas` / `.wav` — fiel
  reserva (BSS até `$3F4E`).
- `carnival-sg6.bin` / `.cas` / `.wav` — blocos SG6
  principal (TLOAD; BSS até `$3D73`).
- `carnival-sg6-basic.bin` / `.cas` / `.wav` — SG6
  reserva (BSS até `$3F51`).
- `carnival*.map` — símbolos dos builds (o smoke lê as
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
