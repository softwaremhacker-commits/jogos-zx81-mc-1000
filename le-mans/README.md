# Le Mans — ZX 81 para MC-1000 (sequência 210)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The Sea
Hare**. Não foi confirmada edição ZX81/TS1000 desse
título nas buscas: é conto dos Grimm, sem jogo ZX81
localizado com esse nome (a troca anterior desse
cogitado, na sequência 186, foi outro título).

Substituto: **Le Mans**, de Sigurdur Reynisson e
Axel Rudolfsson, type-in para o ZX81 16K em
*Sinclair Programs*, junho de 1983, p. 23 (seção
ZX-81 da revista). A descrição pública da revista:
na pista de Le Mans, completar um circuito com o
carro (um sinal de mais) pelas teclas de cursor,
sem bater no muro, porque o carro anda mais rápido
do que se espera; ao completar a volta, o tempo em
segundos é mostrado (o recorde dos autores era
16,31 s). O slug `le-mans` estava livre no
catálogo, no repositório e nas sequências
(conferido antes de fixar); a pasta reservada
`the-sea-hare/` foi renomeada para `le-mans/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir do título
e da descrição pública, com as adaptações declaradas
abaixo. Textos em pt-BR sem acentos.

## Como jogar

Circuito próprio de 16x9 com ilha de grama, cones
nas retas e curvas e 3 checkpoints em ordem
(bandeira vermelha: lado direito, reta de cima,
lado esquerdo) antes de cruzar a largada — sem
atalho. O carro anda sozinho na direção atual,
como no original; você só dirige e freia.
Checkpoint vale 25 pontos; a volta vale 200 mais
10 por segundo abaixo do par do nível. Bater no
muro ou num cone custa uma vida (3 no total) e o
carro volta ao último checkpoint.

- Cota de 3 ou 6 voltas; bônus de 100 por vida
  restante ao fechar a cota.
- Título: **A** muda o nível (velocidade do carro,
  passo a cada 8/6/4 quadros, e par da volta de
  18/14/10 s: fácil/normal/difícil), **B** muda a
  cota (3/6), **H** mostra a ajuda.
- Teclado: **O/P** dirigem para os lados, **A/Z**
  para cima e para baixo, **M** segurado é o freio
  (metade da velocidade, luz de freio acesa). A
  tecla **Q** é inerte no teclado (é o "baixo" do
  joystick 1).
- Joystick 1: direções dirigem, fogo segurado é o
  freio.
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
| CG6 colorida (grama verde, asfalto azul, carro amarelo, muro e cones vermelhos) | `le-mans.wav/.cas` | `le-mans-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `le-mans-mono.wav/.cas` | `le-mans-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos, fundo preto e ponto colorido por casa) | `le-mans-sg6.wav/.cas` | `le-mans-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $316A, CG6-BASIC $3348, RG6
$318B, RG6-BASIC $3369, SG6 $3442, SG6-BASIC $3620.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura de
texto com blocos célula a célula — por isso o placar
e as mensagens também são desenhados em blocos. Como
a cor na SG6 é por byte, cada casa é um ponto
colorido sobre fundo preto, para a cor não vazar
para a casa vizinha.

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
teclado, freio com M, piloto que dirige pelo
circuito desviando dos cones, passa os 3
checkpoints, completa as voltas até fechar a cota
de 3, derrota batendo no muro no difícil até zerar
as vidas, pausa/recomeçar/título, cota 6 e joystick
(inclusive o "baixo" em Q virando a direção e a
volta completa pelo joystick). Tudo verde: CG6
63/63, RG6 64/64 (checagem extra de preto sobre
branco), SG6 63/63. Os 6 previews PNG (`preview`,
`preview-mono`, `preview-sg6` e os três de título)
saem desse smoke; os previews foram conferidos
visualmente (circuito, ilha, cones, bandeira do
checkpoint e largada legíveis nas três versões; na
SG6 a casa é ponto sobre fundo preto pela cor por
byte).

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/le-mans.c` — fonte C original (z88dk
  +mc1000), modo de jogo, IRQ própria, teclado direto
  da matriz AY (reg7 reescrito), desenho incremental
  sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
