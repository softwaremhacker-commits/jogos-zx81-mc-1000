# Centropoid — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Troca declarada: Grandmother's Footsteps → Centropoid

O cogitado era **Grandmother's Footsteps**, mas não há
edição ZX81/TS1000 confirmada desse jogo: nas buscas
(NVG/WOS, Sinclair Library, Timex/Sinclair Computers,
zx81stuff) só aparece a brincadeira tradicional de avançar
e congelar quando a "vovó" se vira (o "batatinha frita"
britânico). Por isso houve troca, com a pasta renomeada de
`grandmothers-footsteps/` para `centropoid/` dentro da
sequência 139.

Substituto: **Centropoid**, de Paul Toland, listagem em
*70 Games for the Timex/Sinclair 1000 and 1500* (Tim
Hartnell, Addison-Wesley, 1983, p. 36), descrito como
parecido com *Avoid*, porém muito mais frenético: você (o
"777") percorre a tela batendo nas estrelas e precisa
pegar as dez antes do fim. O slug `centropoid` estava
livre no catálogo, no `repo/` e na sequência 139
(conferido antes de fixar o substituto e de novo antes de
escrever).

Recriação original em C, com textos em pt-BR sem acentos e
desenho próprio: sem ROM, código ou arte copiados do
original.

## O jogo e as adaptações

A mecânica foi recriada da descrição pública, com
adaptações declaradas:

- O bicho anda sem parar na direção atual; o jogador só
  vira (**O**/**P**/**A**/**Z** ou joystick).
- Dez estrelas espalhadas pela arena: cada uma vale 100
  pontos e, a cada três, o passo acelera.
- Bater na parede rebate o bicho e tira 2 segundos.
- Pegar as 10 fecha a rodada com bônus de 10 pontos por
  segundo restante e sobe o nível (mais rápido).
- Se o tempo acabar, perde uma das 3 vidas; sem vidas, é
  fim de jogo.
- Opções no título: **A** alterna o tempo da rodada
  (30/45/60 s), **B** alterna a velocidade inicial
  (lenta/normal/rápida).

## Controles

- Título: **A** tempo, **B** velocidade, **H** ajuda,
  **M**/ENTER/espaço joga no teclado; fogo ou direção do
  joystick 1 joga no joystick. Quem começa escolhe o
  controle; não misture teclado e joystick na mesma
  partida.
- Teclado: **O**/**P**/**A**/**Z** viram o bicho. **T**
  pausa (ENTER volta, **T** de novo sai para o título),
  **R** recomeça a partida. **Q** é o baixo do joystick 1
  e fica inerte no teclado.
- Joystick 1: as quatro direções viram o bicho (sem pausa
  nem recomeço no joystick).

## Versões e fitas

Três versões, cada uma com a fita principal (modo de jogo,
`TLOAD`) e a reserva BASIC (`LOAD` + `RUN`): 6 builds, 12
fitas WAV/CAS, com `.bin`/`.map` ao lado.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `centropoid` | `centropoid-basic` |
| RG6 fiel monocromática (preto sobre branco) | `centropoid-mono` | `centropoid-mono-basic` |
| SG6 em blocos (placar em blocos) | `centropoid-sg6` | `centropoid-sg6-basic` |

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

- `centropoid.bin` — BSS_END `$21AF`
- `centropoid-basic.bin` — BSS_END `$238D`
- `centropoid-mono.bin` — BSS_END `$21D1`
- `centropoid-mono-basic.bin` — BSS_END `$23AF`
- `centropoid-sg6.bin` — BSS_END `$2353`
- `centropoid-sg6-basic.bin` — BSS_END `$2531`

Modo de jogo com IRQ própria de tick, teclado lido direto
da matriz pelo AY-3-8910 (registrador 7 reescrito a cada
varredura), desenho incremental sem flicker e sem padrões
que o sccz80 miscompila (ex.: soma de comparações
booleanas).

## Smoke

`tests/smoke_z80.py` roda o mesmo roteiro nas três versões
em emulador Z80 genérico, sem pokes (só leitura de
variáveis): opções A/B, ajuda, Q inerte no teclado,
viradas nas quatro direções, perseguição de uma estrela
só com teclas até pegá-la (pontos e contagem coerentes),
bicho dentro da arena, relógio, pausa e recomeço e
joystick (quatro direções), com conferência do modo de
vídeo, do BSS e do registrador 7 do AY. Resultado:
**34/34 verificações em cada versão** (CG6, RG6 e SG6), e
os 6 previews PNG (`preview*.png`, `preview-title*.png`)
foram conferidos visualmente — a RG6 é preta sobre branco.

O smoke não prova carga de fita, cores exatas, ritmo nem
leitura de teclado/joystick no MAME4droid real: isso é
teste de Marcelo no aparelho. A SG6, além disso, não tem
teste em hardware e o EMU1000 não a renderiza.

Preparado por Marcelo Coelho Silva.
