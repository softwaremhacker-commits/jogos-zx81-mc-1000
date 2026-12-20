# GHOSTBUSTERS — Sinclair ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 49 do conjunto **ZX 81 - MC 1000**. Recriação original,
escrita do zero em C (z88dk, alvo `+mc1000`), a partir de
descrições públicas do jogo. Nenhuma ROM foi baixada e nenhum
código, desenho ou som do original foi copiado.

## Confirmação da edição ZX81 (sem troca)

**Ghostbusters teve edição ZX81 confirmada** nas descrições
públicas consultadas, sem necessidade de troca: é a edição de
**YRS, de 2019, em 1K hires**, só com a **parte de capturar o
fantasma** do jogo original da Activision (1984 — na época sem
edição ZX81; as plataformas originais confirmadas são Commodore
64, ZX Spectrum 48K e outras). A descrição pública da edição
ZX81 diz, em resumo: você está no local do fantasma junto com
outro caçador; o caçador da **esquerda anda para a direita com
P**, o da **direita anda para a esquerda com O**; o **fogo (Z)**
liga os **feixes de energia**; feche o cerco no fantasma e
aperte fogo de novo para o **feixe de captura**; capturar rende
os **pontos restantes**, que caem com o tempo — zerados, não há
pontos e o **fantasma acelera**; perde-se uma vida se não
capturar ou se os **feixes se tocarem** (mantenha ao menos meia
casa entre eles); o fantasma não atravessa o feixe, mas mover o
feixe sobre ele dá chance de ele **escapar** do cerco. O slug
`ghostbusters` estava livre nos slugs do repositório e na pasta
da sequência 49 (sem repetir Beach Head, Raid over Moscow e
Impossible Mission).

## O jogo

Na fachada de um prédio à noite, o fantasma flutua entre os dois
caçadores. Feche o cerco andando para dentro, ligue os feixes,
continue fechando sem cruzar os feixes e arme a **armadilha**
com o fogo de novo, com o fantasma entre os feixes e o cerco
fechado o bastante. Capturar rende **100 + os pontos restantes**
(começam em 500 e caem com o tempo; zerados, o fantasma acelera
e, se passar tempo demais, ele foge e custa uma vida). Armar a
armadilha longe demais deixa o fantasma **escapar** (os feixes
desligam, os pontos restantes caem pela metade e ele acelera por
um tempo); mover o feixe sobre o fantasma também pode fazê-lo
escapar. **Cruzar os feixes custa uma vida**, como não capturar.
São **3 vidas** e **5 capturas vencem a noite** (Zuul vencido),
cada fantasma um pouco mais rápido e valendo menos pontos de
partida. O **nível é ajustável no título** (tecla `A`, 1 a 3;
nível maior começa com menos pontos restantes).

## Controles

Quem começa escolhe o controle, e não se mistura no meio da
partida (o joystick 1 divide linhas com o teclado; **Q é o
baixo do joystick 1**):

- **Título:** `H` ajuda; `A` muda o nível (1–3); `M`, espaço
  ou ENTER começa pelo **teclado**; o **fogo do joystick**
  começa pelo joystick.
- **Teclado:** `P` move o caçador da esquerda para a direita e
  `O` move o da direita para a esquerda (como no ZX81, fechando
  o cerco); `A`/`S` ajustam o da esquerda e `K`/`L` o da
  direita; `M`, espaço ou `Z` é o **fogo** (liga os feixes e,
  de novo, arma a armadilha).
- **Joystick 1:** direita **fecha** o cerco (os dois andam para
  dentro), esquerda **abre**, cima/baixo **deslocam o par**
  (baixo é a linha do `Q`); fogo liga os feixes e arma a
  armadilha.
- **T** abandona para o título.

## Versões e fitas

Três versões do mesmo fonte, cada uma com a fita principal
(modo de jogo, `TLOAD`) e a alternativa BASIC (`LOAD` + `RUN`),
em WAV e CAS gerados com `-Cz--fast`:

