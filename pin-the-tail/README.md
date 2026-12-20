# Pin the Tail — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Original confirmado (sem troca)

"Pinning the Tail on the Donkey" abre **The ZX81 Pocket Book**
(Trevor Toms, Phipps Associates, 1981), como programa de 1K de
RAM para o ZX81: rodando em FAST, a tela apaga ao apertar a
tecla e o jogador adivinha por quanto tempo segurar; ao soltar,
o rabo se estica até o burro — tocar pontua, segurar demais
machuca o burro, e o objetivo é pregar no mínimo de
tentativas. A Sinclair Library registra o livro e a resenha da
época cita o programa pelo nome. Não é o jogo de festa genérico
nem uma edição de ZX Spectrum: a edição ZX81 de livro está
confirmada, então não houve troca de título. O slug
`pin-the-tail` estava livre no catálogo, no `repo/` e na
sequência 133 (conferido antes de fixar e de novo antes de
escrever).

Recriação original em C a partir das regras públicas, com
textos em pt-BR sem acentos e desenho próprio: sem ROM, código
ou arte copiados do original.

## O jogo e as adaptações

- Cada rodada o burro aparece por cerca de 2,5 s, com o alvo
  marcado na garupa e uma barra do tempo de memorizar; depois
  a tela fica cega (só o poste de partida), como o FAST do
  original.
- Segure a tecla: o rabo se estica invisível a partir do
  poste. Solte na hora que julgar certa: o burro reaparece com
  o rabo pregado onde você soltou.
- Pontos pela distância da ponta ao alvo: até 3 = 100 ("NA
  MOSCA"), até 8 = 70 ("PREGADO", conta acerto), até 16 = 40
  ("QUASE LA"), passar mais de 16 pelo corpo = 10 ("AI
  MACHUCOU", como o dano do original), curto demais = 0.
- A garupa muda de lugar a cada rodada (distância e altura).
- Opções no título: **A** alterna 3/5/7 rodadas, **B** alterna
  a velocidade do rabo (lenta/normal/rápida). Vence quem acerta
  pelo menos metade das rodadas; recorde e vitórias ficam na
  tela de título.
- Adaptações declaradas: a fase de memorizar com barra, as
  faixas de pontos, rodadas e velocidades são desta conversão;
  no original de 1K era uma tentativa por vez, sem placar de
  rodadas. O núcleo — tela cega, segurar e soltar na hora,
  passar machuca — é o do original.

## Controles

- Título: **A** rodadas, **B** velocidade, **H** ajuda,
  **M**/ENTER/espaço joga no teclado; fogo ou direção do
  joystick 1 joga no joystick. Quem começa escolhe o controle;
  não misture teclado e joystick na mesma partida.
- Teclado: segure **M** para esticar o rabo e solte para
  pregar; **T** pausa (ENTER volta, **T** de novo sai para o
  título), **R** recomeça a partida. **Q** é o baixo do
  joystick 1 e fica inerte no teclado.
- Joystick 1: segure o **fogo** e solte para pregar (sem pausa
  nem recomeço no joystick).

## Versões e fitas

Três versões, cada uma com a fita principal (modo de jogo,
`TLOAD`) e a reserva BASIC (`LOAD` + `RUN`): 6 builds, 12
fitas WAV/CAS, com `.bin`/`.map` ao lado.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `pin-the-tail` | `pin-the-tail-basic` |
| RG6 fiel monocromática (preto sobre branco) | `pin-the-tail-mono` | `pin-the-tail-mono-basic` |
| SG6 em blocos (placar em blocos) | `pin-the-tail-sg6` | `pin-the-tail-sg6-basic` |

Na SG6 a tela toda é de blocos semigráficos: no MC-1000 o
SG4/SG6 é global pela porta `$80`, sem mistura de texto e
blocos célula a célula, então o placar também é desenhado em
blocos. O EMU1000 não renderiza SG6 e não há teste em hardware
real dessa versão.

Para carregar: copie o WAV para a pasta `roms` ao lado do
`mc1000.zip`, ligue a máquina até o prompt do BASIC, monte e
rebobine a fita, digite `TLOAD` e aperte Play. Se não carregar,
use a fita `-basic` correspondente: monte, `LOAD`, Play, e
depois `RUN` (rebobine antes de tentar de novo).

## Build

`./build.sh` recompila as três variantes (CG6, `-DMONO`,
`-DSG6`), cada uma gaming e BASIC, com o z88dk local do projeto
do Freeway (alvo `+mc1000`), e confere `BSS_END < $4000`
(16 KB) nos seis builds:

- `pin-the-tail.bin` — BSS_END `$24C2`
- `pin-the-tail-basic.bin` — BSS_END `$26A0`
- `pin-the-tail-mono.bin` — BSS_END `$24E7`
- `pin-the-tail-mono-basic.bin` — BSS_END `$26C5`
- `pin-the-tail-sg6.bin` — BSS_END `$26AC`
- `pin-the-tail-sg6-basic.bin` — BSS_END `$288A`

Modo de jogo com IRQ própria de tick, teclado lido direto da
matriz pelo AY-3-8910 (registrador 7 reescrito a cada
varredura), desenho incremental sem flicker e sem padrões que
o sccz80 miscompila (ex.: soma de comparações booleanas).

## Smoke

`tests/smoke_z80.py` roda o mesmo roteiro nas três versões em
emulador Z80 genérico, sem pokes (só leitura de variáveis):
opções A/B, ajuda, Q inerte no teclado, pausa e recomeço,
pregar curto demais (0), pregar preciso (acerto), passar e
machucar (10), partida completa de 3 rodadas até o fim e
joystick (fogo segura/solta e acerta, baixo não prega), com
conferência do modo de vídeo, do BSS e do registrador 7 do AY.
Resultado: **37/37 verificações em cada versão** (CG6, RG6 e
SG6), e os 6 previews PNG (`preview*.png`,
`preview-title*.png`) foram conferidos visualmente — a RG6 é
preta sobre branco.

O smoke não prova carga de fita, cores exatas, ritmo nem
leitura de teclado/joystick no MAME4droid real: isso é teste de
Marcelo no aparelho. A SG6, além disso, não tem teste em
hardware e o EMU1000 não a renderiza.

Preparado por Marcelo Coelho Silva.
