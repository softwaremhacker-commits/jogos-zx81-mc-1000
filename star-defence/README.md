# STAR DEFENCE — Sinclair ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 48 do conjunto **ZX 81 - MC 1000**. Recriação original,
escrita do zero em C (z88dk, alvo `+mc1000`), a partir de
descrições públicas do jogo. Nenhuma ROM foi baixada e nenhum
código, desenho ou som do original foi copiado.

## Troca declarada: Congo Bongo → Star Defence

A sequência 48 pedia *Congo Bongo*, mas **nenhuma edição ZX81
dele se confirmou** nas descrições públicas consultadas: as
plataformas confirmadas são arcade (Sega, 1983), Apple II,
Atari 8-bit/2600/5200, ColecoVision, Commodore 64, IBM PC,
Intellivision, MSX, SG-1000, TI-99/4A e VIC-20. No lugar entra
**Star Defence**, clássico com edição ZX81 confirmada e ainda
não convertido (conferido nos slugs do repositório, nas pastas
já criadas da sequência 48 e sem repetir os demais pedidos da
sequência — Zaxxon, Tapper e Spy Hunter): jogo da **JRS
Software, de 1983, para ZX81 16K**, descrito publicamente
assim — defender a nave e o planeta de alienígenas que voam em
rasante, com o planeta embaixo, a nave podendo subir e descer,
tela de radar com placar, vidas e posição dos alienígenas,
canhão laser e bombas inteligentes, antes que destruam a nave
ou o campo de força do planeta entregando **20 bombas**; são
**três vidas**, destruir **20 alienígenas** traz uma onda mais
difícil e cada alienígena vale **10 pontos**.

## O jogo

A nave fica à esquerda, sobre o planeta, e sobe/desce (e avança
e recua um pouco). Alienígenas vêm da direita em **voo rasante**
(subindo e descendo) largando bombas. **Toque de fogo** dispara
o **laser**; **segurar o fogo** detona uma **bomba inteligente**
que limpa a tela (estoque de 3, +1 por onda até o teto de 3).
Bomba que atinge o **campo de força** enfraquece o escudo
(barra sobre o planeta): **20 impactos destroem o planeta** e
acabam o jogo. Bomba ou alienígena na nave custa **1 das 3
vidas** (com invulnerabilidade breve ao renascer). Cada
alienígena vale **10 pontos**; destruir **20** fecha a onda e
abre outra mais difícil (mais alienígenas, mais rápidos, bombas
mais frequentes), com reparo parcial do escudo (+4 até 20).
Vida extra a cada 500 pontos. Placar, vidas, onda, alienígenas
da onda e bombas smart no cabeçalho; **radar** embaixo mostra
nave e alienígenas; o rodapé mostra o escudo e avisos.

A **habilidade é ajustável no título** (tecla `A`, 1 a 3):
níveis maiores trazem mais alienígenas e bombas mais
frequentes.

## Controles

Quem começa escolhe o controle, e não se mistura no meio da
partida (o joystick 1 divide linhas com o teclado; **Q é o
baixo do joystick 1**):

- **Título:** `H` ajuda; `A` muda a habilidade (1–3); `M`,
  espaço ou ENTER começa pelo **teclado**; o **fogo do
  joystick** começa pelo joystick.
- **Teclado:** `O`/`P` recua/avança, `I` sobe, `A` desce
  (também `5`/`8`/`7`/`6`); `M` ou espaço: **toque = laser**,
  **segurar = bomba inteligente**.
- **Joystick 1:** direções movem a nave (baixo é a linha do
  `Q`); fogo: toque = laser, segurar = bomba inteligente.
- **T** abandona para o título.

## Versões e fitas

Três versões do mesmo fonte, cada uma com a fita principal
(modo de jogo, `TLOAD`) e a alternativa BASIC (`LOAD` + `RUN`),
em WAV e CAS gerados com `-Cz--fast`:

| Versão | Modo de vídeo | Fitas |
|---|---|---|
| Colorida | CG6 128×192, 4 cores (CSS=0, porta $80=$98) | `star-defence.wav/.cas`, `star-defence-basic.wav/.cas` |
| Fiel monocromática | RG6/HGR 256×192 (porta $80=$9E) | `star-defence-mono*.wav/.cas` |
| Blocos | SG6 64×48 elementos (porta $80=$60) | `star-defence-sg6*.wav/.cas` |

