# 3D Grand Prix — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 47 do conjunto **ZX 81 - MC 1000**.

## Troca declarada: Underwurlde → 3D Grand Prix

O título pedido para esta posição da sequência 47 era **Underwurlde**, mas não se confirmou edição ZX81 dele em descrições públicas: Underwurlde (Ultimate Play The Game, 1984) consta para ZX Spectrum e Commodore 64, sem ZX81 nas listas de plataformas. Por isso esta conversão é de outro clássico ZX81 confirmado e ainda não convertido no conjunto (conferido contra a lista do repositório do conjunto, sem repetir nenhum dos 184 anteriores nem os outros da sequência 47 — Sabre Wulf, Knight Lore e Jet Set Willy): **3D Grand Prix**.

**3D Grand Prix** consta como edição ZX81 16K em descrições públicas da época (DK'Tronics, 1983): corrida de Fórmula 1 em primeira pessoa numa pista gerada, largando em 18º com luz vermelha/verde; instrumentos com marcha (6), giros (até 15000), posição, velocidade (máxima 180), combustível (50 galões no início) e volta; 5 voltas; placa à direita avisa a velocidade da curva e passar rápido demais pode dar aviso, rodada ou batida (uma vida só); o tempo é informado duas vezes por volta e a chuva reduz o freio; parar no trecho xadrez faz pit stop, reabastece e limpa defeitos como freio falhando ou acelerador travado. As regras recriadas vêm dessas descrições. Nenhuma ROM foi baixada e nenhum código, texto, desenho ou som de edição alguma foi copiado — implementação original.

## Como jogar

- **Largada**: você sai em **18º**; espere a **luz verde** para acelerar. O painel mostra posição, volta (de **5**), velocidade (máxima **180**), marcha (**6**), giros (até **15000**) e combustível (**50 galões** no início).
- **Marchas**: suba a marcha com o fogo antes de os giros estourarem — ficar no limite com o acelerador no fundo estoura o motor. A redução é automática quando a velocidade cai.
- **Ultrapassagens**: carros à frente aparecem na pista; passe ao lado para subir na classificação (100 pontos). Bater neles roda o carro — ou encerra a corrida, se a diferença de velocidade for grande.
- **Curvas**: a placa à direita avisa a velocidade máxima da curva. Um pouco acima, o carro roda e você leva um aviso (três avisos encerram); muito acima, batida e fim de corrida — uma vida só.
- **Tempo**: informado duas vezes por volta; com **chuva** o freio perde força e a tolerância na curva diminui.
- **Boxes**: perto do fim de cada volta a pista fica xadrez; pare ali para reabastecer e limpar defeitos (freio fraco ou acelerador travado, que podem aparecer da segunda volta em diante). Sem combustível fora dos boxes, a corrida acaba.
- **Fim**: completar as 5 voltas vence, com bônus por posição final e combustível restante. No título, **D** escolhe a dificuldade de 0 a 20, de 5 em 5 (adversários mais rápidos e placas de curva mais baixas). **M**/fogo joga de novo no fim, **X** volta ao título.

## Controles

Quem começa escolhe o controle — não misture no meio do jogo (Q é o baixo do joystick 1 na matriz):

- **Teclado**: comece com **M** (ou espaço/ENTER). **7** acelera, **6** freia, **5**/**8** direção, **M** ou espaço sobe a marcha. **H** ajuda no título, **D** dificuldade, **ENTER** pausa, **X** abandona para o título.
- **Joystick 1**: comece com o **fogo**; cima acelera, baixo freia, esquerda/direita dirige, fogo sobe a marcha. No emulador, a opção de mapeamento JOYSTICK A precisa estar ligada nas configurações da máquina.

## Versões

Mesmo fonte (`src/3d-grand-prix.c`, z88dk `+mc1000`, modo de jogo, IRQ própria de 368 Hz sem encadear a da ROM, desenho incremental — faixas da pista, adversário, carro e painel, com a pista redesenhada só quando a curva muda —, matriz de teclado direta via AY com reg7 reescrito a cada varredura), três versões de vídeo, cada uma em fita gaming (**TLOAD**) e BASIC (**LOAD** + **RUN**), WAV+CAS com `-Cz--fast`:

| Versão | Fitas | Tamanho (.bin) | BSS_END |
|---|---|---|---|
| CG6 colorida 128×192/4 cores (porta $80=$98) | `3d-grand-prix.wav/.cas`, `3d-grand-prix-basic.wav/.cas` | 13119 / 12872 | $343F / $361D |
| Fiel RG6/HGR monocromática 256×192 ($80=$9E) | `3d-grand-prix-mono.wav/.cas`, `3d-grand-prix-mono-basic.wav/.cas` | 13150 / 12903 | $345E / $363C |
| Blocos SG6 64×48 ($80=$60) | `3d-grand-prix-sg6.wav/.cas`, `3d-grand-prix-sg6-basic.wav/.cas` | 13197 / 12950 | $348D / $366B |

Todas com BSS < $4000 (limite duro de 16 KB), conferido no `build.sh`. Na SG6 o A/S é global, sem mistura de texto com blocos: o placar usa letras de bloco (mensagem abreviada) e pode haver clash de cor do MC6847 entre vizinhos. O **EMU1000 não renderiza SG6**; a prévia SG6 foi renderizada pelo datasheet do MC6847 no smoke test.

Carregar: monte o WAV, rebobine, digite `TLOAD` (versão gaming) e dê Play; na versão BASIC, `LOAD`, Play e depois `RUN`.

## Adaptações e limites

- As descrições públicas fixam o núcleo (largada em 18º com luz, 5 voltas, 6 marchas, giros até 15000, velocidade máxima 180, 50 galões, placa de curva com aviso/rodada/batida e uma vida só, tempo duas vezes por volta com chuva reduzindo o freio, pit stop no trecho xadrez reabastecendo e limpando defeitos); o comprimento da volta, velocidades por marcha, consumo, tolerâncias da curva, três avisos, velocidade dos adversários, frequência dos defeitos, a dificuldade de 0 a 20 de 5 em 5, a redução automática de marcha e a pontuação são desta conversão, declarados como adaptação.
- Som apenas efeitos curtos e o ronco do motor pelo AY-3-8910. O placar satura em 65000.

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 com a matriz simulada, mesmo roteiro nas três versões (34 verificações cada, verde): título, ajuda, D girando a dificuldade, largada pelo teclado em 18º com luz vermelha segurando o carro, luz verde, acelerar subindo velocidade e giros, subir marcha, direção para os dois lados, freio, ultrapassagem subindo na classificação, curva acima da placa rodando com aviso e voltando à corrida, boxes reabastecendo e limpando defeito, pausa pelo ENTER, chegada após 5 voltas, recomeço, batida na curva encerrando, X e largada/acelerar/marcha/direção/freio pelo joystick. As prévias `preview*.png` (título e jogo das três versões) saem desse smoke e foram conferidas visualmente.

Não provado: carga de fita, cores exatas, ritmo e leitura de teclado/joystick em hardware real ou no MAME4droid; a SG6 em hardware/EMU1000 (o EMU1000 não a renderiza).
