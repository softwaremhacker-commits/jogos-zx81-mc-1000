# Rubik Cube — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 66 do conjunto **ZX 81 - MC 1000**.

**Troca declarada:** o título pedido foi **Halo: Combat Evolved**, mas não se confirmou edição ZX81 nas descrições públicas consultadas: Halo: Combat Evolved é o jogo da Bungie para Xbox (2001), depois PC/Mac, sem edição ZX81. Escolheu-se outro título ZX81 confirmado e ainda não convertido: **Rubik Cube** (CDS Microsystems, 1982, ZX81 16K), simulador do cubo mágico 3×3×3. Nenhuma ROM foi baixada e nenhum código, texto, desenho ou som de edição alguma foi copiado — implementação original a partir dessa descrição e das regras públicas do cubo.

## Como jogar

- O cubo aparece **planificado em cruz**: U em cima, L F R B no meio e D embaixo. Cada peça leva a **letra da face de origem** (o CG6 tem só 4 cores para 6 faces; F e B levam cantos marcados e R leva moldura). No SG6, sem letras nas peças, as faces são **pares de cores**: U amarelo, D vermelho, L verde, R azul, F amarelo/vermelho e B verde/azul.
- A partida começa **embaralhada** conforme o nível (1 a 4: 6, 12, 25 ou 50 giros de embaralhamento). Gire as faces até **cada face ficar de uma só letra/cor**.
- Contam-se **giros e tempo**; ao montar, os pontos são nível×1000 − giros×5 − segundos×2 (mínimo 100).
- **Z desfaz** o último giro (histórico de até 512 giros), **S** embaralha de novo, **X** volta ao título. No título, **D** muda o nível e **H** abre a ajuda.
- Adaptações declaradas: planificação em cruz, letras nas peças, níveis de embaralhamento, contadores, desfazer, pontos e controles são desta conversão; o núcleo confirmado é o simulador do cubo com giros de face até montar cada face de uma cor.

## Controles

Quem começa escolhe o controle — não misture no meio do jogo (Q é o baixo do joystick 1 na matriz):

- **Teclado**: comece com **M** (ou espaço/ENTER). **5**/**6**/**7**/**8** escolhem a face na planificação (com volta L↔B), **M** gira a face escolhida no sentido horário, **N** no anti-horário, **U**/**D**/**L**/**R**/**F**/**B** giram direto a face da letra, **A** inverte o sentido dos giros diretos, **Z** desfaz, **S** embaralha, **X** abandona para o título.
- **Joystick 1**: comece com o **fogo**; as direções escolhem a face, **fogo** gira no sentido horário e **baixo+fogo** (segurar baixo e apertar o fogo) gira no anti-horário. No emulador, a opção de mapeamento JOYSTICK A precisa estar ligada nas configurações da máquina.

## Versões

Mesmo fonte (`src/rubik-cube.c`, z88dk `+mc1000`, modo de jogo, IRQ própria de 368 Hz sem encadear a da ROM, desenho incremental — só as peças que mudam de cor são redesenhadas —, matriz de teclado direta via AY com reg7 reescrito a cada varredura), três versões de vídeo, cada uma em fita gaming (**TLOAD**) e BASIC (**LOAD** + **RUN**), WAV+CAS com `-Cz--fast`:

| Versão | Fitas | Tamanho (.bin) | BSS_END |
|---|---|---|---|
| CG6 colorida 128×192/4 cores (porta $80=$98) | `rubik-cube.wav/.cas`, `rubik-cube-basic.wav/.cas` | 10317 / 10070 | $294D / $2B2B |
| Fiel RG6/HGR monocromática 256×192 ($80=$9E) | `rubik-cube-mono.wav/.cas`, `rubik-cube-mono-basic.wav/.cas` | 10328 / 10081 | $2958 / $2B36 |
| Blocos SG6 64×48 ($80=$60) | `rubik-cube-sg6.wav/.cas`, `rubik-cube-sg6-basic.wav/.cas` | 10620 / 10373 | $2A7C / $2C5A |

Todas com BSS < $4000 (limite duro de 16 KB), conferido no `build.sh`. Na SG6 o A/S é global, sem mistura de texto com blocos: o placar usa letras de bloco, as peças são pares de cores alinhados à grade de células (sem clash) e o cursor é a moldura nos vãos entre as faces. O **EMU1000 não renderiza SG6**; a prévia SG6 foi renderizada pelo datasheet do MC6847 no smoke test.

Carregar: monte o WAV, rebobine, digite `TLOAD` (versão gaming) e dê Play; na versão BASIC, `LOAD`, Play e depois `RUN`.

## Adaptações e limites

- As descrições públicas fixam o núcleo (simulador do cubo 3×3×3 da CDS para ZX81 16K); planificação, letras/pares de cores, níveis, contadores, desfazer, pontos e controles são desta conversão, declarados como adaptação.
- As tabelas de giro foram conferidas algebricamente: giro ×4 e a sequência (R U R' U')×6 voltam à identidade, como num cubo de verdade.
- Som apenas efeitos curtos pelo AY-3-8910. O placar espelhado é a pontuação ao montar.

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 com a matriz simulada, mesmo roteiro nas três versões (33 verificações cada, verde; requer os módulos Python `z80` e `pillow` — crie um venv próprio se não existirem): título com o cubo montado, ajuda, D girando o nível de 1 a 4, começo pelo teclado embaralhado com centros certos, cursor pela planificação com volta L↔B, M/N girando e se anulando, Z desfazendo até esvaziar o histórico, (R U R' U')×6 voltando ao embaralhamento só pelo teclado, giro final montando com vitória e pontos (cubo posto a um giro do montado por poke de cenário, como posicionar um inimigo nos outros smokes do conjunto; todo o resto é sem pokes), jogar de novo, X e começo/cursor nas quatro direções/fogo/baixo+fogo pelo joystick (incluindo Q como baixo). As prévias `preview*.png` (título e jogo das três versões) saem desse smoke e foram conferidas visualmente.

Não provado: carga de fita, cores exatas, ritmo e leitura de teclado/joystick em hardware real ou no MAME4droid; a SG6 em hardware/EMU1000 (o EMU1000 não a renderiza).
