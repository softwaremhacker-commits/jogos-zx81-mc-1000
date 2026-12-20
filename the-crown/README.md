# The Crown — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 119 do conjunto **ZX 81 - MC 1000**.

## Edição ZX81 confirmada

**The Crown**, da **Symbol Software**, foi
lançado originalmente para o **ZX81 16K**
(depois também Spectrum 48K e Lynx), conforme
a resenha da *Personal Computer News* n. 47,
fevereiro de 1984, reproduzida na Sinclair
Library/ZXDB: aventura de texto ambientada
após a queda da Casa de Rof e o roubo do cetro
antigo pelos Orckind, com Invi, o Velho,
guardando a grande Coroa de Rof — a missão é
recuperar a coroa e fazer o bem vencer o mal.
O slug `the-crown` foi conferido no
`CATALOGO-ZX81.md` e no `repo/` do conjunto e
não constava de nenhum dos dois.

Recriação original a partir da descrição
pública, sem ROM, código ou arte copiados.
Textos em pt-BR sem acentos (charset da
máquina).

**Adaptação declarada:** a aventura de texto
vira **arcade de labirinto** jogável. Em cada
fase do castelo, pegue primeiro o **cetro**
(100 pontos; a coroa, verde/apagada, só
"acende" depois dele) e depois a **Coroa de
Rof** (250 pontos + 2 por segundo restante)
para avançar. Orcs patrulham e às vezes caçam
o jogador: encostar num orc (ou deixar o
relógio zerar) custa uma das 3 vidas; a
**espada** derruba o orc à frente por 50
pontos (ele volta depois de um tempo). Gemas
valem 25. São 3 labirintos que se repetem com
orcs mais rápidos nas fases seguintes.

## O jogo

No título: **A** escolhe quantos orcs (2/3/4),
**Z** o tempo por fase (90/75/60 s), **2** a
quantidade de fases (3/6/9), **H** abre a
ajuda e **M** começa. No labirinto, o placar
mostra pontos, fase, vidas e tempo; a linha de
baixo diz o objetivo ("PEGUE O CETRO" /
"PEGUE A COROA") e as mensagens de evento.
**T** pausa (ENTER volta, T de novo sai para o
título). Vencendo todas as fases, a Coroa
volta para a Casa de Rof; perdendo as vidas,
os Orckind vencem. Recorde da sessão na tela
final.

## Controles

Quem começa escolhe o controle — não misture
no meio do jogo:

- **Teclado:** comece com **M** (ou espaço/
  ENTER). **O/P** move para esquerda/direita,
  **A/Z** para cima/baixo, **M** golpeia com a
  espada na direção que você está olhando,
  **T** pausa. A tecla **Q** não é usada no
  teclado: ela é o "baixo" do joystick 1 na
  mesma linha da matriz.
- **Joystick 1:** comece com o **fogo** (ou
  qualquer direção). Direções movem, fogo
  golpeia. No MAME4droid, a opção de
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
| CG6 colorida | `the-crown.wav/.cas` | `the-crown-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-crown-mono.wav/.cas` | `the-crown-mono-basic.wav/.cas` |
| SG6 em blocos | `the-crown-sg6.wav/.cas` | `the-crown-sg6-basic.wav/.cas` |

Na SG6 a tela toda é de blocos (o A/S do
MC-1000 é global, pela porta $80 — não há
mistura de texto e blocos célula a célula):
labirinto, placar e mensagens vão em blocos e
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
CG6 `$326E`, CG6-basic `$344C`, mono `$3292`,
mono-basic `$3470`, SG6 `$318F`, SG6-basic
`$336D`.

Smoke test Z80 sem pokes (só leitura de
variáveis), mesmo roteiro nas 3 versões —
`tests/smoke_z80.py <binário>` com o venv
`~/workspace/zacman-smoke-venv`: **38/38 na
CG6, 38/38 na RG6 e 38/38 na SG6**. O roteiro
confere modo de vídeo, título e opções
(orcs/tempo/fases), ajuda, início por teclado,
Q inerte no teclado, parede segurando o
jogador, movimento nas quatro direções,
espada (cooldown), relógio andando, pausa e
volta, orcs caçando o jogador parado até
tirar as vidas e chegar à tela final com
recorde, retorno ao título e início por
joystick com Q como baixo e fogo golpeando —
além de BSS e da ausência de violação do
reg 7 do AY. Os 6 previews (`preview`,
`preview-mono`, `preview-sg6` e os três de
título) saem do próprio smoke e foram
conferidos visualmente, inclusive o preto
sobre branco da RG6.

O que o smoke **não** prova: carga de fita
(WAV/CAS no MAME4droid ou hardware), cores
exatas, ritmo real do relógio e leitura de
teclado/joystick no aparelho — isso é teste de
Marcelo no MAME4droid/hardware. A SG6 não tem
teste em hardware e o EMU1000 não renderiza
SG6.
