# Super Nine — ZX81 → MC-1000

Preparado por Marcelo Coelho Silva.

## Troca declarada

O cogitado era **Perfection**, o jogo de encaixe contra o relógio.
Não foi encontrada edição ZX81/TS1000 dele nas buscas (NVG/WOS,
Sinclair Library, Timex/Sinclair Computers, zx81stuff): o Perfection
localizado é o jogo de mesa de encaixar 25 peças antes de a bandeja
pular, sem edição para o ZX81 confirmada.

Substituto: **Super Nine** (Romik Software, 1982), pacote ZX81 de
9 jogos de 1K, confirmado na lista de jogos do ZX81 e em anúncio da
época na revista Computer and Video Games ("Super Nine - 9 1K
games"). O slug `super-nine` foi conferido livre no catálogo, no
repositório do conjunto e nas pastas da sequência 129 antes de fixar
o substituto e de novo antes de escrever.

## O jogo

Recriação original, sem ROM, código, arte ou textos copiados. Os 9
jogos de 1K do pacote viram 9 minijogos em sequência numa arena só:
em cada um, pegue a cota de estrelas (3 no primeiro, até 11 no
nono) antes de o tempo acabar, fugindo das patrulhas que quicam
pelos blocos. Cada minijogo muda nome, cota, disposição dos blocos
e ritmo das patrulhas; a terceira patrulha só entra a partir do
segundo minijogo. Estrela vale 10 + 5 por minijogo; fechar um
minijogo rende bônus de 2 pontos por segundo restante. São 3 vidas
para os 9 minijogos: encostar numa patrulha custa uma vida e volta
ao ponto de partida do minijogo. Vencer os 9 encerra a partida.

Adaptações declaradas: o conteúdo individual dos 9 jogos de 1K do
pacote original não é reproduzido — a conversão recria a ideia do
pacote (nove joguinhos curtos em sequência) com uma mecânica única
de coletar e fugir, impulso no fogo, opções de nível/tempo/som no
título e placar na sessão. Textos em pt-BR sem acentos.

## Controles

- Título: **A** nível (1–3), **Z** tempo por minijogo (30/45/20 s),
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
| CG6 colorida | `super-nine`, `super-nine-basic` | $283C / $2A1A |
| RG6 fiel monocromática (preto sobre branco) | `super-nine-mono`, `super-nine-mono-basic` | $2862 / $2A40 |
| SG6 em blocos (tela toda em blocos, placar em letras de bloco) | `super-nine-sg6`, `super-nine-sg6-basic` | $29A0 / $2B7E |

Todos os BSS_END abaixo de $4000: cabe em 16 KB. Cada build também
gera `.bin` e `.map` ao lado das fitas. `./build.sh` recompila os
seis builds com o z88dk local (`+mc1000`) e confere o limite.

No MC-1000 o SG4/SG6 é global (porta $80, pino A/S da tela toda),
sem mistura de texto e blocos célula a célula; por isso a versão
SG6 desenha arena, entidades e placar só com blocos.

Previews: `preview.png`, `preview-mono.png`, `preview-sg6.png` e os
de título `preview-title.png`, `preview-title-mono.png`,
`preview-title-sg6.png`, conferidos visualmente (inclusive o mono
em preto sobre branco).

## Teste

`tests/smoke_z80.py <binário>` roda o mesmo roteiro nas três
versões, sem pokes: opções do título, ajuda, movimento nos quatro
sentidos, impulso, pegar estrela e pontuar, patrulha acertando e
tirando vida, pausa, desistência, tempo esgotado e joystick 1
(inclusive Q como baixo e esquerda+direita para pausar).

Resultado: **39/39 verificações em cada versão** (CG6, RG6 e SG6).

O smoke não prova carga de fita, cores exatas, ritmo nem leitura de
teclado/joystick no MAME4droid real — isso é teste de Marcelo no
aparelho. A versão SG6 não tem teste em hardware e o EMU1000 não
renderiza SG6; ela foi conferida só no emulador Z80 do smoke e no
preview em blocos.
