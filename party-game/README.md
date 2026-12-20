# Party Game — ZX81 → MC-1000

Preparado por Marcelo Coelho Silva.

## Troca declarada

O cogitado era **Ants in the Pants**, o jogo de festa de mesa
(1969) em que formigas de plástico são lançadas para dentro de
uma calça. Não foi encontrada edição ZX81/TS1000 dele nas buscas
(NVG/WOS, Sinclair Library, Timex/Sinclair Computers,
zx81stuff): o Ants in the Pants localizado é só o jogo de mesa,
sem edição para o ZX81 confirmada.

Substituto: **Party Game** (Tyrant, 1982), confirmado na lista
de jogos do ZX81; o zx81stuff registra a fita "Party Games" na
coleção ZX81. O slug `party-game` foi conferido livre no
catálogo, no repositório do conjunto e nas pastas da sequência
130 antes de fixar o substituto e de novo antes de escrever.

## O jogo

Recriação original, sem ROM, código, arte ou textos copiados.
A festa tem 6 rodadas (balões, bolo, música, danças, presentes
e brinde): em cada uma, estoure a cota de balões (4 na primeira,
até 9 na sexta) antes de o tempo acabar. Cada balão nasce
embaixo e sobe pela sala — se escapar pelo teto, nasce outro.
Fuja das abelhas que quicam entre as mesas; a terceira abelha
só entra a partir da terceira rodada. Balão vale 10 + 5 por
rodada; fechar uma rodada rende bônus de 2 pontos por segundo
restante. São 3 vidas para as 6 rodadas: encostar numa abelha
custa uma vida e volta ao ponto de partida da rodada. Vencer
as 6 encerra a festa.

Adaptações declaradas: o conteúdo da fita original não é
reproduzido — a conversão recria a ideia de jogo de festa com
uma mecânica única de estourar balões e fugir de abelhas,
impulso no fogo, opções de nível/tempo/som no título e placar
na sessão. Textos em pt-BR sem acentos.

## Controles

- Título: **A** nível (1–3), **Z** tempo por rodada (30/45/20 s),
  **2** som ligado/desligado, **H** ajuda, **M**/ENTER começa no
  teclado, fogo do joystick 1 começa no joystick. Quem começa
  escolhe o controle — não misture teclado e joystick na partida.
- Teclado: **O/P** esquerda/direita, **A/Z** sobe/desce, **M**
  impulso (anda 3 casas, com recarga), **D** desiste, **:** pausa.
- Joystick 1: direções e fogo (impulso); esquerda+direita juntas
  pausam e voltam. O **Q** é o baixo do joystick 1 e não é usado
  no teclado.

## Versões e fitas

Três versões, cada uma com a fita principal de modo de jogo
(`TLOAD`) e a reserva BASIC (`LOAD` + `RUN`): 6 builds, 12 fitas
WAV/CAS.

| Versão | Fitas | BSS_END (gaming / BASIC) |
| --- | --- | --- |
| CG6 colorida | `party-game`, `party-game-basic` | $2884 / $2A62 |
| RG6 fiel monocromática (preto sobre branco) | `party-game-mono`, `party-game-mono-basic` | $28AA / $2A88 |
| SG6 em blocos (tela toda em blocos, placar em letras de bloco) | `party-game-sg6`, `party-game-sg6-basic` | $29E8 / $2BC6 |

Todos os BSS_END abaixo de $4000: cabe em 16 KB. Cada build também
gera `.bin` e `.map` ao lado das fitas. `./build.sh` recompila os
seis builds com o z88dk local (`+mc1000`) e confere o limite.

No MC-1000 o SG4/SG6 é global (porta $80, pino A/S da tela toda),
sem mistura de texto e blocos célula a célula; por isso a versão
SG6 desenha sala, entidades e placar só com blocos.

Previews: `preview.png`, `preview-mono.png`, `preview-sg6.png` e os
de título `preview-title.png`, `preview-title-mono.png`,
`preview-title-sg6.png`, conferidos visualmente (inclusive o mono
em preto sobre branco).

## Teste

`tests/smoke_z80.py <binário>` roda o mesmo roteiro nas três
versões, sem pokes: opções do título, ajuda, movimento nos quatro
sentidos, impulso, estourar balão e pontuar, abelha acertando e
tirando vida, pausa, desistência, tempo esgotado e joystick 1
(inclusive Q como baixo e esquerda+direita para pausar).

Resultado: **39/39 verificações em cada versão** (CG6, RG6 e SG6).

O smoke não prova carga de fita, cores exatas, ritmo nem leitura de
teclado/joystick no MAME4droid real — isso é teste de Marcelo no
aparelho. A versão SG6 não tem teste em hardware e o EMU1000 não
renderiza SG6; ela foi conferida só no emulador Z80 do smoke e no
preview em blocos.
