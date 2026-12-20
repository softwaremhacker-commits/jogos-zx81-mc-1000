# Archery — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Troca declarada: Pass the Parcel → Archery

O cogitado era **Pass the Parcel**, mas não há edição
ZX81/TS1000 confirmada desse jogo: nas buscas (NVG/WOS,
Sinclair Library, Timex/Sinclair Computers, zx81stuff) só
aparece a brincadeira tradicional de festa de passar o
pacote (e jogos modernos homônimos). Por isso houve troca,
com a pasta renomeada de `pass-the-parcel/` para `archery/`
dentro da sequência 138.

Substituto: **Archery**, ZX81 2K registrado na Sinclair
Library (editora não registrada). O tema também consta
como *Archer*, de Lafayette Bagley, na revista Syntax de
agosto de 1983, descrito como simulação dos efeitos de
gravidade e ângulo no tiro com arco (Timex/Sinclair
Computers). O slug `archery` estava livre no catálogo, no
`repo/` e na sequência 138 (conferido antes de fixar o
substituto e de novo antes de escrever).

Recriação original em C, com textos em pt-BR sem acentos e
desenho próprio: sem ROM, código ou arte copiados do
original.

## O jogo e as adaptações

A mecânica foi recriada a partir do tema e das descrições
públicas, com adaptações declaradas:

- O arqueiro fica à esquerda e o alvo de anéis à direita,
  mudando de altura a cada flecha.
- **A**/**Z** ajusta o ângulo (15–75 graus), **O**/**P**
  ajusta a força base; segurar **M** (ou o fogo) carrega a
  força e soltar atira. Gravidade e vento (sorteado a cada
  flecha e mostrado no placar) afetam o voo.
- Os anéis valem 50 (centro), 30, 20 e 10 pontos; errar o
  alvo ou cair no chão vale 0.
- Opções no título: **A** alterna o número de flechas
  (6/10/15), **B** alterna o vento (fraco/normal/forte).
- O nível sobe a cada 5 tiros e encolhe os anéis. A meta é
  média de 20 pontos por flecha.

## Controles

- Título: **A** flechas, **B** vento, **H** ajuda,
  **M**/ENTER/espaço joga no teclado; fogo ou direção do
  joystick 1 joga no joystick. Quem começa escolhe o
  controle; não misture teclado e joystick na mesma
  partida.
- Teclado: **A**/**Z** ângulo, **O**/**P** força, segurar
  e soltar **M** atira. **T** pausa (ENTER volta, **T** de
  novo sai para o título), **R** recomeça a partida. **Q**
  é o baixo do joystick 1 e fica inerte no teclado.
- Joystick 1: cima/baixo ângulo, esquerda/direita força,
  segurar e soltar o fogo atira (sem pausa nem recomeço no
  joystick).

## Versões e fitas

Três versões, cada uma com a fita principal (modo de jogo,
`TLOAD`) e a reserva BASIC (`LOAD` + `RUN`): 6 builds, 12
fitas WAV/CAS, com `.bin`/`.map` ao lado.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `archery` | `archery-basic` |
| RG6 fiel monocromática (preto sobre branco) | `archery-mono` | `archery-mono-basic` |
| SG6 em blocos (placar em blocos) | `archery-sg6` | `archery-sg6-basic` |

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

- `archery.bin` — BSS_END `$2376`
- `archery-basic.bin` — BSS_END `$2554`
- `archery-mono.bin` — BSS_END `$239E`
- `archery-mono-basic.bin` — BSS_END `$257C`
- `archery-sg6.bin` — BSS_END `$251A`
- `archery-sg6-basic.bin` — BSS_END `$26F8`

Modo de jogo com IRQ própria de tick, teclado lido direto
da matriz pelo AY-3-8910 (registrador 7 reescrito a cada
varredura), desenho incremental sem flicker e sem padrões
que o sccz80 miscompila (ex.: soma de comparações
booleanas).

## Smoke

`tests/smoke_z80.py` roda o mesmo roteiro nas três versões
em emulador Z80 genérico, sem pokes (só leitura de
variáveis): opções A/B, ajuda, Q inerte no teclado, ângulo
e força nas quatro direções, segurar M carregando a força
e soltar atirando, resultado do tiro contado com pontos
coerentes, nova flecha, relógio, pausa e recomeço e
joystick (mira com cima/baixo/direita e atira com o fogo),
com conferência do modo de vídeo, do BSS e do registrador
7 do AY. Resultado: **36/36 verificações em cada versão**
(CG6, RG6 e SG6), e os 6 previews PNG (`preview*.png`,
`preview-title*.png`) foram conferidos visualmente — a RG6
é preta sobre branco.

O smoke não prova carga de fita, cores exatas, ritmo nem
leitura de teclado/joystick no MAME4droid real: isso é
teste de Marcelo no aparelho. A SG6, além disso, não tem
teste em hardware e o EMU1000 não a renderiza.

Preparado por Marcelo Coelho Silva.
