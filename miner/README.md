# Miner — ZX 81 para MC-1000 (sequência 229)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era
**The Fox and the Lion**. Não foi confirmada
edição ZX81/TS1000 desse título nas buscas: é a
fábula de Esopo, sem jogo ZX81 localizado com
esse nome.

Substituto: **Miner**, de Philip Turner, de
Warley, West Midlands, type-in para o ZX81 16K
em *Sinclair Programs*, fevereiro de 1984, p. 50
(seção ZX-81 do sumário; no texto da página,
"Miner for the 16K ZX-81 was submitted by Philip
Turner of Warley, West Midlands"). A descrição
pública da revista: um elevador leva você à mina,
onde procura ouro evitando os perigos; ao limpar
a mina, entre no elevador para voltar à
superfície e depositar o ouro no banco; teclas
do cursor 5, 6, 7 e 8.

O slug `miner` estava livre no catálogo, no
repositório e nas sequências (conferido antes de
fixar, slug com/sem hífen e a fonte revista +
edição + página; Foxhunt, da mesma edição, já
estava convertido). A pasta reservada
`the-fox-and-the-lion/` foi renomeada para
`miner/` após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem original
foi copiada. A mecânica foi recriada a partir do
título e da descrição pública, com as adaptações
declaradas abaixo. Textos em pt-BR sem acentos.

## Como jogar

Adaptação declarada: a mina é uma grade 16x8 de
terra cavável, com o elevador no canto superior
esquerdo e um poço aberto ao lado. O ouro brilha
na terra; os perigos ficam escondidos — gás custa
uma das 3 vidas e água custa 10 de tempo. Rocha
não se cava andando: encare a rocha e use a
picareta. Cada descida tem meta de ouro por nível
(fácil: 4 de 8 pepitas; normal: 6 de 10; difícil:
8 de 12, com mais rocha, gás e água); ao atingir
a meta, volte ao elevador para depositar no banco
e vencer a descida. A lâmpada drena o tempo todo
(o nível manda no ritmo) e apagar custa uma vida.
Na metade da cota a lâmpada drena mais rápido e
as descidas seguintes têm mais gás. Pepita vale
25, terra cavada 1, rocha quebrada 5, depósito
150, e ao cumprir a cota há bônus de 100 por vida
restante e 2 por tempo restante.

- Cota de 4 ou 6 depósitos.
- Título: **A** muda o nível (fácil, normal,
  difícil), **B** muda a cota (4/6), **H** mostra
  a ajuda.
- Teclado: **O/P** e **A/Z** movem e cavam,
  **M** é a picareta na direção olhada. A tecla
  **Q** é inerte no teclado (é o "baixo" do
  joystick 1).
- Joystick 1: direções movem e cavam, fogo é a
  picareta.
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
| CG6 colorida (terra vermelha, ouro amarelo, rocha azul, túnel verde) | `miner.wav/.cas` | `miner-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `miner-mono.wav/.cas` | `miner-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos; cor por byte) | `miner-sg6.wav/.cas` | `miner-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos
cabem em 16 KB (BSS_END < $4000 nos seis
builds; ver `./build.sh`): CG6 $2CE2, CG6-BASIC
$2EC0, RG6 $2D26, RG6-BASIC $2F04, SG6 $2DAE,
SG6-BASIC $2F8C.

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
três versões: opções de nível/cota, ajuda, Q
inerte no teclado, mover nas quatro direções,
rocha barrando e picareta quebrando, piloto BFS
que cava até a meta evitando gás/água/rocha e
deposita no elevador até cumprir a cota de 4,
metade da cota, água custando tempo, gás custando
vida, ficar parado até a lâmpada zerar as vidas,
pausa/recomeçar/título, cota 6 e joystick
(inclusive o "baixo" em Q e cota completa pelo
joystick). Tudo verde: CG6 75/75, RG6 76/76
(checagem extra de preto sobre branco), SG6
75/75. Os 6 previews PNG (`preview`,
`preview-mono`, `preview-sg6` e os três de título)
saem desse smoke e foram conferidos visualmente.

O que o smoke **não** prova: carregamento da
fita, cores exatas, ritmo e leitura do
teclado/joystick no MAME4droid real são teste de
Marcelo. A versão SG6 não tem teste em hardware
e o EMU1000 não renderiza SG6.

## Arquivos

- `src/miner.c` — fonte C original
  (z88dk +mc1000), modo de jogo, IRQ própria,
  teclado direto da matriz AY (reg7 reescrito),
  desenho incremental sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título,
  nas três versões).
