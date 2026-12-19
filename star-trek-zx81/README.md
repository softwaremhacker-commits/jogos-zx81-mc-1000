# Star Trek (ZX81) — MC-1000

Conversão do **Star Trek** de estratégia do **Sinclair ZX81**
(anos 80) para o **CCE MC-1000**, recriada do zero em C
(z88dk, alvo `+mc1000`) a partir de descrições públicas das
regras. Nenhuma ROM foi baixada e nenhum código, texto,
gráfico ou som original foi copiado; textos em português,
desenhos, valores numéricos e sons são originais.

**Preparado pelo Dr. Marcelo Coelho Silva, advogado OAB-ES 28266.**

Conjunto **ZX 81 - MC 1000**, sequência 10. Não publicado —
entrega local, aguardando a sincronização do conjunto.

## O original, conforme as descrições públicas

Nas descrições públicas consultadas (Timex/Sinclair
Computers), o Star Trek do ZX81 é um jogo de estratégia em
texto em que o jogador **comanda a Enterprise numa galáxia
de 5×5 setores** para **destruir 15 cruzadores klingons
antes da data estelar 3290**. A galáxia guarda **40
estrelas, 15 klingons e 2 bases estelares** distribuídos
pelos setores, codificados em dígitos decimais empacotados
(centenas = bases, dezenas = klingons, unidades = estrelas).
Os comandos são numerados de **1 a 6**: **1 warp, 2
varredura de longo alcance, 3 torpedos fotônicos, 4
phasers, 5 escudos e 6 lista de comandos**. Dentro do
setor, a nave se move por **impulso com A/W/D/X**; encostar
numa **base atraca** e reabastece, e colidir com outro
objeto danifica a nave. A **condição** da nave passa por
verde, âmbar, vermelho e crítico conforme a presença de
inimigos e o nível de energia.

## Esta versão

- **Galáxia 5×5 quadrantes**, cada um uma grade **8×8 de
  setores** desenhada na tela: `E` é a Enterprise, `K` os
  klingons, `B` a base e `*` as estrelas. Painel com data
  estelar, klingons restantes, energia, escudos, torpedos,
  quadrante, setor e condição (verde/âmbar/vermelho/
  crítico; crítico com energia abaixo de 500).
- Começa com **3.000 de energia, 10 torpedos e escudos em
  0**, na data **3200**; **15 klingons, 2 bases e 40
  estrelas** sorteados pela galáxia (no máximo 3 klingons
  e 6 estrelas por quadrante). Vence destruindo os 15
  antes de **3290**; perde se a energia acabar ou o prazo
  chegar.
- **1 Warp**: rumo 1–8 (1 leste, 2 nordeste, 3 norte, 4
  noroeste, 5 oeste, 6 sudoeste, 7 sul, 8 sudeste) e fator
  1–4 entre quadrantes; custa 50 de energia e 1,0 de data
  por fator. Sair da galáxia é recusado sem custo.
- **2 Varredura de longo alcance**: os 9 quadrantes em
  volta, no código empacotado do original (centenas =
  base, dezenas = klingons, unidades = estrelas).
- **3 Torpedo fotônico**: rumo 1–8 em linha reta no
  quadrante; abate klingon **ou base** (cuidado), é
  absorvido por estrela e se perde ao sair da grade.
- **4 Phaser**: energia digitada, dividida entre os
  klingons do quadrante e atenuada pela distância; cada
  cruzador aguenta 120–199 de dano.
- **5 Escudos**: nível digitado de 0 a 1.000, transferido
  da energia (e de volta ao baixar). O dano klingon é
  absorvido primeiro pelos escudos.
- **6 Lista de comandos** na tela.
- **Impulso A/W/D/X** dentro do quadrante (10 de energia):
  atracar na base enche energia e torpedos; colidir com
  klingon ou estrela causa 120 de dano sem mover. Depois
  de warp, torpedo, phaser ou impulso, os klingons do
  quadrante atiram de volta (dano maior de perto); atracado
  na base, não atiram. Varredura, escudos e ajuda não
  provocam tiro.
- Som AY original: impulso, warp/torpedo/phaser, atracação,
  colisão, vitória e derrota. Recorde de abates enquanto o
  programa estiver ligado.

