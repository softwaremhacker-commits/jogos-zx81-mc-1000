# Asteroids (Silversoft) — MC-1000

Conversão do **Asteroids** da **Silversoft** (Sinclair ZX81,
1982, 16K) para o **CCE MC-1000**, recriada do zero em C
(z88dk, alvo `+mc1000`) a partir de descrições públicas das
regras. Nenhuma ROM foi baixada e nenhum código, gráfico ou
som original foi copiado; desenhos vetoriais, valores de
pontuação e sons são originais.

**Preparado pelo Dr. Marcelo Coelho Silva, advogado OAB-ES 28266.**

Conjunto **ZX 81 - MC 1000**, sequência 09. Não publicado —
entrega local, aguardando a sincronização do conjunto.

## O original, conforme as descrições públicas

Nas descrições públicas consultadas (Novogamer e catálogos
do ZX81), o Asteroids da Silversoft é um clone do arcade em
que a nave fica **no meio de um campo de asteroides** e
precisa **destruir todos para sobreviver**: os asteroides
começam **grandes** e, ao serem atingidos, **partem-se em
dois**; atingidos de novo, **partem-se em dois outra vez**,
e um terceiro tiro os destrói. **De vez em quando uma nave
alienígena atravessa a tela** e pode ser destruída por
**pontos extras**. Ser atingido por um asteroide ou pela
nave alienígena custa **uma de três vidas**. A nave **gira
360 graus** e **avança para a frente** com impulso.

É um título **distinto do QS Asteroids** (Quicksilva),
convertido na sequência 03 deste conjunto: no QS, segundo as
resenhas da época, a nave é representada por um **número de
1 a 8** indicando a direção, os asteroides são aglomerados
de "O" e **não há nave alienígena**; aqui a nave é
**triangular** e a nave alienígena ocasional é parte central
das regras descritas. As descrições do Silversoft também
não mencionam hiperespaço nem vida extra — esta versão
também não os tem (a tecla `A`/baixo do joystick não faz
nada, e o smoke confere que ela não teleporta a nave).

## Esta versão

- **Nave triangular que gira em 16 direções**, com
  **impulso e inércia** (atrito leve, chama no motor) num
  campo que **envolve nas bordas** — sair de um lado entra
  do outro, inclusive o desenho perto da borda.
- **Asteroides em três tamanhos**: o grande parte em **2
  médios**, o médio em **2 pequenos** e o pequeno é
  destruído, derivando e girando devagar, em três formas
  irregulares originais. Destruir todos vira a fase, com
  mais asteroides grandes (3 na fase 1, até 6) e deriva
  mais rápida.
- **Nave alienígena ocasional** atravessando a tela em
  zigue-zague suave: vale **300 pontos** se abatida e
  **custa uma vida** se colidir com a nave. Ela **não
  atira** — as descrições só falam de atravessar a tela e
  do perigo da colisão.
- **Pontos** (valores próprios, as descrições não os
  trazem): grande 25, médio 50, pequeno 100, nave
  alienígena 300. **3 vidas**, sem vida extra, recorde
  enquanto o programa estiver ligado. Até 3 tiros em voo.
  Ao renascer, volta ao centro invencível por um tempo e
  piscando; os asteroides ficam onde estão. O asteroide da
  colisão se desfaz sem pontuar nem partir, para não cercar
  o ponto de renascimento.
- Som AY original: tiro, explosões, nave alienígena e
  virada de fase.

## Duas versões: fiel RG6 e colorida CG6

Mesmo fonte (`src/asteroids-silversoft.c`, `-DVIDEO_RG6=0/1`),
mesma lógica e mesmas coordenadas lógicas 128×192:

- **Fiel monocromática — RG6** (`asteroids-silversoft-rg6.wav`,
  prévia `preview-rg6.png`): 256×192, branco sobre preto,
  porta `0x80 = 0x9E` (CSS=1), como a tela do ZX81. Cada
  pixel lógico vira 2 pixels RG6; nave, asteroides, nave
  alienígena e tiros são contorno branco sobre o preto.
