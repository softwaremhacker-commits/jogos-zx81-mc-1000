# Postman — ZX 81 para MC-1000 (sequência 214)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The Shoes
That Were Danced to Pieces**. Não foi confirmada
edição ZX81/TS1000 desse título nas buscas: é o conto
dos Grimm (KHM 133, as doze princesas dançarinas),
sem jogo ZX81 localizado com esse nome.

Substituto: **Postman**, de Nicholas Sheard
(Prestbury, Cheshire), type-in para o ZX81 de 1K em
*Sinclair Programs*, novembro/dezembro de 1982,
p. 39. Pela descrição da revista, o carteiro recolhe
cartas numa caixa de correio no centro da tela,
atrapalhado por um cachorro faminto; ele é mais
rápido que o cão ("express deliverer"), pontua a
cada recolha, controla-se pelas teclas de cursor e,
ao ser pego, o número de recolhas é exibido. O slug
`postman` estava livre no catálogo, no repositório e
nas sequências (conferido antes de fixar, incluindo
as variantes `post-man` e "post man"; "Horserace",
da mesma edição, foi descartado por duplicar o
Horse Race já convertido); a pasta reservada
`the-shoes-that-were-danced-to-pieces/` foi
renomeada para `postman/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir da
descrição pública, com as adaptações declaradas
abaixo. Textos em pt-BR sem acentos.

## Como jogar

O carteiro anda numa arena 16×9 com 8 cercas vivas
que bloqueiam a passagem. A caixa de correio fica no
centro, como no original: encostar nela recolhe a
carta (+10). A entrega fecha na porta da agência, à
esquerda (+50) — adaptação declarada para dar ida e
volta à recolha. O cachorro faminto persegue o
carteiro contornando as cercas e acelera um pouco a
cada 3 entregas; ser pego custa uma vida (3 no
total) e derruba a carta. Recolher e entregar dão
uma graça breve em que o cão não anda nem pega.

- Cota de 8 ou 12 entregas; bônus de 100 por vida
  restante e 25 por apito que sobrar.
- Título: **A** muda o nível (velocidade do
  cachorro: fácil, normal, difícil), **B** muda a
  cota (8/12), **H** mostra a ajuda.
- Teclado: **O/P/A/Z** move, **M** apita e congela
  o cachorro por 3 segundos (3 apitos, +1 a cada
  entrega, teto de 3). A tecla **Q** é inerte no
  teclado (é o "baixo" do joystick 1).
- Joystick 1: direções movem, fogo apita.
- Quem começa a partida escolhe o controle
  (ENTER/M = teclado; fogo ou direção do joystick
  = joystick). Não misture os dois no meio do jogo.
- **ESPAÇO** pausa (ENTER volta, **R** recomeça, **T**
  volta ao título).

## Versões e fitas

Três versões, cada uma com a fita principal (modo de
jogo, `TLOAD`) e a reserva BASIC (`LOAD` + `RUN`): 6
builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida (gramado verde, cercas azuis, caixa e cachorro vermelhos, carteiro de uniforme azul e boné vermelho) | `postman.wav/.cas` | `postman-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `postman-mono.wav/.cas` | `postman-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos; carteiro vermelho, cachorro azul, cercas verdes e caixa amarela pela cor por byte) | `postman-sg6.wav/.cas` | `postman-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $2F9F, CG6-BASIC $317D, RG6
$2FD1, RG6-BASIC $31AF, SG6 $2EA2, SG6-BASIC
$3080.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura de
texto com blocos célula a célula — por isso o placar
e as mensagens também são desenhados em blocos e a
cor é por byte (a carta amarela tinge a caixa toda
de amarelo).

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
teclado, mover nas quatro direções, apito com M
congelando o cachorro, piloto que recolhe na caixa
e entrega na porta por BFS fugindo do cachorro até
cumprir a cota de 8 entregas e vencer, cachorro
pegando o carteiro parado até zerar as vidas no
difícil, pausa/recomeçar/título, cota 12 e joystick
(inclusive o "baixo" em Q e cota completa pelo
joystick). Tudo verde: CG6 69/69, RG6 70/70
(checagem extra de preto sobre branco), SG6 69/69.
Os 6 previews PNG (`preview`, `preview-mono`,
`preview-sg6` e os três de título) saem desse smoke
e foram conferidos visualmente.

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/postman.c` — fonte C original (z88dk
  +mc1000), modo de jogo, IRQ própria, teclado direto
  da matriz AY (reg7 reescrito), desenho incremental
  sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
