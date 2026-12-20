# Reactor — ZX 81 para MC-1000 (sequência 202)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **Clever
Grethel**. Não foi confirmada edição ZX81/TS1000
distinta desse título nas buscas: é conto dos
Grimm, sem jogo ZX81 localizado com esse nome.

Substituto: **Reactor**, de Eliot Groves, type-in
para o ZX81 16K em *Sinclair Programs*, junho de
1984, p. 7. A descrição pública da revista: preso
numa usina nuclear, achar os três números do
código no labirinto para entrar na sala de
controle e escolher a chave que desliga o reator
(a outra autodestrói), com o nível da água caindo
como limite de tempo e um mapa breve de ajuda. O
slug `reactor` estava livre no catálogo, no
repositório e nas sequências (conferido antes de
fixar e de novo antes de escrever); a pasta
reservada `clever-grethel/` foi renomeada para
`reactor/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir do título
e da descrição pública, com as adaptações declaradas
abaixo. Textos em pt-BR sem acentos.

## Como jogar

Você está preso na usina e o reator está derretendo.
Primeiro o mapa aparece por um instante revelando
onde estão os dígitos do código; depois eles viram
"?" e você atravessa o labirinto para pegá-los, na
ordem em que forem achados (+100 cada), enquanto o
nível da água cai sem parar. Com todos os dígitos,
vá à porta da sala de controle (canto inferior
direito, marcada "D") e digite o código: são 3
tentativas, código certo vale +200. Na sala, escolha
a chave que desliga o reator — a segura segue a
paridade da soma do código (soma par = esquerda,
soma ímpar = direita, adaptação declarada no lugar
do sorteio original). Células radioativas (X)
drenam 25 de água ao pisar; apertar M/fogo durante
o jogo mostra o mapa breve de novo, por 5 de água.
Água zerada, tentativas esgotadas ou chave errada
custam uma vida (3 no total) e você recomeça na
entrada com a água cheia, mantendo os dígitos.

- Cota de 3 ou 5 dígitos; bônus de 100 por vida
  restante e 2 por unidade de água que sobrar.
- Título: **A** muda o nível (água inicial e ritmo
  da queda: fácil/normal/difícil), **B** muda a cota
  (3/5), **H** mostra a ajuda.
- Teclado: **O/P** move para os lados, **A/Z** sobe
  e desce, **M** mostra o mapa breve e confirma o
  código/chave. Na sala, O/P escolhe a casa ou a
  chave e A/Z muda o dígito. A tecla **Q** é inerte
  no teclado (é o "baixo" do joystick 1).
- Joystick 1: direções movem, fogo mostra o mapa e
  confirma.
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
| CG6 colorida (labirinto azul sobre verde, dígitos e radioativos em vermelho, jogador amarelo) | `reactor.wav/.cas` | `reactor-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `reactor-mono.wav/.cas` | `reactor-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos) | `reactor-sg6.wav/.cas` | `reactor-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $3935, CG6-BASIC $3B13, RG6
$39E5, RG6-BASIC $3BC3, SG6 $39A3, SG6-BASIC $3B81.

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
versões: opções de nível/cota, ajuda, mapa inicial,
Q inerte no teclado, movimento nas quatro direções,
mapa breve custando água, piloto que atravessa o
labirinto e acha os dígitos até fechar a cota de 3,
porta da sala, código errado gastando tentativa,
código certo (+200), chave segura pela paridade e
bônus da vitória, derrota no difícil esgotando as
tentativas do código até zerar as vidas,
pausa/recomeçar/título, cota 5 com mais água e
joystick (inclusive o "baixo" em Q movendo o
jogador e achando dígito). Tudo verde: CG6 76/76,
RG6 77/77 (checagem extra de preto sobre branco),
SG6 76/76. Os 6 previews PNG (`preview`,
`preview-mono`, `preview-sg6` e os três de título)
saem desse smoke e foram conferidos visualmente.

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/reactor.c` — fonte C original (z88dk +mc1000),
  modo de jogo, IRQ própria, teclado direto da
  matriz AY (reg7 reescrito), desenho incremental
  sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
