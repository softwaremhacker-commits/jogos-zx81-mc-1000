# Hang Glider — ZX 81 → MC 1000

Preparado por Marcelo Coelho Silva.

## Troca declarada

O cogitado era **Red Rover** (brincadeira de rua). Não foi encontrada
edição ZX81/TS1000 confirmada nas listas consultadas (NVG/WOS,
Sinclair Library, Timex/Sinclair Computers, zx81stuff): só a
brincadeira tradicional de equipes de mãos dadas.

Substituto confirmado e ainda não convertido: **Hang Glider**,
ZX81 16K da S. Electronics (1983; registro na Sinclair Library e
resenha pública no Spectrum Computing). O slug `hang-glider` foi
conferido livre no catálogo, no `repo/` e nas pastas da sequência
132 antes de fixar o substituto e de novo antes de escrever; a
pasta reservada `red-rover/` foi renomeada para `hang-glider/`.

## Mecânica (da descrição pública)

Guiar a asa-delta sobre um rio tortuoso, com vários mapas e três
asas por mapa. Tocar os prédios/montanhas das margens ou perder
altitude e cair no rio custa uma asa. Os movimentos circulares da
asa dificultam o controle, só se pontua ao pousar em segurança e
há seis graus de jogo.

## Adaptações declaradas

- Rio vertical com rolagem para baixo; a asa fica perto da base da
  tela e o rio serpenteia.
- O movimento circular virou inércia lateral: a asa demora a
  responder e continua derivando ao soltar a tecla.
- Altitude cai sozinha; subir (A) freia o avanço, picar (Z) acelera
  e perde altitude mais rápido. Térmicas amarelas devolvem
  altitude (acréscimo desta conversão).
- Pedras no rio perto das margens representam os obstáculos.
- Pouso automático ao completar a distância do mapa, pontuando
  300 + 100×mapa + 5×altitude restante; nada pontua antes do pouso.
- Grau 1–6 estreita o rio e acelera a rolagem; mapas seguintes
  também estreitam e alongam o percurso. Três asas por mapa,
  renovadas a cada pouso.
- Regras recriadas de descrições públicas, em C original: sem ROM,
  código, arte ou texto copiados. Textos em pt-BR sem acentos.

## Controles

Título: `A` grau (1–6), `Z` mapas (3/5/7), `2` som, `H` ajuda,
`M`/`ENTER` começa no teclado, fogo do joystick 1 começa no
joystick. Não misture teclado e joystick: no joystick 1, `Q` é o
baixo (picar), `I` é o cima (subir), `Y`/`1` giram.

Jogo (teclado): `O`/`P` gira, `A` sobe, `Z` pica, `D` desiste,
`:` pausa. Joystick: esquerda/direita gira, cima sobe, baixo pica,
esquerda+direita pausa.

## Versões e fitas

Três versões, cada uma com fita principal (modo de jogo, `TLOAD`)
e reserva BASIC (`LOAD` + `RUN`): 6 builds, 12 fitas WAV/CAS.

- CG6 colorida: `hang-glider`, `hang-glider-basic`
  (margens verdes, rio azul, asa amarela/vermelha)
- RG6 fiel monocromática, pretas sobre branco:
  `hang-glider-mono`, `hang-glider-mono-basic`
  (margens texturizadas, rio branco)
- SG6 em blocos: `hang-glider-sg6`, `hang-glider-sg6-basic`
  (tela toda em blocos; no MC-1000 o SG4/SG6 é global via porta
  $80, sem mistura texto+blocos célula a célula — placar e
  mensagens também em blocos)

Cada build tem `.bin` e `.map` ao lado das fitas. `./build.sh`
recompila tudo com o z88dk `+mc1000` local do Freeway e confere
`BSS_END < $4000` (cabe em 16 KB) nos seis builds:

| build | BSS_END |
|---|---|
| hang-glider | $2449 |
| hang-glider-basic | $2627 |
| hang-glider-mono | $2574 |
| hang-glider-mono-basic | $2752 |
| hang-glider-sg6 | $26D3 |
| hang-glider-sg6-basic | $28B1 |

Modo de jogo com IRQ própria, teclado direto da matriz AY
(reg7 reescrito a cada varredura), desenho incremental sem
flicker.

## Testes

Smoke Z80 sem pokes (`tests/smoke_z80.py`, mesmo roteiro nas três
versões): título, opções, ajuda, início por teclado e por
joystick, girar/subir/picar nos dois modos, queda na margem,
seguir o rio e pousar no mapa 1 pontuando, pausa, desistência,
três quedas e fim de jogo, matriz AY sem violação de direção.

- CG6: 37/37 verificações
- RG6 mono: 37/37 verificações
- SG6: 37/37 verificações

Previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
`preview-title-mono.png`, `preview-title-sg6.png`.

O smoke não prova carga de fita, cores exatas, ritmo nem leitura
de teclado/joystick no MAME4droid real — isso é teste de Marcelo
no aparelho. A versão SG6 não tem teste em hardware e o EMU1000
não renderiza SG6; a decodificação do preview SG6 segue o
datasheet do MC6847.
