# Pilot — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 52 do conjunto **ZX 81 - MC 1000**.

## Troca declarada: Sensible Soccer → Pilot

O título pedido para esta posição da sequência 52 era **Sensible Soccer**, mas não se confirmou edição ZX81 dele em descrições públicas: Sensible Soccer (Sensible Software, 1992) consta para Amiga, Atari ST, MS-DOS e consoles de 16 bits, sem ZX81 nem outro micro de 8 bits nas listas de plataformas. O primeiro substituto cogitado, Star Soccer, já estava reservado por outro pedido da sequência 52 (pasta `star-soccer` existente, ao lado de `soccer-zx81`, `battle-of-britain` e `tyrant-of-athens`), por isso esta conversão é de outro clássico ZX81 confirmado e ainda não convertido no conjunto (conferido contra os slugs do repositório do conjunto e as pastas já criadas da sequência 52, sem repetir nenhum dos 204 anteriores nem os outros pedidos da sequência 52 — Match Day, Emlyn Hughes International Soccer e Kick Off): **Pilot**.

**Pilot** consta como edição ZX81 em descrições públicas: simulador de voo da Hewson Consultants, em BASIC para o ZX81, lançado pouco depois do Flight Simulation da Psion — voo noturno de avião leve guiado por instrumentos (horizonte artificial, ILS, ADF para o farol, velocidade, altitude, rumo e combustível), com inclinação, subida e descida, leme rudimentar, trem de pouso e flaps que causam dano se baixados rápido demais, e uma cordilheira de morros que à noite não se vê, só se sente ao bater nela. As regras recriadas vêm dessas descrições. Nenhuma ROM foi baixada e nenhum código, texto, desenho ou som de edição alguma foi copiado — implementação original.

## Como jogar

- Você começa a **9 milhas** da pista, a **2.000 pés**, no rumo **270** (pista leste–oeste), com uma **cordilheira invisível de 1.650 pés** entre você e a pista — há um **vale estreito no alinhamento**; fora dele, descer abaixo de 1.650 pés na faixa dos morros é bater neles. O painel avisa "MORROS A FRENTE" quando você está baixo na faixa.
- **Instrumentos**: altitude, velocidade, rumo, DME (em décimos de milha, "DME 21/10" = 2,1 milhas), combustível com barra, razão de subida/descida e o **ILS** à direita do painel (agulha vertical = desvio lateral, agulha horizontal = desvio da rampa de descida). As **luzes da pista** aparecem no para-brisa quando você se aproxima alinhado.
- **Trem e flap**: baixar o trem acima de 110 ou o flap acima de 95 **danifica** o avião (dano acumulado derruba). Abaixo da **velocidade de estol** (70, ou 60 com flap) o nariz cai e o avião afunda. Sem combustível, o motor apaga.
- **Pouso seguro**: sobre a pista, alinhado (rumo perto de 270 ou 90), asas niveladas, trem baixado, velocidade até 95 e descida suave. Vale 500 pontos + combustível restante + bônus por pousar devagar, menos o dano. No título, **D** escolhe o nível de 0 a 20, de 5 em 5 (vento cruzado e menos combustível — adaptação). **M**/fogo joga de novo no fim, **X** volta ao título.

## Controles

Quem começa escolhe o controle — não misture no meio do jogo (Q é o baixo do joystick 1 na matriz):

- **Teclado**: comece com **M** (ou espaço/ENTER). **5**/**8** inclinam para esquerda/direita, **7** desce e **6** sobe (manche), **P**/**O** aceleram/reduzem o motor, **G** baixa/recolhe o trem, **F** baixa/recolhe o flap. **H** ajuda no título, **D** nível, **ENTER** pausa, **X** abandona para o título.
- **Joystick 1**: comece com o **fogo**; esquerda/direita inclinam, cima desce e baixo (Q) sobe, **toque no fogo** baixa/recolhe o trem e **segurar o fogo** baixa/recolhe o flap; o motor acompanha a arfagem automaticamente (adaptação). No emulador, a opção de mapeamento JOYSTICK A precisa estar ligada nas configurações da máquina.

## Versões

Mesmo fonte (`src/pilot-zx81.c`, z88dk `+mc1000`, modo de jogo, IRQ própria de 368 Hz sem encadear a da ROM, desenho incremental — horizonte, luzes da pista e faixas do painel —, matriz de teclado direta via AY com reg7 reescrito a cada varredura), três versões de vídeo, cada uma em fita gaming (**TLOAD**) e BASIC (**LOAD** + **RUN**), WAV+CAS com `-Cz--fast`:

| Versão | Fitas | Tamanho (.bin) | BSS_END |
|---|---|---|---|
| CG6 colorida 128×192/4 cores (porta $80=$98) | `pilot-zx81.wav/.cas`, `pilot-zx81-basic.wav/.cas` | 12905 / 12658 | $3369 / $3547 |
| Fiel RG6/HGR monocromática 256×192 ($80=$9E) | `pilot-zx81-mono.wav/.cas`, `pilot-zx81-mono-basic.wav/.cas` | 12932 / 12685 | $3384 / $3562 |
| Blocos SG6 64×48 ($80=$60) | `pilot-zx81-sg6.wav/.cas`, `pilot-zx81-sg6-basic.wav/.cas` | 12805 / 12558 | $3305 / $34E3 |

Todas com BSS < $4000 (limite duro de 16 KB), conferido no `build.sh`. Na SG6 o A/S é global, sem mistura de texto com blocos: o placar usa letras de bloco (mensagem abreviada) e pode haver clash de cor do MC6847 entre vizinhos. O **EMU1000 não renderiza SG6**; a prévia SG6 foi renderizada pelo datasheet do MC6847 no smoke test.

Carregar: monte o WAV, rebobine, digite `TLOAD` (versão gaming) e dê Play; na versão BASIC, `LOAD`, Play e depois `RUN`.

## Adaptações e limites

- As descrições públicas fixam o núcleo (voo noturno por instrumentos, morros invisíveis, trem/flap com dano por velocidade, pouso como objetivo); a aproximação única de 9 milhas, o vale no alinhamento, os limiares numéricos (estol, dano, pouso), o vento por nível e a pontuação são desta conversão, declarados como adaptação. O tempo é acelerado para a aproximação caber em cerca de um minuto de voo.
- Som apenas efeitos curtos pelo AY-3-8910. O placar satura em 65000.

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 com a matriz simulada, mesmo roteiro nas três versões (35 verificações cada, verde): título, ajuda, D girando o nível, começo pelo teclado, avanço para a pista, inclinação nas duas direções, subida e descida, motor P/O, trem G, flap F, dano por flap rápido, estol, pausa pelo ENTER, morros invisíveis derrubando, recomeço, pouso seguro vencendo, pouso sem trem quebrando, X e começo/inclinação/subida/trem pelo joystick. As prévias `preview*.png` (título e jogo das três versões) saem desse smoke e foram conferidas visualmente.

Não provado: carga de fita, cores exatas, ritmo e leitura de teclado/joystick em hardware real ou no MAME4droid; a SG6 em hardware/EMU1000 (o EMU1000 não a renderiza).
