# Hunt the Thimble — ZX 81 para MC-1000 (sequência 195)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **Godfather
Death**. Não foi confirmada edição ZX81/TS1000 distinta
desse título nas buscas: é conto dos Grimm, sem jogo
ZX81 localizado com esse nome.

Substituto: **Hunt the Thimble**, de Paul Greathead,
type-in para o ZX81 em *Sinclair Programs*, novembro
de 1984, p. 15 (seção ZX-81 da revista; The Type
Fantastic também o registra com autor, edição e
página). O slug `hunt-the-thimble` estava livre no
catálogo, no repositório e nas sequências (conferido
antes de fixar e de novo antes de escrever); a pasta
reservada `godfather-death/` foi renomeada para
`hunt-the-thimble/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir do título
(caçar o dedal), com as adaptações declaradas abaixo.
Textos em pt-BR sem acentos.

## Como jogar

Um dedal está escondido num dos esconderijos da sala
(12 na cota 6, 20 na cota 10). Sonde um lugar: se
errar, gasta uma sonda e recebe a dica de distância
— **Q**uente (a 1 passo), **M**orno (2–3), **F**rio
(4–5), **G**elado (além) — que fica escrita no lugar
sondado. Achar vale +100 (+25 se for de primeira),
devolve 3 sondas e outro dedal se esconde. Sem
sondas, perde uma vida (3 no total) e ganha sondas
novas, com o dedal escondido de novo.

- Cota de 6 ou 10 dedais; bônus de 100 por vida
  restante e 10 por sonda que sobrar.
- Título: **A** muda o nível (sondas iniciais:
  fácil 7, normal 6 e difícil 5 por dedal da cota),
  **B** muda a cota (6/10), **H** mostra a ajuda.
- Teclado: **O/P** move o cursor para os lados,
  **A/Z** sobe e desce, **M** sonda o lugar. A tecla
  **Q** é inerte no teclado (é o "baixo" do
  joystick 1).
- Joystick 1: direções movem o cursor, fogo sonda.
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
| CG6 colorida (sala verde, esconderijos azuis com "?" amarelo, cursor vermelho) | `hunt-the-thimble.wav/.cas` | `hunt-the-thimble-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `hunt-the-thimble-mono.wav/.cas` | `hunt-the-thimble-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos, letra em interior preto) | `hunt-the-thimble-sg6.wav/.cas` | `hunt-the-thimble-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $2D30, CG6-BASIC $2F0E, RG6
$2D56, RG6-BASIC $2F34, SG6 $2D72, SG6-BASIC $2F50.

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
teclado, cursor nas quatro direções, sonda errada
gastando sonda com dica de distância conferida,
dica quente ao lado do dedal, achar valendo +100 e
devolvendo 3 sondas, piloto que acha os dedais até
fechar a cota de 6, derrota gastando sondas até
zerar as vidas no difícil, pausa/recomeçar/título,
cota 10 com sala 5×4 e joystick (inclusive o
"baixo" em Q movendo o cursor). Tudo verde: CG6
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

- `src/hunt-the-thimble.c` — fonte C original (z88dk
  +mc1000), modo de jogo, IRQ própria, teclado direto
  da matriz AY (reg7 reescrito), desenho incremental
  sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
