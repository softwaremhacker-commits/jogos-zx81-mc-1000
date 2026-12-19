# Space Raiders MC-1000

Conversão do **Space Raiders** (Psion/Sinclair, 1981, clone de
Space Invaders para o Sinclair ZX81) para o **CCE MC-1000**,
recriada do zero em C (z88dk, alvo `+mc1000`) a partir de
descrições públicas das regras. Nenhuma ROM foi baixada e
nenhum código, gráfico ou som original foi copiado; desenhos
e sons são originais. **Preparado pelo Dr. Marcelo Coelho
Silva, advogado OAB-ES 28266.**

Conjunto **ZX 81 - MC 1000**, sequência 02. Motor reaproveitado
dos portes anteriores (Galaxians/Mazogs MC-1000, sequência 01):
modo de jogo do MC-1000 inicializado com a IRQ da ROM **não**
encadeada (tick próprio de 368 Hz, placar espelhado em
`MC_SCOREA`/`MC_SCOREB`), desenho incremental (a formação só é
redesenhada quando dá um passo ou alguém morre nela; nave,
tiro, bombas, nave-mãe e explosões só nas suas caixas; escudos
e HUD só quando mudam), leitura direta da matriz pelo AY-3-8910
com o reg7 reescrito a cada varredura e temporização
compensada por dt.

## Três versões: fiel RG6, colorida CG6 e fiel-colorida SG6

Mesmo fonte (`src/space-raiders.c`, `-DVIDEO_MODE=0/1/2`),
mesma lógica e mesmas coordenadas lógicas 128×192:

- **Fiel monocromática — RG6** (`space-raiders-rg6.wav`,
  prévia `preview-rg6.png`): 256×192, branco sobre preto,
  porta `0x80 = 0x9E` (CSS=1), como no ZX81. Cada pixel
  lógico vira 2 pixels RG6 e as fileiras se distinguem só
  pelo desenho.
- **Paralela colorida — CG6** (`space-raiders-cg6.wav`,
  prévia `preview-cg6.png`): 128×192, 4 cores, porta
  `0x80 = 0x98` (CSS=0: verde, amarelo, azul, vermelho),
  fileiras por cor (vermelho/amarelo/verde/amarelo/verde).
  O CG6 não tem preto: o céu é **azul**.
- **Fiel-colorida — SG6** (`space-raiders-sg6.wav`, prévia
  `preview-sg6.png`): semigráfico 6 do MC6847, grade de
  **64×48 blocos** — a grade de blocos do ZX81 já com cor —,
  porta `0x80 = 0x60` (A/G=0, A/S=1, INT/EXT=1, CSS=0), fundo
  preto e fileiras por cor em blocos de 4×3. No MC-1000 de
  fábrica o A/S da porta `$80` é **global**: a tela inteira é
  SG6, sem misturar texto com blocos (a mistura é fiação
  CoCo/Dragon), então placar, fase, vidas e mensagens vão em
  **letras de bloco**, sem troca de porta no meio do quadro.
  Limitação declarada: o **EMU1000 só renderiza SG4**; esta
  versão foi testada em harness próprio que decodifica o SG6
  e no EMU1000 aparece como SG4. Outra limitação do SG6: cada
  célula de caractere (2×3 blocos) tem **uma cor só**, então
  onde fileiras vizinhas (ou a nave-mãe e o HUD) dividem a
  célula, a cor de uma vaza para a outra — visível na prévia.

## O jogo

- **Formação de 50 invasores** (5 fileiras × 10, três desenhos
  originais, animação de 2 quadros a cada passo) marchando de
  um lado para o outro; ao bater na borda, **desce** e inverte.
- **Aceleração clássica:** o intervalo do passo cai conforme a
  formação é abatida (de ~15 para ~3 passos de lógica entre
  marchas, com o baixo de 4 notas do AY a cada passo, também
  acelerando).
- **4 escudos** com arco e entalhe que **se desgastam tiro a
  tiro**: o tiro da nave e as bombas dos invasores abrem
  crateras pixel a pixel, e a formação raspando os escudos
  também os corrói. Escudos refeitos a cada fase.
