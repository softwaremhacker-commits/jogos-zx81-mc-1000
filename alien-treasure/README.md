# Alien Treasure — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 120 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

Não se confirmou edição ZX81 de **Diamond**:
na Sinclair Library/ZXDB o título consta só
para ZX Spectrum (edições de
1988 e 1998), e as buscas no zx81stuff
e em Timex/Sinclair Computers não acharam
edição ZX81. O slug `diamond` também não
constava do `CATALOGO-ZX81.md` nem do
`repo/` do conjunto.

Substituto confirmado e ainda não
convertido (slug conferido no catálogo e no
repo): **Alien Treasure**, de Gary G.
Chandler, publicado na revista **SYNC**
v2 n4, julho/agosto de 1982, programa para
ZX80/81 com 16K, conforme o arquivo
Timex/Sinclair Computers. A pasta foi
renomeada de `diamond/` para
`alien-treasure/`.

Recriação original a partir da descrição
pública, sem ROM, código ou arte copiados.
Textos em pt-BR sem acentos (charset da
máquina).

## O jogo

Regras do original: um robô vasculha a
superfície de um planeta catando tesouros
de **1 ponto** e tesouros grandes de **10
pontos**, enquanto um monstro guarda a área
e persegue o robô; o salto leva o robô a
uma linha aleatória da **mesma coluna** —
podendo cair em cima do monstro.

**Adaptações declaradas:** campo de 16×10
com rochas, até 3 monstros (opção no
título), cota de pontos por fase (30 na
primeira, +15 por fase até 90, bônus de 20
ao fechar a cota), vidas e velocidade
configuráveis e recorde da sessão. Encostar
num monstro (ou cair nele no salto) custa
uma vida e o robô volta ao centro.

No título: **A** escolhe quantos monstros
(1/2/3), **Z** a velocidade (1/2/3), **2** as
vidas (3/4/5), **H** abre a ajuda e **M**
começa. No campo, o placar mostra pontos,
fase, vidas e a meta da fase. **T** pausa
(ENTER volta, T de novo sai para o título).

## Controles

Quem começa escolhe o controle — não misture
no meio do jogo:

- **Teclado:** comece com **M** (ou espaço/
  ENTER). **O/P** move para esquerda/direita,
  **A/Z** para cima/baixo, **M** salta na
  mesma coluna, **T** pausa. A tecla **Q** não
  é usada no teclado: ela é o "baixo" do
  joystick 1 na mesma linha da matriz.
- **Joystick 1:** comece com o **fogo** (ou
  qualquer direção). Direções movem, fogo
  salta. No MAME4droid, a opção de
  mapeamento JOYSTICK A precisa estar ligada
  nas configurações da máquina para o joystick
  entrar na matriz.

A leitura é direta da matriz pelo AY-3-8910,
com o registrador de direção (reg 7) reescrito
a cada varredura. O desenho é incremental
(só as células que mudam), sem flicker.

## Versões e fitas

Três versões, cada uma com a fita principal
(modo de jogo, `TLOAD`) e a reserva BASIC
(`LOAD` + `RUN`) — 6 builds, 12 fitas WAV/CAS,
tudo em 16 KB:

| Versão | Fita principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `alien-treasure.wav/.cas` | `alien-treasure-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `alien-treasure-mono.wav/.cas` | `alien-treasure-mono-basic.wav/.cas` |
| SG6 em blocos | `alien-treasure-sg6.wav/.cas` | `alien-treasure-sg6-basic.wav/.cas` |

Na SG6 a tela toda é de blocos (o A/S do
MC-1000 é global, pela porta $80 — não há
mistura de texto e blocos célula a célula):
campo, placar e mensagens vão em blocos e
letras de bloco.

Para carregar: copie o WAV para a pasta
`roms` ao lado do `mc1000.zip`, ligue a máquina
até o prompt do BASIC, monte e rebobine a fita
(File Manager → Cassette), digite `TLOAD`,
depois Play no Tape Control e aguarde — a tela
parada depois do `TLOAD`, antes do Play, é o
esperado. Reserva: monte o WAV `-basic`,
digite `LOAD`, Play, depois `RUN`; rebobine
antes de qualquer nova tentativa.

## Construção e teste

`./build.sh` recompila os 6 builds com o
z88dk local (`+mc1000`, `-subtype=gaming` na
fita principal, `-DMONO`/`-DSG6` nas variantes)
e confere `BSS_END < $4000` em todos:
CG6 `$2C10`, CG6-basic `$2DEE`, mono `$2C2F`,
mono-basic `$2E0D`, SG6 `$2BDA`,
SG6-basic `$2DB8`.

Smoke test Z80 sem pokes (só leitura de
variáveis), mesmo roteiro nas 3 versões —
`tests/smoke_z80.py <binário>` com o venv
`~/workspace/zacman-smoke-venv`: **35/35 na
CG6, 35/35 na RG6 e 35/35 na SG6**. O roteiro
confere modo de vídeo, título e opções
(monstros/velocidade/vidas), ajuda, início
por teclado, Q inerte no teclado, movimento,
coleta de tesouros e pontos, recorde, salto
na mesma coluna, pausa e volta, monstros
caçando o robô parado até tirar vidas, e
início por joystick com Q como baixo e fogo
saltando — além de BSS e da ausência de
violação do reg 7 do AY. Os 6 previews
(`preview`, `preview-mono`, `preview-sg6` e
os três de título) saem do próprio smoke e
foram conferidos visualmente, inclusive o
preto sobre branco da RG6.

O que o smoke **não** prova: carga de fita
(WAV/CAS no MAME4droid ou hardware), cores
exatas, ritmo real e leitura de
teclado/joystick no aparelho — isso é teste de
Marcelo no MAME4droid/hardware. A SG6 não tem
teste em hardware e o EMU1000 não renderiza
SG6.
