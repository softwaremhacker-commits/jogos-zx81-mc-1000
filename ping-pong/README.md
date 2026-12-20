# Ping Pong — ZX 81 para MC-1000 (sequência 205)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The
Juniper Tree**. Não foi confirmada edição
ZX81/TS1000 desse título nas buscas: é conto dos
Grimm, sem jogo ZX81 localizado com esse nome.

Substituto: **Ping Pong**, type-in para o ZX81 em
*Sinclair Programs*, dezembro de 1983, p. 78 (seção
ZX-81 da revista, sumário da edição conferido). O
slug `ping-pong` estava livre no catálogo, no
repositório e nas sequências (conferido antes de
fixar); a pasta reservada `the-juniper-tree/` foi
renomeada para `ping-pong/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir do título
(tênis de mesa), com as adaptações declaradas
abaixo. Textos em pt-BR sem acentos.

## Como jogar

Tênis de mesa contra o CPU: a sua raquete fica à
esquerda e a do CPU à direita, com rede tracejada
no meio. Rebata a bola e faça a cota de pontos
antes de perder as 3 vidas. Ponto vale +100,
rebatida vale +10 e, com a bola perto da raquete,
o fogo arma um smash que acelera a bola rebatida.
Se o CPU marcar, você perde uma vida e 50 pontos.
O saque sai sozinho após a contagem ou na hora, com
o fogo.

- Cota de 5 ou 11 pontos; bônus de 200 ao fechar a
  cota, mais 100 por vida restante.
- Título: **A** muda o nível (velocidade e erro do
  CPU: fácil/normal/difícil), **B** muda a cota
  (5/11), **H** mostra a ajuda.
- Teclado: **A/Z** sobe e desce a raquete, **M**
  smash/saca. A tecla **Q** é inerte no teclado (é o
  "baixo" do joystick 1).
- Joystick 1: cima/baixo move a raquete, fogo
  smash/saca.
- Quem começa a partida escolhe o controle (ENTER/M =
  teclado; fogo ou direção do joystick = joystick).
  Não misture os dois no meio do jogo.
- **ESPAÇO** pausa (ENTER volta, **R** recomeça, **T**
  volta ao título).

## Versões e fitas

Três versões, cada uma com a fita principal (modo de
jogo, `TLOAD`) e a reserva BASIC (`LOAD` + `RUN`): 6
builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida (mesa verde, raquete azul, CPU e bola vermelhos, rede amarela) | `ping-pong.wav/.cas` | `ping-pong-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `ping-pong-mono.wav/.cas` | `ping-pong-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos) | `ping-pong-sg6.wav/.cas` | `ping-pong-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $28A1, CG6-BASIC $2A7F, RG6
$28C6, RG6-BASIC $2AA4, SG6 $29BF, SG6-BASIC $2B9D.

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
versões: opções de nível/cota, ajuda, saque, Q e P
inertes no teclado, raquete sobe/desce, piloto que
acompanha a bola, rebate (com smash) e fecha a cota
de 5, derrota fugindo da bola no difícil até o CPU
zerar as vidas, pausa/recomeçar/título, cota 11 e
joystick (inclusive o "baixo" em Q movendo a
raquete e ponto feito no joystick). Tudo verde: CG6
60/60, RG6 61/61 (checagem extra de preto sobre
branco), SG6 60/60. Os 6 previews PNG (`preview`,
`preview-mono`, `preview-sg6` e os três de título)
saem desse smoke e foram conferidos visualmente.

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/ping-pong.c` — fonte C original (z88dk
  +mc1000), modo de jogo, IRQ própria, teclado direto
  da matriz AY (reg7 reescrito), desenho incremental
  sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
