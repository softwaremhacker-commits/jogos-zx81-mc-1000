# Fungaloids MC-1000

Conversão do **Fungaloids** (1982, Cassette Four do Sinclair
ZX81) para o **CCE MC-1000**, recriada do zero em C (z88dk,
alvo `+mc1000`) a partir de descrições públicas das regras:
a nave voa no topo da tela soltando bombas anti-fungo sobre
fungos que crescem do solo em direção ao céu; fungo
destruído lança esporos para o ar, que é preciso desviar;
não se deve bombardear as instalações no solo; e é preciso
reabastecer combustível e bombas destruindo os fungos.
Nenhuma ROM foi baixada e nenhum código, gráfico ou som
original foi copiado; desenhos, valores e sons são
originais. **Preparado pelo Dr. Marcelo Coelho Silva,
advogado OAB-ES 28266.**

Conjunto **ZX 81 - MC 1000**, sequência 03. Motor
reaproveitado dos portes anteriores (Galaxians/QS Scramble
MC-1000): modo de jogo do MC-1000 inicializado com a IRQ da
ROM **não** encadeada (tick próprio de 368 Hz, placar
espelhado em `MC_SCOREA`/`MC_SCOREB`), desenho incremental
(colunas de fungo/instalação só redesenhadas quando mudam;
nave, bombas e esporos apagados nas suas caixas), leitura
direta da matriz pelo AY-3-8910 com o reg7 reescrito a cada
varredura e temporização compensada por dt (teto de 5
passos/quadro). O `plot`/`rect_fast` em assembly é o mesmo
nas duas versões — o layout do byte é idêntico (4 pixels
lógicos de 2 bits) e na RG6 a cor é traduzida no wrapper
(azul→preto, resto→branco); em C puro a RG6 levava segundos
desenhando as colunas dos fungos.

## Duas versões: fiel monocromática RG6 e paralela colorida CG6

Mesmo fonte (`src/fungaloids.c`, `-DVIDEO_RG6=0/1`), mesma
lógica e mesmas coordenadas lógicas 128×192:

- **Fiel monocromática — RG6** (`fungaloids-rg6.wav`, prévia
  `preview-rg6.png`): 256×192, branco sobre preto, porta
  `0x80 = 0x9E` (CSS=1), como no ZX81. Cada pixel lógico
  vira 2 pixels RG6. O solo é contorno com pontilhado, não
  maciço branco; fungos, instalações e nave se distinguem
  só pelo desenho.
- **Paralela colorida — CG6** (`fungaloids-cg6.wav`, prévia
  `preview-cg6.png`): 128×192, 4 cores, porta `0x80 = 0x98`
  (CSS=0: verde, amarelo, azul, vermelho). O CG6 não tem
  preto: o céu é **azul**, os chapéus dos fungos são
  **vermelhos** de pintas amarelas sobre caules **verdes**
  segmentados, as instalações são **amarelas** de telhado
  vermelho e a nave é amarela/vermelha. A cor acrescenta
  leitura: esporo verde/amarelo se destaca do céu e o
  alerta de combustível baixo fica vermelho.

### E os semigráficos SG4/SG6?

Avaliados e **não usados** neste título. O SG6 (64×48
elementos, 4 cores + preto, uma cor por célula de 2×3
elementos) é a grade de blocos do ZX81 já com cor, e as
colunas de fungo cresceriam bem nela. O problema é o resto:
a nave de 14×7 px lógicos viraria 7×2 elementos, a bomba
1×2, o esporo 1×1 dividindo a cor da célula com o céu, e o
HUD de recursos (barra de combustível, estoque de bombas,
cota) perderia a leitura fina justamente onde o jogo pede
gestão de recursos. O SG4 (64×32, 8 cores + preto) é ainda
mais grosso na vertical. Registro de hardware: no MC-1000
de fábrica o SG4/SG6 **não** mistura texto com blocos
(mistura é fiação CoCo/Dragon); o A/S da porta `$80` é
global — tela inteira em texto, SG4 ou SG6 —, então placar
e medidores em semigráfico só em letras de bloco ou com HUD
em outro modo. E fica a limitação declarada de sempre: o
EMU1000 só renderiza SG4; uma versão SG6 exigiria harness
próprio de teste e apareceria deformada no EMU1000. A fiel
fica em **RG6 pixel** e a colorida em **CG6 pixel**. Se o
Marcelo quiser uma terceira versão SG6 de blocos mesmo
assim, ela é viável com HUD em letras de bloco — é decisão
dele.

## O jogo

