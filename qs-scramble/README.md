# QS Scramble MC-1000

Conversão do **QS Scramble** (Quicksilva, Sinclair ZX81; clone
do Scramble da Konami) para o **CCE MC-1000**, recriada do zero
em C (z88dk, alvo `+mc1000`) a partir de descrições públicas
das regras. Nenhuma ROM foi baixada e nenhum código, gráfico
ou som original foi copiado; desenhos, terreno e sons são
originais. **Preparado pelo Dr. Marcelo Coelho Silva, advogado
OAB-ES 28266.**

Conjunto **ZX 81 - MC 1000**, sequência 02. Motor reaproveitado
dos portes anteriores (Freeway/Galaxians MC-1000): modo de
jogo do MC-1000 inicializado com a IRQ da ROM **não** encadeada
(tick próprio de 368 Hz, placar espelhado em
`MC_SCOREA`/`MC_SCOREB`), desenho incremental (entidades
apagadas restaurando o terreno atrás da caixa; objetos parados
no solo só são redesenhados quando a tela rola), leitura
direta da matriz pelo AY-3-8910 com o reg7 reescrito a cada
varredura e temporização compensada por dt (teto de 3
passos/quadro, para a entrada ser amostrada com frequência).

A **rolagem é em passos de 4 px** (1 byte de VRAM), como a
rolagem por caractere do ZX81: a faixa de jogo desloca 1 byte
para a esquerda em assembly e só a coluna nova da direita é
desenhada. O perfil do terreno é determinístico por coluna do
mundo e fica em cache por coluna de tela, então apagar e
colidir não recalculam o perfil.

## Duas versões: colorida CG6 e fiel monocromática RG6

Mesmo fonte (`src/qs-scramble.c`, `-DVIDEO_RG6=0/1`), mesma
lógica e mesmas coordenadas lógicas 128×192:

- **Colorida — CG6** (`qs-scramble-cg6.wav`, prévia
  `preview-cg6.png`): 128×192, 4 cores, porta `0x80 = 0x98`
  (CSS=0: verde, amarelo, azul, vermelho). O CG6 não tem
  preto: o céu é **azul**, o solo e o teto da caverna são
  **verdes maciços** de crista amarela (teto com face
  vermelha), a nave é amarela/vermelha e tanques e foguetes
  são vermelhos sobre o verde.
- **Fiel monocromática — RG6** (`qs-scramble-rg6.wav`, prévia
  `preview-rg6.png`): 256×192, branco sobre preto, porta
  `0x80 = 0x9E` (CSS=1), como no ZX81. Cada pixel lógico vira
  2 pixels RG6. O solo e o teto **não** são maciços brancos
  (tanque e foguete sumiriam neles): são contorno branco com
  hachura sobre o preto.

### E os semigráficos SG4/SG6?

Avaliados e **não usados** neste título. O SG6 (64×48
elementos, 4 cores + preto, uma cor por célula de 2×3
elementos) é a grade de blocos do ZX81 já com cor, e o
terreno em degraus com rolagem por coluna casaria bem com
ela. O problema é o resto: a nave de 12×7 px lógicos viraria
6×2 elementos, o tiro 2×1, a bomba 2×1, e tanque/foguete
dividiriam a cor da célula com o solo em que estão apoiados
— justamente os alvos que precisam se destacar. O
estreitamento da caverna também perderia a leitura fina de
quanto espaço sobra. O SG4 (64×32, 8 cores + preto) é ainda
mais grosso na vertical: a nave teria ~1 elemento de altura.
Registro de hardware: no MC-1000 de fábrica o SG4/SG6 **não**
mistura texto com blocos (mistura é fiação CoCo/Dragon); o
A/S da porta `$80` é global — tela inteira em texto, SG4 ou
SG6 —, então placar e barra de combustível em semigráfico só
em letras de bloco ou com HUD em outro modo, o que exigiria
um redesenho próprio da faixa superior. E fica a limitação
declarada de sempre: o EMU1000 só renderiza SG4; uma versão
SG6 exigiria harness próprio de teste e apareceria deformada
no EMU1000. A versão colorida fica melhor em **CG6 pixel** e
a fiel monocromática em **RG6**. Se o Marcelo quiser uma
terceira versão SG6 de blocos mesmo assim, ela é viável com
HUD em letras de bloco — é decisão dele.

