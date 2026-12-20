# Mugwumps — ZX81 → MC-1000

Preparado por Marcelo Coelho Silva.

## Troca declarada

O cogitado era **Jacks** (cinco-marias). Não foi encontrada
edição ZX81/TS1000 dele nas buscas (NVG/WOS, INDEX TSLIB/NVG,
Sinclair Library, Timex/Sinclair Computers, zx81stuff): o que
aparece é o jogo de rua tradicional e títulos parecidos de
outras plataformas (Jumping Jack é ZX Spectrum), sem edição
ZX81 confirmada.

Substituto: **Mugwumps**, confirmado na lista de software
ZX81/TS1000 do Timex/Sinclair Computers, no pacote **Games
One** (Match23, Battlecard, Gunner, Mugwumps e Snark, 2K,
Software Development Associates). O slug `mugwumps` foi
conferido livre no catálogo, no repositório do conjunto e nas
pastas da sequência 131 antes de fixar o substituto e de novo
antes de escrever; a pasta reservada `jacks/` foi renomeada
para `mugwumps/`.

## O jogo

Recriação original das regras clássicas do Mugwump, sem ROM,
código, arte ou textos copiados. Quatro mugwumps estão
escondidos numa grade 10x10. Mova o cursor e varra uma casa
por tentativa: se houver um mugwump ali, ele é revelado e vale
100 pontos mais 10 por tentativa restante; se a casa estiver
vazia, o jogo mostra a distância (com uma casa decimal) até
cada mugwump ainda escondido — triangule as pistas para
achá-los. São 10 tentativas, como no clássico; achar todos
rende bônus de 50 pontos por tentativa restante. Varrer uma
casa já varrida não gasta tentativa. Ao fim, os mugwumps
restantes são revelados.

Adaptações declaradas: opções no título para 3, 4 ou 5
mugwumps e 8, 10 ou 12 tentativas, som ligado/desligado,
cursor gráfico sobre a grade (o clássico era só texto, com
coordenadas digitadas), distâncias em duas linhas no rodapé e
placar na sessão. Textos em pt-BR sem acentos.

## Controles

- Título: **A** mugwumps (3/4/5), **Z** tentativas (10/12/8),
  **2** som ligado/desligado, **H** ajuda, **M**/ENTER começa
  no teclado, fogo do joystick 1 começa no joystick. Quem
  começa escolhe o controle — não misture teclado e joystick
  na partida.
- Teclado: **O/P** esquerda/direita, **A/Z** sobe/desce o
  cursor, **M** varre a casa, **D** desiste, **:** pausa.
- Joystick 1: direções movem o cursor e fogo varre;
  esquerda+direita juntas pausam e voltam. O **Q** é o baixo
  do joystick 1 e não é usado no teclado.

## Versões e fitas

Três versões, cada uma com a fita principal de modo de jogo
(`TLOAD`) e a reserva BASIC (`LOAD` + `RUN`): 6 builds, 12
fitas WAV/CAS.

| Versão | Fitas | BSS_END (gaming / BASIC) |
| --- | --- | --- |
| CG6 colorida | `mugwumps`, `mugwumps-basic` | $25CB / $27A9 |
| RG6 fiel monocromática (preto sobre branco) | `mugwumps-mono`, `mugwumps-mono-basic` | $25F1 / $27CF |
| SG6 em blocos (tela toda em blocos, placar em letras de bloco) | `mugwumps-sg6`, `mugwumps-sg6-basic` | $26DF / $28BD |

Todos os BSS_END abaixo de $4000: cabe em 16 KB. Cada build
também gera `.bin` e `.map` ao lado das fitas. `./build.sh`
recompila os seis builds com o z88dk local (`+mc1000`) e
confere o limite.

No MC-1000 o SG4/SG6 é global (porta $80, pino A/S da tela
toda), sem mistura de texto e blocos célula a célula; por
isso a versão SG6 desenha grade, cursor, mugwumps e placar só
com blocos.

Previews: `preview.png`, `preview-mono.png`, `preview-sg6.png`
e os de título `preview-title.png`, `preview-title-mono.png`,
`preview-title-sg6.png`, conferidos visualmente (inclusive o
mono em preto sobre branco).

## Teste

`tests/smoke_z80.py <binário>` roda o mesmo roteiro nas três
versões, sem pokes: opções do título, ajuda, cursor nos
quatro sentidos, varredura vazia conferindo as distâncias
calculadas, casa repetida sem gastar tentativa, achar um
mugwump e pontuar, pausa, desistência, tentativas esgotadas
e joystick 1 (inclusive Q como baixo, fogo varrendo e
esquerda+direita para pausar).

Resultado: **41/41 verificações em cada versão** (CG6, RG6 e
SG6).

O smoke não prova carga de fita, cores exatas, ritmo nem
leitura de teclado/joystick no MAME4droid real — isso é teste
de Marcelo no aparelho. A versão SG6 não tem teste em
hardware e o EMU1000 não renderiza SG6; ela foi conferida só
no emulador Z80 do smoke e no preview em blocos.
