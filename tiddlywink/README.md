# Tiddlywink — ZX 81 para MC-1000 (sequência 211)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The True
Sweetheart**. Não foi confirmada edição ZX81/TS1000
desse título nas buscas: é conto dos Grimm, sem jogo
ZX81 localizado com esse nome.

Substituto: **Tiddlywink**, de Tim Grubb, type-in
para o ZX81 1K em *Sinclair Programs*,
janeiro/fevereiro de 1983, p. 9. A descrição pública
da revista: arremessar as fichas numeradas de 1 a 3
para dentro do pote no meio da tela, escolhendo a
ficha e a força do arremesso; o computador conta as
tentativas até todas caírem no pote. O slug
`tiddlywink` estava livre no catálogo, no
repositório e nas sequências (conferido antes de
fixar); a pasta reservada `the-true-sweetheart/` foi
renomeada para `tiddlywink/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir do título
e da descrição pública, com as adaptações declaradas
abaixo. Textos em pt-BR sem acentos.

## Como jogar

Três fichas numeradas estão na mesa, à esquerda, e
o pote fica à direita. Escolha a ficha e a força
(1 a 10, no medidor embaixo da mesa) e arremesse:
o pouso é a coluna da ficha mais a força na direção
do pote, mais o vento da rodada (mostrado no placar
como `V+1`, `V-1` etc.). Ficha que pousa no pote
vale +50 e fica lá; curto ou longo, ela para onde
caiu e o próximo arremesso dela vai na direção do
pote. As 3 no pote vencem a rodada: +100 e +20 por
tentativa que sobrar. Tentativas acabadas sem as 3
no pote perdem a rodada.

- Cota de 3 rodadas vencidas em 5, ou 5 em 8;
  bônus de 100 por rodada restante e 10 por
  tentativa restante na última rodada.
- Título: **A** muda o nível (tentativas por rodada
  9/7/5; vento 0 no fácil, -1 a +1 no normal e -2 a
  +2 no difícil; pote mais largo no fácil), **B**
  muda a cota (3/5), **H** mostra a ajuda.
- Teclado: **O/P** ajusta a força, **A/Z** troca a
  ficha (no original digitava-se o número dela),
  **M** arremessa. A tecla **Q** é inerte no teclado
  (é o "baixo" do joystick 1).
- Joystick 1: esquerda/direita ajusta a força,
  cima/baixo troca a ficha, fogo arremessa.
- Quem começa a partida escolhe o controle
  (ENTER/M = teclado; fogo ou direção do joystick
  = joystick). Não misture os dois no meio do jogo.
- **ESPAÇO** pausa (ENTER volta, **R** recomeça, **T**
  volta ao título).

## Versões e fitas

Três versões, cada uma com a fita principal (modo de
jogo, `TLOAD`) e a reserva BASIC (`LOAD` + `RUN`): 6
builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida (céu azul, mesa verde, pote amarelo, fichas vermelha/amarela/verde) | `tiddlywink.wav/.cas` | `tiddlywink-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `tiddlywink-mono.wav/.cas` | `tiddlywink-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos) | `tiddlywink-sg6.wav/.cas` | `tiddlywink-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $2C1E, CG6-BASIC $2DFC, RG6
$2C66, RG6-BASIC $2E44, SG6 $2C97, SG6-BASIC
$2E75.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura de
texto com blocos célula a célula — por isso o placar
e as mensagens também são desenhados em blocos, a
cor é por byte e as fichas aparecem como discos
sólidos, sem o número (a ficha escolhida é a da
seta e a da mensagem).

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
teclado, força com O/P, troca de ficha com A/Z,
arremesso calculado pousando no pote (+50), piloto
que lê ficha/pote/vento e vence rodadas até fechar
a cota de 3, derrota no difícil errando de propósito
até zerar as rodadas, pausa/recomeçar/título, cota
5 e joystick (inclusive o "baixo" em Q e rodada
vencida pelo joystick). Tudo verde: CG6 72/72, RG6
73/73 (checagem extra de preto sobre branco), SG6
72/72. Os 6 previews PNG (`preview`, `preview-mono`,
`preview-sg6` e os três de título) saem desse smoke
e foram conferidos visualmente.

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/tiddlywink.c` — fonte C original (z88dk
  +mc1000), modo de jogo, IRQ própria, teclado direto
  da matriz AY (reg7 reescrito), desenho incremental
  sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
