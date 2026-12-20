# Adventure Quest — ZX81 → CCE MC-1000 (troca declarada)

Preparado por Marcelo Coelho Silva.

Sequência 64 do conjunto **ZX 81 - MC 1000**.

## Troca de título

O título pedido era **The Legend of Zelda: Ocarina
of Time**. Não se confirmou edição ZX81: nas
descrições públicas consultadas é jogo de Nintendo 64
de 1998 (depois GameCube, Wii/Wii U, 3DS e Switch),
sem ZX81. O substituto é **Adventure Quest** (Level 9
Computing, 1982, ZX81, na lista pública de jogos do
ZX81): aventura em que um aprendiz de mago procura as
quatro Pedras dos Elementos e o Medalhao da Vida para
entrar na Torre Negra e derrotar o Senhor Demonio.
Conferido sem duplicata nos 252 slugs já convertidos
e nas pastas da sequência 64 ao reservar esta.

Implementação original em C (z88dk, `+mc1000`) a
partir dessa descrição pública: nenhuma ROM baixada,
nenhum código, desenho ou texto do original copiado.

## O jogo

Mapa 16×11 visto de cima, com a Torre Negra na
fileira do topo e a porta no centro. Recolha as
**4 Pedras dos Elementos** (250 pontos cada) e o
**Medalhao da Vida** (500); sem os cinco itens a
porta não abre. Lobos perseguem o mago pelo mapa:
ser alcançado (ou pisar num lobo) custa uma das três
vidas e você renasce na partida, com o lobo que matou
recuando para longe. Entrar na torre com tudo vence o
Senhor Demonio (1000 mais 100 por vida restante),
sobe o nível e traz mais lobos e obstáculos. No
título, **Z/X** escolhe a dificuldade (2/3/4 lobos no
nível 1). Sem vidas, tela final com nível, pedras,
placar e recorde.

Adaptações declaradas: mapa gráfico único em vez do
parser de texto e dos 225 locais do original, lobos
móveis, feitiço com fogo (alcance de 3 casas na
direção enfrentada, 100 pontos por lobo), poção que
vale 100 pontos e uma vida (teto 5), três vidas e
geração que garante caminho até cada item e até a
porta.

## Controles

Quem começa escolhe o controle; não misture os dois
no meio.

- **M**, espaço ou ENTER no título: teclado. **O/P**
  esquerda/direita, **I** sobe, **A** desce,
  **M**/espaço feitiço.
- **Fogo do joystick 1** no título: joystick —
  direções movem (Q é o baixo do joystick 1 na
  matriz), fogo lança o feitiço.
- **H**: ajuda. **T** durante o jogo: volta ao título.

O HUD mostra nível, pontos, vidas, pedras recolhidas
e se o medalhao já foi pego (na SG6, forma curta em
letras de bloco).

## Versões e fitas

Três versões, cada uma com fita principal (modo de
jogo, `TLOAD`) e alternativa (BASIC `LOAD` + `RUN`),
em WAV e CAS (`-Cz--fast`):

| Versão | Modo | Principal | Alternativa |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `adventure-quest.wav/.cas` | `adventure-quest-basic.wav/.cas` |
| Fiel | RG6/HGR 256×192 monocromática (`$80=$9E`) | `adventure-quest-mono.wav/.cas` | `adventure-quest-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `adventure-quest-sg6.wav/.cas` | `adventure-quest-sg6-basic.wav/.cas` |

Na SG6 a tela inteira é de blocos (o pino A/S é
global, sem mistura texto+blocos): placar e mensagens
em letras de bloco 3×3 e o mapa em blocos 64×48.
**O EMU1000 não renderiza SG6** — essa versão é para
hardware/emulador com suporte ao modo.

Para carregar: monte o WAV, rebobine, digite `TLOAD`
e dê Play; na alternativa, `LOAD`, Play e depois
`RUN`.

## Construção e limites

`./build.sh` recompila as três versões × dois
carregadores com o z88dk local e confere o limite
duro de 16 KB (BSS abaixo de `$4000`) nos seis
builds:

| Build | Bytes | BSS_END |
|---|---:|---:|
| adventure-quest.bin | 12054 | $3016 |
| adventure-quest-basic.bin | 11807 | $31F4 |
| adventure-quest-mono.bin | 12082 | $3032 |
| adventure-quest-mono-basic.bin | 11835 | $3210 |
| adventure-quest-sg6.bin | 12929 | $3381 |
| adventure-quest-sg6-basic.bin | 12682 | $355F |

Modo de jogo com página reinicializada e placar
espelhado, IRQ própria sem encadear a da ROM (tick
368 Hz), desenho incremental (só as células que
mudam, HUD e mensagem quando mudam), matriz de
teclado direta via AY com o registrador 7 reescrito
a cada varredura. Sem soma de comparações booleanas
em C/sccz80.

## Teste

`tests/smoke_z80.py` roda o mesmo roteiro nas três
versões num emulador Z80 genérico (requer `z80` e
Pillow): título, ajuda, dificuldade Z/X, início pelo
teclado, subir I pegando uma pedra, O/P/A, pegar o
medalhao, porta trancada sem as 4 pedras, feitiço com
fogo fulminando lobo, lobo tirando uma vida e
renascendo, vitória forçando os itens e entrando na
torre, nível 2 com mais lobos, fim de jogo forçando a
última vida e, em máquina fresca, início pelo fogo do
joystick com Y/1 andando, I subindo, Q (baixo)
descendo e fogo fulminando lobo. Resultado:
**30/30 nas três versões** (CG6, RG6 e SG6),
previews `preview*.png` conferidos visualmente. O
smoke não prova carga por fita, cores exatas nem
ritmo no hardware — isso fica para o teste no
MAME4droid/hardware.
