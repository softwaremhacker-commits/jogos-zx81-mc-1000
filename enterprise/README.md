# Enterprise — ZX 81 para MC-1000 (sequência 203)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **Fowler's
Fowl**. Não foi confirmada edição ZX81/TS1000 distinta
desse título nas buscas: é conto dos Grimm (variante de
Barba Azul), sem jogo ZX81 localizado com esse nome.

Substituto: **Enterprise**, de D Turner, type-in para o
ZX81 16K em *Sinclair Programs*, dezembro de 1983,
p. 53 (seção ZX-81 da revista). O slug `enterprise`
estava livre no catálogo, no repositório e nas
sequências (conferido antes de fixar e de novo antes de
escrever; o "enterprise" que aparece no catálogo é só
R. H. Enterprises, editora de Basketball); a pasta
reservada `fowlers-fowl/` foi renomeada para
`enterprise/`. Duck Pond e Card Gambit, cogitados no
caminho, foram descartados: Duck Pond já foi convertido
na sequência 164 e Card Gambit é type-in de Spectrum
48K, não de ZX81.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir do título e da
descrição pública (ponte sob fogo alienígena, canhões
de bombordo e estibordo que não atiram no centro da
tela, três níveis de competência), com as adaptações
declaradas abaixo. Textos em pt-BR sem acentos.

## Como jogar

Você está na ponte e os aliens surgem nos flancos,
derivando para o centro da tela. Destrua cada um com a
mira antes que ele entre na zona central: lá os
canhões não alcançam e ele atira no casco. Alien
destruído vale +50; cada tiro alienígena fura 1 ponto
de casco e, sem casco, perde uma vida (3 no total) e o
casco é refeito.

- Cota de 12 ou 20 aliens (a descrição original fala
  em 30; adaptação declarada); bônus de 100 por vida
  restante e 10 por ponto de casco que sobrar.
- Título: **A** muda o nível (fácil/normal/difícil:
  casco 10/8/6, até 2/3/4 aliens ao mesmo tempo e
  deriva mais rápida), **B** muda a cota (12/20), **H**
  mostra a ajuda.
- Teclado: **O/P** move a mira para os lados, **A/Z**
  sobe e desce, **M** atira. A tecla **Q** é inerte no
  teclado (é o "baixo" do joystick 1).
- Joystick 1: direções movem a mira, fogo atira.
- Quem começa a partida escolhe o controle (ENTER/M =
  teclado; fogo ou direção do joystick = joystick).
  Não misture os dois no meio do jogo.
- **ESPAÇO** pausa (ENTER volta, **R** recomeça, **T**
  volta ao título).

Adaptações em relação à descrição: mira móvel única em
vez das duas teclas de canhão do original, aliens
derivando dos flancos para o centro, cota 12/20, casco
por nível com 3 vidas e a pontuação/bônus acima.

## Versões e fitas

Três versões, cada uma com a fita principal (modo de
jogo, `TLOAD`) e a reserva BASIC (`LOAD` + `RUN`): 6
builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida (espaço azul, zona central verde, aliens verdes, mira e canhões vermelhos, nave amarela) | `enterprise.wav/.cas` | `enterprise-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `enterprise-mono.wav/.cas` | `enterprise-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos, centro azul) | `enterprise-sg6.wav/.cas` | `enterprise-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $2ED1, CG6-BASIC $30AF, RG6
$2E9B, RG6-BASIC $3079, SG6 $2EF7, SG6-BASIC $30D5.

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
teclado, mira nas quatro direções, tiro no centro sem
alcance, piloto que destrói aliens até fechar a cota
de 12, derrota sem atirar (aliens derivam ao centro e
furam casco e vidas no difícil), casco do fácil,
pausa/recomeçar/título, cota 20 e joystick (inclusive
o "baixo" em Q movendo a mira). Tudo verde: CG6
72/72, RG6 73/73 (checagem extra de preto sobre
branco), SG6 72/72. Os 6 previews PNG (`preview`,
`preview-mono`, `preview-sg6` e os três de título)
saem desse smoke e foram conferidos visualmente.

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/enterprise.c` — fonte C original (z88dk
  +mc1000), modo de jogo, IRQ própria, teclado direto
  da matriz AY (reg7 reescrito), desenho incremental
  sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
