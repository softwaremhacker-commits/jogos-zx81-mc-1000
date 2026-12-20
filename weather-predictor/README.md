# Weather Predictor — ZX 81 para MC-1000 (sequência 218)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The
Grave-Mound**. Não foi confirmada edição
ZX81/TS1000 desse título nas buscas: é o conto
dos Grimm, sem jogo ZX81 localizado com esse nome.

Substituto: **Weather Predictor**, de Wayne
Phipps (Narborough, Leicester), type-in para o
ZX81 de 1K em *Sinclair Programs*, outubro de
1984, p. 21 (seção ZX-81, "3 into 1K"). Pela
descrição da revista, depois de informar o tempo
do dia, o vento e a umidade, o programa dá a
previsão do dia seguinte — sol, nublado, chuva
ou neve —, que o autor dizia tão confiável
quanto a da televisão. O slug `weather-predictor`
estava livre no catálogo, no repositório e nas
sequências (conferido antes de fixar, incluindo
a variante sem hífen e a fonte
revista+edição+página); a pasta reservada
`the-grave-mound/` foi renomeada para
`weather-predictor/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir da
descrição pública, com a adaptação declarada
abaixo. Textos em pt-BR sem acentos.

## Como jogar

Adaptação declarada: o utilitário vira jogo de
previsão. A cada dia a tela mostra o tempo de
hoje (com seu valor: sol 0, nublado 3, chuva 6,
neve 9), o vento (1 a 10, com a bandeira) e a
umidade (0 a 9, com a barra). Some os três: até
7 é sol amanhã, 8 a 13 nublado, 14 a 20 chuva e
21 ou mais neve. Leve o cursor ao cartão certo e
confirme antes de o tempo acabar (30/20/12
segundos conforme o nível). Acerto vale 100 e
bônus do tempo restante, até 50; previsão vizinha
na escala (sol–nublado–chuva–neve) vale 30, mas
não conta na cota; erro longe desconta 50 e custa
uma vida (3 no total), e deixar o tempo acabar
também custa uma vida. No retorno, o céu mostra
o tempo que veio.

- Cota de 8 ou 12 acertos; bônus de 100 por vida
  restante ao cumprir a cota.
- Título: **A** muda o nível (tempo da previsão:
  fácil, normal, difícil), **B** muda a cota
  (8/12), **H** mostra a ajuda com a tabela das
  faixas.
- Teclado: **O/P/A/Z** move o cursor entre os 4
  cartões, **M** confirma a previsão. A tecla
  **Q** é inerte no teclado (é o "baixo" do
  joystick 1).
- Joystick 1: direção move o cursor, fogo confirma.
- Quem começa a partida escolhe o controle
  (ENTER/M = teclado; fogo ou direção do joystick
  = joystick). Não misture os dois no meio do jogo.
- **ESPAÇO** pausa (ENTER volta, **R** recomeça,
  **T** volta ao título).

## Versões e fitas

Três versões, cada uma com a fita principal (modo
de jogo, `TLOAD`) e a reserva BASIC (`LOAD` +
`RUN`): 6 builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida (fundo azul, céu e cartões verdes, nuvem azul, sol e textos amarelos, cursor e raios vermelhos) | `weather-predictor.wav/.cas` | `weather-predictor-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `weather-predictor-mono.wav/.cas` | `weather-predictor-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos; cartões verdes com ícone e rótulo em fundo limpo pela cor por byte) | `weather-predictor-sg6.wav/.cas` | `weather-predictor-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem
em 16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $2E65, CG6-BASIC $3043, RG6
$2E85, RG6-BASIC $3063, SG6 $3174, SG6-BASIC
$3352.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura
de texto com blocos célula a célula — por isso o
placar e as mensagens também são desenhados em
blocos e a cor é por byte (o ícone pode tingir-se
da cor vizinha no mesmo byte).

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
inerte no teclado, cursor para a direita, para
baixo, para cima e para a esquerda, confirmar com
M, piloto que soma hoje+vento+umidade, leva o
cursor ao cartão da faixa e acerta até cumprir a
cota de 8 e vencer, tempo esgotado no difícil
tirando vida, erros longe zerando as vidas,
pausa/recomeçar/título, cota 12 e joystick
(inclusive o "baixo" em Q e cota completa pelo
joystick). Tudo verde: CG6 66/66, RG6 67/67
(checagem extra de preto sobre branco), SG6
66/66. Os 6 previews PNG (`preview`,
`preview-mono`, `preview-sg6` e os três de título)
saem desse smoke e foram conferidos visualmente.

O que o smoke **não** prova: carregamento da
fita, cores exatas, ritmo e leitura do
teclado/joystick no MAME4droid real são teste de
Marcelo. A versão SG6 não tem teste em hardware e
o EMU1000 não renderiza SG6.

## Arquivos

- `src/weather-predictor.c` — fonte C original
  (z88dk +mc1000), modo de jogo, IRQ própria,
  teclado direto da matriz AY (reg7 reescrito),
  desenho incremental sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
