# Galaxians MC-1000

Conversão do **Galaxians** (arcade da Namco; no Sinclair ZX81, a
versão da Artic Computing) para o **CCE MC-1000**, recriada do
zero em C (z88dk, alvo `+mc1000`) a partir de descrições
públicas das regras. Nenhuma ROM foi baixada e nenhum código,
gráfico ou som original foi copiado; desenhos e sons são
originais. **Preparado pelo Dr. Marcelo Coelho Silva, advogado
OAB-ES 28266.**

Conjunto **ZX 81 - MC 1000**, sequência 01. Motor reaproveitado
dos portes anteriores (Freeway/Demon Attack MC-1000): modo de
jogo do MC-1000 inicializado com a IRQ da ROM **não** encadeada
(tick próprio de 368 Hz, placar espelhado em
`MC_SCOREA`/`MC_SCOREB`), desenho incremental (a formação só é
redesenhada quando o balanço muda de pixel ou alguém sai/morre
nela; mergulhadores, nave, tiro e bombas só nas suas caixas),
leitura direta da matriz pelo AY-3-8910 com o reg7 reescrito a
cada varredura e temporização compensada por dt.

## Duas versões: colorida CG6 e fiel monocromática RG6

Mesmo fonte (`src/galaxians.c`, `-DVIDEO_RG6=0/1`), mesma
lógica e mesmas coordenadas lógicas 128×192:

- **Colorida — CG6** (`galaxians-cg6.wav`, prévia
  `preview-cg6.png`): 128×192, 4 cores, porta `0x80 = 0x98`
  (CSS=0: verde, amarelo, azul, vermelho), fileiras por cor.
  O CG6 não tem preto nem roxo: o céu é **azul** com estrelas
  que descem, a fileira roxa vira **verde** e a azul vira
  **vermelha de núcleo amarelo** (azul sobre azul sumiria).
- **Fiel monocromática — RG6** (`galaxians-rg6.wav`, prévia
  `preview-rg6.png`): 256×192, branco sobre preto, porta
  `0x80 = 0x9E` (CSS=1), como no ZX81. Cada pixel lógico vira
  2 pixels RG6 e as fileiras se distinguem só pelo desenho.

### E os semigráficos SG4/SG6?

Avaliados e **não usados** neste título. O SG6 (64×48 blocos,
4 cores + preto) é a grade de blocos do ZX81 já com cor, e o
SG4 (64×32, 8 cores + preto) é ainda mais grosso. O Galaxians
vive de **mergulho suave em curva**: em grade de blocos, cada
alienígena ocuparia poucos blocos e o mergulho andaria aos
saltos de célula em célula (2×2 pixels lógicos por bloco no
SG6), com tiro e bombas de um bloco de largura — perderia
justamente a identidade do jogo. A versão fiel-colorida fica
melhor em **CG6 pixel** (fileiras por cor, mergulho contínuo)
e a fiel monocromática em **RG6**. Registro de hardware: no
MC-1000 de fábrica o SG4 **não** mistura texto com blocos
(mistura é fiação CoCo/Dragon); o A/S da porta `$80` é global
— tela inteira em texto, SG4 ou SG6 —, então placar em
semigráfico só em letras de bloco ou com HUD CG6/RG6. Se um
título futuro usar SG6, fica a limitação declarada: o EMU1000
só renderiza SG4; SG6 exige harness próprio de teste.

## O jogo

- **Formação de 35 alienígenas** balançando no topo:
  nave-capitânia, 6 escoltas vermelhas, 8 verdes, 10
  vermelhas e 10 amarelas (na RG6, os mesmos desenhos em
  branco). Estrelas descendo ao fundo.
- **Mergulhos individuais** em arco, curvando em direção à
  nave e **atirando durante o mergulho** (só mergulhadores
  atiram); quem sai por baixo reentra pelo topo e volta ao
  seu slot na formação.
- **Esquadrilha:** periodicamente a **capitânia mergulha com
  até 2 escoltas** seguindo atrás.
- **Um tiro por vez** para a nave do jogador, regra clássica.
- **Pontos** (formação / mergulhando): amarela 30/60,
  vermelha 40/80, verde 50/100, escolta 60/120, capitânia
  60 na formação e 150/200/300 mergulhando sozinha, com 1 ou
  com 2 escoltas.
- **Bandeiras de fase** no rodapé (uma por fase, até 12),
  **3 vidas**, **vida extra a cada 7.000 pontos** (máx. 6),
  recorde enquanto o programa estiver ligado.
- **Dificuldade crescente:** mergulhos mais frequentes e mais
  rápidos, mais mergulhadores e bombas simultâneos, bombas
  mais rápidas e balanço da formação mais rápido a cada fase
  (com tetos para continuar jogável).
- Som AY original: tiro, assobio do mergulho, explosão, morte,
  vida extra e troca de fase.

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

Arquivos principais: **`galaxians-cg6.wav`** (colorida) ou
**`galaxians-rg6.wav`** (monocromática).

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

