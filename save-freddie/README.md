# Save Freddie — ZX 81 para MC-1000 (sequência 231)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era
**The Frogs Desiring a King**. Não foi confirmada
edição ZX81/TS1000 desse título nas buscas: é a
fábula de Esopo, sem jogo ZX81 localizado com
esse nome.

Substituto: **Save Freddie**, de David Knight, de
Newcastle-under-Lyme, Staffs, type-in para o ZX81
em *Sinclair Programs*, janeiro de 1984, p. 62.
A descrição pública da revista: Freddie caiu de
um avião num dia frio de inverno sem o
paraquedas; guiar com as teclas 5 e 8 até o lago
que amortece a queda, mas o lago está congelado
e só há uma pequena abertura no gelo para
manobrar Freddie até ela.

O slug `save-freddie` estava livre no catálogo,
no repositório e nas sequências (conferido antes
de fixar, slug com/sem hífen e a fonte revista +
edição + página; Sky Diver, da mesma edição, já
convertido, é outro título). A pasta reservada
`the-frogs-desiring-a-king/` foi renomeada numa
colisão com outro conversor da sequência 231
(Enigma, escolhido pelos dois) e esta conversão
ficou em `save-freddie/`, criada após confirmar
que o destino não existia.

Nenhuma ROM, código, arte ou listagem original
foi copiada. A mecânica foi recriada a partir do
título e da descrição pública, com as adaptações
declaradas abaixo. Textos em pt-BR sem acentos.

## Como jogar

Adaptação declarada: Freddie cai numa grade de
16 colunas e o jogador guia a queda até o buraco
no gelo (5 casas no fácil, 3 no normal e no
difícil). Cair no centro do buraco vale bônus;
cair no gelo custa uma das vidas. Rajadas de
vento empurram Freddie para os lados, um pássaro
cruza o céu e o empurra se encostar, e o frio dá
um tempo limite por queda — estourar custa vida.
Na metade da cota a queda e o pássaro aceleram.
Resgate vale 100, centro +50, e ao cumprir a
cota há bônus de 25 por vida restante e 2 por
tempo restante.

- Cota de 6 ou 10 resgates.
- Título: **A** muda o nível (fácil, normal,
  difícil), **B** muda a cota (6/10), **H** mostra
  a ajuda.
- Teclado: **O/P** guiam (5/8 do original),
  **A** freia a queda abrindo os braços, **Z**
  mergulha, **M** grita e espanta o pássaro da
  mesma fileira, com recarga. A tecla **Q** é
  inerte no teclado (é o "baixo" do joystick 1).
- Joystick 1: esquerda/direita guiam, cima freia,
  baixo mergulha, fogo grita.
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
| CG6 colorida (céu azul, gelo amarelo, Freddie vermelho) | `save-freddie.wav/.cas` | `save-freddie-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `save-freddie-mono.wav/.cas` | `save-freddie-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos; cor por byte) | `save-freddie-sg6.wav/.cas` | `save-freddie-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos
cabem em 16 KB (BSS_END < $4000 nos seis
builds; ver `./build.sh`): CG6 $28EA, CG6-BASIC
$2AC8, RG6 $290D, RG6-BASIC $2AEB, SG6 $2970,
SG6-BASIC $2B4E.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura
de texto com blocos célula a célula — por isso o
placar e as mensagens também são desenhados em
blocos e a cor é por byte (a cor de uma célula
pode tingir a vizinha do mesmo byte). A SG6 tem
10 fileiras de queda contra 12 da CG6/RG6, com a
queda um pouco mais lenta para compensar.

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
três versões: opções de nível/cota, ajuda, guia
para os dois lados, Q inerte no teclado, grito
com M, pouso no centro (150) e na borda (100) do
buraco, piloto que guia o Freddie corrigindo o
vento e cumpre a cota de 6, metade da cota,
derrota no difícil com três pousos no gelo, frio
estourando o tempo ao frear a queda toda,
pausa/recomeçar/título, cota 10 e joystick
(inclusive o "baixo" em Q e cota completa pelo
joystick). Tudo verde: CG6 72/72, RG6 73/73
(checagem extra de preto sobre branco), SG6
72/72. Os 6 previews PNG (`preview`,
`preview-mono`, `preview-sg6` e os três de título)
saem desse smoke e foram conferidos visualmente.

O que o smoke **não** prova: carregamento da
fita, cores exatas, ritmo e leitura do
teclado/joystick no MAME4droid real são teste de
Marcelo. A versão SG6 não tem teste em hardware
e o EMU1000 não renderiza SG6.

## Arquivos

- `src/save-freddie.c` — fonte C original
  (z88dk +mc1000), modo de jogo, IRQ própria,
  teclado direto da matriz AY (reg7 reescrito),
  desenho incremental sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título,
  nas três versões).
