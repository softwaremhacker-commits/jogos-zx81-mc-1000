# Letter Chaser — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Troca declarada: I Spy → Letter Chaser

O cogitado era **I Spy**, mas não há edição ZX81/TS1000
confirmada desse jogo: nas buscas (NVG/WOS, Sinclair
Library, Timex/Sinclair Computers, zx81stuff) só aparece a
brincadeira tradicional de adivinhar o objeto pela letra
inicial. Por isso houve troca, com a pasta renomeada de
`i-spy/` para `letter-chaser/` dentro da sequência 138.

Substituto: **Letter Chaser**, de Paul Toland, listagem
publicada em *70 Games for the Timex/Sinclair 1000 and
1500* (Tim Hartnell, Addison-Wesley, 1983, p. 29). O slug
`letter-chaser` estava livre no catálogo, no `repo/` e na
sequência 138 (conferido antes de fixar o substituto e de
novo antes de escrever).

Recriação original em C, com textos em pt-BR sem acentos e
desenho próprio: sem ROM, código ou arte copiados do
original.

## O jogo e as adaptações

Mecânica da descrição pública do livro: o "O" corre pela
tela e passa por cima das letras em ordem alfabética; a
velocidade (1 a 5) é escolhida no início; encostar numa
letra fora de sequência acaba o jogo.

Adaptações declaradas:

- Arena de 20×10 cercada; a cerca faz o O voltar
  (rebote) em vez de bloquear.
- O O só começa a correr após o primeiro comando de
  direção, e a direção é nos quatro sentidos.
- **M** (ou fogo) para e anda de novo.
- Opções no título: **A** velocidade 1–5, **B** 13 ou 26
  letras.
- A letra A nasce à frente do O e as demais fora da cruz
  central; a próxima letra é destacada em outra cor e
  indicada no placar ("PROX").
- 10 pontos por letra; fechar o alfabeto dá bônus (pelo
  tempo) e começa nova rodada com as letras reembaralhadas.

## Controles

- Título: **A** velocidade, **B** letras, **H** ajuda,
  **M**/ENTER/espaço joga no teclado; fogo ou direção do
  joystick 1 joga no joystick. Quem começa escolhe o
  controle; não misture teclado e joystick na mesma
  partida.
- Teclado: **O**/**P**/**A**/**Z** dá a direção, **M**
  para/anda. **T** pausa (ENTER volta, **T** de novo sai
  para o título), **R** recomeça a partida. **Q** é o baixo
  do joystick 1 e fica inerte no teclado.
- Joystick 1: direções dão o rumo, fogo para/anda (sem
  pausa nem recomeço no joystick).

## Versões e fitas

Três versões, cada uma com a fita principal (modo de jogo,
`TLOAD`) e a reserva BASIC (`LOAD` + `RUN`): 6 builds, 12
fitas WAV/CAS, com `.bin`/`.map` ao lado.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `letter-chaser` | `letter-chaser-basic` |
| RG6 fiel monocromática (preto sobre branco) | `letter-chaser-mono` | `letter-chaser-mono-basic` |
| SG6 em blocos (placar em blocos) | `letter-chaser-sg6` | `letter-chaser-sg6-basic` |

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

- `letter-chaser.bin` — BSS_END `$20AB`
- `letter-chaser-basic.bin` — BSS_END `$2289`
- `letter-chaser-mono.bin` — BSS_END `$20CE`
- `letter-chaser-mono-basic.bin` — BSS_END `$22AC`
- `letter-chaser-sg6.bin` — BSS_END `$2276`
- `letter-chaser-sg6-basic.bin` — BSS_END `$2454`

Modo de jogo com IRQ própria de tick, teclado lido direto
da matriz pelo AY-3-8910 (registrador 7 reescrito a cada
varredura), desenho incremental sem flicker e sem padrões
que o sccz80 miscompila (ex.: soma de comparações
booleanas).

## Smoke

`tests/smoke_z80.py` roda o mesmo roteiro nas três versões
em emulador Z80 genérico, sem pokes (só leitura de
variáveis): opções A/B, ajuda, Q inerte no teclado, correr
nas quatro direções, pegar a letra A, rebote na cerca,
para/anda com M e com o fogo, relógio, pausa, recomeço e
joystick nas quatro direções, com conferência do modo de
vídeo, do BSS e do registrador 7 do AY. Resultado:
**34/34 verificações em cada versão** (CG6, RG6 e SG6), e
os 6 previews PNG (`preview*.png`, `preview-title*.png`)
foram conferidos visualmente — a RG6 é preta sobre branco.

O smoke não prova carga de fita, cores exatas, ritmo nem
leitura de teclado/joystick no MAME4droid real: isso é
teste de Marcelo no aparelho. A SG6, além disso, não tem
teste em hardware e o EMU1000 não a renderiza.

Preparado por Marcelo Coelho Silva.
