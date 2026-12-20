# SCRAMBLE — Sinclair ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 61 do conjunto **ZX 81 - MC 1000**. Recriação original,
escrita do zero em C (z88dk, alvo `+mc1000`), a partir de
descrições públicas. Nenhuma ROM foi baixada e nenhum código,
desenho ou som do original foi copiado.

## Troca declarada: Diablo → Scramble

O pedido era **Diablo**, mas as descrições públicas consultadas
**não confirmam edição ZX81** dele: *Diablo!* (1988, Nebula
Designs/Zenobi, de Mark Cantrell) é aventura do ZX Spectrum
48K/128K, em três partes — sem ZX81. Por isso houve **troca**
para um clássico ZX81 confirmado ainda não convertido:
**Scramble** (Mikro-Gen, ZX81 de 16K), confirmado em resenha da
época na *Sinclair User*, que descreve o terreno rolante, os
mísseis e os depósitos de combustível para bombardear, por
£3,95, sem joystick. O slug `scramble-zx81` estava livre nos
slugs do repositório e na pasta da sequência 61 (`qs-scramble`,
já convertido, é outro título, da Quicksilva).

## O jogo

- **Voo:** a nave voa para a direita sobre terreno que rola;
  depois da distância 40 surge também o teto da caverna.
  Colidir com terreno, base, depósito, OVNI ou míssil custa
  uma vida (3 vidas).
- **Fogo:** lança ao mesmo tempo o tiro para a frente e a bomba
  em diagonal descendente (adaptação declarada: um só botão).
- **Alvos:** base de míssil e OVNI valem 100; depósito de
  combustível vale 150 e reabastece (+600 de combustível).
- **Combustível:** cai sem parar; sem combustível, perde uma
  vida. As bases soltam mísseis que sobem.
- **Pontos:** 10 por unidade de distância; a cada 60, novo
  setor (+500).
- **Nível:** 1–3, tecla `A` no título (rolagem mais rápida e
  menos combustível).

## Controles

Quem começa escolhe o controle, e não se mistura no meio da
partida (o joystick 1 divide linhas com o teclado; **Q é o baixo
do joystick 1**):

- **Título:** `H` ajuda; `A` muda o nível (1–3); `M`, espaço ou
  ENTER começa pelo **teclado**; o **fogo do joystick** começa
  pelo joystick.
- **Teclado:** `A`/`O` esquerda, `L`/`P` direita, `K` sobe,
  `S` desce, `M` fogo (tiro + bomba).
- **Joystick 1:** direções movem, fogo atira e bombardeia.
- **T** abandona para o título.

## Versões e fitas

Três versões do mesmo fonte, cada uma com a fita principal
(modo de jogo, `TLOAD`) e a alternativa BASIC (`LOAD` + `RUN`),
em WAV e CAS gerados com `-Cz--fast` (12 fitas):

| Versão | Modo de vídeo | Fitas |
|---|---|---|
| Colorida | CG6 128×192, 4 cores (CSS=0, porta $80=$98) | `scramble-zx81.wav/.cas`, `scramble-zx81-basic.wav/.cas` |
| Fiel monocromática | RG6/HGR 256×192 (porta $80=$9E) | `scramble-zx81-mono*.wav/.cas` |
| Blocos | SG6 64×48 elementos (porta $80=$60) | `scramble-zx81-sg6*.wav/.cas` |

Na versão CG6 o céu é azul, o terreno é verde, a nave e os
depósitos são amarelos e bases, OVNIs e mísseis são vermelhos.
Na versão SG6 a tela é toda de blocos (o pino A/S é global na
porta $80, sem misturar texto com blocos): placar, painel e
mensagens são desenhados em letras de bloco. **O EMU1000 não
renderiza SG6**; essa versão foi conferida no harness próprio
do smoke test, pelo datasheet do MC6847.

Para carregar: copie o WAV para a pasta das ROMs, inicie a
máquina até o prompt do BASIC, monte e rebobine a fita, digite
`TLOAD` e dê Play; ou monte a fita `-basic`, digite `LOAD`, dê
Play e depois `RUN`.

## Tamanhos (limite duro de 16 KB)

| Binário | Bytes | BSS_END |
|---|---|---|
| `scramble-zx81.bin` | 11559 | $2E27 |
| `scramble-zx81-basic.bin` | 11312 | $3005 |
| `scramble-zx81-mono.bin` | 11596 | $2E4C |
| `scramble-zx81-mono-basic.bin` | 11349 | $302A |
| `scramble-zx81-sg6.bin` | 11482 | $2DDA |
| `scramble-zx81-sg6-basic.bin` | 11235 | $2FB8 |

BSS abaixo de $4000 nos seis builds, conferido pelo `build.sh`.

## Adaptações e limites

- A troca Diablo → Scramble está declarada acima e no cabeçalho
  do fonte: Diablo não teve edição ZX81 confirmada nas
  descrições públicas.
- Valores próprios desta conversão: grade 16×18, terreno e teto
  determinísticos por distância, tiro e bomba no mesmo fogo,
  100/150 pontos, reabastecimento ao destruir depósito, setor a
  cada 60 de distância, 3 vidas e nível 1–3. Mantido das
  descrições públicas: voo sobre terreno rolante, mísseis que
  sobem das bases e depósitos de combustível para bombardear.
- Desenhos, fonte, sons e textos são próprios desta conversão.
- Modo de jogo do MC-1000 na fita principal: página de variáveis
  reinicializada, placar espelhado nas variáveis do modo, IRQ da
  ROM não encadeada e tick próprio; matriz do teclado lida direto
  pelo AY-3-8910, com o registrador 7 reescrito a cada varredura;
  desenho incremental (na rolagem só as casas que mudaram
  redesenham, mais nave, armas e mísseis).
- As fitas usam `-Cz--fast`, pensado para emulador; em hardware
  real pode ser preciso regerar sem o `--fast`.

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 com a matriz
de teclado simulada, o mesmo roteiro nas três versões, jogando de
verdade e sem pokes: título, `A` girando o nível 1→2→3→1, ajuda,
início pelo teclado, **nave com combustível e 3 vidas**, **L
movendo a nave**, **fogo atirando/bombardeando e destruindo
alvo**, **A movendo a nave com o terreno rolado**, **K/S subindo
e descendo**, **parado perdendo uma vida**, em máquina fresca
**as 3 vidas perdidas encerrando o jogo** e volta ao título e,
em outra máquina fresca, início pelo fogo do joystick, movimento,
fogo destruindo alvo e sobe/desce (I/Q) — **22/22 verificações
em cada versão** (CG6, RG6 e SG6), com previews de título e de
jogo gerados do próprio teste e conferidos visualmente.

O que o smoke **não** prova: carregamento real da fita, cores e
ritmo exatos no MAME4droid/hardware, leitura do joystick físico e
a renderização SG6 fora do harness (o EMU1000 não renderiza SG6).
Isso só o teste na máquina/emulador do usuário confirma.
