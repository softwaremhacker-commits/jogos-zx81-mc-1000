# MANIC MINER — Sinclair ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 45 do conjunto **ZX 81 - MC 1000**. Recriação original,
escrita do zero em C (z88dk, alvo `+mc1000`), a partir de
descrições públicas do jogo. Nenhuma ROM foi baixada e nenhum
código, desenho, layout de caverna ou som do original foi copiado.

## Troca declarada: Asteroids Deluxe → Manic Miner

A sequência 45 pedia *Asteroids Deluxe*, mas **nenhuma edição
ZX81 dele se confirmou** nas descrições públicas consultadas:
as edições confirmadas são o arcade de 1981 e as conversões
para Atari ST, Atari 7800 e BBC Micro. Como *Asteroids*
(Silversoft), *QS Asteroids* e *Planetoids* já foram
convertidos neste conjunto, no lugar entra **Manic Miner**,
clássico com edição ZX81 confirmada e ainda não convertido
(conferido na lista do repositório, 176 jogos, e sem repetir
os demais da sequência 45 — Battlezone, Black Widow e
Gravitar): a conversão de Aleš Martiník para o ZX81 de 16K,
em pseudo-hi-res monocromático e sem som, com **11 das 20
cavernas** originais (9 telas ficaram de fora), conforme
descrições públicas (Spectrum Computing/ZXDB e estudo sobre
homebrew tchecoslovaco dos anos 1980).

Regras das descrições públicas: em cada caverna de tela única,
coletar todos os **itens piscantes** antes que o **ar** acabe;
só então o **portal** pisca e pode ser atravessado para a
próxima caverna, com bônus pelo ar restante. O mineiro anda
para esquerda/direita e **pula**, sem atacar; **guardiões**
patrulham caminhos fixos horizontais e verticais; plantas
venenosas/espinhos, **chão que desaba**, **esteiras** e
**queda de altura demais** tiram uma vida e reiniciam a
caverna com os itens de volta. Item vale **100**, são **3
vidas**, vida extra a cada **10000** pontos; ao fim das
cavernas o jogo recomeça da primeira.

## O jogo

Grade própria de **20×16 casas** e **11 cavernas**, como a
edição ZX81, com layouts próprios: a 1ª desenhada à mão e as
demais geradas com semente por caverna a partir de segmentos
ligados em escada (o mesmo layout a cada morte/reinício da
caverna). **5 itens** por caverna; portal fechado até pegar
todos e piscando quando abre. **1 guardião** na 1ª caverna e
**2** nas demais (um no chão e outro em plataforma ou em
patrulha vertical). Ar inicial de **1470 a 1170 quadros**
conforme a caverna, com barra de ar na tela e bônus de
**ar/5** ao sair pelo portal. Queda fatal acima de **36
pixels**; tocar guardião ou espinho, ou ficar sem ar, tira
uma vida e reinicia a caverna. Placar, vidas, recorde,
caverna e itens restantes no cabeçalho.

## Controles

Quem começa escolhe o controle, e não se mistura no meio da
partida (o joystick 1 divide linhas com o teclado; **Q é o
baixo do joystick 1**, sem uso neste jogo):

- **Título:** `H` ajuda; `M`, espaço ou ENTER começa pelo
  **teclado**; o **fogo do joystick** começa pelo joystick.
- **Teclado:** `O`/`P` anda para esquerda/direita (também
  `5`/`8`), `M` ou espaço pula.
- **Joystick 1:** esquerda/direita anda, fogo pula.
- **T** abandona para o título.

## Versões e fitas

Três versões do mesmo fonte, cada uma com a fita principal
(modo de jogo, `TLOAD`) e a alternativa BASIC (`LOAD` + `RUN`),
em WAV e CAS gerados com `-Cz--fast`:

| Versão | Modo de vídeo | Fitas |
|---|---|---|
| Colorida | CG6 128×192, 4 cores (CSS=0, porta $80=$98) | `manic-miner.wav/.cas`, `manic-miner-basic.wav/.cas` |
| Fiel monocromática | RG6/HGR 256×192 (porta $80=$9E) | `manic-miner-mono*.wav/.cas` |
| Blocos | SG6 64×48 elementos (porta $80=$60) | `manic-miner-sg6*.wav/.cas` |

