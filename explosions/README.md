# Explosions — ZX 81 para MC-1000 (sequência 196)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The
Seven Swabians**. Não foi confirmada edição
ZX81/TS1000 distinta desse título nas buscas: é
conto dos Grimm, sem jogo ZX81 localizado com esse
nome.

Substituto: **Explosions**, de Peter Vitray, type-in
para o ZX81 em *Sinclair Programs*, julho de 1983,
p. 28 (seção ZX-81 da revista; The Type Fantastic
também o registra com autor, edição e página). O
slug `explosions` estava livre no catálogo, no
repositório e na sequência 196 (conferido antes de
fixar e de novo antes de escrever); a pasta
reservada `the-seven-swabians/` foi renomeada para
`explosions/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir do título
(explosões em cadeia), com as adaptações declaradas
abaixo. Textos em pt-BR sem acentos.

## Como jogar

Depósito de 8×5 barris, cada um com o pavio
numerado. Detone um barril: ele explode (+10) e tira
1 de pavio de cada vizinho; quem chega a zero acende
e explode em cadeia, tirando pavio dos vizinhos dele
também. Barril dourado vale +50 e devolve 1
detonador. Barril molhado (gota azul, moldura
amarela) não explode: detonar um gasta o detonador,
e ele bloqueia a cadeia. Depois de cada cadeia, uma
carga nova repõe parte das células vazias. Sem
detonadores, perde uma vida (3 no total) e ganha
detonadores novos (4/3/2 conforme o nível).

- Cota de 12 ou 20 barris explodidos; bônus de 100
  por vida restante e 25 por detonador que sobrar.
- Título: **A** muda o nível (detonadores iniciais
  8/6/4, pavios mais longos e mais barris molhados
  no difícil), **B** muda a cota (12/20), **H**
  mostra a ajuda.
- Teclado: **O/P** move a mira para os lados,
  **A/Z** sobe e desce, **M** detona. A tecla **Q**
  é inerte no teclado (é o "baixo" do joystick 1).
- Joystick 1: direções movem a mira, fogo detona.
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
| CG6 colorida (depósito verde, barris azuis com pavio amarelo, dourado amarelo, molhado com gota azul, explosão vermelha) | `explosions.wav/.cas` | `explosions-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `explosions-mono.wav/.cas` | `explosions-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos, pavio em interior preto) | `explosions-sg6.wav/.cas` | `explosions-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $3326, CG6-BASIC $3504, RG6
$3349, RG6-BASIC $3527, SG6 $3389, SG6-BASIC $3567.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura de
texto com blocos célula a célula — por isso o placar
e as mensagens também são desenhados em blocos. A cor
na SG6 é por byte, então barris vizinhos podem puxar
a cor um do outro; o número do pavio fica em interior
preto para não sumir.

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
teclado, mira nas quatro direções, piloto que simula
a cadeia (só leitura) e confere que explode o número
previsto de barris, pontos e detonador gasto, piloto
que detona os melhores barris até fechar a cota de
12, molhado gastando detonador, derrota detonando
molhados até zerar as vidas no difícil,
pausa/recomeçar/título, cota 20 e joystick (inclusive
o "baixo" em Q movendo a mira). Tudo verde: CG6
72/72, RG6 73/73 (checagem extra de preto sobre
branco), SG6 72/72. Os 6 previews PNG (`preview`,
`preview-mono`, `preview-sg6` e os três de título)
saem desse smoke e foram conferidos visualmente.

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/explosions.c` — fonte C original (z88dk
  +mc1000), modo de jogo, IRQ própria, teclado direto
  da matriz AY (reg7 reescrito), desenho incremental
  sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
