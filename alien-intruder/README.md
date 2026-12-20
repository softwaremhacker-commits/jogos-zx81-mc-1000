# Alien Intruder — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 49 do conjunto **ZX 81 - MC 1000**.

## Troca declarada: Impossible Mission → Alien Intruder

O título pedido para esta posição da sequência 49 era **Impossible Mission**, mas não se confirmou edição ZX81 dele em descrições públicas: Impossible Mission (Epyx, 1984) consta para Commodore 64, ZX Spectrum 48K (U.S. Gold, 1985), Apple II, BBC Micro, Acorn Electron, Amstrad CPC, Atari 7800 e Master System, sem ZX81 nas listas de plataformas. Por isso esta conversão é de outro clássico ZX81 confirmado e ainda não convertido no conjunto (conferido contra os slugs do repositório do conjunto e as pastas já criadas da sequência 49, sem repetir nenhum dos 192 anteriores nem os outros pedidos da sequência 49 — Beach Head, Raid over Moscow e Ghostbusters): **Alien Intruder**.

**Alien Intruder** consta como edição ZX81 16K em descrições públicas (Carnell Software, 1982; resenhas na *Sinclair User* e na *Popular Computing Weekly*): você acorda da suspensão criogênica e a tripulação foi devorada por um alienígena que caça você pela nave de três conveses; é preciso juntar os suprimentos — oxigênio, células de energia, água e comida — e escapar no shuttle; o alienígena é imortal, as armas encontradas só o espantam por um tempo. As regras recriadas vêm dessas descrições. Nenhuma ROM foi baixada e nenhum código, texto, desenho ou som de edição alguma foi copiado — implementação original.

## Como jogar

- **A nave**: três conveses ligados por **elevadores** (+ sobe, − desce; pise na célula do elevador). O painel mostra convés, suprimentos, arma e ar restante.
- **Suprimentos**: 8 no total, dois de cada tipo — **O** oxigênio, **E** células de energia, **A** água, **F** comida — espalhados pelos três conveses, piscando. Cada um vale 50 pontos.
- **O alienígena**: caça você pelos conveses (usa os elevadores também) e é **imortal**. Encostar nele custa uma vida (3 vidas).
- **Arma**: você começa com 1 carga e encontra mais armas (**!**, +2 cargas, 25 pontos). O fogo, com o alienígena a até 4 casas no mesmo convés, **espanta** o bicho para longe por 100 pontos — ele sempre volta.
- **Ar**: o oxigênio da missão é limitado; se acabar, perde uma vida.
- **Fuga**: com os 8 suprimentos, vá ao **shuttle** (S, convés 1) para partir: bônus de 250 mais o ar restante. Fugir nas **3 missões** vence, com bônus pelas vidas restantes; a cada missão o alienígena fica mais rápido e o ar, mais curto. No título, **D** escolhe a dificuldade de 0 a 20, de 5 em 5 (alienígena mais rápido e menos ar — adaptação). **M**/fogo joga de novo no fim, **X** volta ao título.

## Controles

Quem começa escolhe o controle — não misture no meio do jogo (Q é o baixo do joystick 1 na matriz):

- **Teclado**: comece com **M** (ou espaço/ENTER). **5**/**8** esquerda/direita, **7**/**6** cima/baixo, **M** ou espaço usa a arma. **H** ajuda no título, **D** dificuldade, **ENTER** pausa, **X** abandona para o título.
- **Joystick 1**: comece com o **fogo**; direções movem o astronauta, fogo usa a arma. No emulador, a opção de mapeamento JOYSTICK A precisa estar ligada nas configurações da máquina.

## Versões

Mesmo fonte (`src/alien-intruder.c`, z88dk `+mc1000`, modo de jogo, IRQ própria de 368 Hz sem encadear a da ROM, desenho incremental — células do astronauta, do alienígena e dos suprimentos piscando —, matriz de teclado direta via AY com reg7 reescrito a cada varredura), três versões de vídeo, cada uma em fita gaming (**TLOAD**) e BASIC (**LOAD** + **RUN**), WAV+CAS com `-Cz--fast`:

| Versão | Fitas | Tamanho (.bin) | BSS_END |
|---|---|---|---|
| CG6 colorida 128×192/4 cores (porta $80=$98) | `alien-intruder.wav/.cas`, `alien-intruder-basic.wav/.cas` | 14297 / 14050 | $38D9 / $3AB7 |
| Fiel RG6/HGR monocromática 256×192 ($80=$9E) | `alien-intruder-mono.wav/.cas`, `alien-intruder-mono-basic.wav/.cas` | 14333 / 14086 | $38FD / $3ADB |
| Blocos SG6 64×48 ($80=$60) | `alien-intruder-sg6.wav/.cas`, `alien-intruder-sg6-basic.wav/.cas` | 14572 / 14325 | $39EC / $3BCA |

Todas com BSS < $4000 (limite duro de 16 KB), conferido no `build.sh`. Na SG6 o A/S é global, sem mistura de texto com blocos: o placar usa letras de bloco (mensagem abreviada) e pode haver clash de cor do MC6847 entre vizinhos. O **EMU1000 não renderiza SG6**; a prévia SG6 foi renderizada pelo datasheet do MC6847 no smoke test.

Carregar: monte o WAV, rebobine, digite `TLOAD` (versão gaming) e dê Play; na versão BASIC, `LOAD`, Play e depois `RUN`.

## Adaptações e limites

- As descrições públicas fixam o núcleo (acordar da suspensão criogênica com a tripulação devorada, nave de três conveses, juntar oxigênio/células/água/comida e escapar no shuttle, alienígena imortal que as armas só espantam); a vista de cima em tempo real (o original era aventura com mapa e comandos), o desenho dos conveses e dos elevadores, 8 suprimentos (dois de cada), 1 carga inicial e armas de +2, o alcance de 4 casas, 3 vidas, o ar limitado por missão, as 3 missões, a dificuldade de 0 a 20 de 5 em 5 e a pontuação são desta conversão, declarados como adaptação.
- Som apenas efeitos curtos pelo AY-3-8910. O placar satura em 65000.

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 com a matriz simulada, mesmo roteiro nas três versões (37 verificações cada, verde): título, ajuda, D girando a dificuldade, começo pelo teclado na missão 1, andar nas quatro direções, parede bloqueando, coletar suprimento e arma, elevador subindo e descendo de convés, fogo espantando o alienígena e gastando carga, pausa pelo ENTER, contato tirando uma vida, shuttle incompleto não partindo, completo avançando de missão, fuga nas 3 missões vencendo, recomeço, morte na última vida, X e começo/andar nas quatro direções/fogo pelo joystick. As prévias `preview*.png` (título e jogo das três versões) saem desse smoke e foram conferidas visualmente.

Não provado: carga de fita, cores exatas, ritmo e leitura de teclado/joystick em hardware real ou no MAME4droid; a SG6 em hardware/EMU1000 (o EMU1000 não a renderiza).