- **Nave-mãe de bônus** cruzando o topo de tempos em tempos,
  valendo **50 a 300 pontos** (o valor ganho aparece na tela).
- **Um tiro por vez** para a nave do jogador, regra clássica;
  bombas em zigue-zague dos invasores mais baixos de cada
  coluna (até 3–5 simultâneas conforme a fase).
- **Pontos por fileira:** 30/20/20/10/10, de cima para baixo.
  **3 vidas**, **vida extra a cada 1.500 pontos** (máx. 6),
  recorde enquanto o programa estiver ligado.
- **Fases:** formação abatida vira a fase; cada fase começa
  com a formação mais baixa e mais rápida e bombas mais
  frequentes (com tetos para continuar jogável). Se a
  formação alcançar a nave, é **invasão** e a partida acaba,
  mesmo com vidas sobrando.
- Som AY original: tiro, baixo de 4 notas do passo, explosão,
  morte, vida extra, troca de fase e nave-mãe.

## Controles

Quem começa o jogo escolhe o modo, porque a tecla **Q é
eletricamente o mesmo ponto do "baixo" do joystick 1** (linha
Y1 da matriz: esquerda=Y, direita=1, fogo=9).

| Ação | Teclado (começar por `M`/espaço) | Joystick 1 (começar pelo fogo) |
|---|---|---|
| Mover a nave | `O`/`P` (ou `Y`/`1`) | esquerda/direita (ou `Y`/`1`) |
| Atirar | `M` ou espaço | botão de fogo (ou `9`) |
| Título/fim: começar/voltar | `M` ou espaço | botão de fogo (ou `9`) |

Segurar o fogo atira assim que o tiro anterior sai ou acerta.
Não misture os modos no meio da partida. Se o joystick de tela
do MAME4droid não responder mesmo começando pelo fogo, confira
nas configurações da máquina/DIP switches a opção
**"JOYSTICK A (P1) keyboard mapping" = On**.

## Como carregar no MAME4droid Current (Android)

Arquivos principais: **`space-raiders-rg6.wav`** (fiel
monocromática), **`space-raiders-cg6.wav`** (colorida) ou
**`space-raiders-sg6.wav`** (blocos).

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

- **Versão alternativa (BASIC):** `space-raiders-rg6-basic.wav`,
  `space-raiders-cg6-basic.wav` ou
  `space-raiders-sg6-basic.wav`, monte do mesmo jeito,
  rebobine, digite **`LOAD`**, dê Play e, no prompt `OK`,
  digite **`RUN`**.
- Confira rebobinar antes de tentar de novo e dar Play depois
  do `TLOAD`/`LOAD`.

O `.cas` é o mesmo programa para outros emuladores; no MAME,
`.wav`. As fitas foram geradas com `-Cz--fast` (timing rápido,
para emulador); para hardware real, recompilar sem esse flag.

## Limites declarados

- Formação de **10 colunas** (50 invasores) em vez das 11 do
  arcade, para a marcha caber nos 128 pixels lógicos com
  folga nas bordas; desenhos originais de 8×7 pixels.
- Na CG6, **céu azul** em vez de preto (o modo não tem preto).
  No SG6, vazamento de cor por célula e HUD em letras de
  bloco (ver seção de vídeo) e a limitação do EMU1000 (SG4).
- Apagar entidades com retângulo do fundo pode apagar um
  pixel de escudo atrás; os escudos são redesenhados quando
  isso acontece. Sprites pré-compostos com o fundo têm o
  mesmo efeito sob a sua caixa.
- Um jogador só; sem os padrões exatos de bomba do original —
  coluna sorteada, cadência e bônus da nave-mãe são regras
  próprias inspiradas na mecânica clássica.
- A tela de título leva alguns segundos para aparecer após a
  carga (desenho em C no Z80 de 3,58 MHz).

## Testes — o que o smoke prova e o que não prova