- **Colorida — CG6** (`asteroids-silversoft-cg6.wav`, prévia
  `preview-cg6.png`): 128×192, 4 cores, porta `0x80 = 0x98`
  (CSS=0: verde, amarelo, azul, vermelho). O CG6 não tem
  preto: o céu é **azul**, a nave é **verde** (chama
  vermelha), os asteroides são **amarelos** e a nave
  alienígena e os tiros são **vermelhos**.

### E os semigráficos SG4/SG6?

Avaliados e **não usados** neste título. O jogo é vetorial:
nave triangular girando em 16 direções e asteroides
irregulares pedem linha fina, e no SG6 (64×48 elementos,
uma cor por célula de 2×3) a nave viraria poucos elementos,
os tiros 1 elemento e os asteroides pequenos quase
sumiriam; a rotação perderia o sentido. O SG4 (64×32) é
ainda mais grosso. Registro de hardware: no MC-1000 de
fábrica o SG4/SG6 **não** mistura texto com blocos (mistura
é fiação CoCo/Dragon); o A/S da porta `$80` é global — tela
inteira em texto, SG4 ou SG6 —, então placar e vidas em
semigráfico só em letras de bloco ou com HUD em outro modo.
E o EMU1000 só renderiza SG4; uma versão SG6 exigiria
harness próprio de teste e apareceria deformada no EMU1000.
A fiel fica melhor em **RG6 vetorial** e a colorida em
**CG6 pixel**.

## Controles

Quem começa o jogo escolhe o modo, porque a tecla **Q é
eletricamente o mesmo ponto do "baixo" do joystick 1**
(linha Y1 da matriz: sobe=I, desce=Q, esquerda=Y, direita=1,
fogo=9).

| Ação | Teclado (começar por `M`/espaço) | Joystick 1 (começar pelo fogo) |
|---|---|---|
| Girar esquerda / direita | `O` / `P` (ou `Y`/`1`) | esquerda / direita (ou `Y`/`1`) |
| Impulso | `Q` | cima |
| Atirar | `M` ou espaço | botão de fogo (ou `9`) |
| Título/fim: começar/voltar | `M` ou espaço | botão de fogo (ou `9`) |

Não misture os modos no meio da partida. Se o joystick de
tela do MAME4droid não responder mesmo começando pelo fogo,
confira nas configurações da máquina/DIP switches a opção
**"JOYSTICK A (P1) keyboard mapping" = On**.

## Como carregar no MAME4droid Current (Android)

Arquivos principais: **`asteroids-silversoft-rg6.wav`**
(fiel monocromática) ou **`asteroids-silversoft-cg6.wav`**
(colorida).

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

- **Versão alternativa (BASIC):**
  `asteroids-silversoft-rg6-basic.wav` ou
  `asteroids-silversoft-cg6-basic.wav`, monte do mesmo jeito,
  rebobine, digite **`LOAD`**, dê Play e, no prompt `OK`,
  digite **`RUN`**.
- Confira rebobinar antes de tentar de novo e dar Play
  depois do `TLOAD`/`LOAD`.

O `.cas` é o mesmo programa para outros emuladores; no MAME,
`.wav`. As fitas foram geradas com `-Cz--fast` (timing
rápido, para emulador); para hardware real, recompilar sem
esse flag.

## Motor e limites declarados

Mesmo padrão das sequências 01–08: modo de jogo do MC-1000
inicializado com a IRQ da ROM **não** encadeada (tick próprio
de 368 Hz, placar espelhado em `MC_SCOREA`/`MC_SCOREB`),
desenho incremental vetorial (cada entidade é apagada
redesenhando suas linhas na cor do fundo na posição anterior
e desenhada na nova; nada de apagar a tela por quadro),
leitura direta da matriz pelo AY-3-8910 com o reg7 reescrito
a cada varredura e temporização compensada por dt (teto de
3 passos/quadro). As linhas de Bresenham e os vértices dos
asteroides são assembly próprio, porque o desenho vetorial
é o custo dominante do quadro — com o campo cheio de
fragmentos o quadro fica mais lento e a entrada é amostrada
uma vez por quadro, então segurar a tecla funciona melhor
que toques curtos.

