# Number Tumbler — ZX 81 para MC-1000 (sequência 210)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The
Shroud**. Não foi confirmada edição ZX81/TS1000 desse
título nas buscas: é conto dos Grimm, sem jogo ZX81
localizado com esse nome.

Substituto: **Number Tumbler**, de Mark Burke, type-in
para o ZX81 em *ZX Computing*, abril/maio de 1983,
p. 108. A descrição pública da revista é só o trocadilho
"your number's up" (seu número chegou). O slug
`number-tumbler` estava livre no catálogo, no
repositório e nas sequências (conferido antes de
fixar); a pasta reservada `the-shroud/` foi renomeada
para `number-tumbler/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir do título e
da descrição pública, com as adaptações declaradas
abaixo. Textos em pt-BR sem acentos.

## Como jogar

Dígitos caem girando por 12 calhas. O placar mostra o
número-alvo de 3 dígitos e, depois do sinal de maior,
o dígito pedido da vez — ele cai em placa vermelha
(na SG6, em blocos vermelhos) e só um dígito certo cai
por vez. Mova o balde para apanhar os dígitos na ordem
e montar o número: dígito certo vale 50, número
completo vale mais 150. Dígito errado apanhado tira 30
pontos e atordoa o balde por instantes; dígito certo
que chega ao chão custa uma vida (3 no total). O fogo
vira o balde de boca para baixo por instantes e deixa
os dígitos passarem — serve para não apanhar o errado
que vem na mesma calha.

- Cota de 6 ou 10 números; bônus de 100 por vida
  restante mais o tempo restante ao fechar a cota.
- Título: **A** muda o nível (queda, ritmo de
  surgimento e tempo: fácil 150s, normal 120s, difícil
  90s), **B** muda a cota (6/10), **H** mostra a ajuda.
- Teclado: **O/P** move o balde, **M** vira o balde. A
  tecla **Q** é inerte no teclado (é o "baixo" do
  joystick 1).
- Joystick 1: esquerda/direita move o balde, fogo vira
  o balde.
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
| CG6 colorida (fundo verde, calhas azuis, balde amarelo, dígito certo vermelho) | `number-tumbler.wav/.cas` | `number-tumbler-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `number-tumbler-mono.wav/.cas` | `number-tumbler-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos, dígitos 3x3 em blocos sobre fundo preto) | `number-tumbler-sg6.wav/.cas` | `number-tumbler-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $3091, CG6-BASIC $326F, RG6 $30B0,
RG6-BASIC $328E, SG6 $3010, SG6-BASIC $31EE.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura de
texto com blocos célula a célula — por isso o placar
e as mensagens também são desenhados em blocos, e os
dígitos caindo usam fonte própria de blocos 3x3.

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
teclado, balde andando para os lados, virar e
desvirar o balde com o fogo, piloto que apanha dígito
errado (protegendo o certo), apanha o certo, completa
números até fechar a cota de 6, derrota no difícil
com o dígito certo caindo no chão até zerar as vidas,
pausa/recomeçar/título, cota 10 e joystick (inclusive
o "baixo" em Q registrado e o dígito certo apanhado
pelo joystick). Tudo verde: CG6 72/72, RG6 73/73
(checagem extra de preto sobre branco), SG6 72/72.
Os 6 previews PNG (`preview`, `preview-mono`,
`preview-sg6` e os três de título) saem desse smoke;
os previews foram conferidos visualmente (dígito certo
em vermelho, alvo e pedido no placar; na SG6 os
dígitos são blocos 3x3 sobre fundo preto).

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/number-tumbler.c` — fonte C original (z88dk
  +mc1000), modo de jogo, IRQ própria, teclado direto
  da matriz AY (reg7 reescrito), desenho incremental
  sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
