# Mince Pounce — ZX 81 para MC-1000 (sequência 230)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era
**The Mice in Council**. Não foi confirmada
edição ZX81/TS1000 desse título nas buscas: é a
fábula de Esopo (o conselho dos ratos e o sino
no pescoço do gato), sem jogo ZX81 localizado
com esse nome.

Substituto: **Mince Pounce**, de Andrew Blight,
de Fleet, Hampshire, type-in para o ZX81 1K em
*Sinclair Programs*, janeiro/fevereiro de 1983,
p. 19 (no sumário, "19 TIMED INPUT / MINCE
POUNCE"). A descrição pública da revista: comer
o caminho por uma mesa de tortinhas de carne
(mince pies) no menor tempo possível; a seta é a
boca, movida pelas teclas do cursor; são 169
tortinhas na mesa, e o código de tempo é
configurável (400 = 1 minuto, 1000 = 2,5
minutos).

O slug `mince-pounce` estava livre no catálogo,
no repositório e nas sequências (conferido antes
de fixar, slug com/sem hífen, variantes
mince/mince-pie e a fonte revista + edição +
página). A pasta reservada
`the-mice-in-council/` foi renomeada para
`mince-pounce/` após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem original
foi copiada. A mecânica foi recriada a partir do
título e da descrição pública, com as adaptações
declaradas abaixo. Textos em pt-BR sem acentos.

## Como jogar

Adaptação declarada: a mesa é uma grade 16x8 com
127 tortinhas (o original tinha 169), comidas
pela boca-seta contra o relógio. Tortinha comum
vale 1; a dourada vale 10 e dá +3 de tempo; a
queimada custa 8 de tempo. O salto (pounce) pula
2 casas na direção olhada comendo no caminho,
vale +5 e tem recarga. Limpar a mesa vence a
rodada (+150); o tempo zerar custa uma das 3
vidas. Nível fácil: tempo 85, 12 douradas e 4
queimadas; normal: 70, 10 e 7; difícil: 55, 8 e
11, com o tempo drenando mais rápido. Na metade
da cota o tempo drena mais rápido ainda e as
mesas seguintes têm +3 queimadas. Ao cumprir a
cota há bônus de 100 por vida restante e 2 por
tempo restante.

- Cota de 3 ou 5 mesas limpas.
- Título: **A** muda o nível (fácil, normal,
  difícil), **B** muda a cota (3/5), **H** mostra
  a ajuda.
- Teclado: **O/P** e **A/Z** movem e comem,
  **M** é o salto na direção olhada. A tecla
  **Q** é inerte no teclado (é o "baixo" do
  joystick 1).
- Joystick 1: direções movem e comem, fogo é o
  salto.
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
| CG6 colorida (mesa azul, tortinha amarela, boca vermelha, queimada verde) | `mince-pounce.wav/.cas` | `mince-pounce-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `mince-pounce-mono.wav/.cas` | `mince-pounce-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos; cor por byte) | `mince-pounce-sg6.wav/.cas` | `mince-pounce-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos
cabem em 16 KB (BSS_END < $4000 nos seis
builds; ver `./build.sh`): CG6 $2BDA, CG6-BASIC
$2DB8, RG6 $2C27, RG6-BASIC $2E05, SG6 $2C52,
SG6-BASIC $2E30.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura
de texto com blocos célula a célula — por isso o
placar e as mensagens também são desenhados em
blocos e a cor é por byte (a cor de uma célula
pode tingir a vizinha do mesmo byte).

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
inerte no teclado, mover e comer nas quatro
direções, salto de 2 casas com recarga que não
repete, piloto em serpentina que limpa as mesas
até cumprir a cota de 3, metade da cota, dourada
valendo 10 e dando tempo, queimada custando
tempo, ficar parado até o tempo zerar as vidas,
pausa/recomeçar/título, cota 5 e joystick
(inclusive o "baixo" em Q e cota completa pelo
joystick). Tudo verde: CG6 76/76, RG6 77/77
(checagem extra de preto sobre branco), SG6
76/76. Os 6 previews PNG (`preview`,
`preview-mono`, `preview-sg6` e os três de título)
saem desse smoke e foram conferidos visualmente.

O que o smoke **não** prova: carregamento da
fita, cores exatas, ritmo e leitura do
teclado/joystick no MAME4droid real são teste de
Marcelo. A versão SG6 não tem teste em hardware
e o EMU1000 não renderiza SG6.

## Arquivos

- `src/mince-pounce.c` — fonte C original
  (z88dk +mc1000), modo de jogo, IRQ própria,
  teclado direto da matriz AY (reg7 reescrito),
  desenho incremental sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título,
  nas três versões).
