# Junior Jackpot — ZX 81 para MC-1000 (sequência 230)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era
**The Eagle and the Fox**. Não foi confirmada
edição ZX81/TS1000 desse título nas buscas: é a
fábula de Esopo, sem jogo ZX81 localizado com
esse nome.

Substituto: **Junior Jackpot**, de S G Wylie, de
Ramsgate, Kent, type-in para o ZX81 1K em
*Sinclair Programs*, fevereiro de 1984, p. 25
(seção ZX-81 do sumário; no texto da página,
"A SIMPLE program submitted by S G Wylie of
Ramsgate, Kent for the 1K ZX-81"). A descrição
pública da revista: três números aleatórios de
1 a 6 aparecem na tela; par vale 50 pontos de
bônus e trio igual vale jackpot de 100; aperta-se
NEWLINE para cada conjunto e o placar soma ao
fim de cada turno.

O slug `junior-jackpot` estava livre no catálogo,
no repositório e nas sequências (conferido antes
de fixar, slug com/sem hífen e a fonte revista +
edição + página; Jailbreak, da mesma edição, já
estava convertido). A pasta reservada
`the-eagle-and-the-fox/` foi renomeada para
`junior-jackpot/` após confirmar que o destino
não existia.

Nenhuma ROM, código, arte ou listagem original
foi copiada. A mecânica foi recriada a partir do
título e da descrição pública, com as adaptações
declaradas abaixo. Textos em pt-BR sem acentos.

## Como jogar

Adaptação declarada: os três rolos giram e o
jogador para um a um, no número visto, tentando
o par (50) ou o trio/jackpot (100). A aposta de
1 a 3 fichas multiplica o prêmio e o retorno de
fichas (par devolve aposta + 1, trio devolve
3× a aposta); sequência crescente (ex.: 2-3-4)
vale 25 e devolve a aposta, sem contar prêmio.
Cada rodada custa a aposta em fichas — sem
fichas antes da cota, perde. O relógio da rodada
zerar trava a máquina sem pagar. Na metade da
cota o giro acelera e o tempo encurta. Níveis:
fácil com números de 1 a 4, giro lento e 10
fichas; normal de 1 a 6 com 8 fichas; difícil
de 1 a 6, giro rápido, menos tempo e 6 fichas.
Ao cumprir a cota há bônus de 25 por ficha
restante e 2 por tempo restante.

- Cota de 6 ou 10 prêmios.
- Título: **A** muda o nível (fácil, normal,
  difícil), **B** muda a cota (6/10), **H** mostra
  a ajuda.
- Teclado: **M** para o rolo atual, **O/P**
  ajustam a aposta (até parar o primeiro rolo),
  **A** freia o giro e **Z** acelera. A tecla
  **Q** é inerte no teclado (é o "baixo" do
  joystick 1).
- Joystick 1: fogo para o rolo, esquerda/direita
  ajustam a aposta, cima freia e baixo acelera.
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
| CG6 colorida (rolos amarelos, números verdes, moldura vermelha) | `junior-jackpot.wav/.cas` | `junior-jackpot-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `junior-jackpot-mono.wav/.cas` | `junior-jackpot-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos; cor por byte) | `junior-jackpot-sg6.wav/.cas` | `junior-jackpot-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos
cabem em 16 KB (BSS_END < $4000 nos seis
builds; ver `./build.sh`): CG6 $2A68, CG6-BASIC
$2C46, RG6 $2A8F, RG6-BASIC $2C6D, SG6 $2B46,
SG6-BASIC $2D24.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura
de texto com blocos célula a célula — por isso o
placar e as mensagens também são desenhados em
blocos e a cor é por byte (a cor de uma célula
pode tingir a vizinha do mesmo byte). Nos rolos
SG6 o interior é preto e o número central é
amarelo, para não borrar.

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
inerte no teclado, aposta subindo e descendo,
freio e aceleração do giro, piloto que para os
rolos no número visto e faz jackpot (100), par
(50) e sequência (25) e cumpre a cota de 6,
metade da cota, derrota no difícil com aposta 3
e duas rodadas sem prêmio, tempo esgotado sem
pagar, pausa/recomeçar/título, cota 10 e
joystick (inclusive o "baixo" em Q e cota
completa pelo joystick). Tudo verde: CG6 83/83,
RG6 84/84 (checagem extra de preto sobre
branco), SG6 83/83. Os 6 previews PNG (`preview`,
`preview-mono`, `preview-sg6` e os três de título)
saem desse smoke e foram conferidos visualmente.

O que o smoke **não** prova: carregamento da
fita, cores exatas, ritmo e leitura do
teclado/joystick no MAME4droid real são teste de
Marcelo. A versão SG6 não tem teste em hardware
e o EMU1000 não renderiza SG6.

## Arquivos

- `src/junior-jackpot.c` — fonte C original
  (z88dk +mc1000), modo de jogo, IRQ própria,
  teclado direto da matriz AY (reg7 reescrito),
  desenho incremental sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título,
  nas três versões).
