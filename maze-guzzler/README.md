# MAZE GUZZLER — Sinclair ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 59 do conjunto **ZX 81 - MC 1000**. Recriação original,
escrita do zero em C (z88dk, alvo `+mc1000`), a partir de
descrições públicas. Nenhuma ROM foi baixada e nenhum código,
desenho ou som do original foi copiado.

## Troca declarada: Doom → Maze Guzzler

O pedido era **Doom**, mas as descrições públicas consultadas
**não confirmam edição ZX81** dele: Doom (1993) teve demakes para
ZX Spectrum 48K/128K nos anos 1990 — sem ZX81. Por isso houve
**troca** para um clássico ZX81 confirmado ainda não convertido:
**Maze Guzzler** (Selec, para ZX81 de 1K, com *Super-breakout* no
lado B da fita), cujo slug `maze-guzzler` estava livre nos slugs
do repositório e na pasta da sequência 59.

Nas descrições públicas (resenha na *Sinclair User*), **Maze
Guzzler** é um jogo no estilo Pac-Man para o ZX81 de 1K, com as
facilidades usuais dos jogos de 16K, em tela pequena ditada pela
memória restrita. É esse núcleo — labirinto pequeno, comer os
pontos fugindo dos fantasmas, com pílulas que invertem a caça —
que esta conversão recria.

## O jogo

- **Labirinto:** grade própria de 16×18 casas, com 148 pontos e
  4 pílulas de força nos cantos.
- **Fantasmas:** 3 caçadores que escolhem o caminho mais curto
  até o jogador (sem dar meia-volta, salvo beco sem saída);
  ficam mais rápidos no nível maior (1–3, tecla `A` no título)
  e a cada labirinto limpo.
- **Pílula de força:** por alguns segundos os fantasmas fogem e
  podem ser comidos (200, 400, 600… em cadeia); o fantasma
  comido volta ao centro do labirinto.
- **Pontos:** 10 por ponto, 50 por pílula, bônus de 500 por
  labirinto limpo, que recomeça mais rápido.
- **Vidas:** 3; ser pego custa uma vida e reposiciona todos;
  perder as três encerra o jogo com o resumo (pontos comidos,
  fantasmas, nível e total).
- **Impulso:** o fogo dá um impulso curto de velocidade
  (adaptação desta conversão, para o botão ter uso).

## Controles

Quem começa escolhe o controle, e não se mistura no meio da
partida (o joystick 1 divide linhas com o teclado; **Q é o baixo
do joystick 1**):

- **Título:** `H` ajuda; `A` muda o nível (1–3); `M`, espaço ou
  ENTER começa pelo **teclado**; o **fogo do joystick** começa
  pelo joystick.
- **Teclado:** `A`/`O` esquerda, `L`/`P` direita, `K` sobe,
  `S` desce, `M` impulso.
- **Joystick 1:** direções movem, fogo dá o impulso.
- **T** abandona para o título.

## Versões e fitas

Três versões do mesmo fonte, cada uma com a fita principal
(modo de jogo, `TLOAD`) e a alternativa BASIC (`LOAD` + `RUN`),
em WAV e CAS gerados com `-Cz--fast`:

| Versão | Modo de vídeo | Fitas |
|---|---|---|
| Colorida | CG6 128×192, 4 cores (CSS=0, porta $80=$98) | `maze-guzzler.wav/.cas`, `maze-guzzler-basic.wav/.cas` |
| Fiel monocromática | RG6/HGR 256×192 (porta $80=$9E) | `maze-guzzler-mono*.wav/.cas` |
| Blocos | SG6 64×48 elementos (porta $80=$60) | `maze-guzzler-sg6*.wav/.cas` |

Na versão CG6 o fundo é azul, as paredes são verdes, o jogador
e os pontos são amarelos e os fantasmas e pílulas são vermelhos
(fantasmas assustados ficam verdes). Na versão SG6 a tela é toda
de blocos (o pino A/S é global na porta $80, sem misturar texto
com blocos): placar, painel e mensagens são desenhados em letras
de bloco. **O EMU1000 não renderiza SG6**; essa versão foi
conferida no harness próprio do smoke test, pelo datasheet do
MC6847.

Para carregar: copie o WAV para a pasta das ROMs, inicie a
máquina até o prompt do BASIC, monte e rebobine a fita, digite
`TLOAD` e dê Play; ou monte a fita `-basic`, digite `LOAD`, dê
Play e depois `RUN`.

## Tamanhos (limite duro de 16 KB)

| Binário | Bytes | BSS_END |
|---|---|---|
| `maze-guzzler.bin` | 10882 | $2B82 |
| `maze-guzzler-basic.bin` | 10635 | $2D60 |
| `maze-guzzler-mono.bin` | 10917 | $2BA5 |
| `maze-guzzler-mono-basic.bin` | 10670 | $2D83 |
| `maze-guzzler-sg6.bin` | 10778 | $2B1A |
| `maze-guzzler-sg6-basic.bin` | 10531 | $2CF8 |

BSS abaixo de $4000 nos seis builds, conferido pelo `build.sh`.

## Adaptações e limites

- A troca Doom → Maze Guzzler está declarada acima e no
  cabeçalho do fonte: Doom não teve edição ZX81 confirmada nas
  descrições públicas.
- Valores próprios desta conversão: desenho do labirinto 16×18,
  3 fantasmas e sua inteligência de caça, velocidades, nível
  1–3, duração da pílula, impulso pelo fogo, 10/50/200+/500
  pontos e 3 vidas. Mantidos das descrições públicas: jogo no
  estilo Pac-Man em tela pequena, com as facilidades usuais do
  gênero (pontos, fantasmas, pílulas).
- Desenhos, fonte, sons e textos são próprios desta conversão.
- Modo de jogo do MC-1000 na fita principal: página de variáveis
  reinicializada, placar espelhado nas variáveis do modo, IRQ da
  ROM não encadeada e tick próprio; matriz do teclado lida direto
  pelo AY-3-8910, com o registrador 7 reescrito a cada varredura;
  desenho incremental (só as casas do jogador e dos fantasmas e
  o painel redesenham quando mudam).
- As fitas usam `-Cz--fast`, pensado para emulador; em hardware
  real pode ser preciso regerar sem o `--fast`.

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 com a matriz
de teclado simulada, o mesmo roteiro nas três versões, jogando de
verdade e sem pokes: título, `A` girando o nível 1→2→3→1, ajuda,
início pelo teclado, **labirinto com pontos e 3 vidas**, **A
movendo e comendo pontos**, **K/S subindo e descendo**, **fogo
dando impulso**, **fantasma pegando o jogador parado**, em
máquina fresca **as 3 vidas perdidas encerrando o jogo** e volta
ao título e, em outra máquina fresca, início pelo fogo do
joystick, movimento e pontos, sobe/desce (I/Q) e impulso com o
fogo — **20/20 verificações em cada versão** (CG6, RG6 e SG6),
com previews de título e de jogo gerados do próprio teste e
conferidos visualmente.

O que o smoke **não** prova: carregamento real da fita, cores e
ritmo exatos no MAME4droid/hardware, leitura do joystick físico e
a renderização SG6 fora do harness (o EMU1000 não renderiza SG6).
Isso só o teste na máquina/emulador do usuário confirma.
