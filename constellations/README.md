# Constellations — ZX 81 para MC-1000 (sequência 228)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era
**The Oak and the Reed**. Não foi confirmada
edição ZX81/TS1000 desse título nas buscas: é a
fábula de Esopo, sem jogo ZX81 localizado com
esse nome.

Substituto: **Constellations**, de
Zoe O'Sullivan, type-in para o ZX81 16K em
*Sinclair Programs*, novembro de 1983, p. 24
(seção ZX-81; programa educacional que mostra
uma de seis constelações na tela). O slug
`constellations` estava livre no catálogo, no
repositório e nas sequências (conferido antes
de fixar, incluindo variantes com/sem hífen e
a fonte revista + edição + página); a pasta
reservada `the-oak-and-the-reed/` foi renomeada
para `constellations/`.

Nenhuma ROM, código, arte ou listagem original
foi copiada. A mecânica foi recriada a partir do
título e da descrição pública, com as adaptações
declaradas abaixo. Textos em pt-BR sem acentos.

## Como jogar

Adaptação declarada: o programa educacional vira
jogo de reconhecimento. O mapa de estrelas de
uma das seis constelações do original (Arado,
Cassiopeia, Ursa Menor, Cefeu, Boieiro e Leão,
desenho nosso das formas clássicas) aparece no
céu e o jogador escolhe o nome certo entre 4
cartões. Acerto vale 25 pontos + tempo restante
+ bônus da sequência de acertos. Erro tira o
cartão errado, zera a sequência e custa 5 de
tempo, sem tirar vida. Tempo zerado custa uma
das 3 vidas. Na metade da cota o tempo drena
mais rápido. Bônus de 100 por vida restante e
10 por ponto de sequência ao cumprir a cota.

- Cota de 8 ou 12 acertos; bônus de 100 por
  vida restante e 10 por sequência final.
- Título: **A** muda o nível (tempo por
  pergunta e ritmo do dreno: fácil, normal,
  difícil), **B** muda a cota (8/12), **H**
  mostra a ajuda.
- Teclado: **O/P** e **A/Z** movem o cursor
  entre os cartões, **M** responde. A tecla
  **Q** é inerte no teclado (é o "baixo" do
  joystick 1).
- Joystick 1: direções movem, fogo responde.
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
| CG6 colorida (céu azul, estrelas e texto amarelos, cartões verdes, cursor vermelho) | `constellations.wav/.cas` | `constellations-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `constellations-mono.wav/.cas` | `constellations-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos; céu preto, cursor é o nome em vermelho) | `constellations-sg6.wav/.cas` | `constellations-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos
cabem em 16 KB (BSS_END < $4000 nos seis
builds; ver `./build.sh`): CG6 $2AFA, CG6-BASIC
$2CD8, RG6 $2B93, RG6-BASIC $2D71, SG6 $2C1A,
SG6-BASIC $2DF8.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura
de texto com blocos célula a célula — por isso o
placar e as mensagens também são desenhados em
blocos e a cor é por byte (o céu SG6 é preto e
o cursor é o nome do cartão em vermelho, para a
cor de um elemento não tingir o vizinho).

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
inerte no teclado, mover o cursor nas quatro
direções, cartão certo único entre os 4, erro
tirando o cartão e custando tempo sem tirar
vida, piloto que reconhece o mapa e responde
até cumprir a cota de 8 e vencer, tempo
acelerando na metade da cota, ficar parado até
o tempo zerar as vidas, pausa/recomeçar/título,
cota 12 e joystick (inclusive o "baixo" em Q e
cota completa pelo joystick). Tudo verde: CG6
73/73, RG6 74/74 (checagem extra de preto sobre
branco), SG6 73/73. Os 6 previews PNG
(`preview`, `preview-mono`, `preview-sg6` e os
três de título) saem desse smoke e foram
conferidos visualmente.

O que o smoke **não** prova: carregamento da
fita, cores exatas, ritmo e leitura do
teclado/joystick no MAME4droid real são teste de
Marcelo. A versão SG6 não tem teste em hardware
e o EMU1000 não renderiza SG6.

## Arquivos

- `src/constellations.c` — fonte C original
  (z88dk +mc1000), modo de jogo, IRQ própria,
  teclado direto da matriz AY (reg7 reescrito),
  desenho incremental sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título,
  nas três versões).
