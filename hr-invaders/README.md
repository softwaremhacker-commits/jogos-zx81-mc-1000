# HR Invaders — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Troca declarada: Oranges and Lemons → HR Invaders

O cogitado era **Oranges and Lemons**, mas não há edição
ZX81/TS1000 confirmada desse jogo: nas buscas (NVG/WOS,
Sinclair Library, Timex/Sinclair Computers, zx81stuff) só
aparecem a cantiga/brincadeira infantil inglesa dos sinos
de Londres e títulos de outras plataformas. Por isso houve
troca, com a pasta renomeada de `oranges-and-lemons/` para
`hr-invaders/` dentro da sequência 140.

Substituto: **HR Invaders** (*High Resolution Invaders*),
Odyssey Computing, 1982, para ZX81/TS1000 (consta da lista
de jogos do ZX81 e do Pixelated Arcade como ZX81/Timex
Sinclair 1000). O slug `hr-invaders` estava livre no
catálogo, no `repo/` e na sequência 140 (conferido antes
de fixar o substituto e de novo antes de escrever).

Recriação original em C, com textos em pt-BR sem acentos e
desenho próprio: sem ROM, código ou arte copiados do
original.

## O jogo e as adaptações

A mecânica foi recriada do gênero (invasores em alta
resolução), com adaptações declaradas:

- Formação de 6 colunas por 3/4/5 fileiras que marcha de
  um lado para o outro, desce ao bater na borda e acelera
  conforme perde invasores e sobe de nível.
- **O**/**P** move o canhão, **M** (ou o fogo) atira, um
  tiro por vez. Os invasores soltam bombas; 3 escudos
  protegem o canhão e se desgastam com os impactos.
- Fileiras valem 30/20/10 pontos; a nave-mãe que cruza o
  topo de vez em quando vale 100. São 3 vidas; limpar a
  onda dá bônus de 100 e a próxima desce mais rápido. Se
  a formação pousar, perde-se uma vida.
- Opções no título: **A** alterna as fileiras (3/4/5),
  **B** alterna a velocidade (lenta/normal/rápida).

## Controles

- Título: **A** fileiras, **B** velocidade, **H** ajuda,
  **M**/ENTER/espaço joga no teclado; fogo ou direção do
  joystick 1 joga no joystick. Quem começa escolhe o
  controle; não misture teclado e joystick na mesma
  partida.
- Teclado: **O**/**P** canhão, **M** atira. **T** pausa
  (ENTER volta, **T** de novo sai para o título), **R**
  recomeça a partida. **Q** é o baixo do joystick 1 e
  fica inerte no teclado.
- Joystick 1: esquerda/direita move o canhão, fogo atira
  (cima/baixo sem uso; sem pausa nem recomeço no
  joystick).

## Versões e fitas

Três versões, cada uma com a fita principal (modo de jogo,
`TLOAD`) e a reserva BASIC (`LOAD` + `RUN`): 6 builds, 12
fitas WAV/CAS, com `.bin`/`.map` ao lado.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `hr-invaders` | `hr-invaders-basic` |
| RG6 fiel monocromática (preto sobre branco) | `hr-invaders-mono` | `hr-invaders-mono-basic` |
| SG6 em blocos (placar em blocos) | `hr-invaders-sg6` | `hr-invaders-sg6-basic` |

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

- `hr-invaders.bin` — BSS_END `$2AB0`
- `hr-invaders-basic.bin` — BSS_END `$2C8E`
- `hr-invaders-mono.bin` — BSS_END `$2ADB`
- `hr-invaders-mono-basic.bin` — BSS_END `$2CB9`
- `hr-invaders-sg6.bin` — BSS_END `$2C58`
- `hr-invaders-sg6-basic.bin` — BSS_END `$2E36`

Modo de jogo com IRQ própria de tick, teclado lido direto
da matriz pelo AY-3-8910 (registrador 7 reescrito a cada
varredura), desenho incremental sem flicker e sem padrões
que o sccz80 miscompila (ex.: soma de comparações
booleanas).

## Smoke

`tests/smoke_z80.py` roda o mesmo roteiro nas três versões
em emulador Z80 genérico, sem pokes (só leitura de
variáveis): opções A/B, ajuda, Q inerte no teclado,
formação marchando, canhão para os dois lados, tiro,
pontos coerentes, relógio, pausa e recomeço e joystick
(move para os dois lados, baixo sem uso e atira com o
fogo), com conferência do modo de vídeo, do BSS e do
registrador 7 do AY. Resultado: **31/31 verificações em
cada versão** (CG6, RG6 e SG6), e os 6 previews PNG
(`preview*.png`, `preview-title*.png`) foram conferidos
visualmente — a RG6 é preta sobre branco.

O smoke não prova carga de fita, cores exatas, ritmo nem
leitura de teclado/joystick no MAME4droid real: isso é
teste de Marcelo no aparelho. A SG6, além disso, não tem
teste em hardware e o EMU1000 não a renderiza.

Preparado por Marcelo Coelho Silva.