- A nave voa na faixa superior, livre nos quatro sentidos.
  Os **fungos crescem** do solo em 7 colunas (3 colunas são
  instalações próprias), segmento a segmento, até o teto da
  faixa de voo; fungo maduro (11+ segmentos) solta esporo de
  tempos em tempos e fungo no teto solta esporo ao tentar
  crescer. Bater no chapéu de um fungo alto custa uma vida.
- **Bomba anti-fungo** (até 3 caindo, cadência própria, com
  a inércia lateral da nave): dano direto de 3 segmentos e
  respingo de 1 nas colunas vizinhas. Destruir o fungo vale
  80 + 10 por segmento de altura (dano pontua 20/segmento)
  e **reabastece +7 de combustível e +2 bombas** — é assim
  que se repõem os recursos.
- **Gestão de recursos:** o combustível esgota sem parar
  (barra COMB no topo, alerta sonoro e barra vermelha
  abaixo de 25; zerado, a nave cai) e as bombas são um
  estoque finito (sem bombas e sem nada caindo, não há como
  reabastecer: perde a vida). Começa com 100 de combustível
  e 24 bombas; tetos de 120 e 60.
- **Esporos:** fungo destruído lança 1–2 esporos para o ar
  (1–3 da fase 3 em diante), com deriva lateral e gravidade
  leve. Esporo na nave custa uma vida — desvie subindo,
  descendo ou saindo de lado.
- **Instalações:** bombardear uma das 3 instalações próprias
  a destrói e penaliza pesado (−300 pontos, −15 de
  combustível, −4 bombas). Perder as 3 é **fim de jogo**
  imediato, quantas vidas restem. Elas são refeitas a cada
  fase.
- **Fases:** cumprir a cota de fungos destruídos (12 na
  fase 1, +2 por fase) vira a fase, com bônus de +30 de
  combustível e +10 bombas, instalações refeitas e bandeira
  no solo. A cada fase os fungos crescem mais rápido, os
  maduros soltam esporos mais seguido e, da fase 4, o
  combustível drena mais rápido (com tetos para continuar
  jogável).
- **3 vidas**, **vida extra a cada 7.000 pontos** (máx. 6),
  recorde enquanto o programa estiver ligado. Ao renascer, a
  nave volta ao topo com invencibilidade breve e o mínimo de
  recursos para continuar (70 de combustível, 12 bombas, se
  estiver abaixo disso); fungos e instalações ficam como
  estão.
- Som AY original: bomba caindo, alerta de combustível,
  explosão, reabastecimento, morte, fase e vida extra.

## Controles

Quem começa o jogo escolhe o modo, porque a tecla **Q é
eletricamente o mesmo ponto do "baixo" do joystick 1**
(linha Y1 da matriz: sobe=I, desce=Q, esquerda=Y, direita=1,
fogo=9).

| Ação | Teclado (começar por `M`/espaço) | Joystick 1 (começar pelo fogo) |
|---|---|---|
| Esquerda / direita | `O` / `P` (ou `Y`/`1`) | esquerda / direita (ou `Y`/`1`) |
| Subir / descer | `Q` / `A` | cima / baixo |
| Soltar bomba | `M` ou espaço | botão de fogo (ou `9`) |
| Título/fim: começar/voltar | `M` ou espaço | botão de fogo (ou `9`) |

Não misture os modos no meio da partida. Se o joystick de
tela do MAME4droid não responder mesmo começando pelo fogo,
confira nas configurações da máquina/DIP switches a opção
**"JOYSTICK A (P1) keyboard mapping" = On**.

## Como carregar no MAME4droid Current (Android)

Arquivos principais: **`fungaloids-rg6.wav`** (fiel
monocromática) ou **`fungaloids-cg6.wav`** (colorida).

1. Copie o `.wav` escolhido para a pasta **`MAME4droid/roms`**
   do celular (nome exato, sem sufixo `(1)`).
2. Abra o MAME4droid e inicie o **MC-1000 vazio**
   (`[Inicia vazio]`), até o prompt `OK` do BASIC.
3. Menu do MAME (**START+COIN** juntos) → **File Manager →
   Cassette** → selecione o `.wav`.
4. **Tape Control → Rewind**.
5. No BASIC, digite **`TLOAD`** e aperte Enter.
6. Menu do MAME → **Tape Control → Play** e aguarde carregar.
7. Na tela de título, comece com **`M`** (teclado) ou com o
   **fogo do joystick** (joystick).

### Se não carregar

- **Versão alternativa (BASIC):** `fungaloids-rg6-basic.wav`
  ou `fungaloids-cg6-basic.wav`, monte do mesmo jeito,
  rebobine, digite **`LOAD`**, dê Play e, no prompt `OK`,
  digite **`RUN`**.
