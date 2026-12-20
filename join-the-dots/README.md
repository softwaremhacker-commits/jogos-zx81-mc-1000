# Join the Dots — ZX 81 para MC-1000 (sequência 200)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **A Good
Bargain**. Não foi confirmada edição ZX81/TS1000
distinta desse título nas buscas: é conto dos Grimm,
sem jogo ZX81 localizado com esse nome.

Substituto: **Join the Dots**, de J Borrett, type-in
para o ZX81 em *Sinclair Programs*, março de 1985,
p. 47 (seção ZX-81 da revista; The Type Fantastic
também o registra com autor, edição e página). O
slug `join-the-dots` estava livre no catálogo, no
repositório e nas sequências (conferido antes de
fixar e de novo antes de escrever); a pasta
reservada `a-good-bargain/` foi renomeada para
`join-the-dots/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir do título
(ligar os pontos), com as adaptações declaradas
abaixo. Textos em pt-BR sem acentos.

## Como jogar

Os pontos estão espalhados numa grade 8×6, cada um
com uma letra. Mova o cursor até o ponto da vez —
o placar mostra o próximo (PROX) — e ligue: o traço
tracejado liga o ponto anterior ao novo e o desenho
vai aparecendo. Ponto certo vale +50 e devolve uma
tinta; ponto fora de ordem gasta uma tinta e conta
erro; demorar demais no ponto da vez gasta 2 de
tinta. Casa vazia e ponto já ligado não custam
nada. Sem tinta, perde uma vida (3 no total) e
ganha 6 de tinta, mantendo os pontos já ligados.

Adaptações declaradas: os pontos levam letras
(A–L) no lugar de números, para caberem na célula
das três versões; grade sorteada a cada partida;
tinta, relógio por ponto e vidas são o relógio e o
custo do erro desta conversão.

- Cota de 8 ou 12 pontos; bônus de 100 por vida
  restante e 10 por tinta que sobrar.
- Título: **A** muda o nível (tinta inicial e
  relógio de cada ponto: fácil/normal/difícil),
  **B** muda a cota (8/12), **H** mostra a ajuda.
- Teclado: **O/P** move o cursor para os lados,
  **A/Z** sobe e desce, **M** liga o ponto. A tecla
  **Q** é inerte no teclado (é o "baixo" do
  joystick 1).
- Joystick 1: direções movem o cursor, fogo liga
  o ponto.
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
| CG6 colorida (caderno verde, pontos azuis, traço e cursor vermelhos) | `join-the-dots.wav/.cas` | `join-the-dots-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `join-the-dots-mono.wav/.cas` | `join-the-dots-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos, letra em interior preto) | `join-the-dots-sg6.wav/.cas` | `join-the-dots-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $2CAC, CG6-BASIC $2E8A, RG6
$2CDE, RG6-BASIC $2EBC, SG6 $2CE1, SG6-BASIC $2EBF.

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
teclado, cursor nas quatro direções, casa vazia e
ponto já ligado sem custo, ponto certo com tinta
devolvida, piloto que liga os pontos na ordem até
fechar a cota de 8, ponto fora de ordem gastando
tinta, derrota gastando tinta até zerar as vidas no
difícil, pausa/recomeçar/título, cota 12 e joystick
(inclusive o "baixo" em Q movendo o cursor). Tudo
verde: CG6 70/70, RG6 71/71 (checagem extra de preto
sobre branco), SG6 70/70. Os 6 previews PNG
(`preview`, `preview-mono`, `preview-sg6` e os três
de título) saem desse smoke; os previews foram
conferidos visualmente (na SG6 a letra fica em
interior preto para não sumir na cor por byte dos
blocos).

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/join-the-dots.c` — fonte C original (z88dk
  +mc1000), modo de jogo, IRQ própria, teclado direto
  da matriz AY (reg7 reescrito), desenho incremental
  sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
