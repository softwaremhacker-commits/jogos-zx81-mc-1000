# Flight Simulation MC-1000

Conversão do **Flight Simulation** (Psion/Sinclair, Sinclair
ZX81, 1982) para o **CCE MC-1000**, recriada do zero em C
(z88dk, alvo `+mc1000`) a partir de descrições públicas do
simulador. Nenhuma ROM foi baixada e nenhum código, gráfico
ou som original foi copiado; física, desenhos e sons são
originais. **Preparado pelo Dr. Marcelo Coelho Silva,
advogado OAB-ES 28266.**

Conjunto **ZX 81 - MC 1000**, sequência 04. Motor
reaproveitado dos portes anteriores: modo de jogo do MC-1000
inicializado com a IRQ da ROM **não** encadeada (tick próprio
de 368 Hz, placar espelhado em `MC_SCOREA`/`MC_SCOREB`),
leitura direta da matriz pelo AY-3-8910 com o reg7 reescrito
a cada varredura, painel estático desenhado uma vez e só os
instrumentos dinâmicos redesenhados por quadro, física
compensada por dt (teto de 12 passos/quadro, ~30 passos/s
nominais mesmo com o quadro a ~2 fps — ver limites).

## Duas versões: fiel monocromática RG6 e colorida CG6

Mesmo fonte (`src/flight-simulation.c`, `-DVIDEO_RG6=0/1`),
mesma lógica e mesmas coordenadas lógicas 128×192:

- **Fiel monocromática — RG6** (`flight-simulation-rg6.wav`,
  prévia `preview-rg6.png`): 256×192, branco sobre preto,
  porta `0x80 = 0x9E` (CSS=1), como a tela do ZX81. Janela
  com horizonte e pista em contorno branco; painel branco
  sobre preto.
- **Colorida — CG6** (`flight-simulation-cg6.wav`, prévia
  `preview-cg6.png`): 128×192, 4 cores, porta `0x80 = 0x98`
  (CSS=0: verde, amarelo, azul, vermelho). Céu **azul**, solo
  **verde**, pista **amarela** com eixo vermelho, painel azul
  com instrumentos amarelos/verdes e avisos vermelhos — a cor
  separa céu, solo, pista e avisos sem perder a leitura dos
  instrumentos.

### E os semigráficos SG4/SG6?

Avaliados e **não usados** neste título. O simulador vive de
instrumentos legíveis (números, fita de bússola, horizonte
artificial inclinado) e da pista em perspectiva com bordas
diagonais finas; no SG6 (64×48 elementos, uma cor por célula
de 2×3) os números de 3×5 virariam borrões, a inclinação do
horizonte perderia os passos intermediários e a pista viraria
escada grossa. O SG4 (64×32) é ainda mais grosso. Registro de
hardware: no MC-1000 de fábrica o SG4/SG6 **não** mistura
texto com blocos (mistura é fiação CoCo/Dragon); o A/S da
porta `$80` é global. E fica a limitação declarada de sempre:
o EMU1000 só renderiza SG4; uma versão SG6 exigiria harness
próprio de teste e apareceria deformada no EMU1000. A fiel
fica melhor em **RG6** e a colorida em **CG6 pixel**.

## O voo

Avião leve na cabeceira da pista (rumo 000, pista ao longo do
eixo X=0, de Y=-10 a Y=330). Painel completo: **horizonte
artificial** (inclina com o banco, sobe/desce com o nariz),
**bússola** em fita com rumo digital, **velocidade** (kt, com
barra), **altitude** (pés), **variômetro** (pés/min, com
sinal), **potência** e **combustível** (barras), pontos e
**posição X/Y** em relação à pista. Pela janela: céu, solo,
horizonte inclinado, marcador do nariz e a **pista em
perspectiva** quando o rumo aponta para ela e a altitude é
baixa.

**Circuito guiado** (mensagem no painel, 200 pontos por
etapa): decolar (55 kt + nariz levantado com `Q`), subir a
500 pés, virar para o rumo 180 (perna do vento) e voltar ao
final rumo 000 para pousar (+400 ao tocar na pista vindo do
final). **Pouso avaliado** com nota A–D por centro da pista,
velocidade e suavidade do toque; pouso suave fora da pista
vale 100 pontos e nota D; toque duro, rápido ou inclinado é
acidente. **Stall** abaixo de 48 kt no ar (aviso no painel,
nariz cai, afunda). Combustível acaba com o uso da potência:
sem combustível, o motor apaga e é pouso forçado. Som do
motor no AY (tom + ruído seguindo a potência) e sinais nas
etapas, no pouso e no acidente.

## Controles

Quem começa o voo escolhe o modo, porque o joystick 1 é
eletricamente paralelo à linha Y1 da matriz (sobe=I,
desce=Q, esquerda=Y, direita=1, fogo=9).

| Ação | Teclado (começar por `M`/espaço) | Joystick 1 (começar pelo fogo) |
|---|---|---|
| Inclinar esquerda / direita | `O` / `P` | esquerda / direita |
| Nariz sobe / desce | `Q` / `A` | puxar (baixo) / empurrar (cima) |
| Potência sobe | `1` ou segurar `M`/espaço | segurar o fogo |
| Potência desce | `Y` | soltar o fogo (reduz devagar) |
| Freio (corta potência; no solo, para) | `B` | — |
| Título/avaliação: começar/voltar | `M` ou espaço | botão de fogo (ou `9`) |

Não misture os modos no meio do voo. Se o joystick de tela
do MAME4droid não responder mesmo começando pelo fogo,
confira nas configurações da máquina/DIP switches a opção
**"JOYSTICK A (P1) keyboard mapping" = On**.

