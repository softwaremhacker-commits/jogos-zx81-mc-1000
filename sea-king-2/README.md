# Sea King 2 — ZX 81 para MC-1000 (sequência 224)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era
**The Lion and the Mouse**. Não foi confirmada
edição ZX81/TS1000 desse título nas buscas: é a
fábula de Esopo, sem jogo ZX81 localizado com
esse nome.

Substituto: **Sea King 2**, de J D Rush, type-in
para o ZX81 16K em *Sinclair Programs*, maio de
1984, p. 53. Pela descrição da revista, o jogador
controla o helicóptero com as teclas de cursor,
resgata os trabalhadores presos numa plataforma
de petróleo e os desembarca em segurança no
navio, voltando para buscar mais (no original,
a tecla 1 embarca os passageiros até aparecer a
mensagem de decolar e a tecla 2 os desembarca
sobre o navio). O slug `sea-king-2` estava livre
no catálogo, no repositório e nas sequências
(conferido antes de fixar, incluindo variantes
de grafia, slug com/sem hífen e a fonte revista
+ edição + página); a pasta reservada
`the-lion-and-the-mouse/` foi renomeada para
`sea-king-2/`.

Nenhuma ROM, código, arte ou listagem original
foi copiada. A mecânica foi recriada a partir da
descrição pública, com as adaptações declaradas
abaixo. Textos em pt-BR sem acentos.

## Como jogar

Adaptação declarada: o helicóptero começa no
convés do navio, no canto inferior esquerdo. Um
operário por vez espera no lado da plataforma
(direita da tela): pousar nele embarca o
operário (+10 pontos) e voltar ao navio entrega
(+50) e cumpre a cota. Para dar risco ao resgate,
nuvens de tempestade perseguem o helicóptero
passo a passo; lançar um sinalizador afasta por
um tempo as nuvens a até 3 casas de distância
(+10 por nuvem), com recarga. Na metade da cota
entra uma terceira nuvem, e as nuvens aceleram
a cada 3 entregas. As torres da plataforma
barram helicóptero e nuvens. Ser pego por uma
nuvem custa uma vida (3 no total); com o
operário a bordo, a nuvem não entra na casa do
navio.

- Cota de 6 ou 10 operários entregues; bônus de
  100 por vida restante.
- Título: **A** muda o nível (velocidade das
  nuvens: fácil, normal, difícil), **B** muda a
  cota (6/10), **H** mostra a ajuda.
- Teclado: **O/P** esquerda/direita, **A/Z**
  sobe/desce, **M** lança o sinalizador. A tecla
  **Q** é inerte no teclado (é o "baixo" do
  joystick 1).
- Joystick 1: direções movem, fogo lança o
  sinalizador.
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
| CG6 colorida (mar azul, helicóptero e torres amarelos, nuvens e operário vermelhos, textos amarelos) | `sea-king-2.wav/.cas` | `sea-king-2-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `sea-king-2-mono.wav/.cas` | `sea-king-2-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos; mar verde sobre preto e nuvens amarelas pela cor por byte) | `sea-king-2-sg6.wav/.cas` | `sea-king-2-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos
cabem em 16 KB (BSS_END < $4000 nos seis
builds; ver `./build.sh`): CG6 $340B, CG6-BASIC
$35E9, RG6 $3436, RG6-BASIC $3614, SG6 $3230,
SG6-BASIC $340E.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura
de texto com blocos célula a célula — por isso o
placar e as mensagens também são desenhados em
blocos e a cor é por byte (a cor de uma nuvem ou
de uma torre pode tingir a casa vizinha).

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
sinalizador, piloto que busca o operário na
plataforma fugindo das nuvens (com sinalizador
quando cercado), entrega no navio até cumprir a
cota de 6 e vencer, terceira nuvem na metade da
cota, ficar parado até ser pego e zerar as
vidas, pausa/recomeçar/título, cota 10 e
joystick (inclusive o "baixo" em Q e cota
completa pelo joystick). Tudo verde: CG6 66/66,
RG6 67/67 (checagem extra de preto sobre
branco), SG6 66/66. Os 6 previews PNG
(`preview`, `preview-mono`, `preview-sg6` e os
três de título) saem desse smoke e foram
conferidos visualmente.

O que o smoke **não** prova: carregamento da
fita, cores exatas, ritmo e leitura do
teclado/joystick no MAME4droid real são teste de
Marcelo. A versão SG6 não tem teste em hardware
e o EMU1000 não renderiza SG6.

## Arquivos

- `src/sea-king-2.c` — fonte C original (z88dk
  +mc1000), modo de jogo, IRQ própria, teclado
  direto da matriz AY (reg7 reescrito), desenho
  incremental sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título,
  nas três versões).
