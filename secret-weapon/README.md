# Secret Weapon — ZX 81 para MC-1000 (sequência 201)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The
Wonderful Musician**. Não foi confirmada edição
ZX81/TS1000 desse título nas buscas: é conto dos
Grimm (KHM 8), sem jogo ZX81 localizado com esse
nome.

Substituto: **Secret Weapon**, type-in para o ZX81
em *Computer Battlegames*, de Daniel Isaaman e
Jenny Tyler, Usborne Publishing, 1982, p. 16
(sumário do livro; a listagem principal é a do
ZX81, com linhas de conversão para os outros
micros). O slug `secret-weapon` estava livre no
catálogo, no repositório e nas sequências
(conferido antes de fixar e de novo antes de
escrever); a pasta reservada
`the-wonderful-musician/` foi renomeada para
`secret-weapon/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir da
descrição pública (o depósito de peças dos robôs
oculto no subsolo; adivinhar as coordenadas X e Y
com a pista da distância, tiros limitados pela
dificuldade), com as adaptações declaradas abaixo.
Textos em pt-BR sem acentos.

## Como jogar

O depósito de peças dos robôs está escondido numa
célula da grade do subsolo. Mova a mira e atire:
o erro marca uma cratera com o número da distância
até o depósito (1 = quente, 2–3 = perto, 4 ou mais
= longe) e atirar de novo na mesma célula não
gasta tiro. O acerto vale 200 + 5 por tiro
restante e traz um depósito novo, com os tiros
recarregados. Sem tiros, o depósito é revelado,
perde uma vida (3 no total) e vem outro depósito.
Um sentinela robô patrulha a superfície (decorativo).

- Cota de 3 ou 5 depósitos; bônus de 100 por vida
  restante e 10 por tiro que sobrar.
- Título: **A** muda o nível (fácil: grade 8×5 e 12
  tiros; normal: 10×6 e 11 tiros; difícil: 12×7 e
  10 tiros), **B** muda a cota (3/5), **H** mostra
  a ajuda.
- Teclado: **O/P** move a mira para os lados,
  **A/Z** sobe e desce, **M** atira. A tecla **Q**
  é inerte no teclado (é o "baixo" do joystick 1).
- Joystick 1: direções movem a mira, fogo atira.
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
| CG6 colorida (subsolo azul, grade verde/azul, mira e crateras vermelhas, texto amarelo) | `secret-weapon.wav/.cas` | `secret-weapon-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `secret-weapon-mono.wav/.cas` | `secret-weapon-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos, dígito em interior preto) | `secret-weapon-sg6.wav/.cas` | `secret-weapon-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $2E20, CG6-BASIC $2FFE, RG6
$2E47, RG6-BASIC $3025, SG6 $2E63, SG6-BASIC $3041.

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
teclado, mira nas quatro direções, tiro errado
gastando tiro e marcando cratera com a distância,
repetir a célula sem gastar, piloto que acerta os
depósitos até fechar a cota de 3, derrota gastando
os tiros até zerar as vidas no difícil (grade
12×7), pausa/recomeçar/título, cota 5 e joystick
(inclusive o "baixo" em Q movendo a mira). Tudo
verde: CG6 73/73, RG6 74/74 (checagem extra de
preto sobre branco), SG6 73/73. Os 6 previews PNG
(`preview`, `preview-mono`, `preview-sg6` e os três
de título) saem desse smoke; os previews foram
conferidos visualmente (a grade CG6 precisou da
rocha verde para não sumir no fundo azul e, na SG6,
o dígito da cratera fica em interior preto).

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/secret-weapon.c` — fonte C original (z88dk
  +mc1000), modo de jogo, IRQ própria, teclado
  direto da matriz AY (reg7 reescrito), desenho
  incremental sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
