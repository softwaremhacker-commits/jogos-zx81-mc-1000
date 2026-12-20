# Mini Artist — ZX 81 para MC-1000 (sequência 225)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era
**The Milkmaid and Her Pail**. Não foi
confirmada edição ZX81/TS1000 desse título
nas buscas: é a fábula de Esopo, sem jogo ZX81
localizado com esse nome.

Substituto: **Mini Artist**, de Keith
Lancaster, type-in para o ZX81 16K em
*Sinclair Programs*, junho de 1985, seção
Beginners (página não localizada no texto
digitalizado). Pela descrição da revista, com
as teclas de cursor desenham-se formas
horizontais e verticais no ZX-81. O slug
`mini-artist` estava livre no catálogo, no
repositório e nas sequências (conferido antes
de fixar, incluindo as variantes
`miniartist`/`mini-artista`, slug com/sem
hífen e a fonte revista + edição); a pasta
reservada `the-milkmaid-and-her-pail/` foi
renomeada para `mini-artist/`.

Nenhuma ROM, código, arte ou listagem original
foi copiada. A mecânica foi recriada a partir da
descrição pública, com as adaptações declaradas
abaixo. Textos em pt-BR sem acentos.

## Como jogar

Adaptação declarada: o programa de desenho
vira jogo. No papel amarelo do cavalete, o
lápis anda pelas casas e pinta (ou apaga) a
casa onde está. Completar a forma do modelo —
retângulo, casa, cruz, losango, triângulo,
árvore, barco, estrela, coração e letra A, em
rodízio — pintando todos os pontos azuis e sem
nenhum borrão no fim cumpre um desenho da cota.
Ponto certo vale 5 e desenho pronto vale 50
mais o tempo que sobrar; borrão tira 10 pontos
e 5 borrões no mesmo desenho custam uma vida
(3 no total), como o tempo esgotado. Na metade
da cota o modelo passa a piscar e o tempo
encurta a cada desenho.

- Cota de 6 ou 10 desenhos; bônus de 100
  por vida restante.
- Título: **A** muda o nível (tempo por
  desenho: fácil, normal, difícil), **B** muda
  a cota (6/10), **H** mostra a ajuda.
- Teclado: **O/P** esquerda/direita, **A/Z**
  sobe/desce, **M** pinta/apaga. A tecla **Q**
  é inerte no teclado (é o "baixo" do
  joystick 1).
- Joystick 1: direções movem, fogo
  pinta/apaga.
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
| CG6 colorida (fundo azul, papel amarelo, tinta vermelha, borrão e pontos do modelo azuis, cavalete e lápis verdes) | `mini-artist.wav/.cas` | `mini-artist-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `mini-artist-mono.wav/.cas` | `mini-artist-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos; papel amarelo e tinta vermelha pela cor por byte) | `mini-artist-sg6.wav/.cas` | `mini-artist-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos
cabem em 16 KB (BSS_END < $4000 nos seis
builds; ver `./build.sh`): CG6 $2F68, CG6-BASIC
$3146, RG6 $2F8B, RG6-BASIC $3169, SG6 $305E,
SG6-BASIC $323C.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura
de texto com blocos célula a célula — por isso o
placar e as mensagens também são desenhados em
blocos e a cor é por byte (a cor de um ponto do
modelo ou de uma casa pintada pode tingir a casa
vizinha).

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
borrão contando erro e sendo apagado, pintar e
apagar ponto certo, 5 borrões custando vida,
piloto que pinta as formas do modelo até cumprir
a cota de 6 e vencer, modelo piscando na metade
da cota, borrões até zerar as vidas, pausa/
recomeçar/título, cota 10 e joystick (inclusive
o "baixo" em Q e cota completa pelo joystick).
Tudo verde: CG6 72/72, RG6 73/73 (checagem extra
de preto sobre branco), SG6 72/72. Os 6 previews
PNG (`preview`, `preview-mono`, `preview-sg6` e
os três de título) saem desse smoke e foram
conferidos visualmente.

O que o smoke **não** prova: carregamento da
fita, cores exatas, ritmo e leitura do
teclado/joystick no MAME4droid real são teste de
Marcelo. A versão SG6 não tem teste em hardware
e o EMU1000 não renderiza SG6.

## Arquivos

- `src/mini-artist.c` — fonte C original (z88dk
  +mc1000), modo de jogo, IRQ própria, teclado
  direto da matriz AY (reg7 reescrito), desenho
  incremental sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título,
  nas três versões).
