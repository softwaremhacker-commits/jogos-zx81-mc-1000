# High Powers — ZX 81 para MC-1000 (sequência 209)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The Spirit
in the Glass Bottle**. Não foi confirmada edição
ZX81/TS1000 distinta desse título nas buscas: é conto
dos Grimm (KHM 99), sem jogo ZX81 localizado com esse
nome.

Substituto: **High Powers**, de J Stephenson, type-in
para o ZX81 16K em *Sinclair Programs*, maio de 1983,
p. 49 (seção ZX-81 da revista). A descrição pública da
revista: utilitário que eleva N à potência P com
resultado exato até o último dígito, sem o limite dos
oito algarismos significativos do ponto flutuante;
cada dígito do resultado fica num array em ordem
inversa e o vai-um faz a conta. O slug `high-powers`
estava livre no catálogo, no repositório e nas
sequências (conferido antes de fixar e de novo antes
de escrever); a pasta reservada
`the-spirit-in-the-glass-bottle/` foi renomeada para
`high-powers/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir do título e
da descrição pública, com as adaptações declaradas
abaixo. Textos em pt-BR sem acentos.

## Como jogar

O utilitário vira jogo: a potência exata é calculada
pelo mesmo método descrito (array de dígitos em ordem
inversa com vai-um) e você digita o resultado dígito
a dígito, **da unidade para cima**, num teclado de
dígitos 5×2 (0–4 em cima, 5–9 embaixo). A tela mostra
`N POT P = ?` e os espaços do resultado, que vão se
preenchendo da direita para a esquerda. Dígito certo
vale 10; potência completa vale 100 mais o tempo
restante. Dígito errado custa 10 segundos; três erros
na mesma potência, ou o tempo zerado, custam uma vida
(3 no total).

- Cota de 6 ou 10 potências; bônus de 100 por vida
  restante ao fechar a cota.
- Título: **A** muda o nível (base, expoente e tempo:
  fácil base 2–9, expoente 2–3, 90s; normal base 3–15,
  expoente 2–4, 60s; difícil base 7–25, expoente 3–5,
  45s), **B** muda a cota (6/10), **H** mostra a ajuda.
- Teclado: **O/P** move o cursor para os lados,
  **A/Z** sobe e desce entre as fileiras do teclado de
  dígitos, **M** escolhe o dígito. A tecla **Q** é
  inerte no teclado (é o "baixo" do joystick 1).
- Joystick 1: direções movem o cursor, fogo escolhe o
  dígito.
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
| CG6 colorida (fundo verde, equação vermelha, teclas azuis com dígito amarelo) | `high-powers.wav/.cas` | `high-powers-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `high-powers-mono.wav/.cas` | `high-powers-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos, fundo preto e dígito amarelo) | `high-powers-sg6.wav/.cas` | `high-powers-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $2B1B, CG6-BASIC $2CF9, RG6
$2B3E, RG6-BASIC $2D1C, SG6 $2BDD, SG6-BASIC $2DBB.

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
versões: opções de nível/cota, ajuda, base/expoente do
nível, potência exata conferida dígito a dígito contra
N^P, Q inerte no teclado, cursor nas quatro direções,
dígito errado custando tempo, piloto que digita as
potências da unidade até fechar a cota de 6, erro no
difícil, derrota sem tempo até zerar as vidas,
pausa/recomeçar/título, cota 10 e joystick (inclusive
o "baixo" em Q movendo o cursor). Tudo verde: CG6
72/72, RG6 73/73 (checagem extra de preto sobre
branco), SG6 72/72. Os 6 previews PNG (`preview`,
`preview-mono`, `preview-sg6` e os três de título)
saem desse smoke e foram conferidos visualmente.

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/high-powers.c` — fonte C original (z88dk
  +mc1000), modo de jogo, IRQ própria, teclado direto
  da matriz AY (reg7 reescrito), desenho incremental
  sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
