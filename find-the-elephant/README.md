# Find the Elephant — ZX 81 para MC-1000 (sequência 196)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The
Mouse, the Bird, and the Sausage**. Não foi
confirmada edição ZX81/TS1000 distinta desse título
nas buscas: é conto dos Grimm, sem jogo ZX81
localizado com esse nome.

Substituto: **Find the Elephant**, de Piers
Pettman, type-in para o ZX81 em *Sinclair Programs*,
março de 1984, p. 19 (seção ZX-81 da revista; The
Type Fantastic também o registra com autor, edição
e página). O slug `find-the-elephant` estava livre
no catálogo, no repositório e nas sequências
(conferido antes de fixar e de novo antes de
escrever); a pasta reservada
`the-mouse-the-bird-and-the-sausage/` foi renomeada
para `find-the-elephant/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir do título,
com as adaptações declaradas abaixo. Textos em
pt-BR sem acentos.

## Como jogar

Um elefante se esconde numa selva de 16×8 casas.
Mova o explorador e procure uma casa: a pista diz
**QUENTE!** se o elefante está a até 2 casas de
distância, **MORNO** até 5 e **FRIO...** mais
longe. Casa já procurada fica marcada com pegada e
não gasta busca de novo. Achou o elefante: +100 e
outro se esconde. Cuidado: há cobras escondidas na
selva — procurar a casa de uma cobra tira uma vida
(3 no total) e o elefante muda de esconderijo. As
buscas de cada esconderijo são limitadas; sem
buscas, também perde uma vida.

- Cota de 3 ou 5 elefantes; bônus de 100 por vida
  restante e 5 por busca que sobrar.
- Título: **A** muda o nível (buscas por
  esconderijo e cobras escondidas: fácil 30/2,
  normal 22/3, difícil 15/4), **B** muda a cota
  (3/5), **H** mostra a ajuda.
- Teclado: **O/P** move o explorador para os lados,
  **A/Z** sobe e desce, **M** procura a casa. A
  tecla **Q** é inerte no teclado (é o "baixo" do
  joystick 1).
- Joystick 1: direções movem o explorador, fogo
  procura a casa.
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
| CG6 colorida (selva verde, elefante azul, cobra e cursor vermelhos, texto amarelo) | `find-the-elephant.wav/.cas` | `find-the-elephant-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `find-the-elephant-mono.wav/.cas` | `find-the-elephant-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos, elefante amarelo em interior preto) | `find-the-elephant-sg6.wav/.cas` | `find-the-elephant-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $2C8E, CG6-BASIC $2E6C, RG6
$2CB4, RG6-BASIC $2E92, SG6 $2BAE, SG6-BASIC $2D8C.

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
teclado, explorador nas quatro direções, busca longe
com pista FRIO gastando uma busca, casa já procurada
sem gastar, busca perto com pista QUENTE, elefante
achado por +100 com placar espelhado, novo
esconderijo com casas limpas, piloto que acha os
elefantes até fechar a cota de 3, cobra tirando vida
no difícil (15 buscas, 4 cobras), derrota procurando
cobras até zerar as vidas, pausa/recomeçar/título,
cota 5 e joystick (inclusive o "baixo" em Q movendo
o explorador e o fogo achando o elefante). Tudo
verde: CG6 74/74, RG6 75/75 (checagem extra de preto
sobre branco), SG6 74/74. Os 6 previews PNG
(`preview`, `preview-mono`, `preview-sg6` e os três
de título) saem desse smoke e foram conferidos
visualmente (na SG6 o elefante fica amarelo em
interior preto para não sumir na cor por byte dos
blocos).

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/find-the-elephant.c` — fonte C original
  (z88dk +mc1000), modo de jogo, IRQ própria,
  teclado direto da matriz AY (reg7 reescrito),
  desenho incremental sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
