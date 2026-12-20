# Gobble Trap — ZX 81 para MC-1000 (sequência 211)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The Little
Peasant**. Não foi confirmada edição ZX81/TS1000
desse título nas buscas: é conto dos Grimm (KHM 61),
sem jogo ZX81 localizado com esse nome.

Substituto: **Gobble Trap**, de Richard Parr, type-in
para o ZX81 16K em *Sinclair Programs*, outubro de
1983, p. 32 (seção ZX-81 da revista). A descrição
pública da revista: um Pac-Man com diferença, sem
fantasmas — o labirinto se desenvolve ao redor do
jogador e pode encurralá-lo ou esmagá-lo sob uma
parede; comer as pílulas em três telas, com
hiperespaço para quando ficar encurralado. O slug
`gobble-trap` estava livre no catálogo, no
repositório e nas sequências (conferido antes de
fixar); a pasta reservada `the-little-peasant/` foi
renomeada para `gobble-trap/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir do título
e da descrição pública, com as adaptações declaradas
abaixo. Textos em pt-BR sem acentos.

## Como jogar

O comedor percorre uma arena 16×9 cheia de pílulas
(+10; as grandes dos cantos valem +50). Paredes
novas caem de tempos em tempos, com aviso piscando
na célula onde vão cair: quem estiver nela quando a
parede cair é esmagado e perde uma vida (3 no
total); ficar encurralado sem hiperespaço também
custa uma vida. Comer a cota de pílulas da tela
fecha a tela (+100) e abre outra, com as paredes
caindo um pouco mais rápido. As pílulas que faltam
nunca acabam: se as paredes cobrirem demais, elas
voltam nas células vazias.

- Cota de 2 ou 3 telas (as três do original são a
  cota maior); bônus de 100 por vida restante e 25
  por hiperespaço que sobrar.
- Título: **A** muda o nível (cota de pílulas por
  tela e ritmo das paredes: fácil 24, normal 30,
  difícil 36), **B** muda a cota (2/3), **H** mostra
  a ajuda.
- Teclado: **O/P/A/Z** move, **M** é o hiperespaço
  (3 por tela, teletransporta para uma célula
  livre). A tecla **Q** é inerte no teclado (é o
  "baixo" do joystick 1).
- Joystick 1: direções movem, fogo é o hiperespaço.
- Quem começa a partida escolhe o controle
  (ENTER/M = teclado; fogo ou direção do joystick
  = joystick). Não misture os dois no meio do jogo.
- **ESPAÇO** pausa (ENTER volta, **R** recomeça, **T**
  volta ao título).

## Versões e fitas

Três versões, cada uma com a fita principal (modo de
jogo, `TLOAD`) e a reserva BASIC (`LOAD` + `RUN`): 6
builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida (labirinto verde, paredes azuis, pílulas e comedor amarelos, pílula grande e aviso vermelhos) | `gobble-trap.wav/.cas` | `gobble-trap-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `gobble-trap-mono.wav/.cas` | `gobble-trap-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos) | `gobble-trap-sg6.wav/.cas` | `gobble-trap-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $2DC5, CG6-BASIC $2FA3, RG6
$2DEE, RG6-BASIC $2FCC, SG6 $2DF8, SG6-BASIC
$2FD6.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura de
texto com blocos célula a célula — por isso o placar
e as mensagens também são desenhados em blocos, e a
cor é por byte, então o comedor aparece em vermelho
sobre o labirinto preto.

Para carregar: copie o WAV para a pasta das ROMs ao
lado de `mc1000.zip`, inicie a máquina até o prompt
BASIC, monte e rebobine a fita no Gerenciador de
Arquivos > Cassette, digite `TLOAD`, aperte Play no
Controle da Fita e aguarde. Na reserva BASIC, monte
a fita `-basic`, digite `LOAD`, aperte Play e depois
`RUN` (rebobine antes de repetir).

## Testes

Smoke Z80 sem pokes (`tests/smoke_z80.py`), nas três
versões: opções de nível/cota, ajuda, Q inerte no
teclado, mover nas quatro direções comendo pílula,
hiperespaço, piloto que busca pílulas por BFS
fugindo do aviso e fecha as duas telas da cota,
esmagamento tirando vida até zerar as vidas no
difícil, pausa/recomeçar/título, cota 3 e joystick
(inclusive o "baixo" em Q e tela completa pelo
joystick). Tudo verde: CG6 72/72, RG6 73/73
(checagem extra de preto sobre branco), SG6 72/72.
Os 6 previews PNG (`preview`, `preview-mono`,
`preview-sg6` e os três de título) saem desse smoke
e foram conferidos visualmente.

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/gobble-trap.c` — fonte C original (z88dk
  +mc1000), modo de jogo, IRQ própria, teclado direto
  da matriz AY (reg7 reescrito), desenho incremental
  sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