Adaptações declaradas: a grade interna 8×8, os rumos 1–8,
o fator de warp 1–4, os custos (warp, impulso), os danos,
a resistência dos cruzadores e a data inicial 3200 são
regras próprias dentro do quadro descrito; ao revisitar um
quadrante, as posições dos objetos restantes são
redistribuídas (as quantidades persistem).

## Duas versões: colorida CG6 e fiel RG6

Mesmo fonte (`src/star-trek-zx81.c`, `-DVIDEO_RG6=0/1`),
mesma lógica e grade lógica 128×192:

- **Colorida — CG6** (`star-trek-zx81-cg6.wav`, prévia
  `preview-cg6.png`): 128×192, 4 cores, porta `0x80 = 0x98`
  (CSS=0: verde, amarelo, azul, vermelho). O CG6 não tem
  preto: o espaço é **azul**, a Enterprise e os destaques
  são **verdes**, texto e estrelas **amarelos** e os
  klingons e a grade **vermelhos**.
- **Fiel monocromática — RG6** (`star-trek-zx81-rg6.wav`,
  prévia `preview-rg6.png`): 256×192, branco sobre preto,
  porta `0x80 = 0x9E` (CSS=1), como a tela do ZX81.

### E os semigráficos SG4/SG6?

Avaliados e **não usados** neste título: é um jogo de
grade, painel e texto digitado — a grade 8×8, o painel de
oito linhas, as mensagens e os comandos precisam coexistir
na mesma tela, e no SG6 (64×48 elementos, uma cor por
célula) o texto viraria letras de bloco de poucas linhas,
sem espaço para painel e mensagens. Registro de hardware:
no MC-1000 de fábrica o A/S da porta `$80` é global (tela
inteira em texto, SG4 ou SG6), sem misturar texto com
blocos, e o EMU1000 não renderiza SG6. A fiel fica em
**RG6** e a colorida em **CG6**.

## Controles

Jogo de teclado digitado (sem joystick):

| Ação | Tecla |
|---|---|
| Título/fim: começar/voltar | `ENTER` (ou espaço) |
| Warp / varredura / torpedo | `1` / `2` / `3`, depois o rumo 1–8 |
| Phaser / escudos | `4` / `5`, digite o valor e `ENTER` (`DEL` apaga, `X` cancela) |
| Lista de comandos | `6` |
| Impulso | `A` esquerda, `W` cima, `D` direita, `X` baixo |
| Cancelar rumo | `0` ou `X` no prompt |
| Voltar da varredura/ajuda | `ENTER` ou `X` |

## Como carregar no MAME4droid Current (Android)

Arquivos principais: **`star-trek-zx81-cg6.wav`**
(colorida) ou **`star-trek-zx81-rg6.wav`** (fiel
monocromática).

1. Copie o `.wav` escolhido para a pasta **`MAME4droid/roms`**
   do celular (nome exato, sem sufixo `(1)`).
2. Abra o MAME4droid e inicie o **MC-1000 vazio**
   (`[Inicia vazio]`), até o prompt `OK` do BASIC.
3. Menu do MAME (**START+COIN** juntos) → **File Manager →
   Cassette** → selecione o `.wav`.
4. **Tape Control → Rewind**.
5. No BASIC, digite **`TLOAD`** e aperte Enter.
6. Menu do MAME → **Tape Control → Play** e aguarde carregar.
7. Na tela de título, comece com **`ENTER`**.

### Se não carregar

- **Versão alternativa (BASIC):**
  `star-trek-zx81-cg6-basic.wav` ou
  `star-trek-zx81-rg6-basic.wav`, monte do mesmo jeito,
  rebobine, digite **`LOAD`**, dê Play e, no prompt `OK`,
  digite **`RUN`**.
- Confira rebobinar antes de tentar de novo e dar Play
  depois do `TLOAD`/`LOAD`.

O `.cas` é o mesmo programa para outros emuladores; no MAME,
`.wav`. As fitas foram geradas com `-Cz--fast` (timing
rápido, para emulador); para hardware real, recompilar sem
esse flag.

## Motor e limites declarados

