# QS Asteroids MC-1000

Conversão do **QS Asteroids** (Quicksilva, Sinclair ZX81; clone
do Asteroids da Atari) para o **CCE MC-1000**, recriada do zero
em C (z88dk, alvo `+mc1000`) a partir de descrições públicas
das regras. Nenhuma ROM foi baixada e nenhum código, gráfico
ou som original foi copiado; desenhos vetoriais e sons são
originais. **Preparado pelo Dr. Marcelo Coelho Silva, advogado
OAB-ES 28266.**

Conjunto **ZX 81 - MC 1000**, sequência 03. Motor reaproveitado
dos portes anteriores (Galaxians/QS Scramble MC-1000): modo de
jogo do MC-1000 inicializado com a IRQ da ROM **não** encadeada
(tick próprio de 368 Hz, placar espelhado em
`MC_SCOREA`/`MC_SCOREB`), desenho incremental (cada entidade é
apagada redesenhando suas linhas na cor do fundo na posição
anterior e desenhada na nova; nada de apagar a tela por
quadro), leitura direta da matriz pelo AY-3-8910 com o reg7
reescrito a cada varredura e temporização compensada por dt
(teto de 3 passos/quadro). As linhas de Bresenham e os
vértices dos asteroides são assembly próprio, porque o desenho
vetorial é o custo dominante do quadro.

## Duas versões: fiel monocromática RG6 e colorida CG6

Mesmo fonte (`src/qs-asteroids.c`, `-DVIDEO_RG6=0/1`), mesma
lógica e mesmas coordenadas lógicas 128×192:

- **Fiel monocromática — RG6** (`qs-asteroids-rg6.wav`, prévia
  `preview-rg6.png`): 256×192, branco sobre preto, porta
  `0x80 = 0x9E` (CSS=1), como o vetorial do arcade e a tela do
  ZX81. Cada pixel lógico vira 2 pixels RG6; nave, asteroides,
  OVNI e tiros são contorno branco sobre o preto.
- **Colorida — CG6** (`qs-asteroids-cg6.wav`, prévia
  `preview-cg6.png`): 128×192, 4 cores, porta `0x80 = 0x98`
  (CSS=0: verde, amarelo, azul, vermelho). O CG6 não tem
  preto: o céu é **azul**, os asteroides são **verdes**, a nave
  é **amarela** (chama vermelha) e o OVNI e os tiros são
  **vermelhos** — a cor separa os papéis sem perder a leitura
  dos contornos.

### E os semigráficos SG4/SG6?

Avaliados e **não usados** neste título. O Asteroids é
vetorial por natureza: nave girando em 16 direções e
asteroides irregulares pedem linha fina, e no SG6 (64×48
elementos, uma cor por célula de 2×3) a nave de 11×12 px
lógicos viraria ~5×3 elementos, os tiros 1 elemento e os
asteroides pequenos quase sumiriam; a rotação em 16 direções
perderia o sentido. O SG4 (64×32) é ainda mais grosso. Registro
de hardware: no MC-1000 de fábrica o SG4/SG6 **não** mistura
texto com blocos (mistura é fiação CoCo/Dragon); o A/S da porta
`$80` é global — tela inteira em texto, SG4 ou SG6 —, então
placar e vidas em semigráfico só em letras de bloco ou com HUD
em outro modo. E fica a limitação declarada de sempre: o
EMU1000 só renderiza SG4; uma versão SG6 exigiria harness
próprio de teste e apareceria deformada no EMU1000. A fiel fica
melhor em **RG6 vetorial** e a colorida em **CG6 pixel**.

## O jogo

- **Nave que gira em 16 direções**, com **impulso e inércia**
  (atrito leve, chama no motor) num campo que **envolve nas
  bordas** — sair de um lado entra do outro, inclusive o
  desenho perto da borda.