- Confira rebobinar antes de tentar de novo e dar Play depois
  do `TLOAD`/`LOAD`.

O `.cas` é o mesmo programa para outros emuladores; no MAME,
`.wav`. As fitas foram geradas com `-Cz--fast` (timing
rápido, para emulador); para hardware real, recompilar sem
esse flag.

## Limites declarados

- Um jogador só; sem os padrões exatos do original — grade
  de colunas, ritmo de crescimento, valores de pontos,
  reabastecimento (+7/+2), penalidade da instalação e cota
  por fase são regras próprias inspiradas na mecânica
  descrita publicamente. A nave fica confinada à faixa
  superior (não pousa nem desce até o solo).
- Na CG6, **céu azul** em vez de preto; na RG6, solo em
  contorno pontilhado. Sprites pequenos (nave 14×7 px
  lógicos), desenhos originais.
- O respingo da bomba atinge fungos vizinhos, mas nunca
  destrói instalação vizinha — só o impacto direto na
  coluna dela conta, para a penalidade ser sempre culpa de
  mira, não de respingo.
- As variantes BASIC (`LOAD`+`RUN`) terminam o BSS em
  `0x37D0` (CG6) e `0x37EC` (RG6): cabem nos 16 KB com
  folga de pilha de ~2 KB.

## Testes — o que o smoke prova e o que não prova

`tests/smoke_z80.py` roda o binário gaming num emulador Z80
genérico (sem BIOS): simula AY-3-8910 com a direção do reg7
imposta (começando errada de propósito), porta `0x80` e IRQ
de 368 Hz, e lê variáveis do `.map`. A mesma bateria roda nas
duas versões:

```
python3 tests/smoke_z80.py fungaloids-cg6 /tmp/cg6.ppm cg6
python3 tests/smoke_z80.py fungaloids-rg6 /tmp/rg6.ppm rg6
```

**33/33 verificações OK em cada versão**: vídeo (porta `0x98`
CG6 / `0x9E` RG6), página do modo de jogo inicializada,
vetor IM1 próprio, título desenhado (cores CG6 / branco
RG6), partida nos dois modos de entrada (nave nos quatro
sentidos no teclado e no joystick, bomba nos dois consumindo
o estoque), **fungos crescendo**, **bomba destruindo fungo,
pontuando, baixando a cota, reabastecendo combustível e
bombas e lançando esporos**, **instalação bombardeada
penalizando** e a última caindo em fim de jogo, **combustível
zerado e sem bombas matando e renascendo reabastecido**,
**cota cumprida virando a fase 2** com instalações refeitas,
esporo matando com 1 vida, fim de jogo e volta ao título. As
prévias saem do framebuffer desse teste.

**O que ele não prova:** a carga da fita, as cores exatas, o
ritmo e o som no aparelho e a leitura real do
teclado/joystick **não estão provados até rodar no MAME4droid
do Marcelo** — em especial a RG6, que depende do modo RG6 do
MC6847 no emulador. Se algo sair deslocado, com cor errada ou
sem responder ao controle, uma foto da tela resolve o
diagnóstico.

## Arquivos

- `src/fungaloids.c` — código-fonte completo e original
  (~1.500 linhas, as duas versões por `-DVIDEO_RG6`).
- `fungaloids-cg6.bin` / `.cas` / `.wav` — colorida
  principal (modo de jogo/TLOAD, origem `0x0100`, 13.554
  bytes; BSS termina em `0x35F2`, folga de pilha até `0x3FFF`
  nos 16 KB).
- `fungaloids-cg6-basic.bin` / `.cas` / `.wav` — colorida
  reserva `LOAD` + `RUN` (13.307 bytes; BSS até `0x37D0`).
- `fungaloids-rg6.bin` / `.cas` / `.wav` — monocromática
  principal (TLOAD, 13.582 bytes; BSS até `0x360E`).
- `fungaloids-rg6-basic.bin` / `.cas` / `.wav` —
  monocromática reserva (13.335 bytes; BSS até `0x37EC`).
- `fungaloids-*.map` — símbolos dos builds (o smoke lê as
  variáveis por eles).
- `build.sh` — recompila as quatro variantes com o z88dk
  local do projeto do Freeway
  (`../../../../projects/freeway-mc1000`).
- `tests/smoke_z80.py` — smoke test em emulador Z80 genérico,
  parametrizado por modo (`cg6`/`rg6`).
- `preview-cg6.png` / `preview-title-cg6.png` — prévia da
  partida e do título da colorida (framebuffer do smoke, ×4);
  `preview.png` / `preview-title.png` são cópias dessas.
- `preview-rg6.png` / `preview-title-rg6.png` — idem, da
  monocromática.
