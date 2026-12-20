# KRAKIT — Sinclair ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 55 do conjunto **ZX 81 - MC 1000**. Recriação original,
escrita do zero em C (z88dk, alvo `+mc1000`), a partir de
descrições públicas do jogo. Nenhuma ROM foi baixada e nenhum
código, desenho, texto ou enigma do original foi copiado.

## Troca declarada: Strider → Krakit

A sequência 55 pedia *Strider*, mas **nenhuma edição ZX81 dele se
confirmou** nas descrições públicas consultadas: *Strider*
(U.S. Gold, 1989) é **ZX Spectrum 48K/128K**, sem edição ZX81
(Spectrum Computing e Sinclair Library). Entra **Krakit**,
clássico com edição ZX81 confirmada e ainda não convertido
(conferido nos slugs do repositório e nas pastas já criadas da
sequência 55 — `fortress-of-zorlac`, `pac-rabbit` e `raider`):
*Krakit* (Artic Computing, 1982, para **ZX81 16K** e Spectrum),
concurso de enigmas em que cada uma das **12 pistas** pede o
nome de um **país**, de uma **cidade** e um **número**, com menu,
exemplo resolvido passo a passo e animação de uma chave girando
na fechadura (Centre for Computing History e resenhas da época).

## O jogo

São **12 enigmas** originais desta conversão (marcos famosos do
mundo). Cada enigma mostra três linhas de pista e pergunta, em
ordem, **país, cidade e número**, com **4 alternativas** por
parte. Errar **elimina** a alternativa (marcada com X) e baixa
os pontos da parte: acerto vale **100** sem erro, **50** com um
erro e **25** com dois. Resolver os 12 enigmas abre o cofre,
com placar final, contagem de erros e recorde da sessão. No
título, `S` mostra um **exemplo resolvido** (como no original) e
`H` a ajuda.

## Controles

Quem começa escolhe o controle, e não se mistura no meio da
partida (o joystick 1 divide linhas com o teclado; **Q é o
baixo do joystick 1**):

- **Título:** `H` ajuda; `S` exemplo; `M`, espaço ou ENTER
  começa pelo **teclado**; o **fogo do joystick** começa pelo
  joystick.
- **Teclado:** `I`/`A` cima/baixo (também `7`/`6`), `O`/`P`
  esquerda/direita (também `5`/`8`) movem o cursor entre as
  alternativas; `M`, espaço ou ENTER confirma.
- **Joystick 1:** direções movem o cursor (baixo na linha do
  `Q`), **fogo confirma**.
- **T** abandona para o título.

## Versões e fitas

Três versões do mesmo fonte, cada uma com a fita principal
(modo de jogo, `TLOAD`) e a alternativa BASIC (`LOAD` + `RUN`),
em WAV e CAS gerados com `-Cz--fast`:

| Versão | Modo de vídeo | Fitas |
|---|---|---|
| Colorida | CG6 128×192, 4 cores (CSS=0, porta $80=$98) | `krakit.wav/.cas`, `krakit-basic.wav/.cas` |
| Fiel monocromática | RG6/HGR 256×192 (porta $80=$9E) | `krakit-mono*.wav/.cas` |
| Blocos | SG6 64×48 elementos (porta $80=$60) | `krakit-sg6*.wav/.cas` |

Na versão CG6 o fundo é azul, o texto amarelo/verde e os destaques
vermelhos, com a chave do título em amarelo. Na versão SG6 a tela
é toda de blocos (o pino A/S é global na porta $80, sem misturar
texto com blocos): placar e telas são desenhados em letras de
bloco, com a cor por byte de 2×3 elementos.
**O EMU1000 não renderiza SG6**; essa versão foi conferida no
harness próprio do smoke test, pelo datasheet do MC6847.

Para carregar: copie o WAV para a pasta das ROMs, inicie a
máquina até o prompt do BASIC, monte e rebobine a fita, digite
`TLOAD` e dê Play; ou monte a fita `-basic`, digite `LOAD`, dê
Play e depois `RUN`.

## Tamanhos (limite duro de 16 KB)

| Binário | Bytes | BSS_END |
|---|---|---|
| `krakit.bin` | 9062 | $2466 |
| `krakit-basic.bin` | 8815 | $2644 |
| `krakit-mono.bin` | 9103 | $248F |
| `krakit-mono-basic.bin` | 8856 | $266D |
| `krakit-sg6.bin` | 9236 | $2514 |
| `krakit-sg6-basic.bin` | 8989 | $26F2 |

BSS abaixo de $4000 nos seis builds, conferido pelo `build.sh`.

## Adaptações e limites

- As descrições públicas confirmam o núcleo — 12 enigmas, cada
  um pedindo país, cidade e número, com menu, exemplo resolvido
  e chave na fechadura. Os enigmas do original eram um concurso
  com prêmio, respondidos por escrito; aqui, para jogar na tela,
  cada parte vira escolha entre 4 alternativas, com eliminação
  por erro e pontuação 100/50/25 — valores próprios desta
  conversão, fiéis a esse núcleo. Os 12 enigmas, textos,
  desenhos e sons são originais.
- Modo de jogo do MC-1000 na fita principal: página de
  variáveis reinicializada, placar espelhado nas variáveis do
  modo, IRQ da ROM não encadeada e tick próprio de 368 Hz;
  matriz do teclado lida direto pelo AY-3-8910, com o
  registrador 7 reescrito a cada varredura; desenho incremental
  (só a linha que muda é redesenhada).
- As fitas usam `-Cz--fast`, pensado para emulador; em
  hardware real pode ser preciso regerar sem o `--fast`.

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 com a
matriz de teclado simulada, o mesmo roteiro nas três versões,
jogando de verdade e sem pokes: título, ajuda, exemplo
resolvido, início pelo teclado, erro que elimina a alternativa,
alternativa eliminada recusada sem novo erro, as quatro direções,
acerto após erro valendo 50, um piloto que só lê o estado e
aperta teclas **resolve os 12 enigmas e abre o cofre** (placar
3550, 1 erro, nas três versões), volta ao título, e em máquina
fresca início pelo fogo do joystick, as quatro direções do
joystick (`Q` é o baixo) e confirmação com o fogo pontuando 100
— **28/28 verificações em cada versão** (CG6, RG6 e SG6), com
previews de título e de jogo gerados do próprio teste e
conferidos visualmente. Requer os módulos `z80` e Pillow (por
exemplo num venv: `python3 -m venv /tmp/z80venv &&
/tmp/z80venv/bin/pip install z80 pillow`, rodando o teste com
esse Python e o nome do binário, ex. `krakit`, `krakit-mono`,
`krakit-sg6`).

O que o smoke **não** prova: carregamento real da fita, cores e
ritmo exatos no MAME4droid/hardware, leitura do joystick físico
e a renderização SG6 fora do harness (o EMU1000 não renderiza
SG6). Isso só o teste na máquina/emulador do usuário confirma.
