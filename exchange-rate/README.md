# Exchange Rate — ZX 81 para MC-1000 (sequência 205)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **Gambling
Hansel**. Não foi confirmada edição ZX81/TS1000
distinta desse título nas buscas: é conto dos Grimm,
sem jogo ZX81 localizado com esse nome.

Substituto: **Exchange Rate**, de David Cockburn,
type-in para o ZX81 de 1K em *Sinclair Programs*,
setembro de 1983, p. 54 (seção ZX-81 da revista;
descrição pública conferida na edição
digitalizada). O slug `exchange-rate` estava livre
no catálogo, no repositório e nas sequências
(conferido antes de fixar e de novo antes de
escrever); a pasta reservada `gambling-hansel/` foi
renomeada para `exchange-rate/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir da
descrição pública, com as adaptações declaradas
abaixo. Textos em pt-BR sem acentos.

## Como jogar

A especulação entre libra e dólar foi proibida, mas
você tem 20 dias para lucrar: começa com 1000
libras e a cotação em 150 centavos por libra. A
cada dia, ajuste o valor com sinal e faça um
câmbio: valor positivo converte libras em dólares,
valor negativo adquire libras pagando em dólares
(como no original). Converter mais do que você tem
prende: perde uma vida (3 no total) e paga multa
de 100 libras. No fim da cota, ficar com mais de
30 dólares também prende — venda antes.

Adaptações declaradas: cota de 20 ou 30 dias, boato
do jornal com a tendência de amanhã (libra cai:
compre dólar; libra sobe: venda), gráfico da
cotação, relógio por dia (o dia passa sem câmbio se
acabar), fiscalização de 7 em 7 dias com o mesmo
limite de dólares e bônus de vitória de 500 + 100
por vida restante. O placar é o lucro (libras mais
dólares convertidos, menos as 1000 iniciais) mais
o bônus.

- Título: **A** muda o nível (oscilação da cotação,
  limite de dólares na fiscalização e relógio do
  dia: fácil/normal/difícil), **B** muda a cota
  (20/30 dias), **H** mostra a ajuda.
- Teclado: **O/P** ajusta o valor de 10 em 10,
  **A/Z** de 100 em 100, **M** faz o câmbio. A
  tecla **Q** é inerte no teclado (é o "baixo" do
  joystick 1).
- Joystick 1: lados e cima/baixo ajustam o valor,
  fogo faz o câmbio.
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
| CG6 colorida (fundo verde-dinheiro, banco e gráfico azuis, cédulas amarelas, fiscal vermelho) | `exchange-rate.wav/.cas` | `exchange-rate-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `exchange-rate-mono.wav/.cas` | `exchange-rate-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos) | `exchange-rate-sg6.wav/.cas` | `exchange-rate-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $2F08, CG6-BASIC $30E6, RG6
$2F2B, RG6-BASIC $3109, SG6 $2EA4, SG6-BASIC $3082.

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
versões: opções de nível/cota, ajuda, Q inerte no
teclado, valor de 10 em 10 e de 100 em 100, compra
forçada de 300 libras, piloto que especula pelo
boato até fechar a cota de 20 dias respeitando a
fiscalização e o limite final de dólares, prisão
vendendo o que não tem até zerar as vidas no
difícil, pausa/recomeçar/título, cota de 30 dias e
joystick (inclusive o "baixo" em Q ajustando o
valor). Tudo verde: CG6 71/71, RG6 72/72 (checagem
extra de preto sobre branco), SG6 71/71. Os 6
previews PNG (`preview`, `preview-mono`,
`preview-sg6` e os três de título) saem desse smoke
e foram conferidos visualmente.

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/exchange-rate.c` — fonte C original (z88dk
  +mc1000), modo de jogo, IRQ própria, teclado direto
  da matriz AY (reg7 reescrito), desenho incremental
  sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
