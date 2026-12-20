# Phoenix Attack — ZX 81 para MC-1000 (sequência 219)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era
**The Old Beggar-Woman**. Não foi confirmada
edição ZX81/TS1000 desse título nas buscas: é o
conto dos Grimm, sem jogo ZX81 localizado com
esse nome.

Substituto: **Phoenix Attack**, de S McQuillan
(Belfast), type-in para o ZX81 de 16K em
*Sinclair Programs*, outubro de 1983, p. 13
(seção ZX-81). Pela descrição da revista, três
tipos de alien aparecem na tela — uma nave
grande, um alien orbital e um alien descendente;
a base laser move-se com 5 e 8 e atira com 1;
são 50 pontos por alien orbital destruído, 100
por descendente destruído e −50 por descendente
que alcança o solo. Cada vez que o orbital
atravessa a tela, recomeça um pouco mais baixo,
e a três quartos da descida o tempo acaba; o
jogo também acaba se um descendente pousa na
base. A nave grande só pode ser atingida quando
um asterisco aparece no canto superior esquerdo
da tela, indicando que o super laser está pronto
para o seu único tiro: ela só é destruída
acertando o A gráfico sob ela, com a tecla 0. O
slug `phoenix-attack` estava livre no catálogo,
no repositório e nas sequências (conferido antes
de fixar, incluindo a variante sem hífen e a
fonte revista + edição + página; é distinto do
Phoenix e do Phoenix Adventure já convertidos);
a pasta reservada `the-old-beggar-woman/` foi
renomeada para `phoenix-attack/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir da
descrição pública, com as adaptações declaradas
abaixo. Textos em pt-BR sem acentos.

## Como jogar

Adaptação declarada: o campo vira uma grade de
16×9 casas, com a nave-mãe derivando no topo e o
A do ponto fraco logo sob ela. A base laser anda
só para os lados na fileira de baixo e atira o
laser comum para cima: alien orbital vale **50**,
descendente vale **100** e descendente que
alcança o solo desconta **50**. São dois
descendentes por vez (três do segundo setor em
diante). O orbital atravessa a tela e recomeça
uma fileira mais baixo a cada travessia; se
chegar à fileira 7 (os três quartos da descida),
o tempo estoura e custa uma vida — o mesmo se um
descendente pousar na base (3 vidas no total, e
o setor recomeça). O laser comum não fura a
nave-mãe: a cada **4 aliens destruídos** o super
laser carrega, o asterisco acende no placar e há
**um tiro** — alinhar a base com a coluna do A e
disparar derruba a nave-mãe (**+1000**) e fecha
o setor; errar gasta a carga e é preciso juntar
outros 4 aliens.

- Cota de 3 ou 5 setores; bônus de 100 por vida
  restante ao cumprir a cota.
- Título: **A** muda o nível (ritmo dos aliens:
  fácil, normal, difícil), **B** muda a cota
  (3/5), **H** mostra a ajuda.
- Teclado: **O/P** move a base, **M** atira o
  laser comum, **0** dispara o super laser (como
  no original). A tecla **Q** é inerte no teclado
  (é o "baixo" do joystick 1).
- Joystick 1: esquerda/direita move a base, fogo
  atira o laser comum, cima dispara o super
  laser.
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
| CG6 colorida (céu azul, estrelas, A e textos amarelos, orbital e solo verdes, nave-mãe e descendentes vermelhos) | `phoenix-attack.wav/.cas` | `phoenix-attack-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `phoenix-attack-mono.wav/.cas` | `phoenix-attack-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos; nave-mãe e descendentes vermelhos, orbital amarelo pela cor por byte) | `phoenix-attack-sg6.wav/.cas` | `phoenix-attack-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem
em 16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $3050, CG6-BASIC $322E, RG6
$3075, RG6-BASIC $3253, SG6 $305B, SG6-BASIC
$3239.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura
de texto com blocos célula a célula — por isso o
placar e as mensagens também são desenhados em
blocos e a cor é por byte (o A pode tingir-se da
cor da nave-mãe vizinha).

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
inerte no teclado, mover a base para a direita e
para a esquerda, laser comum com M, super sem
carga inerte com 0, piloto que destrói os aliens
até carregar o super, alinha com a coluna do A e
derruba a nave-mãe até cumprir a cota de 3
setores e vencer, base parada perdendo vidas até
zerar no difícil, pausa/recomeçar/título, cota 5
e joystick (inclusive o "baixo" em Q, o super no
cima e cota completa pelo joystick). Tudo verde:
CG6 66/66, RG6 67/67 (checagem extra de preto
sobre branco), SG6 66/66. Os 6 previews PNG
(`preview`, `preview-mono`, `preview-sg6` e os
três de título) saem desse smoke e foram
conferidos visualmente.

O que o smoke **não** prova: carregamento da
fita, cores exatas, ritmo e leitura do
teclado/joystick no MAME4droid real são teste de
Marcelo. A versão SG6 não tem teste em hardware e
o EMU1000 não renderiza SG6.

## Arquivos

- `src/phoenix-attack.c` — fonte C original (z88dk
  +mc1000), modo de jogo, IRQ própria, teclado
  direto da matriz AY (reg7 reescrito), desenho
  incremental sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