Mesmo padrão das sequências 01–09: modo de jogo do MC-1000
inicializado com a IRQ da ROM **não** encadeada (tick próprio
de 368 Hz, abates espelhados em `MC_SCOREA`/`MC_SCOREB`),
leitura direta da matriz completa pelo AY-3-8910 com o reg7
reescrito a cada varredura e telas redesenhadas por comando
(jogo por turnos; a linha do prompt é atualizada sozinha ao
digitar).

- **Limite duro de 16 KB respeitado**: BSS termina em
  `$3B0D` (CG6 gaming), `$3CEB` (CG6 basic), `$3B37` (RG6
  gaming) e `$3D15` (RG6 basic) — tudo abaixo de `$4000`,
  com folga de pilha de mais de 700 bytes em todas as
  fitas. O `build.sh` confere isso a cada recompilação.
- Na CG6, **espaço azul** em vez de preto. Um jogador só;
  custos, danos e resistência são regras próprias
  inspiradas na descrição pública.

## Testes — o que o smoke prova e o que não prova

`tests/smoke_z80.py` roda o binário gaming num emulador Z80
genérico (sem BIOS): simula AY-3-8910 com a direção do reg7
imposta (começando errada de propósito), porta `0x80` e IRQ
de 368 Hz, e lê variáveis do `.map`. A mesma bateria roda nas
duas versões:

```
python3 tests/smoke_z80.py star-trek-zx81-cg6 /tmp/cg6.ppm
python3 tests/smoke_z80.py star-trek-zx81-rg6 /tmp/rg6.ppm
```

**23/23 verificações OK em cada versão**: vídeo (porta
`0x98` CG6 / `0x9E` RG6), página do modo de jogo
inicializada, título desenhado, começo com 3.000 de energia,
10 torpedos e 15 klingons, galáxia com 15 klingons e 2
bases, **comando 6 (ajuda) e comando 2 (varredura) com
volta à ponte**, **comando 5 escudos 500 com DEL
corrigindo**, warp cancelado com `0`, **impulso movendo no
quadrante**, e um **capitão automático digitando de verdade
na matriz** — warp rumo aos klingons, torpedo alinhado (com
alinhamento por impulso), phaser digitado, atracação em base
para reabastecer e escudos reforçados atracado — até
**destruir os 15 antes de 3290 (vitória)**, com recorde de
abates; depois novo jogo e **derrota** gastando a energia em
warp de borda a borda. As prévias saem do framebuffer desse
teste.

**O que ele não prova:** a carga da fita, as cores exatas, o
ritmo e o som no aparelho e a leitura real do teclado **não
estão provados até rodar no MAME4droid do Marcelo** — em
especial a RG6, que depende do modo RG6 do MC6847 no
emulador. Se algo sair deslocado, com cor errada ou sem
responder ao teclado, uma foto da tela resolve o diagnóstico.

## Arquivos

- `src/star-trek-zx81.c` — código-fonte completo e original
  (as duas versões por `-DVIDEO_RG6`).
- `star-trek-zx81-cg6.bin` / `.cas` / `.wav` — colorida
  principal (modo de jogo/TLOAD; BSS até `$3B0D`).
- `star-trek-zx81-cg6-basic.bin` / `.cas` / `.wav` —
  colorida reserva `LOAD` + `RUN` (BSS até `$3CEB`).
- `star-trek-zx81-rg6.bin` / `.cas` / `.wav` — fiel
  monocromática principal (TLOAD; BSS até `$3B37`).
- `star-trek-zx81-rg6-basic.bin` / `.cas` / `.wav` — fiel
  reserva (BSS até `$3D15`).
- `star-trek-zx81-*.map` — símbolos dos builds (o smoke lê
  as variáveis por eles).
- `build.sh` — recompila as quatro variantes com o z88dk
  local do projeto do Freeway e confere BSS < `$4000`.
- `tests/smoke_z80.py` — smoke test em emulador Z80
  genérico, parametrizado pelo nome do binário.
- `preview-cg6.png` / `preview-title-cg6.png` — prévia da
  ponte e do título da colorida (framebuffer do smoke, ×4);
  `preview.png` / `preview-title.png` são cópias dessas.
- `preview-rg6.png` / `preview-title-rg6.png` — idem, da
  fiel monocromática.
