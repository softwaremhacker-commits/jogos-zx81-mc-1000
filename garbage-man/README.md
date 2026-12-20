# Garbage Man — ZX 81 para MC-1000 (sequência 204)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The
Twelve Brothers**. Não foi confirmada edição
ZX81/TS1000 distinta desse título nas buscas: é
conto dos Grimm, sem jogo ZX81 localizado com esse
nome.

Substituto: **Garbage Man**, de Russell Wooberry,
type-in para o ZX81 em *Sinclair Programs*, março
de 1984, p. 63 (seção ZX-81 da revista; The Type
Fantastic também o registra com autor, edição e
página). O slug `garbage-man` estava livre no
catálogo, no repositório e nas sequências
(conferido antes de fixar e de novo antes de
escrever); a pasta reservada
`the-twelve-brothers/` foi renomeada para
`garbage-man/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir do título
(lixeiro), com as adaptações declaradas abaixo.
Textos em pt-BR sem acentos.

## Como jogar

Você é o lixeiro da rua: pegue os sacos de lixo
espalhados pelo asfalto (um de cada vez, +10) e
entregue no caminhão estacionado no canto da
calçada (+50; o saco dourado, um a cada cinco,
vale +100). Três sacos ficam na rua de cada vez e
um novo surge a cada entrega. Os cachorros da rua
perseguem você: se um pegar, perde uma vida (3 no
total) e o saco carregado volta para a rua. O
apito atordoa por alguns segundos os cachorros
perto de você. O relógio do turno drena sem parar
e cada entrega repõe 5 segundos; se o turno
acabar, perde uma vida e ganha 25 segundos.

- Cota de 8 ou 14 entregas; bônus de 100 por vida
  restante e 2 por segundo de turno que sobrar.
- Título: **A** muda o nível (tempo do turno e
  número/velocidade dos cachorros:
  fácil/normal/difícil), **B** muda a cota (8/14),
  **H** mostra a ajuda.
- Teclado: **O/P** move para os lados, **A/Z** sobe
  e desce, **M** apita. A tecla **Q** é inerte no
  teclado (é o "baixo" do joystick 1).
- Joystick 1: direções movem o lixeiro, fogo apita.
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
| CG6 colorida (rua azul, calçada e casas em verde/amarelo, sacos e cachorros vermelhos, caminhão amarelo) | `garbage-man.wav/.cas` | `garbage-man-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `garbage-man-mono.wav/.cas` | `garbage-man-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos) | `garbage-man-sg6.wav/.cas` | `garbage-man-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $3321, CG6-BASIC $34FF, RG6
$334A, RG6-BASIC $3528, SG6 $32C3, SG6-BASIC $34A1.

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
teclado, lixeiro nas quatro direções, relógio do
turno drenando, apito, piloto que pega os sacos e
entrega no caminhão até fechar a cota de 8, derrota
com os cachorros zerando as vidas no difícil,
pausa/recomeçar/título, cota 14 e joystick
(inclusive o "baixo" em Q). Tudo verde: CG6 69/69,
RG6 70/70 (checagem extra de preto sobre branco),
SG6 69/69. Os 6 previews PNG (`preview`,
`preview-mono`, `preview-sg6` e os três de título)
saem desse smoke e foram conferidos visualmente.

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/garbage-man.c` — fonte C original (z88dk
  +mc1000), modo de jogo, IRQ própria, teclado direto
  da matriz AY (reg7 reescrito), desenho incremental
  sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