- **Versão alternativa (BASIC):** `galaxians-cg6-basic.wav` ou
  `galaxians-rg6-basic.wav`, monte do mesmo jeito, rebobine,
  digite **`LOAD`**, dê Play e, no prompt `OK`, digite
  **`RUN`**.
- Confira rebobinar antes de tentar de novo e dar Play depois
  do `TLOAD`/`LOAD`.

O `.cas` é o mesmo programa para outros emuladores; no MAME,
`.wav`. As fitas foram geradas com `-Cz--fast` (timing rápido,
para emulador); para hardware real, recompilar sem esse flag.

## Limites declarados

- **Ritmo:** medido no emulador Z80 do smoke, a lógica roda a
  ~25 passos/s dos ~30 projetados (desenho da formação de 35
  alienígenas é o custo dominante; dt compensado com teto de
  5 passos/quadro). O jogo é jogável, mas a animação é menos
  suave que a dos portes menores do conjunto.
- Na CG6, **céu azul** em vez de preto e fileiras roxa/azul
  remapeadas (ver seção de vídeo); alienígenas em 8×6 px
  lógicos, desenhos originais menores que os do arcade.
- Apagar entidades com retângulo do fundo pode apagar uma
  estrela que estivesse atrás; as estrelas voltam ao descer.
  Sprites pré-compostos com o fundo apagam as estrelas sob a
  sua caixa pelo mesmo motivo.
- Um jogador só; sem os padrões de voo exatos do original —
  arco de saída, curva de perseguição, agenda de mergulhos e
  da esquadrilha são regras próprias inspiradas na mecânica
  clássica. A capitânia volta a mergulhar em esquadrilha
  enquanto estiver viva; destruída, a fase segue sem ela.
- A tela de título leva ~2 s para aparecer após a carga.

## Testes — o que o smoke prova e o que não prova

`tests/smoke_z80.py` roda o binário gaming num emulador Z80
genérico (sem BIOS): simula AY-3-8910 com a direção do reg7
imposta (começando errada de propósito), porta `0x80` e IRQ de
368 Hz, e lê variáveis do `.map`. A mesma bateria roda nas
duas versões:

```
python3 tests/smoke_z80.py galaxians-cg6 /tmp/cg6.ppm cg6
python3 tests/smoke_z80.py galaxians-rg6 /tmp/rg6.ppm rg6
```

**26/26 verificações OK em cada versão**: vídeo (porta `0x98`
CG6 / `0x9E` RG6), página do modo de jogo inicializada, vetor
IM1 próprio, título desenhado (cores CG6 / branco RG6),
partida nos dois modos de entrada (nave nos dois sentidos e
tiro no teclado e no joystick), **um tiro por vez**, abate na
formação pontuando 30, mergulho agendado saindo da formação,
**esquadrilha da capitânia com escoltas**, vida extra aos
7.000, fim de fase com a formação refeita, morte por bomba,
fim de jogo e volta ao título. As prévias saem do framebuffer
desse teste.

**O que ele não prova:** a carga da fita, as cores exatas, o
ritmo e o som no aparelho e a leitura real do
teclado/joystick **não estão provados até rodar no MAME4droid
do Marcelo** — em especial a RG6, que depende do modo RG6 do
MC6847 no emulador. Se algo sair deslocado, com cor errada ou
sem responder ao controle, uma foto da tela resolve o
diagnóstico.

## Arquivos

- `src/galaxians.c` — código-fonte completo e original
  (~1.680 linhas, as duas versões por `-DVIDEO_RG6`).
- `galaxians-cg6.bin` / `.cas` / `.wav` — colorida principal
  (modo de jogo/TLOAD, origem `0x0100`, 15.414 bytes; BSS
  termina em `0x3D1F`, folga de pilha até `0x3FFF` nos 16 KB).
- `galaxians-cg6-basic.bin` / `.cas` / `.wav` — colorida
  reserva `LOAD` + `RUN` (15.167 bytes; BSS até `0x3EFD`).
- `galaxians-rg6.bin` / `.cas` / `.wav` — monocromática
  principal (TLOAD, 15.255 bytes; BSS até `0x3C80`).
- `galaxians-rg6-basic.bin` / `.cas` / `.wav` — monocromática
  reserva (15.008 bytes; BSS até `0x3E5E`).
- `galaxians-*.map` — símbolos dos builds (o smoke lê as
  variáveis por eles).
- `build.sh` — recompila as quatro variantes com o z88dk local
  do projeto do Freeway (`../../../../projects/freeway-mc1000`).
- `tests/smoke_z80.py` — smoke test em emulador Z80 genérico,
  parametrizado por modo (`cg6`/`rg6`).
- `preview-cg6.png` / `preview-title-cg6.png` — prévia da
  partida e do título da colorida (framebuffer do smoke, ×4);
  `preview.png` / `preview-title.png` são cópias dessas.
- `preview-rg6.png` / `preview-title-rg6.png` — idem, da
  monocromática.
