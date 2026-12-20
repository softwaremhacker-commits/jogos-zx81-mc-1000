# Electricity Bill — ZX 81 para MC-1000 (sequência 220)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era
**The Peasant and the Devil**. Não foi confirmada
edição ZX81/TS1000 desse título nas buscas: é o
conto dos Grimm, sem jogo ZX81 localizado com
esse nome.

Substituto: **Electricity Bill**, de Brian
Forsyth (Fife, Escócia), type-in para o ZX81 de
1K em *Sinclair Programs*, setembro de 1984,
p. 18 (seção de iniciantes; a mesma página traz
Nine Stop, outro programa, já convertido). Pela
descrição da revista, o programa serve para não
pagar demais pela luz: digita-se o preço por
unidade e os números do medidor e o ZX81 diz
quanto a conta deve ser — leitura anterior,
leitura atual, preço (em pence) das primeiras
unidades, quantas são, e o preço das restantes.
O slug `electricity-bill` estava livre no
catálogo, no repositório e nas sequências
(conferido antes de fixar, incluindo a variante
sem hífen e a fonte revista + edição + página);
a pasta reservada `the-peasant-and-the-devil/`
foi renomeada para `electricity-bill/`.

Nenhuma ROM, código, arte ou listagem original
foi copiada. A mecânica foi recriada a partir do
título e da descrição pública, com as adaptações
declaradas abaixo. Textos em pt-BR sem acentos.

## Como jogar

Adaptação declarada: o utilitário vira jogo. O
medidor mostra a leitura anterior (ANTES) e a
atual (AGORA) e as duas tarifas — as primeiras
N unidades a P1 pence, o resto a P2 pence, com
P1 maior que P2 e o consumo (AGORA menos ANTES)
sempre acima de N — e o jogador escolhe entre 4
cartões, em pence, o total certo contra o
relógio (40/30/20 segundos conforme o nível;
consumo e preços sobem com o nível). Os
distratores são os erros clássicos: tudo a P1,
tudo a P2 e as tarifas trocadas. Erro risca o
cartão, custa 5 segundos e quebra a sequência;
2 erros ou o tempo esgotado custam uma vida (3
no total) e vem outra conta. Acerto mostra a
conta montada (N×P1 + resto×P2 = total) e vale
50 + tempo restante + bônus de sequência (10 por
acerto seguido além do primeiro, até 50).

- Cota de 8 ou 12 contas certas; bônus de 100
  por vida restante.
- Título: **A** muda o nível (fácil, normal,
  difícil), **B** muda a cota (8/12), **H**
  mostra a ajuda.
- Teclado: **O/P** move entre os cartões,
  **A/Z** pula dois cartões, **M** confirma. A
  tecla **Q** é inerte no teclado (é o "baixo"
  do joystick 1).
- Joystick 1: direções movem entre os cartões,
  fogo confirma.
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
| CG6 colorida (noite azul, textos e lâmpadas amarelos, cartões verdes, selo e raio vermelhos) | `electricity-bill.wav/.cas` | `electricity-bill-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `electricity-bill-mono.wav/.cas` | `electricity-bill-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos; textos amarelos, cartões e selo pela cor por byte) | `electricity-bill-sg6.wav/.cas` | `electricity-bill-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos
cabem em 16 KB (BSS_END < $4000 nos seis builds;
ver `./build.sh`): CG6 $3741, CG6-BASIC $391F,
RG6 $3761, RG6-BASIC $393F, SG6 $3AE5,
SG6-BASIC $3CC3.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura
de texto com blocos célula a célula — por isso o
placar, as leituras e as mensagens também são
desenhados em blocos e a cor é por byte (o cartão
pode tingir-se da cor do vizinho).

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
inerte no teclado, cursor nos cartões (O/P e
A/Z), tarifas e leituras conferidas contra o
total certo, erro risca o cartão e custa 5s,
repetir cartão riscado não conta, piloto acerta
as contas até cumprir a cota de 8 e vencer, 2
erros e derrota por tempo esgotado no difícil,
pausa/recomeçar/título, cota 12 e joystick
(inclusive o "baixo" em Q e acerto pelo
joystick). Tudo verde: CG6 75/75, RG6 76/76
(checagem extra de preto sobre branco), SG6
75/75. Os 6 previews PNG (`preview`,
`preview-mono`, `preview-sg6` e os três de
título) saem desse smoke e foram conferidos
visualmente.

O que o smoke **não** prova: carregamento da
fita, cores exatas, ritmo e leitura do
teclado/joystick no MAME4droid real são teste de
Marcelo. A versão SG6 não tem teste em hardware
e o EMU1000 não renderiza SG6.

## Arquivos

- `src/electricity-bill.c` — fonte C original
  (z88dk +mc1000), modo de jogo, IRQ própria,
  teclado direto da matriz AY (reg7 reescrito),
  desenho incremental sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título,
  nas três versões).
