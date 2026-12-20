# Duck Shoot — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Troca declarada: Sleeping Lions → Duck Shoot

O cogitado era **Sleeping Lions**, mas não há edição
ZX81/TS1000 confirmada desse jogo: nas buscas (NVG/WOS,
Sinclair Library, Timex/Sinclair Computers, zx81stuff) só
aparece a brincadeira infantil dos leões dormindo, em que
o caçador tenta fazer os "leões" deitados se mexerem ou
rirem sem tocá-los. Por isso houve troca, com a pasta
renomeada de `sleeping-lions/` para `duck-shoot/` dentro
da sequência 139.

Substituto: **Duck Shoot**, listagem em *70 Games for the
Timex/Sinclair 1000 and 1500* (Tim Hartnell,
Addison-Wesley, 1983, p. 42), entre os jogos gráficos em
movimento do livro. O slug `duck-shoot` estava livre no
catálogo, no `repo/` e na sequência 139 (conferido antes
de fixar o substituto e de novo antes de escrever;
*Duck Duck Goose*, já convertido, é outro jogo).

Recriação original em C, com textos em pt-BR sem acentos e
desenho próprio: sem ROM, código ou arte copiados do
original.

## O jogo e as adaptações

A mecânica foi recriada do título e do gênero (caça aos
patos), com adaptações declaradas:

- Patos cruzam o céu nos dois sentidos, com balanço de
  voo e bater de asas; até 3 ao mesmo tempo nos níveis
  altos. A mira é móvel e o caçador acompanha a mira no
  chão.
- **O**/**P**/**A**/**Z** move a mira, **M** (ou o fogo)
  atira. São 3 cartuchos; ao acabar, a recarga é
  automática e leva um instante.
- Pato comum vale 100 + bônus de velocidade e nível; o
  pato dourado, a cada 7 patos apresentados, vale 300.
  Pato que escapa conta falta.
- Opções no título: **A** alterna a cota de patos
  (10/15/20), **B** alterna a velocidade
  (lenta/normal/rápida).
- O nível sobe a cada 5 patos e acelera o voo. Vence
  acertando pelo menos 60% da cota.

## Controles

- Título: **A** patos, **B** velocidade, **H** ajuda,
  **M**/ENTER/espaço joga no teclado; fogo ou direção do
  joystick 1 joga no joystick. Quem começa escolhe o
  controle; não misture teclado e joystick na mesma
  partida.
- Teclado: **O**/**P**/**A**/**Z** mira, **M** atira.
  **T** pausa (ENTER volta, **T** de novo sai para o
  título), **R** recomeça a partida. **Q** é o baixo do
  joystick 1 e fica inerte no teclado.
- Joystick 1: direções movem a mira, fogo atira (sem
  pausa nem recomeço no joystick).

## Versões e fitas

Três versões, cada uma com a fita principal (modo de jogo,
`TLOAD`) e a reserva BASIC (`LOAD` + `RUN`): 6 builds, 12
fitas WAV/CAS, com `.bin`/`.map` ao lado.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `duck-shoot` | `duck-shoot-basic` |
| RG6 fiel monocromática (preto sobre branco) | `duck-shoot-mono` | `duck-shoot-mono-basic` |
| SG6 em blocos (placar em blocos) | `duck-shoot-sg6` | `duck-shoot-sg6-basic` |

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

- `duck-shoot.bin` — BSS_END `$28BB`
- `duck-shoot-basic.bin` — BSS_END `$2A99`
- `duck-shoot-mono.bin` — BSS_END `$28E3`
- `duck-shoot-mono-basic.bin` — BSS_END `$2AC1`
- `duck-shoot-sg6.bin` — BSS_END `$2A5D`
- `duck-shoot-sg6-basic.bin` — BSS_END `$2C3B`

Modo de jogo com IRQ própria de tick, teclado lido direto
da matriz pelo AY-3-8910 (registrador 7 reescrito a cada
varredura), desenho incremental sem flicker e sem padrões
que o sccz80 miscompila (ex.: soma de comparações
booleanas).

## Smoke

`tests/smoke_z80.py` roda o mesmo roteiro nas três versões
em emulador Z80 genérico, sem pokes (só leitura de
variáveis): opções A/B, ajuda, Q inerte no teclado, pato
nascendo e voando, mira nas quatro direções, tiro
gastando cartucho com pontos coerentes, relógio, pausa e
recomeço e joystick (mira nas quatro direções e atira com
o fogo), com conferência do modo de vídeo, do BSS e do
registrador 7 do AY. Resultado: **34/34 verificações em
cada versão** (CG6, RG6 e SG6), e os 6 previews PNG
(`preview*.png`, `preview-title*.png`) foram conferidos
visualmente — a RG6 é preta sobre branco.

O smoke não prova carga de fita, cores exatas, ritmo nem
leitura de teclado/joystick no MAME4droid real: isso é
teste de Marcelo no aparelho. A SG6, além disso, não tem
teste em hardware e o EMU1000 não a renderiza.

Preparado por Marcelo Coelho Silva.
