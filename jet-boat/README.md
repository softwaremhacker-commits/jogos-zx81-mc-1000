# Jet Boat — ZX 81 para MC-1000 (sequência 198)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **Old
Sultan**. Não foi confirmada edição ZX81/TS1000
distinta desse título nas buscas: é conto dos
Grimm, sem jogo ZX81 localizado com esse nome.

Substituto: **Jet Boat**, de Jonathan Currey,
type-in para o ZX81 em *Sinclair Programs*,
novembro de 1983, p. 46 (seção ZX-81 da revista;
The Type Fantastic também o registra com autor,
edição e página). O slug `jet-boat` estava livre
no catálogo, no repositório e nas sequências
(conferido antes de fixar e de novo antes de
escrever); a pasta reservada `old-sultan/` foi
renomeada para `jet-boat/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir do título
(lancha no rio), com as adaptações declaradas
abaixo. Textos em pt-BR sem acentos.

## Como jogar

A lancha desce o rio em 8 faixas e a correnteza
traz boias e pedras de cima para baixo. Apanhe as
boias (+50; a dourada, a cada 9 objetos, vale
+150) e desvie das pedras: bater numa pedra tira
uma vida (3 no total) e pedra que passa vale +10.
O sinalizador destrói a pedra mais próxima na sua
faixa (+20); são 5 no início e +1 a cada 5 boias.

- Cota de 12 ou 20 boias; bônus de 100 por vida
  restante e 10 por sinalizador que sobrar.
- Título: **A** muda o nível (velocidade da
  correnteza: fácil/normal/difícil), **B** muda a
  cota (12/20), **H** mostra a ajuda.
- Teclado: **O/P** move a lancha para os lados,
  **A/Z** sobe e desce uma linha, **M** dispara o
  sinalizador. A tecla **Q** é inerte no teclado
  (é o "baixo" do joystick 1).
- Joystick 1: direções movem a lancha, fogo
  dispara o sinalizador.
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
| CG6 colorida (rio azul, margens verdes, lancha vermelha e amarela, boias vermelhas) | `jet-boat.wav/.cas` | `jet-boat-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `jet-boat-mono.wav/.cas` | `jet-boat-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos) | `jet-boat-sg6.wav/.cas` | `jet-boat-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $2B62, CG6-BASIC $2D40, RG6
$2B7F, RG6-BASIC $2D5D, SG6 $2C0D, SG6-BASIC $2DEB.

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
teclado, lancha nas quatro direções, piloto que
apanha boias fugindo das pedras, sinalizador
destruindo pedra, cota de 12 completa, derrota
batendo nas pedras até zerar as vidas no difícil,
pausa/recomeçar/título, cota 20 e joystick
(inclusive o "baixo" em Q movendo a lancha). Tudo
verde: CG6 68/68, RG6 69/69 (checagem extra de
preto sobre branco), SG6 68/68. Os 6 previews PNG
(`preview`, `preview-mono`, `preview-sg6` e os três
de título) saem desse smoke e foram conferidos
visualmente.

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/jet-boat.c` — fonte C original (z88dk +mc1000),
  modo de jogo, IRQ própria, teclado direto da
  matriz AY (reg7 reescrito), desenho incremental
  sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