Na versão SG6 a tela é toda de blocos (o pino A/S é global na
porta $80, sem misturar texto com blocos): placar e rodapé
são desenhados em letras de bloco e cada casa tem 2×2
elementos amostrados do desenho 6×6. **O EMU1000 não
renderiza SG6**; essa versão foi conferida no harness próprio
do smoke test, pelo datasheet do MC6847.

Para carregar: copie o WAV para a pasta das ROMs, inicie a
máquina até o prompt do BASIC, monte e rebobine a fita, digite
`TLOAD` e dê Play; ou monte a fita `-basic`, digite `LOAD`, dê
Play e depois `RUN`.

## Tamanhos (limite duro de 16 KB)

| Binário | Bytes | BSS_END |
|---|---|---|
| `manic-miner.bin` | 14218 | $388A |
| `manic-miner-basic.bin` | 13971 | $3A68 |
| `manic-miner-mono.bin` | 14276 | $38C4 |
| `manic-miner-mono-basic.bin` | 14029 | $3AB5 |
| `manic-miner-sg6.bin` | 13793 | $36E1 |
| `manic-miner-sg6-basic.bin` | 13546 | $38BF |

BSS abaixo de $4000 nos seis builds, conferido pelo `build.sh`.

## Adaptações e limites

- **Layouts próprios**: nenhuma caverna copia o desenho das
  telas originais; a 1ª é uma caverna de estreia mais simples
  (itens no chão, guardião em plataforma) e as demais são
  geradas por segmentos em escada com itens, espinhos, chão
  que desaba, esteira e portal em posições derivadas da
  semente da caverna.
- **Plataformas de sentido único**: pousa por cima e
  atravessa por baixo, em vez da solidez total do original.
- **Mecanismos especiais de telas específicas** do original
  (interruptores, viga solar, robôs que caem etc.) não foram
  recriados; ficaram as regras centrais confirmadas — itens,
  portal, ar, guardiões, espinhos, desabamento, esteiras e
  queda fatal.
- Ar, bônus (ar/5), altura fatal (36 pixels) e teto de placar
  (60000) são valores próprios desta conversão; item (100),
  3 vidas e vida extra a cada 10000 seguem as descrições
  públicas.
- Desenhos, fonte, sons e textos são próprios desta conversão.
- Modo de jogo do MC-1000 na fita principal: página de
  variáveis reinicializada, placar espelhado nas variáveis do
  modo, IRQ da ROM não encadeada e tick próprio de 368 Hz;
  matriz do teclado lida direto pelo AY-3-8910, com o
  registrador 7 reescrito a cada varredura; desenho
  incremental (só as casas que mudam; o desenho inicial da
  caverna redesenha a grade).
- As fitas usam `-Cz--fast`, pensado para emulador; em
  hardware real pode ser preciso regerar sem o `--fast`.

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 com a
matriz de teclado simulada, o mesmo roteiro nas três versões,
jogando de verdade e sem pokes: título, ajuda, início pelo
teclado com 3 vidas, caverna 1, 5 itens e portal fechado,
guardião patrulhando, ar diminuindo, andar `O`/`P`, pular com
`M` e pousar, um piloto (só observa variáveis e aperta teclas
na matriz) pegando os 5 itens da caverna 1, abrindo o portal
e saindo para a caverna 2 (5 itens, 2 guardiões, portal
fechado), em máquina fresca um piloto suicida perseguindo o
guardião do chão da caverna 2 até acabarem as 3 vidas (fim de
jogo), volta ao título e, em outra máquina fresca, início
pelo fogo do joystick, andar pelas direções do joystick com
`Q` como baixo sem uso e fogo pulando —
**27/27 verificações em cada versão** (CG6, RG6 e SG6), com
previews de título e de jogo gerados do próprio teste e
conferidos visualmente.

O que o smoke **não** prova: carregamento real da fita, cores e
ritmo exatos no MAME4droid/hardware, leitura do joystick físico
e a renderização SG6 fora do harness (o EMU1000 não renderiza
SG6). Isso só o teste na máquina/emulador do usuário confirma.