- **Asteroides** grandes que se partem em 2 médios, e os
  médios em 2 pequenos, derivando e girando devagar, em três
  formas irregulares. Limpar o campo vira a fase, com mais
  asteroides (4 na fase 1, até 7) e deriva mais rápida.
- **OVNI ocasional** atravessando a tela em zigue-zague e
  atirando: o grande (200 pontos) atira a esmo; da fase 3 vem
  o **pequeno** (1.000 pontos), mais rápido e mirando na nave.
- **Hiperespaço**: some e reaparece em outro ponto, com
  velocidade zerada, invencibilidade breve e recarga — sem o
  risco de morte do arcade.
- **Pontos:** grande 20, médio 50, pequeno 100, OVNI 200/1.000.
  **3 vidas**, **vida extra a cada 10.000 pontos** (máx. 6),
  recorde enquanto o programa estiver ligado. Até 4 tiros em
  voo. Ao renascer, volta ao centro invencível por um tempo e
  piscando; os asteroides ficam onde estão.
- Som AY original: tiro, explosões, OVNI, hiperespaço, fase e
  vida extra. Sem a "batida de coração" do arcade.

## Controles

Quem começa o jogo escolhe o modo, porque a tecla **Q é
eletricamente o mesmo ponto do "baixo" do joystick 1** (linha
Y1 da matriz: sobe=I, desce=Q, esquerda=Y, direita=1,
fogo=9).

| Ação | Teclado (começar por `M`/espaço) | Joystick 1 (começar pelo fogo) |
|---|---|---|
| Girar esquerda / direita | `O` / `P` (ou `Y`/`1`) | esquerda / direita (ou `Y`/`1`) |
| Impulso | `Q` | cima |
| Atirar | `M` ou espaço | botão de fogo (ou `9`) |
| Hiperespaço | `A` | baixo |
| Título/fim: começar/voltar | `M` ou espaço | botão de fogo (ou `9`) |

Não misture os modos no meio da partida. Se o joystick de
tela do MAME4droid não responder mesmo começando pelo fogo,
confira nas configurações da máquina/DIP switches a opção
**"JOYSTICK A (P1) keyboard mapping" = On**.

## Como carregar no MAME4droid Current (Android)

Arquivos principais: **`qs-asteroids-rg6.wav`** (fiel
monocromática) ou **`qs-asteroids-cg6.wav`** (colorida).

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

- **Versão alternativa (BASIC):** `qs-asteroids-rg6-basic.wav`
  ou `qs-asteroids-cg6-basic.wav`, monte do mesmo jeito,
  rebobine, digite **`LOAD`**, dê Play e, no prompt `OK`,
  digite **`RUN`**.
- Confira rebobinar antes de tentar de novo e dar Play depois
  do `TLOAD`/`LOAD`.

O `.cas` é o mesmo programa para outros emuladores; no MAME,
`.wav`. As fitas foram geradas com `-Cz--fast` (timing
rápido, para emulador); para hardware real, recompilar sem
esse flag.

## Limites declarados

- **Ritmo:** o desenho vetorial (apagar e redesenhar os
  contornos de todos os asteroides a cada quadro) é o custo
  dominante. Medido no emulador Z80 do smoke, o campo inicial
  roda a **~4 quadros/s** nas duas versões, com a lógica
  compensada até 3 passos/quadro (~11 passos/s) e giro,
  impulso e deriva calibrados por passo para compensar. É
  jogável, mas bem abaixo dos ~30 quadros/s projetados, e a
  entrada é amostrada uma vez por quadro — segurar a tecla
  funciona melhor que toques curtos. Com o campo cheio de
  fragmentos o quadro fica ainda mais lento.
- Na CG6, **céu azul** em vez de preto. Sprites vetoriais
  pequenos (nave 11×12 px lógicos, asteroide grande com raio
  11), desenhos originais.
