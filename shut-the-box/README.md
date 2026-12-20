# Shut the Box — ZX81 → CCE MC-1000

Sequência 125 do conjunto ZX 81 - MC 1000.

Preparado por Marcelo Coelho Silva.

## Confirmação

Edição ZX81 confirmada com o nome britânico do mesmo jogo de pub:
**Close the box**, da **Dunrobin Software** (John Williamson), na fita
*Nim/Close the box* resenhada na *Sinclair User* 8 (novembro de 1982 —
"a kind of computer dice-rolling game", £3.95) e listada no índice MIA
do zx81stuff (entrada 119, Dunrobin Software, *Nim/Close the box*).
O catálogo Timex/Sinclair Computers também registra *Brainteasers*
(Dunrobin Software, TS1000 16K) com "the old English pub game
'close the box'". O slug `shut-the-box` estava ausente do
`CATALOGO-ZX81.md` (só consta Space Shuttle) e do repo do conjunto.

Recriação original das regras públicas clássicas, em C com z88dk
`+mc1000`: sem ROM, código ou arte copiados. Textos em pt-BR sem
acentos (charset da máquina).

## Como se joga

Você contra 0 a 3 CPUs (1 a 4 jogadores; com 1, é treino solo), em 3
níveis, com caixa de **9 casas** (clássica) ou **12** (opção no
título). Cada jogador joga a sua caixa, refeita na sua vez:

- Role **dois dados** e feche qualquer combinação de casas abertas
  cuja soma seja o total (ex.: total 8 fecha o 8, ou 1+7, 3+5,
  1+3+4). Role de novo e repita.
- Com **7, 8 e 9 fechadas** (na caixa de 12, 7 a 12), você pode
  rolar **um dado só** — antes de rolar, O/P alterna 1/2 dados.
- Quando **nenhuma combinação** das casas abertas soma o total, a
  vez acaba: seus pontos são a **soma das casas que ficaram
  abertas**. Menor placar vence a rodada.
- Fechar **todas** as casas é "shut the box": 0 pontos e vitória na
  rodada na hora.

Na sua vez, **M** (ou fogo) rola; marque as casas com os **dígitos
1–9** (teclado) ou mova o cursor com **O/P** ou **A/Z** e marque com
**M** (ou fogo). Marcar de novo desmarca; ao atingir a soma, as casas
fecham automaticamente. **D** desiste (teclado).

Níveis da CPU: **1** escolhe uma combinação ao acaso (e às vezes um
dado), **2** fecha preferindo as casas altas e usa um dado com soma
aberta baixa, **3** como o 2 e ainda avalia quantos totais de dados
continuam alcançáveis depois do fechamento.

## Adaptações declaradas

- Fechamento automático ao atingir a soma; marcar casa que passaria
  do total é recusado (sem penalidade).
- Caixa de 12 casas é opção além da clássica de 9; nela, um dado só
  libera com 7 a 12 fechadas, e as casas 10–12 marcam-se pelo cursor
  (os dígitos vão até 9).
- Empate no menor placar: vence quem jogou primeiro na rodada.
- Sem salvar partida; vitórias da sessão ficam no contador interno.

## Controles

Título: **A** jogadores 1–4, **Z** nível 1–3, **3** casas 9/12,
**2** som ligado/desligado, **H** ajuda. **M**/ENTER/espaço começa no
teclado; fogo (ou qualquer direção) do joystick 1 começa no joystick.
Quem começa escolhe: não misture teclado e joystick na mesma partida.
No joystick, Q é o baixo (mesma linha da matriz), por isso Q não é
tecla de jogo — no joystick, direções movem o cursor (antes de rolar,
esquerda/direita alterna 1/2 dados quando pode) e o fogo rola/marca.

Jogo: **M** rola e marca a casa do cursor, **O/P/A/Z** movem o
cursor, **dígitos 1–9** marcam direto (teclado), **D** desiste
(teclado). **:** pausa no teclado (**:** volta, **T** título);
esquerda+direita pausa e volta no joystick. No fim da rodada, **M**
(ou fogo) começa outra e **T** volta ao título (teclado).

