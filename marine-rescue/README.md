# Marine Rescue — CCE MC-1000

**Troca declarada.** O jogo pedido era *Sabre Wulf*,
mas não se confirmou edição ZX81 dele nas descrições
públicas: *Sabre Wulf* (Ultimate Play The Game, 1984)
saiu para ZX Spectrum, BBC Micro, Commodore 64 e
Amstrad CPC, sem ZX81 nas listas de plataformas. No
lugar entrou **Marine Rescue** (ZX81, 1982). As
descrições públicas o apresentam assim: descer ao
fundo do mar para resgatar os marinheiros presos num
submarino avariado, começando no topo da tela com
oxigênio 60 que diminui enquanto se desce, evitando
ou atirando nos tubarões que cruzam a tela; no fundo,
entrar no submarino e trazer um marinheiro de cada
vez de volta ao tanque de segurança no topo; há um
tanque de oxigênio onde entrar para recarregar; tocar
num tubarão ou ficar sem oxigênio encerra o jogo. Não
havia pasta `marine-rescue` entre os 184 jogos já
convertidos (sequências 01–46) nem entre os outros da
sequência 47 (Knight Lore, Jet Set Willy,
Underwurlde), conferido em
`jogos-zx81-mc1000-github/repo/`.

Conversão homebrew em implementação original a partir
dessas descrições públicas. Nenhuma ROM foi baixada e
nenhum código ou desenho original foi copiado — o
mergulhador, os tubarões, o submarino e os tanques são
desenhados pelo próprio programa.

Preparado por Marcelo Coelho Silva.

Sequência 47 do conjunto ZX 81 - MC 1000. Não publicado
no GitHub.

## O jogo

No título, **D** escolhe o nível (1–5), **H** abre a
ajuda, **M**/espaço/ENTER começam pelo teclado e o
**fogo** do joystick começa no modo joystick — quem
começa escolhe o controle, sem misturar no meio (o
**Q** é o baixo do joystick 1).

Você é o mergulhador, ao lado do **tanque de
segurança** (vermelho, no topo à esquerda). Desça com
**5/8/7/6** ou as direções do joystick até o
**submarino** avariado no fundo e entre nele para
pegar um marinheiro; leve-o de volta ao tanque de
segurança, um de cada vez. O **oxigênio começa em
60** e diminui sem parar — entre no **tanque de
oxigênio** (amarelo, à direita) para recarregar a 60.
Os **tubarões** cruzam a água nas duas direções:
evite-os ou abata-os com o **arpão** (**M**/espaço,
ou o fogo do joystick, na direção para onde o
mergulhador olha; +50 pontos, e outro tubarão volta
depois de um tempo). Pegar um marinheiro vale 25,
entregá-lo vale 250. **Tocar num tubarão ou ficar
sem oxigênio encerra o jogo**, como nas descrições.
Resgatar todos os marinheiros do nível (4 no nível 1,
um a mais por nível) rende bônus pelo oxigênio
restante e sobe o nível: mais tubarões, mais rápidos
e oxigênio drenando mais depressa. Completar o
**nível 5** vence o jogo. Os pontos vão espelhados
nas variáveis de placar do modo de jogo. **P** pausa
no teclado, **fogo+baixo** pausa no joystick, **A**
encerra e **X** volta ao título (só no teclado).

Adaptações declaradas desta conversão: os cinco
níveis com a progressão acima, a quantidade de
marinheiros por nível (4–8), os valores de pontos
(arpão 50, pegar 25, entregar 250, bônus de oxigênio
×5), o tubarão abatido renascer, as velocidades e a
taxa de drenagem do oxigênio são valores próprios
desta conversão, pois as descrições públicas fixam a
descida ao submarino, o oxigênio 60 diminuindo, os
tubarões evitáveis ou atingíveis, um marinheiro por
viagem ao tanque de segurança, o tanque de oxigênio
para recarregar e o fim ao tocar num tubarão ou sem
oxigênio, mas não as tabelas numéricas completas.

## Versões e fitas

Três versões do mesmo fonte (`src/marine-rescue.c`,
z88dk `+mc1000`, modo de jogo, IRQ própria, matriz de
teclado direta pelo AY com o registrador 7 reescrito
a cada varredura, desenho incremental), cada uma com
a fita principal de modo de jogo (**TLOAD**) e a
alternativa BASIC (**LOAD** + **RUN**), em WAV e CAS
gerados com `-Cz--fast` (para emulador; em hardware
real, regrave sem o `--fast`):

| versão | modo | gaming (TLOAD) | BASIC (LOAD+RUN) |
|---|---|---|---|
| colorida | CG6 128×192, 4 cores (`$80=$98`) | `marine-rescue` — 11.607 bytes, BSS `$2E57` | `marine-rescue-basic` — 11.360 bytes, BSS `$3035` |
| fiel | RG6/HGR monocromática 256×192 (`$80=$9E`) | `marine-rescue-mono` — 11.648 bytes, BSS `$2E80` | `marine-rescue-mono-basic` — 11.401 bytes, BSS `$305E` |
| blocos | SG6 64×48 (`$80=$60`) | `marine-rescue-sg6` — 12.094 bytes, BSS `$303E` | `marine-rescue-sg6-basic` — 11.847 bytes, BSS `$321C` |

Limite duro de 16 KB respeitado: BSS abaixo de
`$4000` nos seis builds, conferido pelo `build.sh`.
Na versão colorida o mar é azul, o mergulhador e o
tanque de oxigênio amarelos, os tubarões e o tanque
de segurança vermelhos e o submarino verde sobre a
areia; na fiel tudo é preto sobre branco. Na versão
SG6 o pino A/S é global — não há mistura de texto com
blocos, então os textos vão em letras de bloco e o
placar é encurtado; como a cor SG6 é por bloco de 2×3
elementos, o mergulhador e os tubarões podem tingir
os elementos vizinhos do mesmo bloco. O EMU1000 não
renderiza SG6. Para carregar: monte o WAV da versão
escolhida, rebobine, digite `TLOAD` (ou `LOAD` e
depois `RUN`, na fita BASIC) e dê play na fita.

## Testes

`tests/smoke_z80.py` roda o mesmo roteiro nas três
versões, na matriz de teclado simulada: título com o
mar, os tanques e o submarino, ajuda, **D** girando
os níveis 1–5 e voltando, início pelo teclado com
oxigênio 60 e 4 marinheiros, movimento nas quatro
direções, arpão abatendo tubarão e pontuando, tubarão
cruzando a água e renascendo depois de abatido,
oxigênio diminuindo e recarregando a 60 no tanque,
entrar no submarino pegando o marinheiro, tanque de
segurança recebendo, resgatar todos completando o
nível e subindo, completar o nível 5 vencendo o jogo,
**M** jogando de novo, pausa com **P** congelando e
retomando, **X** para o título, **A** encerrando, o
toque num tubarão encerrando, o oxigênio zerando
encerrando e, em seguida, o modo joystick (fogo
começa, I/Q/Y/1 movem nas quatro direções, fogo
dispara o arpão e abate o tubarão, fogo+baixo pausa e
retoma). Resultado: **39/39 verificações nas três
versões**, sem violação de direção do AY. Os previews
(`preview*.png`, título e jogo das três versões) foram
gerados pelo próprio smoke e conferidos visualmente.

O que o smoke não prova: carregamento real da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid ou no hardware — isso só o teste no
aparelho confirma.
