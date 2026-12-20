# Log Jump — ZX 81 para MC-1000 (sequência 194)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **Strong
Hans**. Não foi confirmada edição ZX81/TS1000
distinta desse título nas buscas: é conto dos
Grimm, sem jogo ZX81 localizado com esse nome.

Substituto: **Log Jump**, de Hai Ngo, type-in para
o ZX81 em *Sinclair Programs*, novembro de 1984,
p. 20 (seção ZX-81 da revista; The Type Fantastic
também o registra com autor, edição e página). O
slug `log-jump` estava livre no catálogo, no
repositório e nas sequências (conferido antes de
fixar e de novo antes de escrever); a pasta
reservada `strong-hans/` foi renomeada para
`log-jump/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir do título
(pular troncos), com as adaptações declaradas
abaixo. Textos em pt-BR sem acentos.

## Como jogar

O lenhador atravessa o rio pulando de tronco em
tronco: são 8 fileiras de troncos à deriva, em
sentidos alternados, e o tronco leva quem está em
cima dele. Cair na água, ser levado para fora da
tela ou deixar o tempo da travessia zerar perde
uma vida (3 no total). Chegar à margem de lá vale
+100 mais o tempo que sobrar e conta para a cota;
a cada duas travessias os troncos andam um pouco
mais rápido.

- Cota de 6 ou 10 travessias; bônus de 100 por
  vida restante e 5 por segundo que sobrar na
  última travessia.
- Título: **A** muda o nível (velocidade dos
  troncos e tempo por travessia: fácil 45 s,
  normal 35 s, difícil 25 s), **B** muda a cota
  (6/10), **H** mostra a ajuda.
- Teclado: **O/P** anda para os lados, **A** pula
  para a fileira de cima, **Z** pula para a de
  baixo, **M** é o pulo duplo (duas fileiras). A
  tecla **Q** é inerte no teclado (é o "baixo" do
  joystick 1).
- Joystick 1: direções andam e pulam, fogo é o
  pulo duplo.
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
| CG6 colorida (rio azul, margens verdes, troncos amarelos de pontas vermelhas) | `log-jump.wav/.cas` | `log-jump-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `log-jump-mono.wav/.cas` | `log-jump-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos) | `log-jump-sg6.wav/.cas` | `log-jump-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem
em 16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $2C4F, CG6-BASIC $2E2D, RG6
$2C96, RG6-BASIC $2E74, SG6 $2C7D, SG6-BASIC
$2E5B.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura
de texto com blocos célula a célula — por isso o
placar e as mensagens também são desenhados em
blocos, e a cor é por byte, então os troncos
aparecem em verde/vermelho sobre o rio preto.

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
inerte no teclado, andar para os lados, pulo para
o tronco, pulo de volta, pulo duplo, piloto que
atravessa o rio até fechar a cota de 6, queda na
água tirando vida até zerar as vidas no difícil,
pausa/recomeçar/título, cota 10 e joystick
(inclusive o "baixo" em Q e travessia completa
pelo joystick). Tudo verde: CG6 73/73, RG6 74/74
(checagem extra de preto sobre branco), SG6
73/73, repetido três vezes sem falha. Os 6
previews PNG (`preview`, `preview-mono`,
`preview-sg6` e os três de título) saem desse
smoke e foram conferidos visualmente.

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick
no MAME4droid real são teste de Marcelo. A versão
SG6 não tem teste em hardware e o EMU1000 não
renderiza SG6.

## Arquivos

- `src/log-jump.c` — fonte C original (z88dk
  +mc1000), modo de jogo, IRQ própria, teclado
  direto da matriz AY (reg7 reescrito), desenho
  incremental sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