- Um jogador só; sem os padrões exatos do original — formas,
  velocidades, agenda do OVNI e valores são regras próprias
  inspiradas na mecânica clássica. O hiperespaço não mata. O
  campo tem teto de 14 asteroides simultâneos: numa fase
  avançada, um fragmento pode não nascer se o campo estiver
  cheio.
- As variantes BASIC (`LOAD`+`RUN`) terminam o BSS em
  `0x3FCF` (RG6) e `0x3E9A` (CG6): cabem nos 16 KB, mas a
  folga de pilha da RG6 BASIC é pequena (~49 bytes). A fita
  principal (TLOAD) termina em `0x3DF1` (RG6) e `0x3CBC`
  (CG6).

## Testes — o que o smoke prova e o que não prova

`tests/smoke_z80.py` roda o binário gaming num emulador Z80
genérico (sem BIOS): simula AY-3-8910 com a direção do reg7
imposta (começando errada de propósito), porta `0x80` e IRQ
de 368 Hz, e lê variáveis do `.map`. A mesma bateria roda nas
duas versões:

```
python3 tests/smoke_z80.py qs-asteroids-rg6 /tmp/rg6.ppm rg6
python3 tests/smoke_z80.py qs-asteroids-cg6 /tmp/cg6.ppm cg6
```

**28/28 verificações OK em cada versão**: vídeo (porta `0x9E`
RG6 / `0x98` CG6), página do modo de jogo inicializada, vetor
IM1 próprio, título desenhado (branco RG6 / cores CG6),
partida nos dois modos de entrada (**P/O giram, Q dá impulso
com inércia, M atira, A hiperespaço**; no joystick, direita
gira, cima impulsiona, fogo atira e baixo hiperespaço),
**asteroide grande partido em 2 médios pontuando 20**, **OVNI
aparecendo pelo temporizador e abatido por 200**, **campo
limpo virando a fase 2**, colisão com 1 vida, fim de jogo e
volta ao título. As prévias saem do framebuffer desse teste.

**O que ele não prova:** a carga da fita, as cores exatas, o
ritmo e o som no aparelho e a leitura real do
teclado/joystick **não estão provados até rodar no MAME4droid
do Marcelo** — em especial a RG6, que depende do modo RG6 do
MC6847 no emulador. Se algo sair deslocado, com cor errada ou
sem responder ao controle, uma foto da tela resolve o
diagnóstico.

## Arquivos

- `src/qs-asteroids.c` — código-fonte completo e original
  (~2.180 linhas, as duas versões por `-DVIDEO_RG6`).
- `qs-asteroids-rg6.bin` / `.cas` / `.wav` — fiel
  monocromática principal (modo de jogo/TLOAD, origem
  `0x0100`, 15.601 bytes; BSS termina em `0x3DF1`, folga de
  pilha até `0x3FFF` nos 16 KB).
- `qs-asteroids-rg6-basic.bin` / `.cas` / `.wav` — fiel
  reserva `LOAD` + `RUN` (15.354 bytes; BSS até `0x3FCF`).
- `qs-asteroids-cg6.bin` / `.cas` / `.wav` — colorida
  principal (TLOAD, 15.292 bytes; BSS até `0x3CBC`).
- `qs-asteroids-cg6-basic.bin` / `.cas` / `.wav` — colorida
  reserva (15.045 bytes; BSS até `0x3E9A`).
- `qs-asteroids-*.map` — símbolos dos builds (o smoke lê as
  variáveis por eles).
- `build.sh` — recompila as quatro variantes com o z88dk
  local do projeto do Freeway
  (`../../../../projects/freeway-mc1000`).
- `tests/smoke_z80.py` — smoke test em emulador Z80 genérico,
  parametrizado por modo (`rg6`/`cg6`).
- `preview-rg6.png` / `preview-title-rg6.png` — prévia da
  partida e do título da fiel (framebuffer do smoke, ×4);
  `preview.png` / `preview-title.png` são cópias dessas.
- `preview-cg6.png` / `preview-title-cg6.png` — idem, da
  colorida.
