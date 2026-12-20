# GALACTIC GUNNER — Sinclair ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 42 do conjunto **ZX 81 - MC 1000**. Recriação original,
escrita do zero em C (z88dk, alvo `+mc1000`), a partir de
descrições públicas do jogo. Nenhuma ROM foi baixada e nenhum
código, desenho ou som do original foi copiado.

## Troca declarada: Time Pilot não é ZX81

O título pedido para esta vaga era *Time Pilot*, mas ele **não
tem edição ZX81 confirmada** nas descrições públicas: as listas
de plataformas trazem o arcade de 1982 (Konami) e portes para
Atari 2600, MSX e ColecoVision — nenhum ZX81. Por isso esta vaga
é de outro clássico ZX81 confirmado e ainda não convertido neste
conjunto (conferido na lista do repositório, sem repetir nenhum
dos 164 anteriores nem os demais da sequência 42):
**Galactic Gunner** (1983, Timex Computer Corporation, ZX81 16K),
que consta dos catálogos públicos de software Sinclair/ZX81.

Regras das descrições públicas: jogo de tiro espacial em que o
jogador **varre a vista da galáxia** e **dispara lasers contra
naves inimigas em movimento**, dentro de um **limite de tempo** e
com **25 tiros**; **cinco níveis de habilidade**; cada nave
destruída vale **10 vezes o nível de habilidade**.

## O jogo

Arena própria de **20×15 casas** com campo de estrelas que deriva
devagar. A **mira** se move pela arena e o **laser** sobe da parte
de baixo da tela até ela: acerta a nave inimiga que estiver na
casa da mira ou nas casas vizinhas da mesma fileira. As naves
atravessam a tela em fileiras e reaparecem do outro lado, em
outra fileira. São **25 tiros** e **999 contagens de tempo**;
acabando um dos dois, a partida termina. Destruída a frota inteira
(**5 naves** na primeira, **6** nas seguintes), vem outra frota,
até acabarem os tiros ou o tempo. No título, as teclas `1`–`5`
escolhem o **nível de habilidade** (`S` gira o nível): nível mais
alto, naves mais rápidas e cada abate valendo mais (10× o nível).
Placar, tiros, tempo, recorde, nível, frota e naves restantes no
cabeçalho.

## Controles

Quem começa escolhe o controle, e não se mistura no meio da
partida (o joystick 1 divide linhas com o teclado; **Q é o
baixo do joystick 1**):

- **Título:** `1`–`5` escolhem o nível, `S` gira o nível, `H`
  ajuda; `M`, espaço ou ENTER começa pelo **teclado**; o **fogo
  do joystick** começa pelo joystick.
- **Teclado:** `O`/`P` mira para esquerda/direita, `I`/`A` mira
  para cima/baixo (também `5`/`6`/`7`/`8`), `M` ou espaço
  dispara o laser.
- **Joystick 1:** direções movem a mira (baixo é `Q`), fogo
  dispara o laser.
- **T** abandona para o título.

## Versões e fitas

Três versões do mesmo fonte, cada uma com a fita principal
(modo de jogo, `TLOAD`) e a alternativa BASIC (`LOAD` + `RUN`),
em WAV e CAS gerados com `-Cz--fast`:

| Versão | Modo de vídeo | Fitas |
|---|---|---|
| Colorida | CG6 128×192, 4 cores (CSS=0, porta $80=$98) | `galactic-gunner.wav/.cas`, `galactic-gunner-basic.wav/.cas` |
| Fiel monocromática | RG6/HGR 256×192 (porta $80=$9E) | `galactic-gunner-mono*.wav/.cas` |
| Blocos | SG6 64×48 elementos (porta $80=$60) | `galactic-gunner-sg6*.wav/.cas` |

