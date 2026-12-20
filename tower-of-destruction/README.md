# Tower of Destruction — ZX 81 para MC-1000 (sequência 216)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The
Skillful Huntsman**. Não foi confirmada edição
ZX81/TS1000 desse título nas buscas: é o conto dos
Grimm (KHM 111), sem jogo ZX81 localizado com esse
nome.

Substituto: **Tower of Destruction** (no texto da
revista, "Tower Destruction"), de Stephen Hill
(Seabridge, Newcastle), type-in para o ZX81 de 1K em
*Sinclair Programs*, fevereiro de 1984, p. 17 (seção
ZX-81 dos iniciantes). Pela descrição da revista, o
jogador é o piloto de um avião que voa sobre uma
cidade gerada ao acaso bombardeando os prédios ao
passar; só pode soltar duas bombas em cada passagem
e precisa esperar a volta para atirar de novo; a
tecla Z solta as bombas. O slug
`tower-of-destruction` estava livre no catálogo, no
repositório e nas sequências (conferido antes de
fixar, incluindo as variantes `tower-destruction` e
"destruction"; distinto de Tower of Brahma e Tower
of Hanoi já convertidos, e sem outro jogo da mesma
revista/edição/página); a pasta reservada
`the-skillful-huntsman/` foi renomeada para
`tower-of-destruction/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir da
descrição pública, com as adaptações declaradas
abaixo. Textos em pt-BR sem acentos.

## Como jogar

A cidade ocupa uma grade 16×9, com prédios nas
colunas 1 a 14 sobre a rua. O avião voa sozinho da
esquerda para a direita e desce uma fileira a cada
volta completa. São 2 bombas por volta (as duas
podem estar no ar ao mesmo tempo), rearmadas ao
começar a volta seguinte; a bomba cai na coluna do
avião e derruba a coluna atingida inteira: +10 por
andar e +25 pela coluna. Limpar a cidade vale +100;
se o avião completar a descida e pousar, vale +50.
Bater num prédio custa uma vida (3 no total) e o
avião volta ao alto, com os prédios como estão.
Cada cidade feita devolve +1 vida (teto de 3) e o
voo fica um pouco mais rápido; os prédios são mais
altos nos níveis mais difíceis.

- Cota de 3 ou 5 cidades; bônus de 100 por vida
  restante ao cumprir a cota.
- Título: **A** muda o nível (fácil, normal,
  difícil: altura dos prédios e velocidade do voo),
  **B** muda a cota (3/5), **H** mostra a ajuda.
- Teclado: **M** solta a bomba (o Z do original vira
  M, porque neste conjunto o Z é o "baixo" do
  teclado). A tecla **Q** é inerte no teclado (é o
  "baixo" do joystick 1).
- Joystick 1: fogo solta a bomba.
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
| CG6 colorida (céu verde, prédios azuis de janelas amarelas, avião e bomba vermelhos, textos amarelos) | `tower-of-destruction.wav/.cas` | `tower-of-destruction-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `tower-of-destruction-mono.wav/.cas` | `tower-of-destruction-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos; avião vermelho, prédios azuis/amarelos pela cor por byte) | `tower-of-destruction-sg6.wav/.cas` | `tower-of-destruction-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem
em 16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $2B87, CG6-BASIC $2D65, RG6
$2BB0, RG6-BASIC $2D8E, SG6 $2B86, SG6-BASIC
$2D64.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura
de texto com blocos célula a célula — por isso o
placar e as mensagens também são desenhados em
blocos e a cor é por byte (a coluna do prédio pode
tingir-se da cor da janela vizinha).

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
inerte no teclado, avião voando sozinho e descendo
uma fileira por volta com as bombas rearmadas,
piloto que bombardeia as colunas mais altas até
cumprir a cota de 3 cidades e vencer, sem bomba
batendo nos prédios até zerar as vidas no difícil,
pausa/recomeçar/título, cota 5 e joystick
(inclusive o "baixo" em Q e cota completa pelo
joystick). Tudo verde: CG6 64/64, RG6 65/65
(checagem extra de preto sobre branco), SG6 64/64.
Os 6 previews PNG (`preview`, `preview-mono`,
`preview-sg6` e os três de título) saem desse smoke
e foram conferidos visualmente.

O que o smoke **não** prova: carregamento da
fita, cores exatas, ritmo e leitura do
teclado/joystick no MAME4droid real são teste de
Marcelo. A versão SG6 não tem teste em hardware e
o EMU1000 não renderiza SG6.

## Arquivos

- `src/tower-of-destruction.c` — fonte C original
  (z88dk +mc1000), modo de jogo, IRQ própria,
  teclado direto da matriz AY (reg7 reescrito),
  desenho incremental sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