| Versão | Modo de vídeo | Fitas |
|---|---|---|
| Colorida | CG6 128×192, 4 cores (CSS=0, porta $80=$98) | `ghostbusters.wav/.cas`, `ghostbusters-basic.wav/.cas` |
| Fiel monocromática | RG6/HGR 256×192 (porta $80=$9E) | `ghostbusters-mono*.wav/.cas` |
| Blocos | SG6 64×48 elementos (porta $80=$60) | `ghostbusters-sg6*.wav/.cas` |

Na versão CG6 a noite é azul, o fantasma é verde, os feixes são
vermelhos e as janelas do prédio são amarelas. Na versão SG6 a
tela é toda de blocos (o pino A/S é global na porta $80, sem
misturar texto com blocos): placar e rodapé são desenhados em
letras de bloco. **O EMU1000 não renderiza SG6**; essa versão
foi conferida no harness próprio do smoke test, pelo datasheet
do MC6847.

Para carregar: copie o WAV para a pasta das ROMs, inicie a
máquina até o prompt do BASIC, monte e rebobine a fita, digite
`TLOAD` e dê Play; ou monte a fita `-basic`, digite `LOAD`, dê
Play e depois `RUN`.

## Tamanhos (limite duro de 16 KB)

| Binário | Bytes | BSS_END |
|---|---|---|
| `ghostbusters.bin` | 11460 | $2DC4 |
| `ghostbusters-basic.bin` | 11213 | $2FA2 |
| `ghostbusters-mono.bin` | 11514 | $2DFA |
| `ghostbusters-mono-basic.bin` | 11267 | $2FD8 |
| `ghostbusters-sg6.bin` | 11536 | $2E10 |
| `ghostbusters-sg6-basic.bin` | 11289 | $2FEE |

BSS abaixo de $4000 nos seis builds, conferido pelo `build.sh`.

## Adaptações e limites

- Só a captura do fantasma, como na edição ZX81 confirmada: não
  há a parte de franquia/mapa/carros do jogo original da
  Activision, que não teve edição ZX81.
- Valores próprios desta conversão, fiéis ao núcleo confirmado:
  pontos restantes começando em 500 caindo com o tempo, bônus de
  100 por captura, 3 vidas, 5 capturas para vencer a noite,
  níveis 1–3, teclas de ajuste `A`/`S`/`K`/`L` (o ZX81 só anda
  para dentro com `P`/`O`), fogo também em `M`/espaço (além do
  `Z` do ZX81) e o esquema de joystick fecha/abre/desloca o par.
- Desenhos, fonte, sons e textos são próprios desta conversão.
- Modo de jogo do MC-1000 na fita principal: página de
  variáveis reinicializada, placar espelhado nas variáveis do
  modo, IRQ da ROM não encadeada e tick próprio de 368 Hz;
  matriz do teclado lida direto pelo AY-3-8910, com o
  registrador 7 reescrito a cada varredura; desenho
  incremental (só caçadores, fantasma, feixes, armadilha e as
  janelas atingidas).
- As fitas usam `-Cz--fast`, pensado para emulador; em
  hardware real pode ser preciso regerar sem o `--fast`.

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 com a
matriz de teclado simulada, o mesmo roteiro nas três versões,
jogando de verdade e sem pokes: título, `A` girando o nível
1→2→3→1, ajuda, início pelo teclado com 3 vidas e pontos
restantes, `P`/`O` fechando o cerco e `A`/`L` abrindo, fogo
ligando os feixes, armadilha longe demais deixando o fantasma
escapar, um piloto (só observa variáveis e aperta teclas na
matriz) fechando o cerco e capturando 5 fantasmas até vencer a
noite, em máquina fresca cruzando os feixes até perder as 3
vidas (fim de jogo), volta ao título e, em outra máquina
fresca, início pelo fogo do joystick, cerco fechando e abrindo
pelas direções, par deslocando com `Q` como baixo e captura
pelo fogo — **21/21 verificações em cada versão** (CG6, RG6 e
SG6), com previews de título e de jogo gerados do próprio teste
e conferidos visualmente.

O que o smoke **não** prova: carregamento real da fita, cores e
ritmo exatos no MAME4droid/hardware, leitura do joystick físico
e a renderização SG6 fora do harness (o EMU1000 não renderiza
SG6). Isso só o teste na máquina/emulador do usuário confirma.