`tests/smoke_z80.py` roda o binário gaming num emulador Z80
genérico (sem BIOS): simula AY-3-8910 com a direção do reg7
imposta (começando errada de propósito), porta `0x80` e IRQ de
368 Hz, e lê variáveis do `.map`. A mesma bateria roda nas
três versões; o SG6 é decodificado no harness (blocos 64×48,
cor por célula), já que o EMU1000 só renderiza SG4:

```
python3 tests/smoke_z80.py space-raiders-rg6 /tmp/rg6.ppm rg6
python3 tests/smoke_z80.py space-raiders-cg6 /tmp/cg6.ppm cg6
python3 tests/smoke_z80.py space-raiders-sg6 /tmp/sg6.ppm sg6
```

**32/32 verificações OK em cada versão**: vídeo (porta `0x9E`
RG6 / `0x98` CG6 / `0x60` SG6), página do modo de jogo
inicializada, vetor IM1 próprio, título desenhado (branco
RG6 / cores CG6 / letras de bloco SG6), partida nos dois
modos de entrada (nave nos dois sentidos e tiro no teclado e
no joystick), **um tiro por vez**, abate na formação
pontuando 10, **passo da marcha, descida na borda e
aceleração ao ser abatida** (mais passos com 10 vivos que com
50 no mesmo tempo), **escudo desgastando** com o tiro,
**nave-mãe cruzando e pagando bônus**, vida extra aos 1.500,
fim de fase com a formação refeita, morte por bomba, fim de
jogo, volta ao título e **invasão** encerrando a partida. As
prévias saem do framebuffer desse teste.

**O que ele não prova:** a carga da fita, as cores exatas, o
ritmo e o som no aparelho e a leitura real do
teclado/joystick **não estão provados até rodar no MAME4droid
do Marcelo** — em especial a RG6 e a SG6, que dependem dos
modos RG6/SG6 do MC6847 no emulador. Se algo sair deslocado,
com cor errada ou sem responder ao controle, uma foto da tela
resolve o diagnóstico.

## Arquivos

- `src/space-raiders.c` — código-fonte completo e original
  (~2.000 linhas, as três versões por `-DVIDEO_MODE`).
- `src/gen_sprites.py` — gera `src/sprites.h` (desenhos
  originais pré-compostos CG6/RG6 e padrões de bloco SG6).
- `space-raiders-rg6.bin` / `.cas` / `.wav` — fiel
  monocromática principal (modo de jogo/TLOAD, origem
  `0x0100`, 15.072 bytes; BSS termina em `0x3BE0`).
- `space-raiders-rg6-basic.bin` / `.cas` / `.wav` — fiel
  reserva `LOAD` + `RUN` (14.825 bytes; BSS até `0x3DBE`).
- `space-raiders-cg6.bin` / `.cas` / `.wav` — colorida
  principal (TLOAD, 14.562 bytes; BSS até `0x39E2`).
- `space-raiders-cg6-basic.bin` / `.cas` / `.wav` — colorida
  reserva (14.315 bytes; BSS até `0x3BC0`).
- `space-raiders-sg6.bin` / `.cas` / `.wav` — blocos
  principal (TLOAD, 14.041 bytes; BSS até `0x37D9`).
- `space-raiders-sg6-basic.bin` / `.cas` / `.wav` — blocos
  reserva (13.794 bytes; BSS até `0x39B7`).
- `space-raiders-*.map` — símbolos dos builds (o smoke lê as
  variáveis por eles).
- `build.sh` — recompila as seis variantes com o z88dk local
  do projeto do Freeway (`../../../../projects/freeway-mc1000`).
- `tests/smoke_z80.py` — smoke test em emulador Z80 genérico,
  parametrizado por modo (`rg6`/`cg6`/`sg6`).
- `preview-rg6.png` / `preview-title-rg6.png` — prévia da
  partida e do título da fiel (framebuffer do smoke, ×4);
  `preview.png` / `preview-title.png` são cópias dessas.
- `preview-cg6.png` / `preview-title-cg6.png` — idem, da
  colorida.
- `preview-sg6.png` / `preview-title-sg6.png` — idem, da de
  blocos (64×48 ampliado ×8, decodificado pelo harness).