## O jogo

- **Rolagem horizontal** sobre o terreno, nave livre para
  subir, descer e avançar/recuar na metade esquerda da tela.
  Bater no solo, no teto da caverna ou num objeto custa uma
  vida.
- **Tiro para a frente** (até 3 em voo, cadência própria) e
  **bomba** que cai para a frente com gravidade (até 2), com
  respingo ao explodir no solo perto do alvo.
- **Combustível** que esgota sem parar (barra COMB no topo,
  alerta piscando e apito abaixo de 25): destruir um **tanque
  de combustível** no solo reabastece (+24) e vale 150
  pontos. Combustível zerado derruba a nave.
- **Cinco seções por fase**, nomeadas na faixa inferior com
  marcas de progresso: **Montanhas** (foguetes no solo que
  **decolam** quando a nave se aproxima), **OVNIs** que
  avançam ondulando, **Meteoros** em diagonal, **Cidade**
  (prédios em degraus com janelas na CG6, tanques mais
  frequentes) e **Caverna** (teto que desce e solo que sobe:
  o estreitamento), com a **base** no trecho final — destruí-
  la vale 800 pontos; passar dela vira a fase de qualquer
  jeito.
- **Pontos:** foguete 50, OVNI 100, meteoro 100, tanque 150,
  base 800. **3 vidas**, **vida extra a cada 10.000 pontos**
  (máx. 6), recorde enquanto o programa estiver ligado.
- **Dificuldade crescente:** rolagem mais rápida a partir da
  fase 3, combustível drenando mais rápido e objetos mais
  frequentes a cada fase (com tetos para continuar jogável).
  Uma fase dura ~75 s nas fases 1–2.
- Som AY original: tiro, bomba, explosão, morte, foguete
  decolando, reabastecimento, alerta de combustível, base/
  fase e vida extra.

## Controles

Quem começa o jogo escolhe o modo, porque a tecla **Q é
eletricamente o mesmo ponto do "baixo" do joystick 1** (linha
Y1 da matriz: sobe=I, desce=Q, esquerda=Y, direita=1,
fogo=9).

| Ação | Teclado (começar por `M`/espaço) | Joystick 1 (começar pelo fogo) |
|---|---|---|
| Subir / descer | `Q` / `A` | cima / baixo |
| Recuar / avançar | `O` / `P` (ou `Y`/`1`) | esquerda / direita (ou `Y`/`1`) |
| Atirar | `M` | botão de fogo (ou `9`) |
| Soltar bomba | espaço | o mesmo botão (tiro e bomba juntos, cadências próprias) |
| Título/fim: começar/voltar | `M` ou espaço | botão de fogo (ou `9`) |

Não misture os modos no meio da partida. Se o joystick de
tela do MAME4droid não responder mesmo começando pelo fogo,
confira nas configurações da máquina/DIP switches a opção
**"JOYSTICK A (P1) keyboard mapping" = On**.

## Como carregar no MAME4droid Current (Android)

Arquivos principais: **`qs-scramble-cg6.wav`** (colorida) ou
**`qs-scramble-rg6.wav`** (monocromática).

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

- **Versão alternativa (BASIC):** `qs-scramble-cg6-basic.wav`
  ou `qs-scramble-rg6-basic.wav`, monte do mesmo jeito,
  rebobine, digite **`LOAD`**, dê Play e, no prompt `OK`,
  digite **`RUN`**.
- Confira rebobinar antes de tentar de novo e dar Play depois
  do `TLOAD`/`LOAD`.

O `.cas` é o mesmo programa para outros emuladores; no MAME,
`.wav`. As fitas foram geradas com `-Cz--fast` (timing
rápido, para emulador); para hardware real, recompilar sem
esse flag.

