# Jailbreak — ZX 81 para MC-1000 (sequência 215)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The Jew
in the Thornbush**. Não foi confirmada edição
ZX81/TS1000 desse título nas buscas: é o conto dos
Grimm (KHM 110), sem jogo ZX81 localizado com esse
nome.

Substituto: **Jailbreak**, de P Carolan (Marsh
Green, Wigan), type-in para o ZX81 de 16K em
*Sinclair Programs*, fevereiro de 1984, p. 61
(seção ZX-81; no sumário, "Jail Break"). Pela
descrição da revista, é uma corrida contra o
relógio: com as teclas de cursor, o jogador sai da
cela quando o guarda está de costas; uma chave
está escondida no pátio da prisão num dos lugares
marcados "X"; achada a chave, pode passar pelo
muro da direita da tela e correr para casa ("H").
O slug `jailbreak` estava livre no catálogo, no
repositório e nas sequências (conferido antes de
fixar, incluindo as variantes `jail-break` e "jail
break"; distinto do Galaxy Jailbreak já
convertido); a pasta reservada
`the-jew-in-the-thornbush/` foi renomeada para
`jailbreak/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir da
descrição pública, com as adaptações declaradas
abaixo. Textos em pt-BR sem acentos.

## Como jogar

O fugitivo sai da cela à esquerda de um pátio
16×9 com 6 caixotes que bloqueiam a passagem e 10
marcas X no chão. Uma das marcas esconde a chave
(+50); X vazio vale +5, mas custa 5 segundos do
relógio. Com a chave, o portão de grades no muro
da direita abre: atravessar e chegar à casa H
fecha a fuga (+100 e bônus do tempo restante, até
30). Sem a chave, o portão está trancado. O guarda
persegue o fugitivo contornando os caixotes (não
passa do muro) e acelera um pouco a cada fuga; ser
pego ou deixar o tempo acabar custa uma vida (3
no total) e volta para a cela, com a chave ainda
na mão se já a tiver. Achar a chave dá uma graça
breve em que o guarda não anda nem pega. O tempo
de cada fuga é de 100/80/60 segundos conforme o
nível.

- Cota de 3 ou 5 fugas; bônus de 100 por vida
  restante e 25 por pedra que sobrar.
- Título: **A** muda o nível (velocidade do guarda
  e tempo da fuga: fácil, normal, difícil), **B**
  muda a cota (3/5), **H** mostra a ajuda.
- Teclado: **O/P/A/Z** move, **M** joga uma pedra
  e congela o guarda por 3 segundos (3 pedras, +1
  a cada fuga, teto de 3). A tecla **Q** é inerte
  no teclado (é o "baixo" do joystick 1).
- Joystick 1: direções movem, fogo joga a pedra.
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
| CG6 colorida (pátio verde, muro e guarda azuis, marcas X e caixotes amarelos, fugitivo de roupa listrada vermelha) | `jailbreak.wav/.cas` | `jailbreak-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `jailbreak-mono.wav/.cas` | `jailbreak-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos; fugitivo vermelho, muro azul, marcas X amarelas pela cor por byte) | `jailbreak-sg6.wav/.cas` | `jailbreak-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem
em 16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $330B, CG6-BASIC $34E9, RG6
$3350, RG6-BASIC $352E, SG6 $31BC, SG6-BASIC
$339A.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura
de texto com blocos célula a célula — por isso o
placar e as mensagens também são desenhados em
blocos e a cor é por byte (o guarda pode tingir-se
da cor do X ou do caixote vizinho).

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
inerte no teclado, mover nas quatro direções,
pedra com M congelando o guarda, piloto que acha
a chave no X e foge para casa por BFS fugindo do
guarda até cumprir a cota de 3 fugas e vencer,
guarda pegando o fugitivo parado até zerar as
vidas no difícil, pausa/recomeçar/título, cota 5
e joystick (inclusive o "baixo" em Q e cota
completa pelo joystick). Tudo verde: CG6 69/69,
RG6 70/70 (checagem extra de preto sobre branco),
SG6 69/69. Os 6 previews PNG (`preview`,
`preview-mono`, `preview-sg6` e os três de título)
saem desse smoke e foram conferidos visualmente.

O que o smoke **não** prova: carregamento da
fita, cores exatas, ritmo e leitura do
teclado/joystick no MAME4droid real são teste de
Marcelo. A versão SG6 não tem teste em hardware e
o EMU1000 não renderiza SG6.

## Arquivos

- `src/jailbreak.c` — fonte C original (z88dk
  +mc1000), modo de jogo, IRQ própria, teclado
  direto da matriz AY (reg7 reescrito), desenho
  incremental sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