Modo de jogo do MC-1000, IRQ própria de ticks, teclado lido direto da
matriz pelo AY-3-8910 com o registrador 7 reescrito a cada varredura,
desenho incremental (só casas e dados que mudam) sem flicker.

## Versões e fitas

Três versões, cada uma com a fita principal (gaming, `TLOAD`) e a
reserva BASIC (`LOAD` + `RUN`) — 6 builds, 12 fitas WAV/CAS:

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida (128×192, 4 cores) | `shut-the-box.wav/.cas` | `shut-the-box-basic.wav/.cas` |
| RG6 fiel monocromática (256×192, preto sobre branco) | `shut-the-box-mono.wav/.cas` | `shut-the-box-mono-basic.wav/.cas` |
| SG6 em blocos (64×48 elementos, tela toda em blocos) | `shut-the-box-sg6.wav/.cas` | `shut-the-box-sg6-basic.wav/.cas` |

Na CG6, casa aberta é amarela com número verde, marcada é vermelha e
fechada é azul; na RG6, casas são placas brancas de contorno preto
(marcada inverte para preto) sobre fundo branco; na SG6, casas, dados
e placar são desenhados em blocos. Na SG6 o A/S do MC-1000 é global
(porta $80): não há mistura de texto com blocos célula a célula.

Para carregar: copie o `.wav` para a pasta `roms` ao lado do
`mc1000.zip`, ligue a máquina até o prompt do BASIC, monte e rebobine a
fita (Gerenciador de Arquivos → Cassette), digite `TLOAD` e aperte Play
no Controle da Fita — a tela fica parada enquanto a máquina escuta,
isso é esperado. Reserva: monte a fita `-basic`, digite `LOAD`, Play,
depois `RUN` (rebobine antes de tentar de novo).

Previews: `preview.png`, `preview-mono.png`, `preview-sg6.png`
(caixa e dados) e `preview-title.png`, `preview-title-mono.png`,
`preview-title-sg6.png` (título), conferidos visualmente — a mono é
preta sobre branco.

## Construção e teste

`./build.sh` recompila os 6 builds com o z88dk local do projeto do
Freeway (ou o do PATH) e confere `BSS_END < $4000` (16 KB) em todos:

- `shut-the-box.bin` 11000 bytes, BSS_END=$2BF8
- `shut-the-box-basic.bin` 10753 bytes, BSS_END=$2DD6
- `shut-the-box-mono.bin` 11174 bytes, BSS_END=$2CA6
- `shut-the-box-mono-basic.bin` 10927 bytes, BSS_END=$2E84
- `shut-the-box-sg6.bin` 11527 bytes, BSS_END=$2E07
- `shut-the-box-sg6-basic.bin` 11280 bytes, BSS_END=$2FE5

Smoke test Z80 sem pokes (só leitura de variáveis), mesmo roteiro nas 3
versões: `tests/smoke_z80.py <binário>` com o Python do venv
`~/workspace/zacman-smoke-venv`. Resultado: **38/38 verificações em cada
versão** (CG6, RG6 mono e SG6). O roteiro cobre opções A/Z/3/2, ajuda,
pausa, caixa inicial (1–9 abertas, soma 45) e rodadas completas contra
a CPU em que cada rolagem humana confere, contra um modelo
independente das regras em Python: dados de 1 a 6, total igual à soma
dos dados, casas fechadas somando exatamente o total, fim da vez
quando não há combinação, pontos iguais à soma das casas abertas
restantes, um dado liberado com 7–9 fechadas e marcação de casa
fechada recusada; depois placar da CPU, menor placar vencendo a
rodada, desistência, nova rodada e joystick (fogo rola e fecha a
soma pelo cursor Q, esquerda+direita pausa), sem violação do
registrador 7 do AY.

O que o smoke **não** prova: carga de fita, cores exatas, ritmo e
teclado/joystick no MAME4droid e no hardware real são teste de
Marcelo. A versão SG6 não tem teste em hardware e o EMU1000 não
renderiza SG6.