- **Limite duro de 16 KB respeitado**: BSS termina em
  `$39C4` (RG6 gaming), `$3BA2` (RG6 basic), `$388F` (CG6
  gaming) e `$3A6D` (CG6 basic) — tudo abaixo de `$4000`,
  com folga de pilha de mais de 1 KB em todas as fitas. O
  `build.sh` confere isso a cada recompilação.
- Na CG6, **céu azul** em vez de preto. Sprites vetoriais
  pequenos (nave 13×12 px lógicos, asteroide grande com
  raio 10), desenhos originais.
- Um jogador só; formas, velocidades, agenda da nave
  alienígena e valores de pontuação são regras próprias
  inspiradas na descrição pública. O campo tem teto de 14
  asteroides simultâneos: numa fase avançada, um fragmento
  pode não nascer se o campo estiver cheio.

## Testes — o que o smoke prova e o que não prova

`tests/smoke_z80.py` roda o binário gaming num emulador Z80
genérico (sem BIOS): simula AY-3-8910 com a direção do reg7
imposta (começando errada de propósito), porta `0x80` e IRQ
de 368 Hz, e lê variáveis do `.map`. A mesma bateria roda nas
duas versões:

```
python3 tests/smoke_z80.py asteroids-silversoft-rg6 /tmp/rg6.ppm rg6
python3 tests/smoke_z80.py asteroids-silversoft-cg6 /tmp/cg6.ppm cg6
```

**31/31 verificações OK em cada versão**: vídeo (porta
`0x9E` RG6 / `0x98` CG6), página do modo de jogo
inicializada, vetor IM1 próprio, título desenhado (branco
RG6 / cores CG6), partida nos dois modos de entrada
(**início por teclado com `M` e por fogo do joystick**;
P/O e esquerda/direita giram, Q/cima dá impulso com inércia,
**M/fogo atira**, A/baixo não teleporta), **grande partido
em 2 médios (+25), médio em 2 pequenos (+50), pequeno
destruído (+100)**, **nave alienígena aparecendo pelo
temporizador, abatida por +300 e custando uma vida na
colisão**, **campo limpo virando a fase 2**, colisão com 1
vida, fim de jogo e volta ao título. As prévias saem do
framebuffer desse teste.

**O que ele não prova:** a carga da fita, as cores exatas, o
ritmo e o som no aparelho e a leitura real do
teclado/joystick **não estão provados até rodar no MAME4droid
do Marcelo** — em especial a RG6, que depende do modo RG6 do
MC6847 no emulador. Se algo sair deslocado, com cor errada ou
sem responder ao controle, uma foto da tela resolve o
diagnóstico.

## Arquivos

- `src/asteroids-silversoft.c` — código-fonte completo e
  original (~2.090 linhas, as duas versões por
  `-DVIDEO_RG6`).
- `asteroids-silversoft-rg6.bin` / `.cas` / `.wav` — fiel
  monocromática principal (modo de jogo/TLOAD, origem
  `0x0100`, 14.532 bytes; BSS até `$39C4`).
- `asteroids-silversoft-rg6-basic.bin` / `.cas` / `.wav` —
  fiel reserva `LOAD` + `RUN` (14.285 bytes; BSS até
  `$3BA2`).
- `asteroids-silversoft-cg6.bin` / `.cas` / `.wav` —
  colorida principal (TLOAD, 14.223 bytes; BSS até `$388F`).
- `asteroids-silversoft-cg6-basic.bin` / `.cas` / `.wav` —
  colorida reserva (13.976 bytes; BSS até `$3A6D`).
- `asteroids-silversoft-*.map` — símbolos dos builds (o
  smoke lê as variáveis por eles).
- `build.sh` — recompila as quatro variantes com o z88dk
  local do projeto do Freeway e confere BSS < `$4000`.
- `tests/smoke_z80.py` — smoke test em emulador Z80
  genérico, parametrizado por modo (`rg6`/`cg6`).
- `preview-rg6.png` / `preview-title-rg6.png` — prévia da
  partida e do título da fiel (framebuffer do smoke, ×4);
  `preview.png` / `preview-title.png` são cópias dessas.
- `preview-cg6.png` / `preview-title-cg6.png` — idem, da
  colorida.
