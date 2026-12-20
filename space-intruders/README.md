# SPACE INTRUDERS — Sinclair ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 32 do conjunto **ZX 81 - MC 1000**. Recriação original,
escrita do zero em C (z88dk, alvo `+mc1000`), a partir de
descrições públicas do jogo. Nenhuma ROM foi baixada e nenhum
código, desenho ou som do original foi copiado.

## Troca declarada: 3D Space Wars não é ZX81

O título pedido para esta vaga era *3D Space Wars* (Hewson
Consultants, 1983, de Steve Turner). A confirmação em descrições
públicas mostrou que ele **não teve edição ZX81**: é jogo de
**ZX Spectrum** (depois também Dragon 32), o primeiro da trilogia
Seiddab — vista de cabine, mira laser, naves Seiddab em ondas de
24, scanner galáctico, combustível e ponto de reabastecimento —,
e o próprio autor nem comprou um ZX81, passando do ZX80 direto
ao Spectrum. Sem edição ZX81, ele não foi convertido.

Substituto da mesma editora, ainda não convertido no conjunto e
com edição ZX81 confirmada: **Space Intruders** (Hewson
Consultants, 1981, **ZX81 16K** — não confundir com o homônimo da
Quicksilva para ZX Spectrum, de 1982, cujas descrições falam de
mutantes e nave-mãe e não foram usadas aqui). As regras das
descrições públicas do original ZX81: clone de *Space Invaders*
em código de máquina, **40 alienígenas em cada esquadrão**,
**três canhões laser**, **tiro contínuo**, bombas dos
alienígenas para desviar, placar completo, a formação varrendo
de um lado ao outro **sem descer** e um modo em que **o ZX81
joga sozinho**.

## O jogo

O esquadrão de 40 alienígenas (5 fileiras de 8) varre a tela de
um lado ao outro, sem descer, mas acelerando conforme perde
membros e de esquadrão para esquadrão. Você comanda o canhão
laser na base: mova para os lados e **segure o fogo para tiro
contínuo**. Os alienígenas lançam bombas do membro mais baixo de
cada coluna; quatro bunkers erodíveis protegem o canhão, e tiro
e bomba se anulam ao se encontrarem. Pontos por fileira: 30 (a
de cima), 20, 20, 10 e 10; destruir o esquadrão inteiro dá bônus
de 100 × número do esquadrão e traz o próximo, mais rápido e com
bombas mais frequentes. São **3 canhões**; bomba no canhão custa
um, e o renascimento vem com invulnerabilidade piscante.

No título, `D` liga a **demonstração** — a máquina joga sozinha,
mirando e atirando, como no original — e ela também entra
sozinha se o título ficar parado por cerca de um minuto;
qualquer tecla de início volta ao título.

## Controles

Quem começa escolhe o controle, e não se mistura no meio da
partida (o joystick 1 divide linhas com o teclado; **Q é o baixo
do joystick 1**):

- **Título:** `M`, espaço ou ENTER começa pelo **teclado**; o
  **fogo do joystick** começa pelo joystick; `D` demonstração,
  `H` ajuda.
- **Teclado:** `O`/`P` esquerda/direita (também `5`/`8`), segurar
  `M` ou espaço para tiro contínuo.
- **Joystick 1:** esquerda/direita move, segurar o fogo atira.
- **ENTER** pausa/retoma, **T** abandona para o título.

## Versões e fitas

Três versões do mesmo fonte, cada uma com a fita principal
(modo de jogo, `TLOAD`) e a alternativa BASIC (`LOAD` + `RUN`),
em WAV e CAS gerados com `-Cz--fast`:

| Versão | Modo de vídeo | Fitas |
|---|---|---|
| Colorida | CG6 128×192, 4 cores (CSS=0, porta $80=$98) | `space-intruders.wav/.cas`, `space-intruders-basic.wav/.cas` |
| Fiel monocromática | RG6/HGR 256×192 (porta $80=$9E) | `space-intruders-mono*.wav/.cas` |
| Blocos | SG6 64×48 elementos (porta $80=$60) | `space-intruders-sg6*.wav/.cas` |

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
| `space-intruders.bin` | 11383 | $2D77 |
| `space-intruders-basic.bin` | 11136 | $2F55 |
| `space-intruders-mono.bin` | 11417 | $2D99 |
| `space-intruders-mono-basic.bin` | 11170 | $2F77 |
| `space-intruders-sg6.bin` | 10758 | $2B06 |
| `space-intruders-sg6-basic.bin` | 10511 | $2CE4 |

BSS abaixo de $4000 nos seis builds, conferido pelo `build.sh`.

## Adaptações e limites

- As descrições públicas do original são curtas (resenha e
  catálogo): esquadrão de 40, três canhões, tiro contínuo,
  bombas, placar, formação que não desce e demonstração são as
  regras documentadas; pontos por fileira (30/20/20/10/10),
  bônus de esquadrão, bunkers erodíveis, aceleração progressiva,
  bomba do membro mais baixo da coluna e anulação tiro×bomba são
  a interpretação desta conversão onde as fontes são omissas.
- Desenhos, fonte, sons e textos são próprios desta conversão.
- Modo de jogo do MC-1000 na fita principal: página de variáveis
  reinicializada, placar espelhado nas variáveis do modo, IRQ da
  ROM não encadeada e tick próprio de 368 Hz; matriz do teclado
  lida direto pelo AY-3-8910, com o registrador 7 reescrito a
  cada varredura; desenho incremental (entidades apagadas e
  redesenhadas; a faixa do esquadrão só redesenha ao varrer).
- As fitas usam `-Cz--fast`, pensado para emulador; em hardware
  real pode ser preciso regerar sem o `--fast`.

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 com a matriz
de teclado simulada, o mesmo roteiro nas três versões: título,
ajuda, início pelo teclado, esquadrão de 40, movimento,
varredura sem descer, tiro contínuo, alienígena abatido, bombas,
pausa, bunker erodido, canhão perdido, esquadrão destruído com
bônus, esquadrão 2, fim de jogo, demonstração jogando sozinha e,
em máquina fresca, início, movimento e fogo contínuo pelo
joystick — **31/31 verificações em cada versão** (CG6, RG6 e
SG6), com previews de título e de jogo gerados do próprio teste
e conferidos visualmente.

O que o smoke **não** prova: carregamento real da fita, cores e
ritmo exatos no MAME4droid/hardware, leitura do joystick físico
e a renderização SG6 fora do harness (o EMU1000 não renderiza
SG6). Isso só o teste na máquina/emulador do usuário confirma.
