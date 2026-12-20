# Reckless Russian Roulette — ZX 81 para MC-1000 (sequência 221)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era
**Mother Holle**. Não foi confirmada edição
ZX81/TS1000 desse título nas buscas: é o conto
dos Grimm, sem jogo ZX81 localizado com esse nome.

Substituto: **Reckless Russian Roulette**, de
N J Watkins (Penn, Wolverhampton), type-in para
o ZX81 1K em *Sinclair Programs*, abril de 1984,
p. 13. Pela descrição da revista, a arma tem seis
canos e cinco estão carregados; quem escolhe o
vazio passa à rodada seguinte. O slug
`reckless-russian-roulette` estava livre no
catálogo, no repositório e nas sequências
(conferido antes de fixar, incluindo a variante
sem hífen e a fonte revista + edição + página; a
mesma página traz Alphabet Game, já convertido,
que é outro programa); a pasta reservada
`mother-holle/` foi renomeada para
`reckless-russian-roulette/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir da
descrição pública, com as adaptações declaradas
abaixo. Textos em pt-BR sem acentos.

## Como jogar

Adaptação declarada: as 6 câmaras ficam na mesa,
5 carregadas e 1 vazia, e o marcador anda sobre
elas. Escutar uma câmara gasta uma escuta e
responde pelo som: "ECO OCO!" na vazia, "CLIQUE
PERTO" na vizinha dela e "SILENCIO..." nas
demais; a câmara escutada fica marcada. Girar o
tambor embaralha a vazia, apaga as marcas de
escuta e custa 5 segundos. Escolher a vazia vale
+100 e bônus do tempo restante (até 50) e devolve
uma escuta (máximo de 5); escolher uma carregada
ou deixar o tempo acabar (50/40/25 segundos
conforme o nível) custa uma vida (3 no total) e a
rodada recomeça.

- Cota de 3 ou 5 rodadas vencidas; bônus de 100
  por vida restante e 10 por escuta que sobrar.
- Título: **A** muda o nível (tempo da rodada e
  escutas iniciais, 4/3/2: fácil, normal,
  difícil), **B** muda a cota (3/5), **H** mostra
  a ajuda.
- Teclado: **O/P** move o marcador, **A** escuta,
  **Z** gira o tambor, **M** escolhe a câmara. A
  tecla **Q** é inerte no teclado (é o "baixo" do
  joystick 1).
- Joystick 1: esquerda/direita move o marcador,
  cima escuta, baixo gira o tambor, fogo escolhe.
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
| CG6 colorida (mesa verde, câmaras vermelhas e azuis, marcador e textos amarelos) | `reckless-russian-roulette.wav/.cas` | `reckless-russian-roulette-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `reckless-russian-roulette-mono.wav/.cas` | `reckless-russian-roulette-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos; câmaras azuis com faixa vermelha pela cor por byte) | `reckless-russian-roulette-sg6.wav/.cas` | `reckless-russian-roulette-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem
em 16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $277B, CG6-BASIC $2959, RG6
$279B, RG6-BASIC $2979, SG6 $27FF, SG6-BASIC
$29DD.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura
de texto com blocos célula a célula — por isso o
placar e as mensagens também são desenhados em
blocos e a cor é por byte (a faixa vermelha da
câmara pode tingir a casa vizinha).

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
inerte no teclado, mover o marcador, escutar a
câmara vazia com A (eco oco), girar o tambor com
Z, piloto que escolhe a vazia até cumprir a cota
de 3 rodadas e vencer, tempo curto e 2 escutas no
difícil, câmara carregada custando vida até zerar
as vidas, pausa/recomeçar/título, cota 5 e
joystick (inclusive o "baixo" em Q girando o
tambor e cota completa pelo joystick). Tudo
verde: CG6 71/71, RG6 72/72 (checagem extra de
preto sobre branco), SG6 71/71. Os 6 previews PNG
(`preview`, `preview-mono`, `preview-sg6` e os
três de título) saem desse smoke e foram
conferidos visualmente.

O que o smoke **não** prova: carregamento da
fita, cores exatas, ritmo e leitura do
teclado/joystick no MAME4droid real são teste de
Marcelo. A versão SG6 não tem teste em hardware e
o EMU1000 não renderiza SG6.

## Arquivos

- `src/reckless-russian-roulette.c` — fonte C
  original (z88dk +mc1000), modo de jogo, IRQ
  própria, teclado direto da matriz AY (reg7
  reescrito), desenho incremental sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
