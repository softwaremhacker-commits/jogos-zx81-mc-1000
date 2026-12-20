# Fruit Collector — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Troca declarada: Spin the Bottle → Fruit Collector

O cogitado era **Spin the Bottle**, mas não há edição
ZX81/TS1000 confirmada desse jogo: nas buscas (NVG/WOS,
Sinclair Library, Timex/Sinclair Computers, zx81stuff)
só aparece a brincadeira de festa e jogos modernos
homônimos. Por isso houve troca, com a pasta renomeada de
`spin-the-bottle/` para `fruit-collector/` dentro da
sequência 138.

Substituto: **Fruit Collector**, listagem para o ZX81
publicada na *Sinclair Programs* de maio de 1983, p. 11
(sumário da seção ZX-81 da edição). O slug
`fruit-collector` estava livre no catálogo, no `repo/` e
na sequência 138 (conferido antes de fixar o substituto
e de novo antes de escrever).

Recriação original em C, com textos em pt-BR sem acentos
e desenho próprio: sem ROM, código ou arte copiados do
original.

## O jogo e as adaptações

Descrição pública da mecânica original não foi localizada
além do título no sumário da revista; a mecânica abaixo
foi recriada a partir do título, com adaptações
declaradas:

- A cesta anda no chão do pomar e apanha as frutas que
  caem da copa: maçã vale 10, pera 20, cereja 30 e a
  fruta dourada 50. Combo de 5 apanhadas seguidas dá
  +10 a cada fruta seguinte.
- Vespa apanhada custa uma vida (3 vidas); vespa que
  passa vale 5. Fruta que cai no chão conta falta e
  zera o combo; 3 faltas custam uma vida.
- **M** (ou fogo) abre a rede larga por alguns segundos
  (3 redes por nível), apanhando numa faixa maior.
- Apanhar a cota do nível sobe de nível (+100), com
  queda mais rápida e mais vespas.
- Opções no título: **A** alterna a cota (10/15/20),
  **B** alterna a velocidade da queda
  (lento/normal/rápido).

## Controles

- Título: **A** cota, **B** queda, **H** ajuda,
  **M**/ENTER/espaço joga no teclado; fogo ou direção do
  joystick 1 joga no joystick. Quem começa escolhe o
  controle; não misture teclado e joystick na mesma
  partida.
- Teclado: **O**/**P** move a cesta, **M** abre a rede.
  **T** pausa (ENTER volta, **T** de novo sai para o
  título), **R** recomeça a partida. **Q** é o baixo do
  joystick 1 e fica inerte no teclado.
- Joystick 1: esquerda/direita move, fogo abre a rede
  (sem pausa nem recomeço no joystick).

## Versões e fitas

Três versões, cada uma com a fita principal (modo de
jogo, `TLOAD`) e a reserva BASIC (`LOAD` + `RUN`): 6
builds, 12 fitas WAV/CAS, com `.bin`/`.map` ao lado.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `fruit-collector` | `fruit-collector-basic` |
| RG6 fiel monocromática (preto sobre branco) | `fruit-collector-mono` | `fruit-collector-mono-basic` |
| SG6 em blocos (placar em blocos) | `fruit-collector-sg6` | `fruit-collector-sg6-basic` |

Na SG6 a tela toda é de blocos semigráficos: no MC-1000
o SG4/SG6 é global pela porta `$80`, sem mistura de
texto e blocos célula a célula, então o placar também é
desenhado em blocos. O EMU1000 não renderiza SG6 e não
há teste em hardware real dessa versão.

Para carregar: copie o WAV para a pasta `roms` ao lado
do `mc1000.zip`, ligue a máquina até o prompt do BASIC,
monte e rebobine a fita, digite `TLOAD` e aperte Play.
Se não carregar, use a fita `-basic` correspondente:
monte, `LOAD`, Play, e depois `RUN` (rebobine antes de
tentar de novo).

## Build

`./build.sh` recompila as três variantes (CG6, `-DMONO`,
`-DSG6`), cada uma gaming e BASIC, com o z88dk local do
projeto do Freeway (alvo `+mc1000`), e confere
`BSS_END < $4000` (16 KB) nos seis builds:

- `fruit-collector.bin` — BSS_END `$25CB`
- `fruit-collector-basic.bin` — BSS_END `$27A9`
- `fruit-collector-mono.bin` — BSS_END `$25EA`
- `fruit-collector-mono-basic.bin` — BSS_END `$27C8`
- `fruit-collector-sg6.bin` — BSS_END `$2772`
- `fruit-collector-sg6-basic.bin` — BSS_END `$2950`

Modo de jogo com IRQ própria de tick, teclado lido direto
da matriz pelo AY-3-8910 (registrador 7 reescrito a cada
varredura), desenho incremental sem flicker e sem
padrões que o sccz80 miscompila (ex.: soma de comparações
booleanas).

## Smoke

`tests/smoke_z80.py` roda o mesmo roteiro nas três versões
em emulador Z80 genérico, sem pokes (só leitura de
variáveis): opções A/B, ajuda, Q inerte no teclado, cesta
para os dois lados, fruta caindo, relógio, rede gastando
carga, pausa e recomeço e joystick (move com
direita/esquerda, cima/baixo sem mover a cesta e rede com
o fogo), com conferência do modo de vídeo, do BSS e do
registrador 7 do AY. Resultado: **33/33 verificações em
cada versão** (CG6, RG6 e SG6), e os 6 previews PNG
(`preview*.png`, `preview-title*.png`) foram conferidos
visualmente — a RG6 é preta sobre branco.

O smoke não prova carga de fita, cores exatas, ritmo nem
leitura de teclado/joystick no MAME4droid real: isso é
teste de Marcelo no aparelho. A SG6, além disso, não tem
teste em hardware e o EMU1000 não a renderiza.

Preparado por Marcelo Coelho Silva.
