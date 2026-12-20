# Kalabrasz — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 122 do conjunto **ZX 81 - MC 1000**.

## Troca declarada e confirmação

**Canasta não se confirmou** como edição
ZX81: buscas públicas nas listas NVG/WOS de
snaps ZX81, Sinclair Library, Timex/Sinclair
Computers e zx81stuff não trouxeram nenhuma
edição ZX81 de Canasta (só o jogo de cartas
clássico e versões de outras plataformas).
O slug `canasta` também não constava do
`CATALOGO-ZX81.md` nem do `repo/`.

Substituto confirmado: **Kalabriasz**, na
**Cassette 3 de Michael Orwin** (8 programas
para ZX81 16K), anunciado na **Sinclair User
de novembro de 1982** como "world's silliest
card game, full of pointless complicated
rules". O slug `kalabrasz` não constava do
catálogo, do `repo/` nem das pastas paralelas
da sequência 122 (uno, spades, euchre) —
conferido antes da conversão. A pasta foi
renomeada de `canasta/` para `kalabrasz/`.

É o **Calabrasella** clássico, recriado de
descrições públicas das regras, sem ROM,
código ou arte copiados. Textos em pt-BR sem
acentos (charset da máquina).

## O jogo

Você é o **solista** contra duas CPUs aliadas:

- Baralho de **40 cartas** (sem 8, 9 e 10),
  12 para cada um e 4 no monte.
- Ordem de força: **3, 2, A, K, Q, J, 7, 6, 5, 4**.
  Sem trunfo; **seguir o naipe é obrigatório**
  (carta fora do naipe tendo o naipe é recusada).
- Pontos: **A = 3, 3 = 2, K/Q/J = 1**; a última
  vaza vale **3 + os pontos do monte** (talão).
  Total da mão: **35 pontos**.
- Antes das vazas, você pode **trocar cartas
  com o monte**: marque com M e confirme com
  ENTER (joystick: fogo marca, cima confirma).
- A mão vale a **diferença** (seus pontos menos
  os da dupla); a partida vai até a meta.

**Adaptações declaradas:** troca limitada a
0/2/4 cartas (opção **Z** no título), sem o
pedido do 3 nem a troca aberta do original;
as CPUs não trocam; você é sempre o solista;
meta de 20/35/50 (opção **A**); quem sai na
primeira mão é a opção **2** (você/CPU1/CPU2)
e gira nas mãos seguintes. **H** abre a ajuda,
**M** começa, **T** pausa (ENTER volta, T de
novo sai para o título).

## Controles

Quem começa escolhe o controle — não misture
no meio do jogo:

- **Teclado:** comece com **M** (ou espaço/
  ENTER). **O/P** move o cursor na mão, **M**
  marca/joga a carta, **ENTER** confirma a
  troca, **T** pausa. A tecla **Q** não é usada
  no teclado: ela é o "baixo" do joystick 1 na
  mesma linha da matriz.
- **Joystick 1:** comece com o **fogo** (ou
  qualquer direção). Esquerda/direita move o
  cursor, fogo marca/joga, cima confirma a
  troca. No MAME4droid, a opção de mapeamento
  JOYSTICK A precisa estar ligada nas
  configurações da máquina para o joystick
  entrar na matriz.

A leitura é direta da matriz pelo AY-3-8910,
com o registrador de direção (reg 7) reescrito
a cada varredura. O desenho é incremental
(mão, vaza e linhas do placar que mudam), sem
flicker.

## Versões e fitas

Três versões, cada uma com a fita principal
(modo de jogo, `TLOAD`) e a reserva BASIC
(`LOAD` + `RUN`) — 6 builds, 12 fitas WAV/CAS,
tudo em 16 KB:

| Versão | Fita principal | Reserva BASIC |
|---|---|---|
| CG6 colorida (feltro verde) | `kalabrasz.wav/.cas` | `kalabrasz-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `kalabrasz-mono.wav/.cas` | `kalabrasz-mono-basic.wav/.cas` |
| SG6 em blocos | `kalabrasz-sg6.wav/.cas` | `kalabrasz-sg6-basic.wav/.cas` |

Na SG6 a tela toda é de blocos (o A/S do
MC-1000 é global, pela porta $80 — não há
mistura de texto e blocos célula a célula):
cartas alinhadas às células 2×3 com o valor
vazado na cor do naipe, placar e mensagens em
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
CG6 `$3461`, CG6-basic `$363F`, mono `$3468`,
mono-basic `$3646`, SG6 `$3515`,
SG6-basic `$36F3`.

Smoke test Z80 sem pokes (só leitura de
variáveis), mesmo roteiro nas 3 versões —
`tests/smoke_z80.py <binário>` com o venv
`~/workspace/.venvs/life-smoke`: **43/43 na
CG6, 43/43 na RG6 e 43/43 na SG6**. O roteiro
confere modo de vídeo, título e opções
(meta/troca/quem sai), ajuda, início por
teclado, Q inerte no teclado, cursor, troca
no limite recusada e confirmada, a mão
inteira de 12 vazas com o baralho íntegro o
tempo todo (40 cartas, soma dos ids 780, sem
repetição), ninguém furando o naipe, pontos
somando 35, diferença coerente, mão seguinte,
pausa e volta, e início por joystick com
cursor, marca, confirmação e carta jogada —
além de BSS e da ausência de violação do
reg 7 do AY. Os 6 previews (`preview`,
`preview-mono`, `preview-sg6` e os três de
título) saem do próprio smoke e foram
conferidos visualmente, inclusive o preto
sobre branco da RG6.

O que o smoke **não** prova: carga de fita
(WAV/CAS no MAME4droid ou hardware), cores
exatas, ritmo real e leitura de
teclado/joystick no aparelho — isso é teste de
Marcelo no MAME4droid/hardware. A SG6 não tem
teste em hardware e o EMU1000 não renderiza
SG6.
