# Number Flash — ZX 81 para MC-1000 (sequência 227)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era
**The Miser and His Gold**. Não foi confirmada
edição ZX81/TS1000 desse título nas buscas: é a
fábula de Esopo, sem jogo ZX81 localizado com
esse nome.

Substituto: **Number Flash**, de R Williamson,
type-in para o ZX81 em *Sinclair Programs*,
fevereiro de 1984, p. 47. Na descrição da
revista, o jogador ajusta o nível — difícil ou
suicida — e digita de volta o número que pisca
diante dos olhos. O slug `number-flash` estava
livre no catálogo, no repositório e nas
sequências (conferido antes de fixar, incluindo
a variante `numberflash`, slug com/sem hífen e
a fonte revista + edição + página); a pasta
reservada `the-miser-and-his-gold/` foi
renomeada para `number-flash/`.

Nenhuma ROM, código, arte ou listagem original
foi copiada. A mecânica foi recriada a partir do
título e da descrição pública, com as
adaptações declaradas abaixo. Textos em pt-BR
sem acentos.

## Como jogar

Adaptação declarada: um número pisca numa
posição ao acaso da arena e some; o jogador
digita de volta antes de o tempo de resposta
acabar. O nível manda nos dígitos e nos tempos
(fácil: 2 dígitos, piscar longo; normal: 3;
difícil: 4, piscar curto). Acerto vale 50
pontos mais os segundos que sobrarem, e uma
sequência de 3 acertos dá +30; erro ou tempo
esgotado custa uma das 3 vidas e mostra o
número certo. Na metade da cota o piscar
acelera. Bônus de 100 por vida restante e 2
por segundo que sobrar na última resposta.

- Cota de 8 ou 12 acertos; bônus de 100 por
  vida restante e 2 por segundo restante.
- Título: **A** muda o nível (fácil, normal,
  difícil), **B** muda a cota (8/12), **H**
  mostra a ajuda.
- Teclado: **0-9** digita, **ENTER** confirma,
  a tecla de apagar corrige; **O/P/A/Z** andam
  com o cursor pelo teclado de dígitos da tela
  e **M** escolhe a casa (dígito, DEL ou OK).
  A tecla **Q** é inerte no teclado (é o
  "baixo" do joystick 1).
- Joystick 1: direções andam pelo teclado de
  dígitos, fogo escolhe a casa.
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
| CG6 colorida (arena azul, número amarelo em painel vermelho, teclado de dígitos verde) | `number-flash.wav/.cas` | `number-flash-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `number-flash-mono.wav/.cas` | `number-flash-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos; cor por byte) | `number-flash-sg6.wav/.cas` | `number-flash-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos
cabem em 16 KB (BSS_END < $4000 nos seis
builds; ver `./build.sh`): CG6 $2DAA, CG6-BASIC
$2F88, RG6 $2DCF, RG6-BASIC $2FAD, SG6 $2E9C,
SG6-BASIC $307A.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura
de texto com blocos célula a célula — por isso o
placar e as mensagens também são desenhados em
blocos e a cor é por byte (a cor de um dígito
pode tingir a casa vizinha). O número que pisca
é desenhado em bloco inteiro (3x5) para ser
legível, sem o painel das outras versões, e o
cursor do teclado de dígitos é sublinhado em
vermelho.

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
inerte no teclado, dígito durante o piscar
ignorado, cursor nas quatro direções, apagar,
confirmar vazio sem julgar, piloto que lê o
número e digita de volta até cumprir a cota de
8 e vencer, piscar acelerando na metade, erro
e tempo esgotado custando vida até zerar as
vidas, pausa/recomeçar/título, cota 12 e
joystick pelo teclado de dígitos (inclusive o
"baixo" em Q e cota completa pelo joystick).
Tudo verde: CG6 79/79, RG6 80/80 (checagem
extra de preto sobre branco), SG6 79/79. Os 6
previews PNG (`preview`, `preview-mono`,
`preview-sg6` e os três de título) saem desse
smoke e foram conferidos visualmente.

O que o smoke **não** prova: carregamento da
fita, cores exatas, ritmo e leitura do
teclado/joystick no MAME4droid real são teste de
Marcelo. A versão SG6 não tem teste em hardware
e o EMU1000 não renderiza SG6.

## Arquivos

- `src/number-flash.c` — fonte C original
  (z88dk +mc1000), modo de jogo, IRQ própria,
  teclado direto da matriz AY (reg7 reescrito),
  desenho incremental sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título,
  nas três versões).
