# Mind That Meteor — ZX81 para MC-1000

Preparado por Marcelo Coelho Silva.

## Troca declarada

O cogitado era **Operation** (jogo de tabuleiro de destreza). Não se
confirmou edição ZX81/TS1000: as buscas (NVG/WOS, Sinclair Library,
Timex/Sinclair Computers, zx81stuff) só trouxeram o jogo de tabuleiro
físico (Milton Bradley/Hasbro, pinça e cavidades) e títulos do ZX
Spectrum como Operation Wolf. Não se presumiu ZX81.

Substituto: **Mind That Meteor**, da fita ICL Super Programs para o
ZX81 de 1K (Sinclair/ICL, início dos anos 1980), descrito em resenha
da época como o programa em que o jogador guia a nave da esquerda
para a direita através do campo de meteoros. O slug
`mind-that-meteor` estava livre no catálogo, no `repo/` e nas pastas
da sequência 127 (conferido antes de fixar o substituto e de novo
antes de escrever; a pasta reservada `operation/` foi renomeada).

Recriação original em C a partir da descrição pública das regras:
nenhuma ROM, código, arte ou texto do original foi copiado. Textos
em pt-BR sem acentos.

## Mecânica

- A nave parte da esquerda e deve atravessar o campo de meteoros
  até a faixa de saída verde à direita.
- Meteoros derivam para a esquerda e ricocheteiam no topo e na
  base do campo; ao sair pela esquerda, reaparecem à direita.
- Colisão com meteoro perde uma vida e a nave recomeça à esquerda
  com invulnerabilidade breve (nave vermelha na CG6/SG6).
- Pontos: 1 por cada 8 pixels de avanço máximo na travessia, 5 por
  quase-colisão (passar raspando, uma vez por meteoro) e
  100 + 10×nível por travessia completa, com bônus de rapidez.
- Cada travessia sobe o nível: mais meteoros (até 20) e, do nível
  4 em diante, meteoros um passo mais rápidos.
- Fim de jogo ao perder todas as vidas, com pontos, travessias e
  recorde da sessão.

### Adaptações declaradas

- O original de 1K usava só a metade superior da tela para o campo;
  aqui o campo ocupa quase toda a altura, com placar no topo.
- Vidas (3 ou 5), níveis progressivos, quase-colisão, bônus de
  rapidez, opções no título e as três versões de vídeo são
  acréscimos desta conversão, não do original.
- Saída desenhada como faixa à direita; estrela de fundo é enfeite.

## Controles

- Título: **A** velocidade (1–3), **Z** meteoros (8/12/16),
  **N** vidas (3/5), **2** nível inicial (1–3), **H** ajuda.
- Começar com **M** (ou espaço/ENTER) = teclado: **O/P** esquerda/
  direita, **A/Z** cima/baixo, **ENTER** pausa, **T** volta ao
  título.
- Começar com o **fogo do joystick 1** = joystick: direções do
  joystick 1 (baixo é a linha do **Q** na matriz). Quem começa
  escolhe o modo; não misturar teclado e joystick na mesma partida
  (Q não é "baixo" no teclado).

## Versões e fitas

Três versões, cada uma com fita principal (modo de jogo, `TLOAD`) e
reserva BASIC (`LOAD` + `RUN`) — 6 builds, 12 fitas WAV/CAS:

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida (`$98`) | `mind-that-meteor` | `mind-that-meteor-basic` |
| RG6 fiel monocromática (`$9E`, pretas sobre branco) | `mind-that-meteor-mono` | `mind-that-meteor-mono-basic` |
| SG6 em blocos (`$60`) | `mind-that-meteor-sg6` | `mind-that-meteor-sg6-basic` |

Cada build gera `.bin`, `.map`, `.wav` e `.cas` com o mesmo nome.
Na SG6 a tela toda é em blocos (o pino A/S do MC-1000 é global, sem
mistura de texto e blocos célula a célula); o placar também é
desenhado em blocos.

Para carregar: copie o WAV para a pasta das ROMs, inicie a máquina
até o prompt do BASIC, monte e rebobine a fita no gerenciador de
arquivos, digite `TLOAD` e dê Play no controle da fita (a tela fica
parada enquanto a máquina escuta — é esperado). Na reserva BASIC,
monte o WAV `-basic`, digite `LOAD`, Play, e depois `RUN`; rebobine
antes de tentar de novo.

### BSS_END dos 6 builds (limite 16 KB: < `$4000`)

- `mind-that-meteor.bin` 8558 bytes, BSS_END=`$226E`
- `mind-that-meteor-basic.bin` 8311 bytes, BSS_END=`$244C`
- `mind-that-meteor-mono.bin` 8580 bytes, BSS_END=`$2284`
- `mind-that-meteor-mono-basic.bin` 8333 bytes, BSS_END=`$2462`
- `mind-that-meteor-sg6.bin` 9165 bytes, BSS_END=`$24CD`
- `mind-that-meteor-sg6-basic.bin` 8918 bytes, BSS_END=`$26AB`

## Como recompilar

```sh
./build.sh
```

Usa o z88dk local do projeto do Freeway (`+mc1000`) se existir,
senão o do PATH; confere BSS < `$4000` nos seis builds.

## Smoke test

```sh
python3 tests/smoke_z80.py mind-that-meteor
python3 tests/smoke_z80.py mind-that-meteor-mono
python3 tests/smoke_z80.py mind-that-meteor-sg6
```

Roteiro sem pokes, só leitura de variáveis e teclas simuladas:
opções A/Z/N/2, ajuda, bot que pilota com O/P/A/Z desviando dos
meteoros até completar travessias e subir de nível, pausa/retoma,
bot suicida que mira nos meteoros para colidir e perder vida, e
joystick 1 (fogo começa, teclado ignorado, direita e baixo Q
movem). Resultado: **35/35 nas três versões** (CG6, RG6 e SG6).
Os previews `preview*.png` (jogo e título nas três versões) são
gerados pelo próprio smoke e foram conferidos visualmente — na
RG6, desenhos pretos sobre fundo branco.

O que o smoke **não** prova: carga de fita, cores exatas, ritmo e
leitura de teclado/joystick no MAME4droid real são teste de
Marcelo. A SG6 não tem hardware de referência aqui e o EMU1000 não
renderiza SG6; a versão em blocos foi conferida só no emulador Z80
do smoke.

## Estrutura

- `src/mind-that-meteor.c` — fonte C único (três versões por
  `-DMONO`/`-DSG6`), modo de jogo, IRQ própria, teclado direto da
  matriz AY com reg7 reescrito, desenho incremental sem flicker.
- `build.sh` — recompila os 6 builds e confere o BSS.
- `tests/smoke_z80.py` — smoke Z80 e geração dos previews.
- `preview.png`, `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png`,
  `preview-title-sg6.png` — imagens do jogo e do título.
