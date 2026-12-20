# Runway — ZX 81 para MC-1000 (sequência 222)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era
**The Summer and Winter Garden**. Não foi confirmada
edição ZX81/TS1000 desse título nas buscas: é o conto
dos Grimm, sem jogo ZX81 localizado com esse nome.

Substituto: **Runway**, de James Hutchinson, type-in
para o ZX81 16K em *Sinclair Programs*, agosto de
1984, p. 26. Pela descrição da revista, há seis
pistas horizontais e o androide corre por uma delas;
o jogador vai a essa pista e atira antes que ele
chegue ao fim, senão é destruído; com o jogo a pista
encurta e sobra menos tempo para atirar, e os pontos
dependem da rapidez do tiro (teclas 6 desce, 7 sobe
e 0 atira no original). O slug `runway` estava livre
no catálogo, no repositório e nas sequências
(conferido antes de fixar, incluindo a variante sem
hífen e a fonte revista + edição + página); a pasta
reservada `the-summer-and-winter-garden/` foi
renomeada para `runway/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir da
descrição pública, com as adaptações declaradas
abaixo. Textos em pt-BR sem acentos.

## Como jogar

Adaptação declarada: o canhão fica na direita e muda
entre as 6 pistas horizontais; o androide entra pela
esquerda numa pista sorteada e corre para a direita.
Atirar só acerta se o canhão estiver na pista dele:
acerto vale 20 mais 10 por casa que ainda faltava
para o fim — atirar cedo vale mais, como no
original. Tiro na pista errada esquenta o canhão
(recarga maior) e custa 5 pontos. A cada 4 acertos
a pista encurta uma casa (o canhão anda para a
esquerda), até o mínimo de 10 casas; androide que
chega ao fim custa uma vida (3 no total; no original
destruía de vez). A cada 5 androides vem um dourado,
mais rápido e valendo o dobro.

- Cota de 12 ou 20 androides abatidos; bônus de 100
  por vida restante.
- Título: **A** muda o nível (velocidade do androide
  e comprimento inicial da pista: fácil, normal,
  difícil), **B** muda a cota (12/20), **H** mostra a
  ajuda.
- Teclado: **A/Z** sobe/desce de pista, **M** atira.
  A tecla **Q** é inerte no teclado (é o "baixo" do
  joystick 1) e O/P também não fazem nada, como no
  original só havia sobe/desce/atira.
- Joystick 1: cima/baixo muda de pista, fogo atira.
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
| CG6 colorida (céu azul, pistas verdes com faixas amarelas, androides e canhão vermelhos, textos amarelos) | `runway.wav/.cas` | `runway-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `runway-mono.wav/.cas` | `runway-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos; pistas verdes sobre preto e androide vermelho pela cor por byte) | `runway-sg6.wav/.cas` | `runway-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem
em 16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $29B1, CG6-BASIC $2B8F, RG6
$29C0, RG6-BASIC $2B9E, SG6 $295D, SG6-BASIC
$2B3B.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura
de texto com blocos célula a célula — por isso o
placar e as mensagens também são desenhados em
blocos e a cor é por byte (o androide e o canhão
podem tingir a casa vizinha da pista).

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
inerte no teclado, mudar de pista com A/Z, O/P
inertes, tiro na pista errada, piloto que vai à
pista do androide e atira até cumprir a cota de 12
e vencer (com a pista encurtando), pista curta e
androide chegando ao fim no difícil até zerar as
vidas, pausa/recomeçar/título, cota 20 e joystick
(inclusive o "baixo" em Q e cota completa pelo
joystick). Tudo verde: CG6 66/66, RG6 67/67
(checagem extra de preto sobre branco), SG6
66/66. Os 6 previews PNG (`preview`,
`preview-mono`, `preview-sg6` e os três de título)
saem desse smoke e foram conferidos visualmente.

O que o smoke **não** prova: carregamento da
fita, cores exatas, ritmo e leitura do
teclado/joystick no MAME4droid real são teste de
Marcelo. A versão SG6 não tem teste em hardware e
o EMU1000 não renderiza SG6.

## Arquivos

- `src/runway.c` — fonte C original
  (z88dk +mc1000), modo de jogo, IRQ própria,
  teclado direto da matriz AY (reg7 reescrito),
  desenho incremental sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
