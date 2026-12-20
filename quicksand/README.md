# Quicksand — ZX 81 para MC-1000 (sequência 204)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era
**Allerleirauh**. Não foi confirmada edição
ZX81/TS1000 distinta desse título nas buscas: é
conto dos Grimm, sem jogo ZX81 localizado com esse
nome.

Substituto: **Quicksand**, de Richard Papworth,
type-in para o ZX81 em *Sinclair Programs*, março
de 1984, p. 16 (seção ZX-81 da revista; The Type
Fantastic também o registra com autor, edição e
página). O slug `quicksand` estava livre no
catálogo, no repositório e nas sequências
(conferido antes de fixar e de novo antes de
escrever); a pasta reservada `allerleirauh/` foi
renomeada para `quicksand/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir do título
(areia movediça), com as adaptações declaradas
abaixo. Textos em pt-BR sem acentos.

## Como jogar

Atravesse o atoleiro da margem esquerda até a
bandeira da margem direita. A areia amarela é
móvel: afunda atrás de você (o caminho de volta
vira poço) e, parado nela, você afunda. As pedras
são firmes. Os poços de areia funda são fatais —
pule por cima deles com o salto de 2 casas, que
gasta uma prancha. Gemas valem +50, cada
travessia vale +100 e devolve uma prancha; a maré
é o relógio de cada travessia e, se ela fechar,
perde uma vida (3 no total). Todo atoleiro tem um
caminho de pedras garantido até o outro lado.

- Cota de 6 ou 10 travessias; bônus de 100 por
  vida restante e 10 por prancha que sobrar.
- Título: **A** muda o nível (maré, pranchas
  iniciais e tempo parado na areia:
  fácil/normal/difícil), **B** muda a cota (6/10),
  **H** mostra a ajuda.
- Teclado: **O/P** move para os lados, **A/Z** sobe
  e desce, **M** salta 2 casas na última direção.
  A tecla **Q** é inerte no teclado (é o "baixo" do
  joystick 1).
- Joystick 1: direções movem, fogo salta.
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
| CG6 colorida (areia amarela, pedras azuis, poços verdes de borda vermelha, gemas e explorador vermelhos) | `quicksand.wav/.cas` | `quicksand-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco; pedras com contorno, poços pretos) | `quicksand-mono.wav/.cas` | `quicksand-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos) | `quicksand-sg6.wav/.cas` | `quicksand-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $30D6, CG6-BASIC $32B4, RG6
$311B, RG6-BASIC $32F9, SG6 $30F2, SG6-BASIC $32D0.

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
teclado, movimento nas quatro direções, salto de 2
casas gastando prancha, piloto que atravessa
coletando gema até fechar a cota de 6, derrota
caindo nos poços até zerar as vidas no difícil,
pausa/recomeçar/título, cota 10 com travessia e
joystick (inclusive o "baixo" em Q movendo o
explorador). Tudo verde: CG6 77/77, RG6 78/78
(checagem extra de preto sobre branco), SG6 77/77.
Os 6 previews PNG (`preview`, `preview-mono`,
`preview-sg6` e os três de título) saem desse smoke;
os previews foram conferidos visualmente (pedra,
poço e areia distinguíveis nas três versões).

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/quicksand.c` — fonte C original (z88dk +mc1000),
  modo de jogo, IRQ própria, teclado direto da
  matriz AY (reg7 reescrito), desenho incremental
  sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
