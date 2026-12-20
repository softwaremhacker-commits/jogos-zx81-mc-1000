# Wordsquare — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Troca declarada: Twenty Questions → Wordsquare

O cogitado era **Twenty Questions**, mas não há edição
ZX81/TS1000 confirmada desse jogo: nas buscas (NVG/WOS,
Sinclair Library, Timex/Sinclair Computers, zx81stuff) só
aparece a brincadeira tradicional de perguntas sim/não,
homônimos de outras máquinas (ex.: Spectrum) e o
*Twenty-One* da Cassette 4 da Sinclair, que é outro jogo e
já está convertido (`twenty-one-zx81/`). Por isso houve
troca, com a pasta renomeada de `twenty-questions/` para
`wordsquare/` dentro da sequência 138.

Substituto: **Wordsquare**, listagem publicada em
*70 Games for the Timex/Sinclair 1000 and 1500* (Tim
Hartnell, Addison-Wesley, 1983, p. 152). O slug
`wordsquare` estava livre no catálogo, no `repo/` e na
sequência 138 (conferido antes de fixar o substituto e de
novo antes de escrever).

Recriação original em C, com textos em pt-BR sem acentos e
desenho próprio: sem ROM, código, arte ou perguntas
copiados do original.

## O jogo e as adaptações

Descrição pública da mecânica original não foi localizada
além do título no sumário do livro; a mecânica abaixo foi
recriada a partir do título, com adaptações declaradas:

- Caça-palavras em grade de 10×8 letras. As palavras da
  lista (pt-BR, próprias, de 4 a 7 letras) estão escondidas
  na horizontal ou na vertical, podendo se cruzar.
- Mova o cursor e marque o início e o fim da palavra
  (**M** ou fogo). Vale também selecionar de trás para
  frente. Palavra achada vale 20 pontos por letra e sai da
  lista (vira pontinhos); seleção errada ou diagonal custa
  5 pontos e conta um erro.
- Achar todas antes do tempo acabar sobe o nível
  (+100 e bônus do tempo restante, com menos tempo a cada
  nível); vencer o nível 5 encerra com vitória. Se o tempo
  zerar, o jogo mostra as palavras que faltavam.
- Opções no título: **A** alterna o número de palavras
  (4/5/6), **B** alterna o tempo (60/90/120 segundos).

## Controles

- Título: **A** palavras, **B** tempo, **H** ajuda,
  **M**/ENTER/espaço joga no teclado; fogo ou direção do
  joystick 1 joga no joystick. Quem começa escolhe o
  controle; não misture teclado e joystick na mesma
  partida.
- Teclado: **O**/**P**/**A**/**Z** move o cursor, **M**
  marca início/fim. **T** pausa (ENTER volta, **T** de novo
  sai para o título), **R** recomeça a partida. **Q** é o
  baixo do joystick 1 e fica inerte no teclado.
- Joystick 1: direções movem o cursor, fogo marca (sem
  pausa nem recomeço no joystick).

## Versões e fitas

Três versões, cada uma com a fita principal (modo de jogo,
`TLOAD`) e a reserva BASIC (`LOAD` + `RUN`): 6 builds, 12
fitas WAV/CAS, com `.bin`/`.map` ao lado.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `wordsquare` | `wordsquare-basic` |
| RG6 fiel monocromática (preto sobre branco) | `wordsquare-mono` | `wordsquare-mono-basic` |
| SG6 em blocos (placar em blocos) | `wordsquare-sg6` | `wordsquare-sg6-basic` |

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

- `wordsquare.bin` — BSS_END `$2C2B`
- `wordsquare-basic.bin` — BSS_END `$2E09`
- `wordsquare-mono.bin` — BSS_END `$2C4E`
- `wordsquare-mono-basic.bin` — BSS_END `$2E2C`
- `wordsquare-sg6.bin` — BSS_END `$2CE4`
- `wordsquare-sg6-basic.bin` — BSS_END `$2EC2`

Modo de jogo com IRQ própria de tick, teclado lido direto
da matriz pelo AY-3-8910 (registrador 7 reescrito a cada
varredura), desenho incremental sem flicker e sem padrões
que o sccz80 miscompila (ex.: soma de comparações
booleanas).

## Smoke

`tests/smoke_z80.py` roda o mesmo roteiro nas três versões
em emulador Z80 genérico, sem pokes (só leitura de
variáveis): opções A/B, ajuda, Q inerte no teclado, cursor
nas quatro direções, relógio, marcar e achar de fato a
primeira palavra (coordenadas lidas das variáveis
`w0_*`), erro em seleção diagonal, pausa e recomeço e
joystick (move com direita/baixo/cima e marca com o fogo),
com conferência do modo de vídeo, do BSS e do registrador
7 do AY. Resultado: **35/35 verificações em cada versão**
(CG6, RG6 e SG6), e os 6 previews PNG (`preview*.png`,
`preview-title*.png`) foram conferidos visualmente — a
RG6 é preta sobre branco.

O smoke não prova carga de fita, cores exatas, ritmo nem
leitura de teclado/joystick no MAME4droid real: isso é
teste de Marcelo no aparelho. A SG6, além disso, não tem
teste em hardware e o EMU1000 não a renderiza.

Preparado por Marcelo Coelho Silva.
