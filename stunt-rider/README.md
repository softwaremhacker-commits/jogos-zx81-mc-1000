# Stunt Rider — ZX 81 para MC-1000 (sequência 224)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era
**Little Red Riding Hood**. Não foi confirmada
edição ZX81/TS1000 desse título nas buscas: é o
conto clássico, sem jogo ZX81 localizado com
esse nome.

Substituto: **Stunt Rider**, de Paul Richards,
type-in para o ZX81 em *Sinclair Programs*,
julho/agosto de 1982, p. 30. Pela descrição da
revista, um motociclista estilo Evil Knievel
salta uma fileira de barris; a tecla J é
segurada para saltar e, se não for segurada
tempo bastante, o piloto cai nos barris e a
tela mostra CRASH. O slug `stunt-rider` estava
livre no catálogo, no repositório e nas
sequências (conferido antes de fixar, incluindo
variantes de grafia, slug com/sem hífen e a
fonte revista + edição + página); a pasta
reservada `little-red-riding-hood/` foi
renomeada para `stunt-rider/`.

Nenhuma ROM, código, arte ou listagem original
foi copiada. A mecânica foi recriada a partir da
descrição pública, com as adaptações declaradas
abaixo. Textos em pt-BR sem acentos.

## Como jogar

Adaptação declarada: a moto avança sozinha da
esquerda para a direita, rumo à rampa e à
fileira de barris. Segurar o salto faz a moto
subir; soltar faz descer — como o J segurado do
original, segurar pouco demais é cair nos
barris (CRASH) e perder uma vida (3 no total).
Os barris começam em 4 e a fileira cresce a
cada 2 saltos limpos, até 7; a moto também
acelera conforme os saltos se acumulam. Salto
limpo vale 50 + 10 por barril.

- Cota de 8 ou 12 saltos limpos; bônus de 100
  por vida restante.
- Título: **A** muda o nível (velocidade da
  moto: fácil, normal, difícil), **B** muda a
  cota (8/12), **H** mostra a ajuda.
- Teclado: **M** ou **A** segurados sobem,
  soltar desce, **Z** desce rápido, **O/P**
  freia/acelera. A tecla **Q** é inerte no
  teclado (é o "baixo" do joystick 1).
- Joystick 1: fogo ou cima segurados sobem,
  baixo desce rápido, esquerda/direita
  freia/acelera.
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
| CG6 colorida (céu azul, moto e barris vermelhos de faixas amarelas, piloto amarelo, grama verde) | `stunt-rider.wav/.cas` | `stunt-rider-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `stunt-rider-mono.wav/.cas` | `stunt-rider-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos; céu azul, barris vermelhos e chão amarelo pela cor por byte) | `stunt-rider-sg6.wav/.cas` | `stunt-rider-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos
cabem em 16 KB (BSS_END < $4000 nos seis
builds; ver `./build.sh`): CG6 $28EA, CG6-BASIC
$2AC8, RG6 $290D, RG6-BASIC $2AEB, SG6 $2822,
SG6-BASIC $2A00.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura
de texto com blocos célula a célula — por isso o
placar e as mensagens também são desenhados em
blocos e a cor é por byte (os barris viram um
bloco vermelho só e a cor de um elemento pode
tingir a casa vizinha).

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
inerte no teclado, freia/acelera, sobe segurado
e desce, piloto que segura M/fogo da rampa até
passar os barris e solta para descer até cumprir
a cota de 8 e vencer, barris crescendo, não
saltar e zerar as vidas no CRASH, pausa/
recomeçar/título, cota 12 e joystick (inclusive
o "baixo" em Q e cota completa pelo joystick).
Tudo verde: CG6 62/62, RG6 63/63 (checagem extra
de preto sobre branco), SG6 62/62. Os 6 previews
PNG (`preview`, `preview-mono`, `preview-sg6` e
os três de título) saem desse smoke e foram
conferidos visualmente.

O que o smoke **não** prova: carregamento da
fita, cores exatas, ritmo e leitura do
teclado/joystick no MAME4droid real são teste de
Marcelo. A versão SG6 não tem teste em hardware
e o EMU1000 não renderiza SG6.

## Arquivos

- `src/stunt-rider.c` — fonte C original (z88dk
  +mc1000), modo de jogo, IRQ própria, teclado
  direto da matriz AY (reg7 reescrito), desenho
  incremental sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título,
  nas três versões).
