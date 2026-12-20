# Harriet Dodges the Spiders — ZX 81 para MC-1000 (sequência 216)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The
Young Giant**. Não foi confirmada edição
ZX81/TS1000 desse título nas buscas: é o conto dos
Grimm, sem jogo ZX81 localizado com esse nome.

Substituto: **Harriet Dodges the Spiders**, type-in
da seção ZX-81 de *Sinclair Programs*, maio de
1984, p. 13 (autor não consta no sumário
consultado). O slug `harriet-dodges-the-spiders`
estava livre no catálogo, no repositório e nas
sequências (conferido antes de fixar, incluindo
`harriet` e `spider`; distinto de Spider Attack,
*Sinclair Programs* janeiro de 1985, e de
Spider-Dan, já convertidos — fonte revista+edição+
página diferente); a pasta reservada
`the-young-giant/` foi renomeada para
`harriet-dodges-the-spiders/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir do
título, com as adaptações declaradas abaixo.
Textos em pt-BR sem acentos.

## Como jogar

Harriet anda num jardim 16×9 com 6 arbustos que
bloqueiam a passagem e 8 maçãs espalhadas: maçã
comum vale +25 e a dourada, +100. Três aranhas a
perseguem contornando os arbustos (não passam da
cerca viva da direita) e aceleram um pouco a cada
jardim. Apanhadas as 8 maçãs, o portão na cerca
abre: atravessar e chegar à casa H fecha o jardim
(+100 e bônus do tempo restante, até 30). Antes
disso, o portão está fechado. Cada maçã dá uma
graça breve em que as aranhas não andam nem pegam.
Ser pega ou deixar o tempo acabar custa uma vida
(3 no total) e volta ao início, com as maçãs já
apanhadas mantidas. O tempo de cada jardim é de
100/80/60 segundos conforme o nível.

- Cota de 3 ou 5 jardins; bônus de 100 por vida
  restante e 25 por lata de spray que sobrar.
- Título: **A** muda o nível (velocidade das
  aranhas e tempo do jardim: fácil, normal,
  difícil), **B** muda a cota (3/5), **H** mostra
  a ajuda.
- Teclado: **O/P/A/Z** move, **M** usa o spray e
  congela as aranhas por 3 segundos (3 latas, +1
  a cada jardim, teto de 3). A tecla **Q** é inerte
  no teclado (é o "baixo" do joystick 1).
- Joystick 1: direções movem, fogo usa o spray.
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
| CG6 colorida (jardim verde, cerca e aranhas azuis, arbustos e maçã dourada amarelos, maçãs e vestido vermelhos) | `harriet.wav/.cas` | `harriet-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `harriet-mono.wav/.cas` | `harriet-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos; Harriet e maçãs vermelhas, aranhas e cerca azuis pela cor por byte) | `harriet-sg6.wav/.cas` | `harriet-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem
em 16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $37F9, CG6-BASIC $39D7, RG6
$3847, RG6-BASIC $3A25, SG6 $35BE, SG6-BASIC
$379C.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura
de texto com blocos célula a célula — por isso o
placar e as mensagens também são desenhados em
blocos e a cor é por byte (a aranha pode tingir-se
da cor da maçã ou do arbusto vizinho).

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
inerte no teclado, mover nas quatro direções,
spray com M congelando as aranhas, piloto que
apanha as 8 maçãs fugindo das 3 aranhas por BFS
até cumprir a cota de 3 jardins e vencer, aranha
pegando a Harriet parada até zerar as vidas no
difícil, pausa/recomeçar/título, cota 5 e joystick
(inclusive o "baixo" em Q e cota completa pelo
joystick). Tudo verde: CG6 69/69, RG6 70/70
(checagem extra de preto sobre branco), SG6 69/69.
Os 6 previews PNG (`preview`, `preview-mono`,
`preview-sg6` e os três de título) saem desse
smoke e foram conferidos visualmente.

O que o smoke **não** prova: carregamento da
fita, cores exatas, ritmo e leitura do
teclado/joystick no MAME4droid real são teste de
Marcelo. A versão SG6 não tem teste em hardware e
o EMU1000 não renderiza SG6.

## Arquivos

- `src/harriet.c` — fonte C original (z88dk
  +mc1000), modo de jogo, IRQ própria, teclado
  direto da matriz AY (reg7 reescrito), desenho
  incremental sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