Na versão CG6 o espaço é azul, o planeta verde, a nave amarela
e os alienígenas vermelhos. Na versão SG6 a tela é toda de
blocos (o pino A/S é global na porta $80, sem misturar texto
com blocos): placar e rodapé são desenhados em letras de bloco
e os objetos são amostrados das coordenadas lógicas.
**O EMU1000 não renderiza SG6**; essa versão foi conferida no
harness próprio do smoke test, pelo datasheet do MC6847.

Para carregar: copie o WAV para a pasta das ROMs, inicie a
máquina até o prompt do BASIC, monte e rebobine a fita, digite
`TLOAD` e dê Play; ou monte a fita `-basic`, digite `LOAD`, dê
Play e depois `RUN`.

## Tamanhos (limite duro de 16 KB)

| Binário | Bytes | BSS_END |
|---|---|---|
| `star-defence.bin` | 13331 | $3513 |
| `star-defence-basic.bin` | 13084 | $36F1 |
| `star-defence-mono.bin` | 13385 | $3549 |
| `star-defence-mono-basic.bin` | 13138 | $3727 |
| `star-defence-sg6.bin` | 13367 | $3537 |
| `star-defence-sg6-basic.bin` | 13120 | $3715 |

BSS abaixo de $4000 nos seis builds, conferido pelo `build.sh`.

## Adaptações e limites

- A descrição pública é curta; avançar/recuar a nave, toque ×
  segurar o fogo para laser × bomba inteligente, estoque de
  bombas smart, reparo do escudo entre ondas, vida extra a
  cada 500 pontos, invulnerabilidade ao renascer, níveis de
  habilidade 1–3 e os ritmos de voo/bombas são valores próprios
  desta conversão, fiéis ao núcleo confirmado — planeta
  embaixo, nave que sobe e desce, radar com placar/vidas/
  posição, laser e bombas inteligentes, campo de força
  destruído por 20 bombas, 3 vidas, onda nova a cada 20
  alienígenas e 10 pontos por alienígena. A opção de dois
  jogadores da descrição não foi incluída.
- Desenhos, fonte, sons e textos são próprios desta conversão.
- Modo de jogo do MC-1000 na fita principal: página de
  variáveis reinicializada, placar espelhado nas variáveis do
  modo, IRQ da ROM não encadeada e tick próprio de 368 Hz;
  matriz do teclado lida direto pelo AY-3-8910, com o
  registrador 7 reescrito a cada varredura; desenho
  incremental (só os objetos que mudam, com redesenho
  periódico contra artefatos de cruzamento).
- As fitas usam `-Cz--fast`, pensado para emulador; em
  hardware real pode ser preciso regerar sem o `--fast`.

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 com a
matriz de teclado simulada, o mesmo roteiro nas três versões,
jogando de verdade e sem pokes: título, `A` girando a
habilidade 1→2→3→1, ajuda, início pelo teclado com 3 vidas,
escudo 20 e 3 bombas smart, alienígenas em rasante, mover
`O`/`P`/`I`/`A`, um piloto que só observa variáveis e aperta
teclas (mira com antecedência no voo rasante, desvia de quem
chega perto) matando 3 alienígenas a laser, segurar o fogo
para a bomba inteligente limpar a tela, piloto fechando os 20
e abrindo a onda 2 com escudo reparado, em máquina fresca um
piloto suicida sem atirar até acabarem as 3 vidas (fim de
jogo), volta ao título e, em outra máquina fresca, início pelo
fogo do joystick, mover pelas direções do joystick com `Q`
como baixo descendo e fogo atirando e matando —
**29/29 verificações em cada versão** (CG6, RG6 e SG6), com
previews de título e de jogo gerados do próprio teste e
conferidos visualmente.

O que o smoke **não** prova: carregamento real da fita, cores e
ritmo exatos no MAME4droid/hardware, leitura do joystick físico
e a renderização SG6 fora do harness (o EMU1000 não renderiza
SG6). Isso só o teste na máquina/emulador do usuário confirma.
