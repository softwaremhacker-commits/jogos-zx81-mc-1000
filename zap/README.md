# Zap — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Troca declarada: Statues → Zap

O cogitado era **Statues**, mas não há edição ZX81/TS1000
confirmada desse jogo: nas buscas (NVG/WOS, Sinclair
Library, Timex/Sinclair Computers, zx81stuff) só aparece a
brincadeira tradicional de congelar como estátua (e jogos
de mesa modernos homônimos). Por isso houve troca, com a
pasta renomeada de `statues/` para `zap/` dentro da
sequência 137.

Substituto: **Zap**, de Paul Toland, listagem publicada em
*70 Games for the Timex/Sinclair 1000 and 1500* (Tim
Hartnell, Addison-Wesley, 1983, p. 32). O slug `zap`
estava livre no catálogo, no `repo/` e na sequência 137
(conferido antes de fixar o substituto e de novo antes de
escrever).

Recriação original em C, com textos em pt-BR sem acentos e
desenho próprio: sem ROM, código ou arte copiados do
original.

## O jogo e as adaptações

Descrição pública da mecânica original não foi localizada
além do título e do autor no sumário do livro; a mecânica
abaixo foi recriada a partir do título, com adaptações
declaradas:

- Arena de 20×10 cercada por borda. Alienigenas saem dos
  cantos e perseguem você passo a passo. Encostar num
  alienigena custa uma vida (3 vidas); a borda só bloqueia
  o movimento.
- **M** (ou fogo) dispara o zap: destrói todos os
  alienigenas a até 2 casas de distância, 50 pontos cada,
  e gasta 1 carga. Você começa cada nível com 3 cargas.
- Células de energia espalhadas pela arena dão +1 carga e
  10 pontos ao serem coletadas.
- Limpar todos os alienigenas sobe o nível (+100), com
  mais alienigenas, mais células e perseguição mais
  rápida.
- Opções no título: **A** alterna os alienigenas iniciais
  (2/3/4), **B** alterna a velocidade deles
  (lento/normal/rápido).

## Controles

- Título: **A** alienigenas, **B** velocidade, **H**
  ajuda, **M**/ENTER/espaço joga no teclado; fogo ou
  direção do joystick 1 joga no joystick. Quem começa
  escolhe o controle; não misture teclado e joystick na
  mesma partida.
- Teclado: **O**/**P**/**A**/**Z** move nas quatro
  direções (diagonal combinando), **M** zapa. **T** pausa
  (ENTER volta, **T** de novo sai para o título), **R**
  recomeça a partida. **Q** é o baixo do joystick 1 e fica
  inerte no teclado.
- Joystick 1: direções movem, fogo zapa (sem pausa nem
  recomeço no joystick).

## Versões e fitas

Três versões, cada uma com a fita principal (modo de jogo,
`TLOAD`) e a reserva BASIC (`LOAD` + `RUN`): 6 builds, 12
fitas WAV/CAS, com `.bin`/`.map` ao lado.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `zap` | `zap-basic` |
| RG6 fiel monocromática (preto sobre branco) | `zap-mono` | `zap-mono-basic` |
| SG6 em blocos (placar em blocos) | `zap-sg6` | `zap-sg6-basic` |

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

- `zap.bin` — BSS_END `$2847`
- `zap-basic.bin` — BSS_END `$2A25`
- `zap-mono.bin` — BSS_END `$2866`
- `zap-mono-basic.bin` — BSS_END `$2A44`
- `zap-sg6.bin` — BSS_END `$29EB`
- `zap-sg6-basic.bin` — BSS_END `$2BC9`

Modo de jogo com IRQ própria de tick, teclado lido direto
da matriz pelo AY-3-8910 (registrador 7 reescrito a cada
varredura), desenho incremental sem flicker e sem padrões
que o sccz80 miscompila (ex.: soma de comparações
booleanas).

## Smoke

`tests/smoke_z80.py` roda o mesmo roteiro nas três versões
em emulador Z80 genérico, sem pokes (só leitura de
variáveis): opções A/B, ajuda, Q inerte no teclado, mover
nas quatro direções, alienigena perseguindo, relógio, zap
gastando carga, pausa e recomeço e joystick (move com
direita/baixo/cima e zapa com o fogo), com conferência do
modo de vídeo, do BSS e do registrador 7 do AY. Resultado:
**32/32 verificações em cada versão** (CG6, RG6 e SG6), e
os 6 previews PNG (`preview*.png`, `preview-title*.png`)
foram conferidos visualmente — a RG6 é preta sobre branco.

O smoke não prova carga de fita, cores exatas, ritmo nem
leitura de teclado/joystick no MAME4droid real: isso é
teste de Marcelo no aparelho. A SG6, além disso, não tem
teste em hardware e o EMU1000 não a renderiza.

Preparado por Marcelo Coelho Silva.
