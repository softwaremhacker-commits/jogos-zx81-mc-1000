# Silverstone — ZX 81 para MC-1000 (sequência 191)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era
**Ferdinand the Faithful**. Não foi confirmada
edição ZX81/TS1000 desse título: é conto dos
Grimm, sem jogo ZX81 localizado com esse nome.

Substituto: **Silverstone**, type-in para o ZX81
em *Sinclair Programs*, dezembro de 1983, p. 59
(sumário da revista, seção ZX-81). O slug
`silverstone` estava livre no catálogo, no
repositório e na sequência 191 (conferido antes
de fixar); a pasta reservada
`ferdinand-the-faithful/` foi renomeada para
`silverstone/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir do título
(o circuito de Silverstone), com as adaptações
declaradas abaixo. Textos em pt-BR sem acentos.

## Como jogar

Corrida vista de cima: você desvia dos carros
rivais que descem a pista. Ultrapassar um rival
vale +10, e o carro dourado vale +30. Bater num
rival ou passar sobre o óleo custa uma vida (3 no
total) — mas com o freio segurado a batida vira
raspão (+5) e os rivais descem mais devagar. Você
tem 3 nitros: usar um empurra todos os rivais da
tela (+5 cada, sem contar na cota; o óleo fica).

- Cota de 12 ou 20 ultrapassagens; bônus de 100
  por vida restante e 20 por nitro que sobrar.
- Título: **A** muda o nível (ritmo dos rivais:
  fácil/normal/difícil), **B** muda a cota (12/20),
  **H** mostra a ajuda.
- Teclado: **O/P** move, **A** ou **M** usa um
  nitro, **Z** freia (segurar). A tecla **Q** é
  inerte no teclado (é o "baixo" do joystick 1).
- Joystick 1: esquerda/direita move, cima ou fogo
  usa um nitro, baixo freia.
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
| CG6 colorida (grama verde, pista azul, zebras e carro vermelhos, rivais amarelos) | `silverstone.wav/.cas` | `silverstone-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `silverstone-mono.wav/.cas` | `silverstone-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos) | `silverstone-sg6.wav/.cas` | `silverstone-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $2976, CG6-BASIC $2B54, RG6
$2999, RG6-BASIC $2B77, SG6 $29A6, SG6-BASIC $2B84.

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
teclado, movimento, uso de nitro, freio segurado e
solto, piloto que desvia dos rivais e do óleo até
fechar a cota de 12 ultrapassagens, derrota parado
no nível difícil, pausa/recomeçar/título, cota 20 e
joystick (inclusive o "baixo" em Q freando). Tudo
verde: CG6 64/64, RG6 65/65 (checagem extra de
preto sobre branco), SG6 64/64. Os 6 previews PNG
(`preview`, `preview-mono`, `preview-sg6` e os três
de título) saem desse smoke; os previews foram
conferidos visualmente (inclusive o mono, preto
sobre branco).

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/silverstone.c` — fonte C original (z88dk
  +mc1000), modo de jogo, IRQ própria, teclado
  direto da matriz AY (reg7 reescrito), desenho
  incremental sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
