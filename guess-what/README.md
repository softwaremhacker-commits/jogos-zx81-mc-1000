# Guess What — ZX 81 para MC-1000 (sequência 196)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **Doctor
Know-all**. Não foi confirmada edição ZX81/TS1000
desse título nas buscas: é conto dos Grimm, sem jogo
ZX81 localizado com esse nome.

Substituto: **Guess What**, de David Hughes, type-in
para o ZX81 em *Sinclair Programs*, agosto de 1984,
p. 62 (The Type Fantastic também o registra com
autor, edição e página). O slug `guess-what` estava
livre no catálogo, no repositório e nas sequências
(conferido antes de fixar); a pasta reservada
`doctor-know-all/` foi renomeada para `guess-what/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir do título
(adivinhar), com as adaptações declaradas abaixo.
Textos em pt-BR sem acentos.

## Como jogar

O computador pensa num número secreto e você move o
marcador sobre a régua até o seu palpite, mostrado
em número grande no painel do palco. Ao palpitar, a
dica diz se o segredo é **maior** ou **menor** que o
palpite e se você está **quente** (a até 5),
**morno** (a até 15) ou **frio**. Acerto vale
50 + 20 por tentativa que sobrar. Sem tentativas,
perde uma vida (3 no total) e o segredo é revelado.

- Cota de 6 ou 10 acertos; bônus de 100 por vida
  restante e 10 por tentativa que sobrar no acerto
  final.
- Título: **A** muda o nível (fácil: número de 1 a
  50 com 8 tentativas; normal: 1 a 99 com 7;
  difícil: 1 a 99 com 5), **B** muda a cota (6/10),
  **H** mostra a ajuda.
- Teclado: **O/P** move o marcador −1/+1, **A/Z**
  move +10/−10, **M** palpita. A tecla **Q** é inerte
  no teclado (é o "baixo" do joystick 1).
- Joystick 1: esquerda/direita −1/+1, cima/baixo
  +10/−10, fogo palpita.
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
| CG6 colorida (palco azul, cortina e marcador vermelhos, caixas do segredo com ?) | `guess-what.wav/.cas` | `guess-what-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `guess-what-mono.wav/.cas` | `guess-what-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos, número grande em glifo inteiro) | `guess-what-sg6.wav/.cas` | `guess-what-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $2ADF, CG6-BASIC $2CBD, RG6
$2B05, RG6-BASIC $2CE3, SG6 $2BEE, SG6-BASIC $2DCC.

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
teclado, marcador −1/+1 e −10/+10, palpite errado
gastando tentativa com dica maior/menor, piloto que
move o marcador até o segredo e acerta até fechar a
cota de 6, derrota gastando as tentativas até zerar
as vidas no difícil, pausa/recomeçar/título, cota
10 e joystick (inclusive o "baixo" em Q movendo o
marcador −10). Tudo verde: CG6 71/71, RG6 72/72
(checagem extra de preto sobre branco), SG6 71/71.
Os 6 previews PNG (`preview`, `preview-mono`,
`preview-sg6` e os três de título) saem desse smoke;
os previews foram conferidos visualmente (o número
grande do palpite fica legível nas três versões; na
SG6 ele usa glifo 3×5 inteiro em painel alinhado
aos grupos de byte, porque a fonte mini 3×3 borra
dígito e a cor da SG6 é por byte).

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/guess-what.c` — fonte C original (z88dk
  +mc1000), modo de jogo, IRQ própria, teclado direto
  da matriz AY (reg7 reescrito), desenho incremental
  sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
