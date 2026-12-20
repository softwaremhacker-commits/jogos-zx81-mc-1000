# DEMOLITION — Sinclair ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 58 do conjunto **ZX 81 - MC 1000**. Recriação original,
escrita do zero em C (z88dk, alvo `+mc1000`), a partir de
descrições públicas. Nenhuma ROM foi baixada e nenhum código,
desenho ou som do original foi copiado.

## Troca declarada: Lemmings → Demolition

O pedido era **Lemmings**, mas as descrições públicas consultadas
**não confirmam edição ZX81** dele: Lemmings (1991, DMA Design,
publicado pela Psygnosis) saiu para o Amiga e foi convertido para
ZX Spectrum 48K/128K e muitos outros formatos da época — sem
ZX81. Por isso houve **troca** para um clássico ZX81 confirmado
ainda não convertido: **Demolition** (Phipps Associates, 1982,
para ZX81, na fita *The Nowotnik Puzzle and Other Diversions*),
cujo slug `demolition` estava livre nos slugs do repositório e na
pasta da sequência 58.

Nas descrições públicas, em **Demolition** uma parede aparece no
fundo da tela e o objetivo é derrubar o maior número de tijolos
com um `*` disparado repetidamente contra a parede; a parede sobe
um pouco mais rápido do que se consegue derrubar tijolos e mais
paredes aparecem; o jogo termina quando uma parede alcança o topo
da tela; pontos são dados por tijolo removido e o total é exibido
no fim. É esse núcleo que esta conversão recria.

## O jogo

- **Parede:** grade de 16×20 tijolos; começa com 8 fileiras no
  fundo (128 tijolos) e sobe uma fileira de cada vez, com uma
  fileira nova entrando embaixo — mais parede sempre vindo.
- **Estrela:** o fogo lança um `*` do lançador no topo, em linha
  reta para baixo; ele derruba o primeiro tijolo da coluna.
  Terminou uma estrela, pode disparar outra — fogo repetido,
  como no original. Se a coluna estiver limpa, a estrela passa
  direto e conta erro.
- **Ritmo:** a parede sobe um pouco mais rápido do que dá para
  derrubar tijolos, e acelera a cada subida; o nível maior
  (1–3, tecla `A` no título) sobe mais rápido ainda.
- **Pontos:** 10 por tijolo derrubado; limpar a parede inteira
  vale bônus de 100 e uma nova parede aparece.
- **Fim:** quando um tijolo alcança o topo da tela, o jogo acaba
  e o resumo mostra derrubados, paredes, estrelas, erros e o
  total de pontos.

## Controles

Quem começa escolhe o controle, e não se mistura no meio da
partida (o joystick 1 divide linhas com o teclado; **Q é o baixo
do joystick 1**):

- **Título:** `H` ajuda; `A` muda o nível (1–3); `M`, espaço ou
  ENTER começa pelo **teclado**; o **fogo do joystick** começa
  pelo joystick.
- **Teclado:** `A`/`O` movem o lançador para a esquerda, `L`/`P`
  para a direita, `M` lança a estrela.
- **Joystick 1:** esquerda/direita movem o lançador, fogo lança a
  estrela (cima/baixo não movem o lançador).
- **T** abandona para o título.

## Versões e fitas

Três versões do mesmo fonte, cada uma com a fita principal
(modo de jogo, `TLOAD`) e a alternativa BASIC (`LOAD` + `RUN`),
em WAV e CAS gerados com `-Cz--fast`:

| Versão | Modo de vídeo | Fitas |
|---|---|---|
| Colorida | CG6 128×192, 4 cores (CSS=0, porta $80=$98) | `demolition.wav/.cas`, `demolition-basic.wav/.cas` |
| Fiel monocromática | RG6/HGR 256×192 (porta $80=$9E) | `demolition-mono*.wav/.cas` |
| Blocos | SG6 64×48 elementos (porta $80=$60) | `demolition-sg6*.wav/.cas` |

Na versão CG6 o fundo é azul, os tijolos alternam vermelho e
verde, o lançador é amarelo com mira vermelha e a estrela é
amarela. Na versão SG6 a tela é toda de blocos (o pino A/S é
global na porta $80, sem misturar texto com blocos): placar,
painel e mensagens são desenhados em letras de bloco. **O
EMU1000 não renderiza SG6**; essa versão foi conferida no
harness próprio do smoke test, pelo datasheet do MC6847.

Para carregar: copie o WAV para a pasta das ROMs, inicie a
máquina até o prompt do BASIC, monte e rebobine a fita, digite
`TLOAD` e dê Play; ou monte a fita `-basic`, digite `LOAD`, dê
Play e depois `RUN`.

## Tamanhos (limite duro de 16 KB)

| Binário | Bytes | BSS_END |
|---|---|---|
| `demolition.bin` | 9056 | $2460 |
| `demolition-basic.bin` | 8809 | $263E |
| `demolition-mono.bin` | 9091 | $2483 |
| `demolition-mono-basic.bin` | 8844 | $2661 |
| `demolition-sg6.bin` | 8879 | $23AF |
| `demolition-sg6-basic.bin` | 8632 | $258D |

BSS abaixo de $4000 nos seis builds, conferido pelo `build.sh`.

## Adaptações e limites

- A troca Lemmings → Demolition está declarada acima e no
  cabeçalho do fonte: Lemmings não teve edição ZX81 confirmada
  nas descrições públicas.
- Valores próprios desta conversão: grade de 16×20, parede
  inicial de 8 fileiras, fileira nova a cada subida, intervalos
  de subida e aceleração, nível 1–3, velocidade do lançador e
  da estrela, 10 pontos por tijolo e bônus de 100 por parede
  limpa. Mantidos das descrições públicas: parede no fundo
  subindo sem parar e mais rápido do que se derruba, mais
  paredes aparecendo, `*` disparado repetidamente, fim quando a
  parede alcança o topo, pontos por tijolo e total no fim.
- Desenhos, fonte, sons e textos são próprios desta conversão.
- Modo de jogo do MC-1000 na fita principal: página de variáveis
  reinicializada, placar espelhado nas variáveis do modo, IRQ da
  ROM não encadeada e tick próprio; matriz do teclado lida direto
  pelo AY-3-8910, com o registrador 7 reescrito a cada varredura;
  desenho incremental (só lançador, estrela, tijolo atingido e
  painel redesenham quando mudam; a parede inteira redesenha a
  cada subida).
- As fitas usam `-Cz--fast`, pensado para emulador; em hardware
  real pode ser preciso regerar sem o `--fast`.

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 com a matriz
de teclado simulada, o mesmo roteiro nas três versões, jogando de
verdade e sem pokes: título, `A` girando o nível 1→2→3→1, ajuda,
início pelo teclado, **parede no fundo com 128 tijolos**, **A/L
movendo o lançador**, **estrela derrubando tijolo por +10**,
**fogo repetido limpando a coluna até a estrela passar direto**,
**parede subindo com fileira nova entrando**, em máquina fresca
**parede alcançando o topo e encerrando o jogo** e volta ao
título e, em outra máquina fresca, início pelo fogo do joystick,
movimento esquerda/direita (Y/1, com I/Q sem mover o lançador) e
estrela com o fogo — **19/19 verificações em cada versão**
(CG6, RG6 e SG6), com previews de título e de jogo gerados do
próprio teste e conferidos visualmente.

O que o smoke **não** prova: carregamento real da fita, cores e
ritmo exatos no MAME4droid/hardware, leitura do joystick físico e
a renderização SG6 fora do harness (o EMU1000 não renderiza SG6).
Isso só o teste na máquina/emulador do usuário confirma.
