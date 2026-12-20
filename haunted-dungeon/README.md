# Haunted Dungeon — ZX 81 para MC-1000 (sequência 230)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era
**The Wolf and the Lamb**. Não foi confirmada
edição ZX81/TS1000 desse título nas buscas: é a
fábula de Esopo, sem jogo ZX81 localizado com
esse nome.

Substituto: **Haunted Dungeon**, de David
Aubrey-Jones, de Burley, Leeds, type-in para o
ZX81 em *Sinclair Programs*, novembro de 1983,
p. 31, Program of the Month (seção ZX-81 do
sumário). A descrição pública da revista: seis
meses depois de comprar o ZX-81, o autor retirou
o pack de RAM e se desafiou a escrever um jogo
de aventura mapeável em 1K, com técnicas de
economia de memória — o resultado foi Haunted
Dungeon.

O slug `haunted-dungeon` estava livre no
catálogo, no repositório e nas sequências
(conferido antes de fixar, slug com/sem hífen e
a fonte revista + edição + página; Haunted
House, da Usborne, já convertido, é outro
título). A pasta reservada
`the-wolf-and-the-lamb/` foi renomeada para
`haunted-dungeon/` após confirmar que o destino
não existia.

Nenhuma ROM, código, arte ou listagem original
foi copiada. A mecânica foi recriada a partir do
título e da descrição pública, com as adaptações
declaradas abaixo. Textos em pt-BR sem acentos.

## Como jogar

Adaptação declarada: a aventura mapeável vira
uma masmorra em grade 16x8, com três muros
verticais de duas passagens cada (sempre
atravessável), pilares, entrada à esquerda e
porta de saída à direita. Pegue a meta de
tesouros da rodada (fácil: 3 de 6; normal: 4 de
8; difícil: 5 de 10, com mais pilares), pegue a
chave escondida no lado direito e saia pela
porta. O fantasma persegue pelo caminho mais
curto contornando os muros; encostar nele custa
uma das 3 vidas. **M**/fogo espanta o fantasma
de perto: ele para por um tempo, com recarga
entre espantos. A tocha drena o tempo todo (o
nível manda no ritmo) e apagar custa uma vida.
Na metade da cota o fantasma anda mais rápido,
a tocha drena mais rápido e há mais pilares.
Tesouro vale 25, chave 50, espanto 10, escape
150, e ao cumprir a cota há bônus de 100 por
vida restante e 2 por tempo restante.

- Cota de 3 ou 5 escapes.
- Título: **A** muda o nível (fácil, normal,
  difícil), **B** muda a cota (3/5), **H** mostra
  a ajuda.
- Teclado: **O/P** e **A/Z** andam, **M** espanta
  o fantasma. A tecla **Q** é inerte no teclado
  (é o "baixo" do joystick 1).
- Joystick 1: direções andam, fogo espanta.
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
| CG6 colorida (chão azul, muro vermelho, tesouro e fantasma amarelos) | `haunted-dungeon.wav/.cas` | `haunted-dungeon-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `haunted-dungeon-mono.wav/.cas` | `haunted-dungeon-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos; cor por byte) | `haunted-dungeon-sg6.wav/.cas` | `haunted-dungeon-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos
cabem em 16 KB (BSS_END < $4000 nos seis
builds; ver `./build.sh`): CG6 $35C8, CG6-BASIC
$37A6, RG6 $360A, RG6-BASIC $37E8, SG6 $3660,
SG6-BASIC $383E.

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
inerte no teclado, andar nas quatro direções,
parede barrando, tocha drenando, fantasma
chegando perto e M espantando (ele para),
piloto BFS que pega a meta de tesouros e a chave
desviando do fantasma e escapa pela porta até
cumprir a cota de 3, metade da cota, fantasma
pegando o herói parado até zerar as vidas,
pausa/recomeçar/título, cota 5 e joystick
(inclusive o "baixo" em Q e cota completa pelo
joystick). Tudo verde: CG6 77/77, RG6 78/78
(checagem extra de preto sobre branco), SG6
77/77. Os 6 previews PNG (`preview`,
`preview-mono`, `preview-sg6` e os três de título)
saem desse smoke e foram conferidos visualmente.

O que o smoke **não** prova: carregamento da
fita, cores exatas, ritmo e leitura do
teclado/joystick no MAME4droid real são teste de
Marcelo. A versão SG6 não tem teste em hardware
e o EMU1000 não renderiza SG6.

## Arquivos

- `src/haunted-dungeon.c` — fonte C original
  (z88dk +mc1000), modo de jogo, IRQ própria,
  teclado direto da matriz AY (reg7 reescrito),
  desenho incremental sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título,
  nas três versões).
