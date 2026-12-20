# Mail Train — ZX 81 para MC-1000 (sequência 223)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era
**The Tortoise and the Hare**. Não foi confirmada
edição ZX81/TS1000 desse título nas buscas: é a
fábula de Esopo, sem jogo ZX81 localizado com esse
nome.

Substituto: **The Mail Train**, de Stephen Woods,
type-in para o ZX81 16K em *Sinclair Programs*, maio
de 1984, p. 51. Pela descrição da revista, o jogador
recolhe os sacos de correio espalhados pela tela com
as teclas de cursor; cada saco recolhido dá um vagão
a mais ao trem; não se deve voltar atrás, pois o trem
bate nos próprios vagões, nem bater a locomotiva.
O slug `mail-train` estava livre no catálogo, no
repositório e nas sequências (conferido antes de
fixar, incluindo a variante sem hífen e a fonte
revista + edição + página); a pasta reservada
`the-tortoise-and-the-hare/` foi renomeada para
`mail-train/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir da
descrição pública, com as adaptações declaradas
abaixo. Textos em pt-BR sem acentos.

## Como jogar

Adaptação declarada: o trem anda sozinho pelo pátio
murado de 14×7 casas e o jogador só guia a
locomotiva, sem poder dar meia-volta. Há sempre 5
sacos de correio na tela; cada saco recolhido vale
20 pontos e dá um vagão a mais, como no original, e
a cada 5 sacos nascidos um é dourado e vale 40.
Bater no muro ou nos próprios vagões custa uma vida
(3 no total; no original acabava de vez) e o trem
recomeça curto, mantendo os sacos já recolhidos.
Segurar o fogo é o freio: o trem anda a metade da
velocidade enquanto o freio estiver acionado.

- Cota de 12 ou 20 sacos recolhidos; bônus de 100
  por vida restante.
- Título: **A** muda o nível (velocidade do trem:
  fácil, normal, difícil), **B** muda a cota (12/20),
  **H** mostra a ajuda.
- Teclado: **O/P** esquerda/direita, **A/Z**
  sobe/desce, **M** freio (segurando). A tecla **Q**
  é inerte no teclado (é o "baixo" do joystick 1).
- Joystick 1: direções guiam o trem, fogo é o freio.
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
| CG6 colorida (céu azul, pátio verde, locomotiva vermelha, vagões azuis, sacos amarelos e dourado vermelho, textos amarelos) | `mail-train.wav/.cas` | `mail-train-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `mail-train-mono.wav/.cas` | `mail-train-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos; pátio preto com muro azul e trem/sacos coloridos pela cor por byte) | `mail-train-sg6.wav/.cas` | `mail-train-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem
em 16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $2F65, CG6-BASIC $3143, RG6
$2F5C, RG6-BASIC $313A, SG6 $2F2B, SG6-BASIC
$3109.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura
de texto com blocos célula a célula — por isso o
placar e as mensagens também são desenhados em
blocos e a cor é por byte (a chaminé da locomotiva
pode tingir a casa vizinha).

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
inerte no teclado, freio acionado e solto, piloto
BFS que guia o trem aos sacos até cumprir a cota
de 12 e vencer (trem crescendo a cada saco), bater
no muro no difícil até zerar as vidas, derrota,
pausa/recomeçar/título, cota 20 e joystick
(inclusive o "baixo" em Q e cota completa pelo
joystick). Tudo verde: CG6 61/61, RG6 62/62
(checagem extra de preto sobre branco), SG6
61/61. Os 6 previews PNG (`preview`,
`preview-mono`, `preview-sg6` e os três de título)
saem desse smoke e foram conferidos visualmente.

O que o smoke **não** prova: carregamento da
fita, cores exatas, ritmo e leitura do
teclado/joystick no MAME4droid real são teste de
Marcelo. A versão SG6 não tem teste em hardware e
o EMU1000 não renderiza SG6.

## Arquivos

- `src/mail-train.c` — fonte C original
  (z88dk +mc1000), modo de jogo, IRQ própria,
  teclado direto da matriz AY (reg7 reescrito),
  desenho incremental sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
