# Jaws — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Troca declarada: Telephone → Jaws

O cogitado era **Telephone** (telefone sem fio), mas não há
edição ZX81/TS1000 confirmada desse jogo: no ZX81,
"Telephone" é uma agenda telefônica (Sinclair Cassette 3,
1981, de negócios e casa), e o jogo *Telephone* consta na
Sinclair Library como ZX Spectrum 16K (1982), sem edição
ZX81. Nas buscas (Sinclair Library, Timex/Sinclair
Computers, NVG/WOS) não apareceu um Telephone de ZX81 como
jogo. Por isso houve troca, com a pasta renomeada de
`telephone/` para `jaws/` dentro da sequência 134.

Substituto: **Jaws**, de **The ZX81 Pocket Book** (Trevor
Toms, Phipps Associates, 1981), página 71, programa para
ZX81 de 16K: você controla o tubarão que aterroriza quatro
nadadores inocentes e tenta pegar todos no mínimo de
movimentos. As teclas 5, 6, 7 e 8 mudam o rumo do tubarão
sem precisar segurar a tecla; os quatro nadadores começam
em posições aleatórias, cada um nadando numa direção
diferente, a um quarto da sua velocidade, e ricocheteiam
ao chegar à borda da tela. O slug `jaws` estava livre no
catálogo, no `repo/` e na sequência 134 (conferido antes de
fixar o substituto e de novo antes de escrever).

Recriação original em C a partir das regras públicas, com
textos em pt-BR sem acentos e desenho próprio: sem ROM,
código ou arte copiados do original.

## O jogo e as adaptações

- Você é o tubarão vermelho no mar cercado. Ele nada sem
  parar no rumo atual; as teclas só mudam o rumo, como no
  original. Encostar num nadador pega o nadador (+100).
- Os nadadores começam em posições aleatórias, cada um numa
  direção distinta, a 1/4 da velocidade do tubarão, e
  ricocheteiam na borda do mar.
- O placar mostra maré, pontos, quantos faltam, o tempo e
  os movimentos (mudanças de rumo) — o objetivo do original
  é pegar todos no mínimo de movimentos.
- Pegar todos limpa a maré, com bônus de 5 pontos por
  segundo restante, e a maré seguinte recomeça com
  nadadores mais rápidos (1/3 e depois 1/2 da velocidade).
  Se o tempo acabar, a partida termina.
- Opções no título: **A** alterna 4/6/8 nadadores, **B**
  alterna a velocidade do tubarão (lento/normal/rápido).
  Recorde e marés limpas ficam na tela de título.
- Adaptações declaradas: tempo por maré, pontos e bônus,
  opções de nadadores e velocidade e as marés seguintes
  são desta conversão; no original de livro era uma caçada
  só, contando os movimentos. O núcleo — tubarão de rumo
  persistente, quatro nadadores lentos ricocheteando — é o
  do original.

## Controles

- Título: **A** nadadores, **B** velocidade, **H** ajuda,
  **M**/ENTER/espaço joga no teclado; fogo ou direção do
  joystick 1 joga no joystick. Quem começa escolhe o
  controle; não misture teclado e joystick na mesma
  partida.
- Teclado: **O** esquerda, **P** direita, **A** sobe,
  **Z** desce — ou as teclas do original, **5** esquerda,
  **6** desce, **7** sobe, **8** direita. **T** pausa
  (ENTER volta, **T** de novo sai para o título), **R**
  recomeça a partida. **Q** é o baixo do joystick 1 e fica
  inerte no teclado.
- Joystick 1: direções mudam o rumo (sem pausa nem
  recomeço no joystick).

## Versões e fitas

Três versões, cada uma com a fita principal (modo de jogo,
`TLOAD`) e a reserva BASIC (`LOAD` + `RUN`): 6 builds, 12
fitas WAV/CAS, com `.bin`/`.map` ao lado.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `jaws` | `jaws-basic` |
| RG6 fiel monocromática (preto sobre branco) | `jaws-mono` | `jaws-mono-basic` |
| SG6 em blocos (placar em blocos) | `jaws-sg6` | `jaws-sg6-basic` |

Na SG6 a tela toda é de blocos semigráficos: no MC-1000 o
SG4/SG6 é global pela porta `$80`, sem mistura de texto e
blocos célula a célula, então o placar também é desenhado
em blocos. O EMU1000 não renderiza SG6 e não há teste em
hardware real dessa versão.

Para carregar: copie o WAV para a pasta `roms` ao lado do
`mc1000.zip`, ligue a máquina até o prompt do BASIC, monte
e rebobine a fita, digite `TLOAD` e aperte Play. Se não
carregar, use a fita `-basic` correspondente: monte,
`LOAD`, Play, e depois `RUN` (rebobine antes de tentar de
novo).

## Build

`./build.sh` recompila as três variantes (CG6, `-DMONO`,
`-DSG6`), cada uma gaming e BASIC, com o z88dk local do
projeto do Freeway (alvo `+mc1000`), e confere
`BSS_END < $4000` (16 KB) nos seis builds:

- `jaws.bin` — BSS_END `$26C7`
- `jaws-basic.bin` — BSS_END `$28A5`
- `jaws-mono.bin` — BSS_END `$26E8`
- `jaws-mono-basic.bin` — BSS_END `$28C6`
- `jaws-sg6.bin` — BSS_END `$2832`
- `jaws-sg6-basic.bin` — BSS_END `$2A10`

Modo de jogo com IRQ própria de tick, teclado lido direto
da matriz pelo AY-3-8910 (registrador 7 reescrito a cada
varredura), desenho incremental sem flicker e sem padrões
que o sccz80 miscompila (ex.: soma de comparações
booleanas).

## Smoke

`tests/smoke_z80.py` roda o mesmo roteiro nas três versões
em emulador Z80 genérico, sem pokes (só leitura de
variáveis): opções A/B, ajuda, quatro direções distintas
dos nadadores, Q inerte no teclado, teclas 6/5 do original
mudando o rumo, pausa e recomeço, perseguir e pegar o
primeiro nadador, pegar todos com bônus de maré limpa,
maré 2 recomeçando e joystick (baixo desce e persegue até
pegar), com conferência do modo de vídeo, do BSS e do
registrador 7 do AY. Resultado: **31/31 verificações em
cada versão** (CG6, RG6 e SG6), e os 6 previews PNG
(`preview*.png`, `preview-title*.png`) foram conferidos
visualmente — a RG6 é preta sobre branco.

O smoke não prova carga de fita, cores exatas, ritmo nem
leitura de teclado/joystick no MAME4droid real: isso é
teste de Marcelo no aparelho. A SG6, além disso, não tem
teste em hardware e o EMU1000 não a renderiza.

Preparado por Marcelo Coelho Silva.
