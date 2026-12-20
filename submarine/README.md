# Submarine — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Troca declarada: The Hokey Cokey → Submarine

O cogitado era **The Hokey Cokey**, mas não há edição
ZX81/TS1000 confirmada desse jogo: nas buscas (NVG/WOS,
Sinclair Library, Timex/Sinclair Computers, zx81stuff) só
aparece a dança de festa ("in, out, in, out, shake it all
about") e menções em outros jogos. Por isso houve troca,
com a pasta renomeada de `hokey-cokey/` para `submarine/`
dentro da sequência 140.

Substituto: **Submarine**, da Intercomputer Inc., para o
TS1000 de 16K, catalogado no Timex/Sinclair Computers
(inclusive no pacote Combo Pak IV, com *Guard the
President*): comandar o navio caçador contra 5 submarinos
inimigos, com sonar de uso limitado por submarino. O slug
`submarine` estava livre no catálogo, no `repo/` e na
sequência 140 (conferido antes de fixar o substituto e de
novo antes de escrever).

Recriação original em C, com textos em pt-BR sem acentos e
desenho próprio: sem ROM, código ou arte copiados do
original.

## O jogo e as adaptações

A mecânica foi recriada da descrição pública, com
adaptações declaradas:

- O navio fica na superfície e o submarino navega oculto
  embaixo d'água, mudando de rumo nas bordas e de
  profundidade aos poucos.
- **O**/**P** move o navio, **A**/**Z** marca a
  profundidade da carga (linha tracejada), **M** (ou o
  fogo) solta a carga de profundidade, que explode ao
  chegar à marca. Acerto vale 200 + 10 por eco de sonar
  restante; explosão perto avisa "PERTO".
- Adaptação: o sonar é automático e periódico — 12 ecos
  por submarino —, mostra a distância no placar (D), apita
  mais agudo quando perto e revela o vulto do submarino
  por um instante.
- O submarino contra-ataca com torpedo quando passa perto
  do navio; torpedo que acerta custa 1 das 3 vidas.
- Opções no título: **A** alterna os submarinos (3/5/7),
  **B** alterna a velocidade (lenta/normal/rápida). As
  cargas são 6 por submarino; afundar todos vence, com
  bônus por cargas e vidas restantes.

## Controles

- Título: **A** submarinos, **B** velocidade, **H**
  ajuda, **M**/ENTER/espaço joga no teclado; fogo ou
  direção do joystick 1 joga no joystick. Quem começa
  escolhe o controle; não misture teclado e joystick na
  mesma partida.
- Teclado: **O**/**P** navio, **A**/**Z** marca, **M**
  solta a carga. **T** pausa (ENTER volta, **T** de novo
  sai para o título), **R** recomeça a partida. **Q** é o
  baixo do joystick 1 e fica inerte no teclado.
- Joystick 1: esquerda/direita move o navio, cima/baixo
  move a marca, fogo solta a carga (sem pausa nem
  recomeço no joystick).

## Versões e fitas

Três versões, cada uma com a fita principal (modo de jogo,
`TLOAD`) e a reserva BASIC (`LOAD` + `RUN`): 6 builds, 12
fitas WAV/CAS, com `.bin`/`.map` ao lado.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `submarine` | `submarine-basic` |
| RG6 fiel monocromática (preto sobre branco) | `submarine-mono` | `submarine-mono-basic` |
| SG6 em blocos (placar em blocos) | `submarine-sg6` | `submarine-sg6-basic` |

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

- `submarine.bin` — BSS_END `$28E1`
- `submarine-basic.bin` — BSS_END `$2ABF`
- `submarine-mono.bin` — BSS_END `$2901`
- `submarine-mono-basic.bin` — BSS_END `$2ADF`
- `submarine-sg6.bin` — BSS_END `$2A85`
- `submarine-sg6-basic.bin` — BSS_END `$2C63`

Modo de jogo com IRQ própria de tick, teclado lido direto
da matriz pelo AY-3-8910 (registrador 7 reescrito a cada
varredura), desenho incremental sem flicker e sem padrões
que o sccz80 miscompila (ex.: soma de comparações
booleanas).

## Smoke

`tests/smoke_z80.py` roda o mesmo roteiro nas três versões
em emulador Z80 genérico, sem pokes (só leitura de
variáveis): opções A/B, ajuda, Q inerte no teclado,
submarino nascendo e navegando, navio e marca nas quatro
direções, carga soltando e explodindo com sonar ecoando,
relógio, pausa e recomeço e joystick (navio/marca nas
quatro direções e carga com o fogo), com conferência do
modo de vídeo, do BSS e do registrador 7 do AY. Resultado:
**34/34 verificações em cada versão** (CG6, RG6 e SG6), e
os 6 previews PNG (`preview*.png`, `preview-title*.png`)
foram conferidos visualmente — a RG6 é preta sobre branco.

O smoke não prova carga de fita, cores exatas, ritmo nem
leitura de teclado/joystick no MAME4droid real: isso é
teste de Marcelo no aparelho. A SG6, além disso, não tem
teste em hardware e o EMU1000 não a renderiza.

Preparado por Marcelo Coelho Silva.
