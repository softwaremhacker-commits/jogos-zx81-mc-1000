# SUPER SPACE MISSION — Sinclair ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 31 do conjunto **ZX 81 - MC 1000**. Recriação original,
escrita do zero em C (z88dk, alvo `+mc1000`), a partir de
descrições públicas do jogo. Nenhuma ROM foi baixada e nenhum
código, desenho ou som do original foi copiado.

## Troca declarada: Ship of the Line não é ZX81

O título pedido para esta vaga era *Ship of the Line* (Richard
Shepherd Software, 1982). A confirmação em descrições públicas
mostrou que ele **não teve edição ZX81**: o anúncio da editora na
*ZX Computing* de dezembro de 1982 o oferece apenas para
**Spectrum 16K (£4.95) e 48K (£6.50)** — no mesmo anúncio, outros
títulos são anunciados também para o ZX81 16K, e ele não —, os
catálogos o registram como jogo de ZX Spectrum 16K/48K (depois
também Commodore 64), e a resenha da *Crash* o descreve na versão
48K: oficial da Marinha Real no Mediterrâneo, cutter com 50
tripulantes, engajar ou fugir, prêmio pela rendição e promoção ao
voltar ao porto. Sem edição ZX81 confirmada, ele não foi
convertido.

Substituto do mesmo anúncio e da mesma editora, ainda não
convertido no conjunto e com edição ZX81 confirmada: **Super
Space Mission** (Richard Shepherd Software, 1982, **ZX81 16K** —
anunciado para "16 or 48K SPECTRUM or 16K ZX81" e resenhado na
*ZX Computing* nº 4 como programa ZX81). As regras das descrições
públicas: gráficos rápidos em código de máquina, desviar de
**alienígenas em voo rasante** e de **meteoros**, batalhas de
**laser multidirecionais** a partir da nave em movimento e **sete
níveis de habilidade**.

## O jogo

Sua nave voa livre pela tela. Alienigenas cruzam em voo rasante
(ondulando para cima e para baixo) e meteoros caem na diagonal:
desvie dos dois e atire. O **laser sai na direção para onde a
nave está virada** — a virada segue a última direção de voo —
então dá para combater para cima, para baixo e para os lados.

No título você escolhe o **nível de habilidade, de 1 a 7**: nível
maior significa enxame maior, cota maior de alienígenas por onda,
voo mais rápido e mais meteoros; **do nível 3 em diante, os
alienígenas também atiram**. Cada onda tem uma cota de
alienígenas (6 + 2×onda + nível); abatido vale **100 pontos**,
meteoro destruído vale **50** e limpar a onda dá bônus de
**250 + 50×nível**, com a onda seguinte mais rápida. Você tem
**3 naves**; colidir com alienígena, meteoro ou tiro inimigo
custa uma, e o renascimento vem com alguns segundos de
invulnerabilidade piscante.

## Controles

Quem começa escolhe o controle, e não se mistura no meio da
partida (o joystick 1 divide linhas com o teclado; **Q é o baixo
do joystick 1**):

- **Título:** `O`/`P` (ou esquerda/direita do joystick) ajusta o
  nível de 1 a 7 — as teclas `2`–`7` também escolhem direto;
  `M`, espaço ou ENTER começa pelo **teclado**; o **fogo do
  joystick** começa pelo joystick; `H` abre a ajuda.
- **Teclado:** `I`/`Q` sobe/desce, `O`/`P` esquerda/direita
  (também `7`/`6`/`5`/`8`), `M` ou espaço atira.
- **Joystick 1:** direções voam, fogo atira.
- **ENTER** pausa/retoma, **T** abandona para o título.

## Versões e fitas

Três versões do mesmo fonte, cada uma com a fita principal
(modo de jogo, `TLOAD`) e a alternativa BASIC (`LOAD` + `RUN`),
em WAV e CAS gerados com `-Cz--fast`:

| Versão | Modo de vídeo | Fitas |
|---|---|---|
| Colorida | CG6 128×192, 4 cores (CSS=0, porta $80=$98) | `super-space-mission.wav/.cas`, `super-space-mission-basic.wav/.cas` |
| Fiel monocromática | RG6/HGR 256×192 (porta $80=$9E) | `super-space-mission-mono*.wav/.cas` |
| Blocos | SG6 64×48 elementos (porta $80=$60) | `super-space-mission-sg6*.wav/.cas` |

Na versão SG6 a tela é toda de blocos (o pino A/S é global na
porta $80, sem misturar texto com blocos): o placar é desenhado
em letras de bloco e a cor é por byte de 2×3 elementos, então
sprites vizinhos podem compartilhar cor. **O EMU1000 não
renderiza SG6**; essa versão foi conferida no harness próprio do
smoke test, pelo datasheet do MC6847.

Para carregar: copie o WAV para a pasta das ROMs, inicie a
máquina até o prompt do BASIC, monte e rebobine a fita, digite
`TLOAD` e dê Play; ou monte a fita `-basic`, digite `LOAD`, dê
Play e depois `RUN`.

## Tamanhos (limite duro de 16 KB)

| Binário | Bytes | BSS_END |
|---|---|---|
| `super-space-mission.bin` | 11736 | $2ED8 |
| `super-space-mission-basic.bin` | 11489 | $30B6 |
| `super-space-mission-mono.bin` | 11769 | $2EF9 |
| `super-space-mission-mono-basic.bin` | 11522 | $30D7 |
| `super-space-mission-sg6.bin` | 11673 | $2E99 |
| `super-space-mission-sg6-basic.bin` | 11426 | $3077 |

BSS abaixo de $4000 nos seis builds, conferido pelo `build.sh`.

## Adaptações e limites

- As descrições públicas são curtas (anúncio e resenhas): voo
  livre, virada seguindo a última direção, cota por onda, pontos
  (100/50), bônus, 3 naves, tiro inimigo a partir do nível 3 e a
  progressão de dificuldade são a interpretação desta conversão
  das regras anunciadas — desvio de alienígenas rasantes e
  meteoros, laser multidirecional e sete níveis.
- Desenhos, fonte, sons e textos são próprios desta conversão.
- Modo de jogo do MC-1000 na fita principal: página de variáveis
  reinicializada, placar espelhado nas variáveis do modo, IRQ da
  ROM não encadeada e tick próprio de 368 Hz; matriz do teclado
  lida direto pelo AY-3-8910, com o registrador 7 reescrito a
  cada varredura; desenho incremental (só as entidades são
  apagadas e redesenhadas).
- As fitas usam `-Cz--fast`, pensado para emulador; em hardware
  real pode ser preciso regerar sem o `--fast`.

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 com a matriz
de teclado simulada, o mesmo roteiro nas três versões: título,
sete níveis, ajuda, início pelo teclado, voo nas quatro
direções, laser, alienígena abatido, meteoro destruído, tiro
lateral, pausa, nave perdida, onda limpa com bônus, onda 2, fim
de jogo, nível 7 e, em máquina fresca, início, voo e tiro pelo
joystick — **37/37 verificações em cada versão** (CG6, RG6 e
SG6), com previews de título e de jogo gerados do próprio teste.

O que o smoke **não** prova: carregamento real da fita, cores e
ritmo exatos no MAME4droid/hardware, leitura do joystick físico
e a renderização SG6 fora do harness (o EMU1000 não renderiza
SG6). Isso só o teste na máquina/emulador do usuário confirma.
