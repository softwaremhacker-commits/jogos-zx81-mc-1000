# Code Breaker — ZX 81 para MC-1000 (sequência 195)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The Spirit
in the Bottle**. Não foi confirmada edição ZX81/TS1000
desse título nas buscas: é conto dos Grimm, sem jogo
ZX81 localizado com esse nome.

Substituto: **Code Breaker**, de B Merry, type-in para
o ZX81 em *Sinclair Programs*, outubro de 1983, p. 41
(The Type Fantastic também o registra com autor, edição
e página). O slug `code-breaker` estava livre no
catálogo, no repositório e na sequência 195 (conferido
antes de fixar e de novo antes de escrever); a pasta
reservada `the-spirit-in-the-bottle/` foi renomeada
para `code-breaker/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir do título
(quebrar o código), com as adaptações declaradas
abaixo. Textos em pt-BR sem acentos.

## Como jogar

Um código secreto de 4 letras fica escondido no cofre
(letras podem repetir). Você monta um palpite na fileira
de baixo e envia: o retorno à direita mostra quadrados
cheios para cada letra certa na casa certa e quadrados
vazados para cada letra certa fora da casa; o histórico
dos palpites fica na tela para deduzir o código.
Código certo vale +100 e +20 por tentativa que sobrar;
sem tentativas, perde uma vida (3 no total), o segredo
é revelado e vem um código novo.

- Cota de 3 ou 5 códigos; bônus de 100 por vida
  restante ao fechar a cota.
- Título: **A** muda o nível (letras em uso e
  tentativas por código: fácil 4 letras/8 tentativas,
  normal 5/7, difícil 6/6), **B** muda a cota (3/5),
  **H** mostra a ajuda.
- Teclado: **O/P** escolhe a casa, **A/Z** muda a
  letra, **M** envia o palpite. A tecla **Q** é inerte
  no teclado (é o "baixo" do joystick 1).
- Joystick 1: direções escolhem a casa e mudam a
  letra, fogo envia o palpite.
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
| CG6 colorida (fundo verde, pinos azuis/vermelhos/amarelos, cursor vermelho) | `code-breaker.wav/.cas` | `code-breaker-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `code-breaker-mono.wav/.cas` | `code-breaker-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos, letra em interior preto) | `code-breaker-sg6.wav/.cas` | `code-breaker-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $2D40, CG6-BASIC $2F1E, RG6
$2D49, RG6-BASIC $2F27, SG6 $2D59, SG6-BASIC $2F37.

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
teclado, casas e letras nas quatro direções, palpite
errado com retorno de certos/trocados e histórico,
piloto que quebra os códigos até fechar a cota de 3
com bônus, derrota gastando as tentativas até zerar
as vidas no fácil, pausa/recomeçar/título, cota 5 no
difícil (6 letras/6 tentativas) e joystick (inclusive
o "baixo" em Q mudando a letra). Tudo verde: CG6
69/69, RG6 70/70 (checagem extra de preto sobre
branco), SG6 69/69. Os 6 previews PNG (`preview`,
`preview-mono`, `preview-sg6` e os três de título)
saem desse smoke; os previews foram conferidos
visualmente (na SG6 a letra fica em interior preto
para não sumir na cor por byte dos blocos).

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/code-breaker.c` — fonte C original (z88dk
  +mc1000), modo de jogo, IRQ própria, teclado direto
  da matriz AY (reg7 reescrito), desenho incremental
  sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
