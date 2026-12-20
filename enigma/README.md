# Enigma — ZX 81 para MC-1000 (sequência 231)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era
**The Goatherd and the Goats**. Não foi confirmada
edição ZX81/TS1000 desse título nas buscas: é a
fábula de Esopo, sem jogo ZX81 localizado com
esse nome.

Substituto: **Enigma**, de Robert Street, de
Belper, Derbyshire, type-in para o ZX81 16K em
*Sinclair Programs*, setembro de 1984, p. 13
(seção ZX-81 do sumário). A descrição pública da
revista: programa para espiões em formação;
escolhe-se um número-código entre 1 e 65535 e o
ZX-81 codifica a mensagem, que o cúmplice
decodifica em outro ZX-81 com o mesmo programa e
o mesmo código, para os inimigos gastarem semanas
tentando quebrar a cifra.

O slug `enigma` estava livre no catálogo, no
repositório e nas sequências (conferido antes de
fixar, slug com/sem hífen, e a fonte revista +
edição + página). A pasta reservada
`the-goatherd-and-the-goats/` foi renomeada para
`enigma/` após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem original
foi copiada. A mecânica foi recriada a partir do
título e da descrição pública, com as adaptações
declaradas abaixo. Textos em pt-BR sem acentos.

## Como jogar

Adaptação declarada: o codificador vira jogo de
decodificação. No início de cada rodada o
número-código pisca na tela e some: decore. A
palavra interceptada aparece cifrada e, girando
os rotores (fácil: 3 dígitos; normal: 4; difícil:
5, com menos tempo de código na tela e relógio
mais curto), a linha decodificada vai mudando —
quando os rotores batem com o código decorado, a
palavra volta a ser legível. Transmita com
**M**/fogo antes de o relógio zerar. Transmissão
errada acende um alarme e come 10 do relógio;
três alarmes na rodada custam uma das 3 vidas, e
o relógio zerado também. Na metade da cota o
relógio drena mais rápido e o código pisca menos
tempo. Decodificar vale 100 mais o tempo
restante, e ao cumprir a cota há bônus de 100 por
vida restante e 2 por tempo restante.

- Cota de 6 ou 10 mensagens.
- Título: **A** muda o nível (fácil, normal,
  difícil), **B** muda a cota (6/10), **H** mostra
  a ajuda.
- Teclado: **O/P** escolhe o rotor, **A/Z** gira o
  dígito, **M** transmite. A tecla **Q** é inerte
  no teclado (é o "baixo" do joystick 1).
- Joystick 1: esquerda/direita escolhe o rotor,
  cima/baixo gira o dígito, fogo transmite.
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
| CG6 colorida (mesa azul, letras amarelas, rotores e alarme vermelhos) | `enigma.wav/.cas` | `enigma-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `enigma-mono.wav/.cas` | `enigma-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos; cor por byte) | `enigma-sg6.wav/.cas` | `enigma-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos
cabem em 16 KB (BSS_END < $4000 nos seis
builds; ver `./build.sh`): CG6 $2B2D, CG6-BASIC
$2D0B, RG6 $2B52, RG6-BASIC $2D30, SG6 $2C14,
SG6-BASIC $2DF2.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura
de texto com blocos célula a célula — por isso o
placar e as mensagens também são desenhados em
blocos e a cor é por byte (a cor de uma célula
pode tingir a vizinha do mesmo byte).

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
três versões: opções de nível/cota, ajuda, código
piscando e sumindo, Q inerte no teclado, escolher
rotor e girar dígito nos dois sentidos,
transmissão errada acendendo alarme e comendo o
relógio, relógio drenando, piloto que ajusta os
rotores pelo código e transmite até cumprir a
cota de 6, metade da cota, três alarmes custando
vida até zerar as vidas no difícil (5 rotores),
pausa/recomeçar/título, cota 10 e joystick
(inclusive o "baixo" em Q e cota completa pelo
joystick). Tudo verde: CG6 74/74, RG6 75/75
(checagem extra de preto sobre branco), SG6
74/74. Os 6 previews PNG (`preview`,
`preview-mono`, `preview-sg6` e os três de título)
saem desse smoke e foram conferidos visualmente.

O que o smoke **não** prova: carregamento da
fita, cores exatas, ritmo e leitura do
teclado/joystick no MAME4droid real são teste de
Marcelo. A versão SG6 não tem teste em hardware
e o EMU1000 não renderiza SG6.

## Arquivos

- `src/enigma.c` — fonte C original
  (z88dk +mc1000), modo de jogo, IRQ própria,
  teclado direto da matriz AY (reg7 reescrito),
  desenho incremental sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título,
  nas três versões).
