# OLYMPIADE — Sinclair ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 51 do conjunto **ZX 81 - MC 1000**. Recriação original,
escrita do zero em C (z88dk, alvo `+mc1000`), a partir de
descrições públicas. Nenhuma ROM foi baixada e nenhum código,
desenho ou som do original foi copiado.

## Troca declarada: Track & Field → Olympiade

O pedido era **Track & Field**, mas as descrições públicas
consultadas **não confirmam edição ZX81** dele: é o arcade da
Konami de 1983, com computadores confirmados Commodore 64,
ZX Spectrum 48K (1988), MSX e Apple II — sem ZX81; a Sinclair
Library lista Track and Field como ZX-Spectrum 48K. Por isso
houve **troca** para um clássico ZX81 confirmado ainda não
convertido: **Olympiade** (ZX81 16K, 1984, na lista pública
Sinclair Library). O slug `olympiade-zx81` estava livre nos
slugs do repositório e na pasta da sequência 51, sem repetir
Daley Thompson's Decathlon, Hyper Sports e Combat School.

Nas descrições públicas do atletismo da época, o núcleo é
correr **alternando duas teclas** (ou balançando o joystick) o
mais rápido possível e usar o **botão de ação** no momento
certo nas provas de campo, com **índice de classificação** por
prova e **vidas** perdidas ao falhar. É esse núcleo que esta
conversão recria.

## O jogo

Quatro provas por volta: **100 metros**, **salto em distância**,
**lançamento de dardo** e **60 metros com barreiras** (rival ao
lado nas corridas; bater na barreira corta a velocidade, passar
por cima rende 25 pontos). Alterne as teclas para encher a
barra de velocidade; no salto e no dardo, aperte a ação perto
da tábua/linha — passar dela sem agir **queima** a tentativa.
Classificar rende **300 pontos + bônus** pela margem sobre o
índice; falhar custa **uma vida** e repete a prova. São
**3 vidas** e **2 voltas** (8 provas, índices mais duros na
segunda) para ser **campeão**. O **nível é ajustável no título**
(tecla `A`, 1 a 3; nível maior = índices mais duros e rival
mais rápido).

## Controles

Quem começa escolhe o controle, e não se mistura no meio da
partida (o joystick 1 divide linhas com o teclado; **Q é o
baixo do joystick 1**):

- **Título:** `H` ajuda; `A` muda o nível (1–3); `M`, espaço
  ou ENTER começa pelo **teclado**; o **fogo do joystick**
  começa pelo joystick.
- **Teclado:** alterne `A` e `L` para correr (também `O`/`P`);
  `M`, espaço ou `Z` é a **ação** (saltar/arremessar).
- **Joystick 1:** balance esquerda/direita para correr; fogo é
  a ação.
- **T** abandona para o título.

## Versões e fitas

Três versões do mesmo fonte, cada uma com a fita principal
(modo de jogo, `TLOAD`) e a alternativa BASIC (`LOAD` + `RUN`),
em WAV e CAS gerados com `-Cz--fast`:

| Versão | Modo de vídeo | Fitas |
|---|---|---|
| Colorida | CG6 128×192, 4 cores (CSS=0, porta $80=$98) | `olympiade-zx81.wav/.cas`, `olympiade-zx81-basic.wav/.cas` |
| Fiel monocromática | RG6/HGR 256×192 (porta $80=$9E) | `olympiade-zx81-mono*.wav/.cas` |
| Blocos | SG6 64×48 elementos (porta $80=$60) | `olympiade-zx81-sg6*.wav/.cas` |

Na versão CG6 o céu é azul, a pista é vermelha, a grama e a
arquibancada são verdes e o atleta é amarelo. Na versão SG6
a tela é toda de blocos (o pino A/S é global na porta $80, sem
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
| `olympiade-zx81.bin` | 11030 | $2C16 |
| `olympiade-zx81-basic.bin` | 10783 | $2DF4 |
| `olympiade-zx81-mono.bin` | 11079 | $2C47 |
| `olympiade-zx81-mono-basic.bin` | 10832 | $2E25 |
| `olympiade-zx81-sg6.bin` | 10884 | $2B84 |
| `olympiade-zx81-sg6-basic.bin` | 10637 | $2D62 |

BSS abaixo de $4000 nos seis builds, conferido pelo `build.sh`.

## Adaptações e limites

- A troca Track & Field → Olympiade está declarada acima e no
  cabeçalho do fonte: Track & Field não teve edição ZX81
  confirmada nas descrições públicas, e as descrições públicas
  do Olympiade são esparsas (ZX81 16K, 1984), então as provas
  seguem o núcleo do gênero de atletismo da época.
- Valores próprios desta conversão: 4 provas por volta
  (100m, salto em distância, dardo, 60m com barreiras),
  índices de classificação por volta/nível, 3 vidas, 2 voltas
  para vencer, rival decorativo nas corridas e pontuação
  300 + bônus de margem. Não há ângulo de arremesso ajustável:
  valem velocidade e momento da ação.
- Desenhos, fonte, sons e textos são próprios desta conversão.
- Modo de jogo do MC-1000 na fita principal: página de
  variáveis reinicializada, placar espelhado nas variáveis do
  modo, IRQ da ROM não encadeada e tick próprio; matriz do
  teclado lida direto pelo AY-3-8910, com o registrador 7
  reescrito a cada varredura; desenho incremental (atleta,
  rival, barreira e projétil).
- As fitas usam `-Cz--fast`, pensado para emulador; em
  hardware real pode ser preciso regerar sem o `--fast`.

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 com a
matriz de teclado simulada, o mesmo roteiro nas três versões,
jogando de verdade e sem pokes: título, `A` girando o nível
1→2→3→1, ajuda, início pelo teclado com 3 vidas, um piloto que
**alterna A/L na matriz** e aperta a ação na hora certa
classificando nas 4 provas das 2 voltas até o título de
campeão, em máquina fresca enrolar nos 100m não classificando
e custando as 3 vidas (fim de jogo), volta ao título e, em
outra máquina fresca, início pelo fogo do joystick, balanço
esquerda/direita classificando nos 100m e no salto —
**25/25 verificações em cada versão** (CG6, RG6 e SG6),
com previews de título e de jogo gerados do próprio teste e
conferidos visualmente.

O que o smoke **não** prova: carregamento real da fita, cores e
ritmo exatos no MAME4droid/hardware, leitura do joystick físico
e a renderização SG6 fora do harness (o EMU1000 não renderiza
SG6). Isso só o teste na máquina/emulador do usuário confirma.
