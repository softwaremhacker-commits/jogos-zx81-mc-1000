# Fleet Brigadier — ZX 81 para MC-1000 (sequência 219)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era
**The Little Shroud**. Não foi confirmada edição
ZX81/TS1000 desse título nas buscas: é o conto
dos Grimm, sem jogo ZX81 localizado com esse nome.

Substituto: **Fleet Brigadier**, de Phillip Woods
(Chester), type-in para o ZX81 de 16K em
*Sinclair Programs*, maio de 1984, p. 27 (seção
ZX-81). Pela descrição da revista, o jogo começa
com dois portões de atracação em posições
sorteadas, no meio e no lado direito da tela;
as teclas 6 e 7 controlam a nave; passando com
sucesso pelo primeiro par de portões, segue-se
ao segundo; cinco corridas bem-sucedidas dão a
maior honraria. O slug `fleet-brigadier` estava
livre no catálogo, no repositório e nas
sequências (conferido antes de fixar, incluindo
a variante sem hífen e a fonte revista + edição +
página); a pasta reservada `the-little-shroud/`
foi renomeada para `fleet-brigadier/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir da
descrição pública, com as adaptações declaradas
abaixo. Textos em pt-BR sem acentos.

## Como jogar

Adaptação declarada: a nave avança sozinha para a
direita por uma grade de 16×9 casas e o jogador a
sobe e desce para alinhar nas aberturas dos dois
portões de atracação — o do meio vale +100 e o da
direita +150 — e atracar na doca da estação na
borda direita (+200 e bônus do tempo restante,
até 50). As aberturas têm 3 fileiras (no nível
difícil, só a fileira do centro) e a doca ocupa as
3 fileiras do segundo portão. Pelo caminho há 4
balizas de navegação (+50 cada) e 2 células de
energia (+25 cada e recarregam uma carga do
escudo). Minas à deriva (2 por corrida, 3 da
terceira atracação em diante) sobem e descem
devagar: encostar numa mina, bater na parede do
portão ou da doca, ou deixar o tempo acabar
(45/37/30 segundos conforme o nível) custa uma
vida (3 no total) e a corrida recomeça. O escudo
(3 cargas no início, 4 segundos por carga)
destrói a mina no choque, valendo +50.

- Cota de 5 ou 8 atracações (cinco, como no
  original, é a cota menor); bônus de 100 por vida
  restante e 10 por carga de escudo que sobrar.
- Título: **A** muda o nível (velocidade da nave
  e das minas; no difícil a abertura estreita:
  fácil, normal, difícil), **B** muda a cota
  (5/8), **H** mostra a ajuda.
- Teclado: **A/Z** sobe/desce a nave, **O** freia
  e **P** acelera o avanço, **M** liga o escudo.
  A tecla **Q** é inerte no teclado (é o "baixo"
  do joystick 1).
- Joystick 1: cima/baixo sobe/desce,
  esquerda/direita freia/acelera, fogo liga o
  escudo.
- Quem começa a partida escolhe o controle
  (ENTER/M = teclado; fogo ou direção do joystick
  = joystick). Não misture os dois no meio do jogo.
- **ESPAÇO** pausa (ENTER volta, **R** recomeça,
  **T** volta ao título).

## Versões e fitas

Três versões, cada uma com a fita principal (modo
de jogo, `TLOAD`) e a reserva BASIC (`LOAD` +
`RUN`): 6 builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida (espaço azul, balizas e textos amarelos, portões e minas verdes, nave e doca vermelhas) | `fleet-brigadier.wav/.cas` | `fleet-brigadier-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `fleet-brigadier-mono.wav/.cas` | `fleet-brigadier-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos; balizas amarelas, portões verdes, doca vermelha pela cor por byte) | `fleet-brigadier-sg6.wav/.cas` | `fleet-brigadier-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem
em 16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $326A, CG6-BASIC $3448, RG6
$3293, RG6-BASIC $3471, SG6 $329A, SG6-BASIC
$3478.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura
de texto com blocos célula a célula — por isso o
placar e as mensagens também são desenhados em
blocos e a cor é por byte (a nave pode tingir-se
da cor da baliza ou do portão vizinho).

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
inerte no teclado, subir e descer, escudo com M,
piloto que acelera, alinha na fileira mais segura
da abertura de cada portão, desvia das minas (e
liga o escudo se uma encosta) e atraca até
cumprir a cota de 5 atracações e vencer, abertura
estreita no difícil, bater no portão até zerar as
vidas, pausa/recomeçar/título, cota 8 e joystick
(inclusive o "baixo" em Q e cota completa pelo
joystick). Tudo verde: CG6 67/67, RG6 68/68
(checagem extra de preto sobre branco), SG6
67/67. Os 6 previews PNG (`preview`,
`preview-mono`, `preview-sg6` e os três de título)
saem desse smoke e foram conferidos visualmente.

O que o smoke **não** prova: carregamento da
fita, cores exatas, ritmo e leitura do
teclado/joystick no MAME4droid real são teste de
Marcelo. A versão SG6 não tem teste em hardware e
o EMU1000 não renderiza SG6.

## Arquivos

- `src/fleet-brigadier.c` — fonte C original
  (z88dk +mc1000), modo de jogo, IRQ própria,
  teclado direto da matriz AY (reg7 reescrito),
  desenho incremental sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