## Limites declarados

- **Ritmo:** medido no emulador Z80 do smoke, a lógica roda a
  ~25 passos/s dos ~30 projetados (rolagem + desenho das
  entidades é o custo dominante; dt compensado com teto de 3
  passos/quadro). A rolagem anda em passos de 4 px, como no
  ZX81 — é o caráter do original, mas não é rolagem suave
  pixel a pixel.
- Na CG6, **céu azul** em vez de preto e solo verde maciço;
  na RG6, solo/teto em contorno hachurado. Sprites pequenos
  (nave 12×7 px lógicos), desenhos originais.
- Um jogador só; sem os padrões exatos do original — perfil
  do terreno, agenda de objetos, decolagem dos foguetes e
  valores de pontos são regras próprias inspiradas na
  mecânica clássica. A base não precisa ser destruída para
  virar a fase (vale o bônus, não é trava).
- Ao renascer, a nave volta no mesmo trecho da rolagem, com
  combustível cheio e invencibilidade breve; os objetos da
  tela são limpos.
- As variantes BASIC (`LOAD`+`RUN`) terminam o BSS em
  `0x3E58` (CG6) e `0x3F54` (RG6): cabem nos 16 KB, mas a
  folga de pilha da RG6 BASIC é pequena (~170 bytes).

## Testes — o que o smoke prova e o que não prova

`tests/smoke_z80.py` roda o binário gaming num emulador Z80
genérico (sem BIOS): simula AY-3-8910 com a direção do reg7
imposta (começando errada de propósito), porta `0x80` e IRQ
de 368 Hz, e lê variáveis do `.map`. A mesma bateria roda nas
duas versões:

```
python3 tests/smoke_z80.py qs-scramble-cg6 /tmp/cg6.ppm cg6
python3 tests/smoke_z80.py qs-scramble-rg6 /tmp/rg6.ppm rg6
```

**31/31 verificações OK em cada versão**: vídeo (porta `0x98`
CG6 / `0x9E` RG6), página do modo de jogo inicializada, vetor
IM1 próprio, título desenhado (cores CG6 / branco RG6),
partida nos dois modos de entrada (nave nos quatro sentidos,
tiro e bomba no teclado e no joystick — no joystick o botão
único faz os dois), **rolagem avançando**, **tanque
destruído pontuando 150 e reabastecendo**, **foguete
decolando** com a nave perto, **combustível zerado matando e
renascendo abastecido**, **caverna com a base no fim e
virada para a fase 2**, morte por colisão com o terreno, fim
de jogo e volta ao título. As prévias saem do framebuffer
desse teste.

**O que ele não prova:** a carga da fita, as cores exatas, o
ritmo e o som no aparelho e a leitura real do
teclado/joystick **não estão provados até rodar no MAME4droid
do Marcelo** — em especial a RG6, que depende do modo RG6 do
MC6847 no emulador. Se algo sair deslocado, com cor errada ou
sem responder ao controle, uma foto da tela resolve o
diagnóstico.

## Arquivos

- `src/qs-scramble.c` — código-fonte completo e original
  (~1.700 linhas, as duas versões por `-DVIDEO_RG6`).
- `qs-scramble-cg6.bin` / `.cas` / `.wav` — colorida
  principal (modo de jogo/TLOAD, origem `0x0100`, 15.226
  bytes; BSS termina em `0x3C7A`, folga de pilha até `0x3FFF`
  nos 16 KB).
- `qs-scramble-cg6-basic.bin` / `.cas` / `.wav` — colorida
  reserva `LOAD` + `RUN` (14.979 bytes; BSS até `0x3E58`).
- `qs-scramble-rg6.bin` / `.cas` / `.wav` — monocromática
  principal (TLOAD, 15.478 bytes; BSS até `0x3D76`).
- `qs-scramble-rg6-basic.bin` / `.cas` / `.wav` —
  monocromática reserva (15.231 bytes; BSS até `0x3F54`).
- `qs-scramble-*.map` — símbolos dos builds (o smoke lê as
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