Na versão SG6 a tela é toda de blocos (o pino A/S é global na
porta $80, sem misturar texto com blocos): painel e cabeçalho
são desenhados em letras de bloco e cada casa tem 2×2 elementos
alinhados à largura do byte semigráfico (o byte cobre 2×3, por
isso casas vizinhas na vertical dividem a cor do byte e são
redesenhadas para restaurar a sua). **O EMU1000 não renderiza
SG6**; essa versão foi conferida no harness próprio do smoke
test, pelo datasheet do MC6847.

Para carregar: copie o WAV para a pasta das ROMs, inicie a
máquina até o prompt do BASIC, monte e rebobine a fita, digite
`TLOAD` e dê Play; ou monte a fita `-basic`, digite `LOAD`, dê
Play e depois `RUN`.

## Tamanhos (limite duro de 16 KB)

| Binário | Bytes | BSS_END |
|---|---|---|
| `galactic-gunner.bin` | 10994 | $2BF2 |
| `galactic-gunner-basic.bin` | 10747 | $2DD0 |
| `galactic-gunner-mono.bin` | 11037 | $2C1D |
| `galactic-gunner-mono-basic.bin` | 10790 | $2DFB |
| `galactic-gunner-sg6.bin` | 10134 | $2896 |
| `galactic-gunner-sg6-basic.bin` | 9887 | $2A74 |

BSS abaixo de $4000 nos seis builds, conferido pelo `build.sh`.

## Adaptações e limites

- **Arena própria 20×15** com mira móvel casa a casa; as
  descrições públicas não detalham o tamanho da vista nem o
  passo da mira.
- **Limite de tempo próprio de 999 contagens** (a descrição
  pública confirma o limite, sem dar o valor em segundos).
- **Naves em fileiras atravessando a tela**, reaparecendo do
  outro lado em outra fileira; **5 na primeira frota, 6 nas
  seguintes**, mais rápidas conforme o nível de habilidade.
- O laser acerta a nave na **casa da mira ou nas vizinhas da
  mesma fileira** (a nave é larga); frota destruída traz outra,
  até acabarem os 25 tiros ou o tempo — sem vidas, como nas
  descrições.
- Desenhos, fonte, sons e textos são próprios desta conversão.
- Modo de jogo do MC-1000 na fita principal: página de
  variáveis reinicializada, placar espelhado nas variáveis do
  modo, IRQ da ROM não encadeada e tick próprio de 368 Hz;
  matriz do teclado lida direto pelo AY-3-8910, com o
  registrador 7 reescrito a cada varredura; desenho incremental
  (só as casas que mudam, vizinhos verticais no SG6 e o
  cabeçalho).
- As fitas usam `-Cz--fast`, pensado para emulador; em
  hardware real pode ser preciso regerar sem o `--fast`.

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 com a
matriz de teclado simulada, o mesmo roteiro nas três versões,
jogando de verdade e sem pokes: título com nível 2 padrão,
tecla `3` escolhendo o nível 3, `S` girando para 4, tecla `1`
voltando ao nível 1, ajuda, início pelo teclado com 25 tiros,
tempo e 5 naves, laser acertando a nave da fileira da mira
(+10 no nível 1, 24 tiros), mira `O`/`P`/`I`/`A`, um piloto (só
observa variáveis e aperta teclas na matriz) destruindo a frota
inteira (50 pontos, 5 abates), frota nova com 6 naves, tiros
até acabar os 25 (fim de jogo por falta de tiros), volta ao
título e, em máquina fresca, início pelo fogo do joystick,
naves se movendo, mira pelas direções do joystick com `Q` como
baixo e fogo disparando o laser —
**27/27 verificações em cada versão** (CG6, RG6 e SG6), com
previews de título e de jogo gerados do próprio teste e
conferidos visualmente.

O que o smoke **não** prova: carregamento real da fita, cores e
ritmo exatos no MAME4droid/hardware, leitura do joystick físico
e a renderização SG6 fora do harness (o EMU1000 não renderiza
SG6). O fim de jogo por falta de tempo está implementado mas
não foi exercitado pelo roteiro. Isso só o teste na
máquina/emulador do usuário confirma.
