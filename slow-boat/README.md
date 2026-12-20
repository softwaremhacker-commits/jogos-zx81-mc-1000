# Slow Boat — ZX 81 para MC-1000 (sequência 213)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The
Devil's Sooty Brother**. Não foi confirmada edição
ZX81/TS1000 desse título nas buscas: é conto dos
Grimm (KHM 100), sem jogo ZX81 localizado com esse
nome.

Substituto: **Slowboat (Slow Boat)**, de Matthew
Norman, type-in para o ZX81 1K em *Sinclair
Programs*, junho de 1984, p. 15 (seção ZX-81 da
revista). A descrição pública da revista: atirar no
barco lento que atravessa a tela e impedir a
invasão do território; se o barco passar quatro
vezes, o jogo acaba; teclas K (sobe), M (desce) e
Z (atira) no original. O slug `slow-boat` (e a
variante `slowboat`) estava livre no catálogo, no
repositório e nas sequências (conferido antes de
fixar); a pasta reservada
`the-devils-sooty-brother/` foi renomeada para
`slow-boat/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir do título
e da descrição pública, com as adaptações declaradas
abaixo. Textos em pt-BR sem acentos.

## Como jogar

O barco lento entra pela esquerda do rio (9
fileiras) e navega para a margem direita, onde fica
o canhão. Alinhe o canhão na fileira do barco e
atire: o projétil viaja até o barco (no original o
tiro acertava na hora, se alinhado). Barco comum
afunda com 1 tiro (+20); a cada 5 barcos vem um
blindado, que precisa de 2 tiros (o primeiro vale
+10, afundar vale +50) e o barco acelera um pouco
a cada 5 afundados. Se o barco alcançar a margem,
conta uma passagem: na quarta passagem o jogo
acaba (regra do original).

- Cota de 10 ou 15 barcos afundados vence; bônus de
  100 por passagem que sobrar.
- Título: **A** muda o nível (ritmo do barco: fácil,
  normal, difícil), **B** muda a cota (10/15), **H**
  mostra a ajuda.
- Teclado: **A/Z** sobe/desce o canhão, **M** atira.
  A tecla **Q** é inerte no teclado (é o "baixo" do
  joystick 1).
- Joystick 1: sobe/desce move o canhão, fogo atira.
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
| CG6 colorida (rio azul, margem verde, barco vermelho, canhão e cabine amarelos) | `slow-boat.wav/.cas` | `slow-boat-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `slow-boat-mono.wav/.cas` | `slow-boat-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos) | `slow-boat-sg6.wav/.cas` | `slow-boat-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $2760, CG6-BASIC $293E, RG6
$27A8, RG6-BASIC $2986, SG6 $27B5, SG6-BASIC
$2993.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura de
texto com blocos célula a célula — por isso o placar
e as mensagens também são desenhados em blocos, e a
cor é por byte, então o barco aparece em silhueta
vermelha sobre o rio azul.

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
teclado, canhão sobe/desce, O/P inertes, tiro,
piloto que alinha o canhão e afunda a cota de 10
(inclusive o blindado de 2 tiros), as 4 passagens
encerrando o jogo no difícil, pausa/recomeçar/
título, cota 15 e joystick (inclusive o "baixo" em
Q e barcos afundados pelo joystick). Tudo verde:
CG6 70/70, RG6 71/71 (checagem extra de preto sobre
branco), SG6 70/70. Os 6 previews PNG (`preview`,
`preview-mono`, `preview-sg6` e os três de título)
saem desse smoke e foram conferidos visualmente.

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/slow-boat.c` — fonte C original (z88dk
  +mc1000), modo de jogo, IRQ própria, teclado direto
  da matriz AY (reg7 reescrito), desenho incremental
  sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