## Como carregar no MAME4droid Current (Android)

Arquivos principais: **`flight-simulation-rg6.wav`** (fiel
monocromática) ou **`flight-simulation-cg6.wav`** (colorida).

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
  `flight-simulation-rg6-basic.wav` ou
  `flight-simulation-cg6-basic.wav`, monte do mesmo jeito,
  rebobine, digite **`LOAD`**, dê Play e, no prompt `OK`,
  digite **`RUN`**.
- Confira rebobinar antes de tentar de novo e dar Play depois
  do `TLOAD`/`LOAD`.

O `.cas` é o mesmo programa para outros emuladores; no MAME,
`.wav`. As fitas foram geradas com `-Cz--fast` (timing
rápido, para emulador); para hardware real, recompilar sem
esse flag.

## Limites declarados

- **Ritmo:** janela + instrumentos são redesenhados por
  quadro e o desenho em C/sccz80 custa caro: medido no
  emulador Z80 do smoke, o quadro roda a **~2 quadros/s** nas
  duas versões, com a física compensada até 12 passos/quadro
  (~30 passos/s, tempo real). A entrada é amostrada uma vez
  por quadro — segurar a tecla funciona melhor que toques
  curtos, e a resposta visual é em passos. A tela de título
  leva ~2,5 s para desenhar.
- **Modelo de voo simplificado e próprio:** sem vento, sem
  flaps/trem, sem efeito solo; velocidade-alvo por potência
  e nariz, variômetro proporcional a nariz × velocidade
  (teto de 2.000 pés/min), curva só pelo banco. A pista só
  aparece abaixo de 900 pés e com o rumo a até 70° dela; a
  navegação do circuito é pelos instrumentos e pela posição
  X/Y do painel (pista em X=0). Sem outros aeroportos, sem
  rádio/ILS e sem voo noturno — o original tinha mais
  cenários e opções de partida.
- Um voo por partida (título → circuito → avaliação →
  título); recorde de pontos enquanto o programa estiver
  ligado. As variantes BASIC (`LOAD`+`RUN`) terminam o BSS
  em `0x30FE` (RG6) e `0x32BE` (CG6): cabem nos 16 KB com
  folga. A fita principal (TLOAD) termina em `0x2F20` (RG6)
  e `0x30E0` (CG6).

## Testes — o que o smoke prova e o que não prova

`tests/smoke_z80.py` roda o binário gaming num emulador Z80
genérico (sem BIOS): simula AY-3-8910 com a direção do reg7
imposta (começando errada de propósito), porta `0x80` e IRQ
de 368 Hz, e lê variáveis do `.map`. A mesma bateria roda nas
duas versões:

```
python3 tests/smoke_z80.py flight-simulation-rg6 /tmp/rg6.ppm rg6
python3 tests/smoke_z80.py flight-simulation-cg6 /tmp/cg6.ppm cg6
```

**23/23 verificações OK em cada versão**: vídeo (porta
`0x9E` RG6 / `0x98` CG6), página do modo de jogo
inicializada, vetor IM1 próprio, título desenhado (branco
RG6 / cores CG6), voo no teclado (**`1`+`Q` dão potência,
decolam e sobem com variômetro positivo**, missão avança,
**`P` inclina e vira o rumo**, **`A` baixa o nariz**, **`Y`
reduz a potência**), **pouso na pista avaliado com pontos do
circuito (1.050) e volta ao título**, **acidente no toque
duro fora da pista**, **stall sinalizado afundando** e voo no
joystick (**fogo dá potência e decola; soltar reduz**). As
prévias saem do framebuffer desse teste.

**O que ele não prova:** a carga da fita, as cores exatas, o
ritmo e o som no aparelho e a leitura real do
teclado/joystick **não estão provados até rodar no MAME4droid
do Marcelo** — em especial a RG6, que depende do modo RG6 do
MC6847 no emulador, e a tecla `B` (freio), cuja posição na
matriz (linha Y2) veio dos portes anteriores. Se algo sair
deslocado, com cor errada ou sem responder ao controle, uma
foto da tela resolve o diagnóstico.

## Arquivos

- `src/flight-simulation.c` — código-fonte completo e
  original (~1.720 linhas, as duas versões por
  `-DVIDEO_RG6`).
- `flight-simulation-rg6.bin` / `.cas` / `.wav` — fiel
  monocromática principal (modo de jogo/TLOAD, origem
  `0x0100`, 11.808 bytes; BSS termina em `0x2F20`, folga de
  pilha até `0x3FFF` nos 16 KB).
- `flight-simulation-rg6-basic.bin` / `.cas` / `.wav` — fiel
  reserva `LOAD` + `RUN` (11.561 bytes; BSS até `0x30FE`).
- `flight-simulation-cg6.bin` / `.cas` / `.wav` — colorida
  principal (TLOAD, 12.256 bytes; BSS até `0x30E0`).
- `flight-simulation-cg6-basic.bin` / `.cas` / `.wav` —
  colorida reserva (12.009 bytes; BSS até `0x32BE`).
- `flight-simulation-*.map` — símbolos dos builds (o smoke lê
  as variáveis por eles).
- `build.sh` — recompila as quatro variantes com o z88dk
  local do projeto do Freeway
  (`../../../../projects/freeway-mc1000`).
- `tests/smoke_z80.py` — smoke test em emulador Z80
  genérico, parametrizado por modo (`rg6`/`cg6`).
- `preview-rg6.png` / `preview-title-rg6.png` — prévia do voo
  e do título da fiel (framebuffer do smoke, ×4);
  `preview.png` / `preview-title.png` são cópias dessas.
- `preview-cg6.png` / `preview-title-cg6.png` — idem, da
  colorida.
