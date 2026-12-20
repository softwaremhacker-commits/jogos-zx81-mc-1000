# SOKOBAN — Sinclair ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 39 do conjunto **ZX 81 - MC 1000**. Recriação original,
escrita do zero em C (z88dk, alvo `+mc1000`), a partir de
descrições públicas do jogo. Nenhuma ROM foi baixada e nenhum
código, desenho, som ou fase do original foi copiado — as 10
fases são próprias desta conversão.

## Edição ZX81 confirmada

*Sokoban* teve edição ZX81 confirmada em descrições públicas:
**Sokoban RK** (2025, RobertK, ZX81 16K) consta do catálogo
público de software Sinclair, e há ainda **Sokob-One** (2013,
YRS, ZX81 1K). Regras das descrições públicas do Sokoban (o
"zelador do armazém", criado em 1981): o zelador **empurra
todas as caixas para os pontos marcados** no chão; só se
**empurra, nunca se puxa**, e **uma caixa de cada vez** —
parede ou outra caixa atrás bloqueia o empurrão. Caixa
encostada num **canto sem marca fica presa**, e a fase precisa
ser desfeita ou recomeçada. Completa a fase quem deixa
**todas as caixas sobre os pontos** ao mesmo tempo.

## O jogo

**10 fases próprias**, de 8×5 com 1 caixa até 12×9/11×10 com
4 caixas, todas **verificadas solúveis** (solver de empurrões
nas fases 1–9; a fase 10, por plano explícito de 45 empurrões
simulado). O cabeçalho mostra fase, **movimentos** e
**empurrões** (`F1 MOV5 EMP1`); caixa sobre o ponto muda de
cor. Empurrar uma caixa para um canto sem marca mostra o
aviso **CAIXA PRESA!**. Pontos por fase: **1000 − movimentos
− 2×empurrões** (mínimo 100), somados na sessão, com recorde.
Ao completar a fase 10, o armazém fica pronto.

## Controles

Quem começa escolhe o controle, e não se mistura no meio da
partida (o joystick 1 divide linhas com o teclado; **Q é o
baixo do joystick 1**):

- **Título:** `O`/`P` escolhem a **fase inicial** (1–10); `M`,
  espaço ou ENTER começa pelo **teclado**; o **fogo do
  joystick** começa pelo joystick; `H` ajuda.
- **Teclado:** `I`/`A` e `O`/`P` (ou `7`/`6` e `5`/`8`) movem
  o **zelador** (segurar repete), andando contra uma caixa
  ela é **empurrada**; `U` ou `M` **desfaz** o último
  movimento (até 240), `R` **recomeça** a fase, `N` **pula**
  para a fase seguinte.
- **Joystick 1:** direções movem e empurram, **fogo desfaz**,
  **cima+fogo recomeça** a fase.
- **T** abandona para o título.

## Versões e fitas

Três versões do mesmo fonte, cada uma com a fita principal
(modo de jogo, `TLOAD`) e a alternativa BASIC (`LOAD` + `RUN`),
em WAV e CAS gerados com `-Cz--fast`:

| Versão | Modo de vídeo | Fitas |
|---|---|---|
| Colorida | CG6 128×192, 4 cores (CSS=0, porta $80=$98) | `sokoban.wav/.cas`, `sokoban-basic.wav/.cas` |
| Fiel monocromática | RG6/HGR 256×192 (porta $80=$9E) | `sokoban-mono*.wav/.cas` |
| Blocos | SG6 64×48 elementos (porta $80=$60) | `sokoban-sg6*.wav/.cas` |

Na versão SG6 a tela é toda de blocos (o pino A/S é global na
porta $80, sem misturar texto com blocos): painel e cabeçalho
são desenhados em letras de bloco, cada casa tem 4×3 elementos
alinhados ao byte semigráfico (uma cor por byte de 2×3, detalhe
em furo preto). **O EMU1000 não renderiza SG6**; essa versão
foi conferida no harness próprio do smoke test, pelo datasheet
do MC6847.

Para carregar: copie o WAV para a pasta das ROMs, inicie a
máquina até o prompt do BASIC, monte e rebobine a fita, digite
`TLOAD` e dê Play; ou monte a fita `-basic`, digite `LOAD`, dê
Play e depois `RUN`.

## Tamanhos (limite duro de 16 KB)

| Binário | Bytes | BSS_END |
|---|---|---|
| `sokoban.bin` | 12564 | $3214 |
| `sokoban-basic.bin` | 12317 | $33F2 |
| `sokoban-mono.bin` | 12783 | $32EF |
| `sokoban-mono-basic.bin` | 12536 | $34CD |
| `sokoban-sg6.bin` | 11219 | $2CD3 |
| `sokoban-sg6-basic.bin` | 10972 | $2EB1 |

BSS abaixo de $4000 nos seis builds, conferido pelo `build.sh`.

## Adaptações e limites

- **10 fases próprias** dimensionadas para a tela do MC-1000
  nos três modos de vídeo (até 12×10, 1–4 caixas), em vez das
  coleções clássicas de dezenas de fases grandes; nenhuma fase
  original foi copiada. Todas verificadas solúveis antes da
  entrega; duas fases iniciais de desenho foram descartadas
  por se mostrarem insolúveis nessa verificação.
- **Desfazer** de até 240 movimentos (passando disso, o
  histórico mais antigo é descartado), **recomeçar** e **pular**
  fase, aviso de **caixa presa em canto** (só canto; outros
  travamentos, como caixa encostada em parede fora do ponto,
  não são detectados) e pontos por fase — recursos das
  descrições públicas do gênero.
- Sem editor de fases e sem salvar progresso entre sessões;
  o recorde é só da sessão.
- Desenhos, fonte, sons e textos são próprios desta conversão.
- Modo de jogo do MC-1000 na fita principal: página de
  variáveis reinicializada, placar espelhado nas variáveis do
  modo, IRQ da ROM não encadeada e tick próprio de 368 Hz;
  matriz do teclado lida direto pelo AY-3-8910, com o
  registrador 7 reescrito a cada varredura; desenho incremental
  (só as casas que mudam e o cabeçalho).
- As fitas usam `-Cz--fast`, pensado para emulador; em
  hardware real pode ser preciso regerar sem o `--fast`.

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 com a
matriz de teclado simulada, o mesmo roteiro nas três versões,
jogando de verdade e sem pokes: título, escolha de fase com
`O`/`P`, ajuda, início pelo teclado, movimento nos quatro
sentidos, parede que bloqueia sem contar movimento, empurrão,
desfazer devolvendo caixa e zelador, caixa no ponto
completando a fase 1 com os pontos certos, recomeçar, pular
fase, abandono, caixa empurrada para o canto com o aviso de
presa e o desfazer tirando-a de lá, e, em máquina fresca,
início, movimento, empurrão, desfazer pelo fogo e recomeçar
com cima+fogo pelo joystick — **24/24 verificações em cada
versão** (CG6, RG6 e SG6), com previews de título e de jogo
gerados do próprio teste e conferidos visualmente.

O que o smoke **não** prova: carregamento real da fita, cores e
ritmo exatos no MAME4droid/hardware, leitura do joystick físico
e a renderização SG6 fora do harness (o EMU1000 não renderiza
SG6). Isso só o teste na máquina/emulador do usuário confirma.
