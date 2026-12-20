# Twiggy — ZX 81 para MC-1000 (sequência 228)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era
**The Two Pots**. Não foi confirmada edição
ZX81/TS1000 desse título nas buscas: é a fábula
de Esopo, sem jogo ZX81 localizado com esse nome.

Substituto: **Twiggy**, de M Clarkson, de Leeds,
type-in para o ZX81 16K em *Sinclair Programs*,
outubro de 1983, p. 35 (seção ZX-81 do sumário;
no texto da página, "Twiggy was written by
M Clarkson of Leeds for the 16K ZX-81"). A
descrição pública da revista: define-se o tamanho
da pilha de fósforos e o máximo que se pode tirar
de uma vez; você e o computador tiram
alternadamente e o objetivo é forçar o outro a
tirar o último fósforo.

O slug `twiggy` estava livre no catálogo, no
repositório e nas sequências (conferido antes de
fixar, slug com/sem hífen e a fonte revista +
edição + página). A pasta reservada
`the-two-pots/` foi consumida numa colisão de
substituto entre conversores (Constellations, de
outro cogitado, ficou com outro conversor); esta
pasta `twiggy/` foi criada nova na sequência 228
após reconferir que o destino não existia.

Nenhuma ROM, código, arte ou listagem original
foi copiada. A mecânica foi recriada a partir do
título e da descrição pública, com as adaptações
declaradas abaixo. Textos em pt-BR sem acentos.

## Como jogar

Adaptação declarada: a pilha e o máximo por
jogada são fixos por nível — fácil: 22 fósforos,
tira até 3; normal: 26, até 3; difícil: 27, até
4, com o computador mais esperto. Na metade da
cota o computador também fica esperto (joga o
ótimo do misère). Você ajusta quantos tirar
(os últimos da pilha acendem) e confirma; o
computador responde. Quem tira o último fósforo
perde a rodada; se for você, perde uma das 3
vidas. O tempo de pensar drena na sua vez (o
nível manda no ritmo, +10 a cada resposta dele)
e zerar custa uma vida. Cada fósforo que você
tira vale 5 pontos, rodada vencida vale 150, e
ao cumprir a cota há bônus de 100 por vida
restante e 2 por tempo restante. Dica da ajuda:
deixe 1 para ele.

- Cota de 4 ou 6 rodadas vencidas.
- Título: **A** muda o nível (fácil, normal,
  difícil), **B** muda a cota (4/6), **H** mostra
  a ajuda.
- Teclado: **O/P** e **A/Z** ajustam quantos
  tirar, **M** tira. A tecla **Q** é inerte no
  teclado (é o "baixo" do joystick 1).
- Joystick 1: direções ajustam, fogo tira.
- Quem começa a partida escolhe o controle
  (ENTER/M = teclado; fogo ou direção do
  joystick = joystick). Não misture os dois no
  meio do jogo.
- **ESPAÇO** pausa (ENTER volta, **R** recomeça,
  **T** volta ao título).

## Versões e fitas

Três versões, cada uma com a fita principal
(modo de jogo, `TLOAD`) e a reserva BASIC
(`LOAD` + `RUN`): 6 builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida (fósforos amarelos de cabeça vermelha sobre verde, seleção vermelha) | `twiggy.wav/.cas` | `twiggy-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `twiggy-mono.wav/.cas` | `twiggy-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos; cor por byte) | `twiggy-sg6.wav/.cas` | `twiggy-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos
cabem em 16 KB (BSS_END < $4000 nos seis
builds; ver `./build.sh`): CG6 $294C, CG6-BASIC
$2B2A, RG6 $2973, RG6-BASIC $2B51, SG6 $2B07,
SG6-BASIC $2CE5.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura
de texto com blocos célula a célula — por isso o
placar e as mensagens também são desenhados em
blocos e a cor é por byte (a cor de um fósforo
pode tingir o elemento vizinho do mesmo byte;
os vizinhos são apagados para os fósforos não
fundirem).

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
inerte no teclado, ajustar nas quatro direções,
tirar com M diminuindo a pilha, piloto que joga
o ótimo do misère até cumprir a cota de 4 e
vencer, computador esperto na metade da cota,
ficar parado até zerar as vidas, pausa/
recomeçar/título, cota 6 e joystick (inclusive
o "baixo" em Q e cota completa pelo joystick).
Tudo verde: CG6 70/70, RG6 71/71 (checagem extra
de preto sobre branco), SG6 70/70. Os 6 previews
PNG (`preview`, `preview-mono`, `preview-sg6` e
os três de título) saem desse smoke e foram
conferidos visualmente.

O que o smoke **não** prova: carregamento da
fita, cores exatas, ritmo e leitura do
teclado/joystick no MAME4droid real são teste de
Marcelo. A versão SG6 não tem teste em hardware
e o EMU1000 não renderiza SG6.

## Arquivos

- `src/twiggy.c` — fonte C original
  (z88dk +mc1000), modo de jogo, IRQ própria,
  teclado direto da matriz AY (reg7 reescrito),
  desenho incremental sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título,
  nas três versões).
