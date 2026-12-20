# Adventure One — CCE MC-1000

**Troca declarada.** O jogo pedido era *SimCity*,
mas não se confirmou edição ZX81 dele nas
descrições públicas: *SimCity* é de 1989 (Maxis) e
a edição Sinclair encontrada é ZX Spectrum
(Infogrames/Probe, 1990), sem ZX81. No lugar
entrou **Adventure One**, clássico com edição
ZX81 confirmada (Abersoft, 1982, ZX81 de 16K, de
John Jones-Steele): a caça ao tesouro da Caverna
Colossal de Crowther e Woods, descrita
publicamente como a primeira versão comercial
caseira do clássico na Grã-Bretanha, com os
quebra-cabeças do original em locais abreviados,
palavra mágica para voltar ao prédio e depósito
dos tesouros nele. Não havia pasta
`adventure-one` entre os 232 jogos já convertidos
(sequências 01–58) nem entre os outros da
sequência 59 no momento da reserva, conferido em
`jogos-zx81-mc1000-github/repo/` e na pasta da
sequência 59 antes de codar — a pasta
`adventure-one` foi reservada de imediato.

Conversão homebrew em implementação original a
partir das descrições públicas das regras.
Nenhuma ROM foi baixada e nenhum código, texto ou
desenho original foi copiado — a caverna, os
desenhos e os sons são do próprio programa.

Preparado por Marcelo Coelho Silva.

Sequência 59 do conjunto ZX 81 - MC 1000. Não
publicado no GitHub.

## O jogo

Você parte do **prédio** (verde, canto superior
esquerdo) e explora a caverna em grade **16×10**
atrás dos **8 tesouros** amarelos. Carrega até
**3** de cada vez e deposita no prédio (100
pontos cada); depositar os 8 vence. A **lâmpada**
gasta fora do prédio — sem luz, perde uma vida;
frascos de **óleo** recarregam e o prédio
recarrega tudo. **Dois anões** perseguem você
pela caverna: se pegarem, perde uma vida e os
tesouros carregados voltam aos lugares; o
**machado** afugenta anão a até 3 casas na
direção que você olha (25 pontos). **Fossos**
(tracinhos vermelhos) também tiram vida. São
**3 vidas** e **4 dificuldades** (**D** no
título; muda a velocidade dos anões). Placar
espelhado nas variáveis de placar do modo de
jogo.

Controles: **5/8** esquerda/direita, **6** desce,
**7** sobe, **M**/espaço machado, **B** palavra
mágica (prédio ↔ boca da caverna), **P** pausa,
**H** ajuda no título, **X** volta ao título. No
título, **M**/espaço/ENTER começam pelo teclado
e o **fogo** do joystick começa no modo joystick
— quem começa escolhe o controle, sem misturar
no meio (o **Q** é o baixo do joystick 1). No
joystick, direções andam, **fogo** é o machado e
**fogo+baixo** pausa (a palavra mágica é só no
teclado).

Adaptações declaradas desta conversão: a
aventura de texto vira exploração gráfica em
grade 16×10 com 8 tesouros (carrega até 3),
lâmpada com bateria e óleo, dois anões que
perseguem e fogem a machadadas, fossos, 3 vidas
e 4 dificuldades são próprios; o tema, a caça ao
tesouro, o prédio-depósito e a palavra mágica
são do original descrito.

## Versões e fitas

Três versões do mesmo fonte
(`src/adventure-one.c`, z88dk `+mc1000`, modo de
jogo, IRQ própria, matriz de teclado direta pelo
AY com o registrador 7 reescrito a cada
varredura, desenho incremental — só as células
que mudam), cada uma com a fita principal de
modo de jogo (**TLOAD**) e a alternativa BASIC
(**LOAD** + **RUN**), em WAV e CAS gerados com
`-Cz--fast` (para emulador; em hardware real,
regrave sem o `--fast`):

| versão | modo | gaming (TLOAD) | BASIC (LOAD+RUN) |
|---|---|---|---|
| colorida | CG6 128×192, 4 cores (`$80=$98`) | `adventure-one` — 10.997 bytes, BSS `$2BF5` | `adventure-one-basic` — 10.750 bytes, BSS `$2DD3` |
| fiel | RG6/HGR monocromática 256×192 (`$80=$9E`) | `adventure-one-mono` — 11.037 bytes, BSS `$2C1D` | `adventure-one-mono-basic` — 10.790 bytes, BSS `$2DFB` |
| blocos | SG6 64×48 (`$80=$60`) | `adventure-one-sg6` — 10.549 bytes, BSS `$2A35` | `adventure-one-sg6-basic` — 10.302 bytes, BSS `$2C13` |

Limite duro de 16 KB respeitado: BSS abaixo de
`$4000` nos seis builds, conferido pelo
`build.sh`. Na versão colorida as paredes são
vermelhas sobre azul, com tesouros amarelos e o
prédio verde; na fiel tudo é preto sobre branco,
no espírito do ZX81. Na versão SG6 o pino A/S é
global — não há mistura de texto com blocos,
então os textos vão em letras de bloco e a
caverna vai azul sobre preto. O EMU1000 não
renderiza SG6. Para carregar: monte o WAV da
versão escolhida, rebobine, digite `TLOAD` (ou
`LOAD` e depois `RUN`, na fita BASIC) e dê play
na fita.

## Testes

`tests/smoke_z80.py` roda o mesmo roteiro nas
três versões, na matriz de teclado simulada:
título animado com os 8 tesouros, ajuda, **D**
girando as dificuldades 1–4, início pelo teclado
no prédio, andar com **5/6/7/8**, **B** palavra
mágica prédio↔caverna, pegar tesouro e
depositar no prédio, **M** machado afugentando
anão, fosso e lâmpada sem luz tirando vida, óleo
recarregando, **P** pausa/retoma, depositar os 8
vencendo, volta ao título e, em seguida, o modo
joystick (fogo começa e é o machado, direções
andam, fogo+baixo pausa/retoma). Resultado:
**35/35 verificações nas três versões**, sem
violação de direção do AY. Os previews
(`preview*.png`, título e jogo das três versões)
foram gerados pelo próprio smoke e conferidos
visualmente.

O que o smoke não prova: carregamento real da
fita, cores exatas, ritmo e leitura do
teclado/joystick no MAME4droid ou no hardware —
isso só o teste no aparelho confirma.
