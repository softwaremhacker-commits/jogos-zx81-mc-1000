# BATTLE OF BRITAIN — Sinclair ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 52 do conjunto **ZX 81 - MC 1000**. Recriação original,
escrita do zero em C (z88dk, alvo `+mc1000`), a partir de
descrições públicas do jogo. Nenhuma ROM foi baixada e nenhum
código, desenho ou som do original foi copiado.

## Troca declarada: Emlyn Hughes International Soccer → Battle of Britain

A sequência 52 pedia *Emlyn Hughes International Soccer*, mas
**nenhuma edição ZX81 dele se confirmou** nas descrições públicas
consultadas: o jogo da Audiogenic (1988) saiu para Commodore 64,
Amstrad CPC, ZX Spectrum, Atari ST e Amiga, sem ZX81 (Wikipedia e
demais listas de plataformas). O primeiro substituto cogitado,
*Star Soccer* (Watson Software Services, original do ZX81), já
estava sendo convertido por outro agente da mesma sequência
(pasta `star-soccer` já criada), por isso entra **Battle of
Britain**, clássico com edição ZX81 confirmada e ainda não
convertido (conferido nos slugs do repositório — só há
`battleships` — e nas pastas já criadas da sequência 52:
`soccer-zx81`, `star-soccer` e `tyrant-of-athens`, sem repetir os
demais pedidos da sequência: Match Day, Sensible Soccer e Kick
Off): *Battle of Britain* (Microgame Simulations, 1981, Robert
Erskine), estratégia solo descrita publicamente com mapa em alta
resolução da tela, níveis variáveis de dificuldade, **9
esquadrões de defesa**, alvos e rotas de bombardeiros escolhidos
aleatoriamente e instruções no programa (lista de jogos do ZX81;
Centre for Computing History, catálogo da edição; resenhas de
1982).

## O jogo

Comande os **9 esquadrões de caça** no mapa do sul da Inglaterra
por **10 dias** de incursões. Cada dia, grupos de bombardeiros
entram pelo leste ou pelo sul rumo a um alvo sorteado — Londres,
radar, porto, fábrica, aeródromo ou cidade — e avançam a cada
ação sua; se chegarem, bombardeiam e voltam para casa.

- **Esquerda/direita:** escolhe o esquadrão (cursor sob o
  marcador numerado).
- **Fogo:** intercepta o grupo de bombardeiros mais próximo do
  esquadrão escolhido. A chance depende da força do esquadrão,
  da distância e da dificuldade; abate bombardeiros, gasta
  combustível e pode sofrer perdas.
- **Cima:** espera um turno e reabastece todos os esquadrões.
- **Baixo:** repara o alvo mais danificado (custa um turno).
- Ao fim de cada dia os esquadrões reabastecem e recebem
  reforços; as incursões crescem e, nos dias finais, miram
  Londres com mais frequência.
- **Londres a zero** ou **sem caças**: derrota. **Resistir aos
  10 dias**: vitória.
- **Dificuldade ajustável no título** (tecla `A`, 1 a 3): mais
  grupos por incursão, grupos mais fortes e interceptação mais
  difícil.

## Controles

Quem começa escolhe o controle, e não se mistura no meio da
partida (o joystick 1 divide linhas com o teclado; **Q é o
baixo do joystick 1**):

- **Título:** `H` ajuda; `A` muda a dificuldade (1–3); `M`,
  espaço ou ENTER começa pelo **teclado**; o **fogo do
  joystick** começa pelo joystick.
- **Teclado:** `O`/`P` escolhe o esquadrão, `M` ou espaço
  intercepta, `I` espera/reabastece, `A` repara.
- **Joystick 1:** esquerda/direita escolhe, fogo intercepta,
  cima espera/reabastece, baixo (linha do `Q`) repara.
- **T** abandona para o título.

## Versões e fitas

Três versões do mesmo fonte, cada uma com a fita principal
(modo de jogo, `TLOAD`) e a alternativa BASIC (`LOAD` + `RUN`),
em WAV e CAS gerados com `-Cz--fast`:

