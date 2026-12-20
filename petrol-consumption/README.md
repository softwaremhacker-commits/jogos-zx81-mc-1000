# Petrol Consumption — ZX 81 para MC-1000 (sequência 229)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era
**The Cat and the Mice**. Não foi confirmada
edição ZX81/TS1000 desse título nas buscas: é a
fábula de Esopo, sem jogo ZX81 localizado com
esse nome.

Substituto: **Petrol Consumption**, de A Briggs,
de Bromsgrove, Worcestershire, type-in para o
ZX81 em *Sinclair Programs*, novembro de 1983,
pp. 52-53 (seção ZX-81 do sumário; no texto da
página, "Petrol Consumption, written by
A Briggs of Bromsgrove, Worcestershire
calculates and displays graphically vehicle fuel
consumption on the ZX-81"). A descrição pública
da revista: calcula e exibe em gráfico o consumo
geral do carro a cada compra de combustível, a
partir do odômetro, do custo e do preço por
galão/litro, com instruções no próprio programa.

O slug `petrol-consumption` estava livre no
catálogo, no repositório e nas sequências
(conferido antes de fixar, slug com/sem hífen,
variantes de grafia e a fonte revista + edição +
página). A pasta reservada
`the-cat-and-the-mice/` foi renomeada para
`petrol-consumption/` após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem original
foi copiada. A mecânica foi recriada a partir do
título e da descrição pública, com as adaptações
declaradas abaixo. Textos em pt-BR sem acentos.

## Como jogar

Adaptação declarada: o utilitário virou uma
viagem de economia. Você acelera e freia o carro
na estrada; o consumo por 10 km é menor a
40-60 km/h e maior correndo (80-90) ou
arrastando (10-20). O terreno muda a cada 30 km
(subida gasta mais, descida poupa) e na metade
da cota entra vento contra. Postos surgem a cada
60 km (90 no difícil): com a placa e a bomba na
tela, abasteça para encher o tanque de 60
litros, pagando 2 pontos por litro. Como no
original, um gráfico de barras mostra a economia
de cada trecho de 10 km (barra alta = trecho
econômico). Pane seca ou prazo zerado custa uma
das 3 vidas. Cada km vale 10 pontos e, ao
cumprir a cota, há bônus de 5 por litro restante,
100 por vida e 2 por prazo restante.

- Cota de 240 ou 400 km.
- Título: **A** muda o nível (fácil, normal,
  difícil), **B** muda a cota (240/400), **H**
  mostra a ajuda.
- Teclado: **P/A** acelera, **O/Z** freia, **M**
  abastece no posto. A tecla **Q** é inerte no
  teclado (é o "baixo" do joystick 1).
- Joystick 1: direções aceleram/freiam, fogo
  abastece.
- Quem começa a partida escolhe o controle
  (ENTER/M = teclado; fogo ou direção do
  joystick = joystick). Não misture os dois no
  meio do jogo.
- **ESPAÇO** pausa (ENTER volta, **R** recomeça,
  **T** volta ao título).

## Versões e fitas

Três versões, cada uma com a fita principal
(modo de jogo, `TLOAD`) e a reserva BASIC
(`LOAD` + `RUN`): 6 builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida (céu azul, carro vermelho, gráfico amarelo) | `petrol-consumption.wav/.cas` | `petrol-consumption-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `petrol-consumption-mono.wav/.cas` | `petrol-consumption-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos; cor por byte) | `petrol-consumption-sg6.wav/.cas` | `petrol-consumption-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos
cabem em 16 KB (BSS_END < $4000 nos seis
builds; ver `./build.sh`): CG6 $2CB9, CG6-BASIC
$2E97, RG6 $2CDC, RG6-BASIC $2EBA, SG6 $2D07,
SG6-BASIC $2EE5.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura
de texto com blocos célula a célula — por isso o
placar e as mensagens também são desenhados em
blocos e a cor é por byte (a cor de um elemento
pode tingir o vizinho do mesmo byte).

Para carregar: copie o WAV para a pasta das ROMs
ao lado de `mc1000.zip`, inicie a máquina até o
prompt BASIC, monte e rebobine a fita no
Gerenciador de Arquivos > Cassette, digite
`TLOAD`, aperte Play no Controle da Fita e
aguarde. Na reserva BASIC, monte a fita `-basic`,
digite `LOAD`, aperte Play e depois `RUN`
(rebobine antes de repetir).

## Testes

Smoke Z80 sem pokes (`tests/smoke_z80.py`), nas
três versões: opções de nível/cota, ajuda, Q
inerte no teclado, acelerar/frear nas quatro
direções, M sem posto não abastece, piloto
econômico a 60 km/h abastecendo nos postos até
cumprir a cota de 240 km e vencer, vento na
metade, gráfico de economia com as barras dos
trechos, correr a 90 sem abastecer até a pane
seca zerar as vidas, pausa/recomeçar/título,
cota 400 e joystick (inclusive o "baixo" em Q e
cota completa pelo joystick). Tudo verde: CG6
70/70, RG6 71/71 (checagem extra de preto sobre
branco), SG6 70/70. Os 6 previews PNG (`preview`,
`preview-mono`, `preview-sg6` e os três de
título) saem desse smoke e foram conferidos
visualmente.

O que o smoke **não** prova: carregamento da
fita, cores exatas, ritmo e leitura do
teclado/joystick no MAME4droid real são teste de
Marcelo. A versão SG6 não tem teste em hardware
e o EMU1000 não renderiza SG6.

## Arquivos

- `src/petrol-consumption.c` — fonte C original
  (z88dk +mc1000), modo de jogo, IRQ própria,
  teclado direto da matriz AY (reg7 reescrito),
  desenho incremental sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título,
  nas três versões).
