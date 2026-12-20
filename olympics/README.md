# Olympics — ZX 81 para MC-1000 (sequência 194)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **Iron
Hans**. Não foi confirmada edição ZX81/TS1000 distinta
desse título nas buscas: é conto dos Grimm, sem jogo
ZX81 localizado com esse nome.

Substituto: **Olympics**, de T Vaskevicus, type-in
para o ZX81 em *Sinclair Programs*, maio de 1983,
p. 34 (seção ZX-81 da revista; The Type Fantastic
também o registra com autor, edição e página). O
slug `olympics` estava livre no catálogo, no
repositório e nas sequências (conferido antes de
fixar e de novo antes de escrever); a pasta
reservada `iron-hans/` foi renomeada para
`olympics/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir do título
(jogos olímpicos), com as adaptações declaradas
abaixo. Textos em pt-BR sem acentos.

## Como jogar

Corrida com barreiras em 3 raias: as barreiras vêm
da direita, uma em cada raia sorteada. Alinhe o
atleta na raia da barreira e salte sobre ela no
momento certo: cada barreira vencida vale +50.
Desviar para outra raia é seguro, mas não pontua;
tropeçar na barreira (ou deixar o tempo acabar)
perde uma vida (3 no total) e limpa a pista.

- Cota de 6 ou 10 barreiras vencidas; bônus de 100
  por vida restante e 10 por segundo que sobrar.
- Título: **A** muda o nível (velocidade das
  barreiras e tempo: fácil 75 s, normal 60 s,
  difícil 50 s), **B** muda a cota (6/10), **H**
  mostra a ajuda.
- Teclado: **O/P** move o atleta para os lados,
  **A/Z** muda de raia, **M** salta. A tecla **Q** é
  inerte no teclado (é o "baixo" do joystick 1).
- Joystick 1: direções movem o atleta, fogo salta.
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
| CG6 colorida (pista vermelha, atleta azul/amarelo, barreira amarela listrada, anéis na faixa) | `olympics.wav/.cas` | `olympics-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `olympics-mono.wav/.cas` | `olympics-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos, pista vermelha com linhas pretas, atleta azul e barreira amarela em uma cor só por causa da cor por byte) | `olympics-sg6.wav/.cas` | `olympics-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $2EDF, CG6-BASIC $30BD, RG6
$2F43, RG6-BASIC $3121, SG6 $2DB4, SG6-BASIC $2F92.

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

Smoke Z80 sem pokes (`tests/smoke_z80.py`, requer o
módulo Python `z80`), nas três versões: opções de
nível/cota, ajuda, fase de preparação, salto, Q
inerte no teclado, atleta nas quatro direções,
barreira gerada, piloto que alinha a raia e salta
até fechar a cota de 6, tropeço perdendo vida,
derrota tropeçando até zerar as vidas no difícil,
pausa/recomeçar/título, cota 10 e joystick
(inclusive o "baixo" em Q mudando de raia e o fogo
saltando a barreira). Tudo verde: CG6 71/71, RG6
72/72 (checagem extra de preto sobre branco), SG6
71/71. Os 6 previews PNG (`preview`, `preview-mono`,
`preview-sg6` e os três de título) saem desse smoke;
os previews foram conferidos visualmente (na SG6 as
linhas da pista são vazadas em preto e atleta e
barreira têm uma cor só, para não sumirem na cor
por byte dos blocos).

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/olympics.c` — fonte C original (z88dk +mc1000),
  modo de jogo, IRQ própria, teclado direto da
  matriz AY (reg7 reescrito), desenho incremental
  sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