| Versão | Modo de vídeo | Fitas |
|---|---|---|
| Colorida | CG6 128×192, 4 cores (CSS=0, porta $80=$98) | `battle-of-britain.wav/.cas`, `battle-of-britain-basic.wav/.cas` |
| Fiel monocromática | RG6/HGR 256×192 (porta $80=$9E) | `battle-of-britain-mono*.wav/.cas` |
| Blocos | SG6 64×48 elementos (porta $80=$60) | `battle-of-britain-sg6*.wav/.cas` |

Na versão CG6 o mar é azul, a terra verde, os caças amarelos
numerados, os alvos amarelos com centro vermelho e os
bombardeiros vermelhos. Na versão SG6 a tela é toda de blocos
(o pino A/S é global na porta $80, sem misturar texto com
blocos): placar e telas são desenhados em letras de bloco. **O
EMU1000 não renderiza SG6**; essa versão foi conferida no
harness próprio do smoke test, pelo datasheet do MC6847.

Para carregar: copie o WAV para a pasta das ROMs, inicie a
máquina até o prompt do BASIC, monte e rebobine a fita, digite
`TLOAD` e dê Play; ou monte a fita `-basic`, digite `LOAD`, dê
Play e depois `RUN`.

## Tamanhos (limite duro de 16 KB)

| Binário | Bytes | BSS_END |
|---|---|---|
| `battle-of-britain.bin` | 10631 | $2A87 |
| `battle-of-britain-basic.bin` | 10384 | $2C65 |
| `battle-of-britain-mono.bin` | 10673 | $2AB1 |
| `battle-of-britain-mono-basic.bin` | 10426 | $2C8F |
| `battle-of-britain-sg6.bin` | 10764 | $2B0C |
| `battle-of-britain-sg6-basic.bin` | 10517 | $2CEA |

BSS abaixo de $4000 nos seis builds, conferido pelo `build.sh`.

## Adaptações e limites

- As descrições públicas confirmam o núcleo — mapa, dificuldade
  variável, 9 esquadrões de defesa, alvos e rotas de
  bombardeiros aleatórios, jogo solo de estratégia. Os 10 dias,
  os seis alvos nomeados, combustível e força por esquadrão,
  reparo de alvo, probabilidades de interceptação e perdas,
  dano por bombardeio e reforços diários são valores próprios
  desta conversão, fiéis a esse núcleo.
- Desenhos (mapa estilizado do sul da Inglaterra, marcadores,
  fonte), sons e textos são próprios desta conversão.
- Modo de jogo do MC-1000 na fita principal: página de
  variáveis reinicializada, placar espelhado nas variáveis do
  modo, IRQ da ROM não encadeada e tick próprio de 368 Hz;
  matriz do teclado lida direto pelo AY-3-8910, com o
  registrador 7 reescrito a cada varredura; desenho incremental
  (só marcador e cursor que mudam).
- As fitas usam `-Cz--fast`, pensado para emulador; em
  hardware real pode ser preciso regerar sem o `--fast`.

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 com a
matriz de teclado simulada, o mesmo roteiro nas três versões,
jogando de verdade e sem pokes: título, `A` girando a
dificuldade 1→2→3→1, ajuda, início pelo teclado (dia 1,
Londres 100, incursão ativa), cursor com `O`/`P`, espera com
`I`, reparo com `A`, um piloto que só observa variáveis e
aperta teclas interceptando em rodízio com os 9 esquadrões
(reabastecendo quando um esquadrão fica sem combustível) até
resistir aos 10 dias — CG6/RG6: 214 abatidos, dano 114,
Londres 49; SG6: 219 abatidos, dano 111, Londres 40 —, em
máquina fresca só esperar (dano 180 e 12 alvos atingidos até o
dia 5), volta ao título e, em outra máquina fresca, início
pelo fogo do joystick, escolha de esquadrão com
esquerda/direita, reparo com `Q` (baixo do joystick 1) e
interceptações pelo joystick — **24/24 verificações em cada
versão** (CG6, RG6 e SG6), com previews de título e de jogo
gerados do próprio teste e conferidos visualmente.

O que o smoke **não** prova: carregamento real da fita, cores e
ritmo exatos no MAME4droid/hardware, leitura do joystick físico
e a renderização SG6 fora do harness (o EMU1000 não renderiza
SG6). Isso só o teste na máquina/emulador do usuário confirma.
