# Alien Lander — ZX 81 para MC-1000 (sequência 192)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The
Goose-Girl**. Não foi confirmada edição ZX81/TS1000
distinta desse título nas buscas: é conto dos Grimm,
sem jogo ZX81 localizado com esse nome.

Substituto: **Alien Lander**, de Andrew Pitcher,
type-in para o ZX81 em *Sinclair Programs*, agosto de
1985, p. 57 (seção ZX80/81 da revista; The Type
Fantastic também o registra com autor, edição e
página). O slug `alien-lander` estava livre no
catálogo, no repositório e nas sequências (conferido
antes de fixar e de novo antes de escrever); a pasta
reservada `the-goose-girl/` foi renomeada para
`alien-lander/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir do título
(pouso alienígena), com as adaptações declaradas
abaixo. Textos em pt-BR sem acentos.

## Como jogar

Você pilota o disco alienígena, que cai sem parar com
a gravidade, e deve pousar na base plana de 3 células
destacada no solo. Pouso certo vale +100 e mais 2 por
unidade de combustível que restar; pousar fora da base
bate no solo e perde uma vida (3 no total). O
propulsor empurra o disco para cima gastando
combustível; os cristais vermelhos no caminho valem
+25 e repõem 5 de combustível. A cada tentativa a
base muda de lugar e o combustível enche de novo.

- Cota de 6 ou 10 pousos; bônus de 100 por vida
  restante e 5 por combustível que sobrar.
- Título: **A** muda o nível (queda e combustível:
  fácil 70, normal 50, difícil 35, com vento lateral
  no difícil), **B** muda a cota (6/10), **H** mostra
  a ajuda.
- Teclado: **O/P** move para os lados, **A** ou **M**
  é o propulsor, **Z** desce mais rápido. A tecla
  **Q** é inerte no teclado (é o "baixo" do
  joystick 1).
- Joystick 1: direções movem e descem, fogo (ou
  cima) é o propulsor.
- Quem começa a partida escolhe o controle (ENTER/M =
  teclado; fogo ou direção do joystick = joystick).
  Não misture os dois no meio do jogo.
- **ESPAÇO** pausa (ENTER volta, **R** recomeça, **T**
  volta ao título).

## Versões e fitas

Três versões, cada uma com a fita principal (modo de
jogo, `TLOAD`) e a reserva BASIC (`LOAD` + `RUN`): 6
builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida (céu azul, solo verde, disco amarelo, base e cristais vermelhos) | `alien-lander.wav/.cas` | `alien-lander-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco, base branca no solo preto) | `alien-lander-mono.wav/.cas` | `alien-lander-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos, base amarela no solo verde) | `alien-lander-sg6.wav/.cas` | `alien-lander-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $29D7, CG6-BASIC $2BB5, RG6
$2A1E, RG6-BASIC $2BFC, SG6 $2A02, SG6-BASIC $2BE0.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura de
texto com blocos célula a célula — por isso o placar
e as mensagens também são desenhados em blocos.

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
teclado, movimento lateral, descida rápida,
propulsor subindo e gastando combustível, piloto que
alinha com a base e pousa até fechar a cota de 6,
derrota batendo fora da base até zerar as vidas no
difícil (com vento), pausa/recomeçar/título, cota 10
e joystick (inclusive o "baixo" em Q descendo e o
piloto pousando). Tudo verde: CG6 69/69, RG6 70/70
(checagem extra de preto sobre branco), SG6 69/69. Os
6 previews PNG (`preview`, `preview-mono`,
`preview-sg6` e os três de título) saem desse smoke;
os previews foram conferidos visualmente (na SG6 o
disco tem pernas nos cantos para não se confundir com
o cristal, e a base sai amarela pela cor por byte dos
blocos).

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/alien-lander.c` — fonte C original (z88dk
  +mc1000), modo de jogo, IRQ própria, teclado direto
  da matriz AY (reg7 reescrito), desenho incremental
  sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
