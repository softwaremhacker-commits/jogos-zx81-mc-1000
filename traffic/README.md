# Traffic (ZX81) — CCE MC-1000

**Troca declarada.** O título pedido para esta vaga
era *Bruce Lee*, mas as descrições públicas **não
confirmam edição ZX81**: *Bruce Lee* (Datasoft,
1984) saiu para Atari 8-bit, Commodore 64, Apple II,
IBM PC, PC-88, BBC Micro, MSX, Amstrad CPC e ZX
Spectrum (U.S. Gold) — nenhum ZX81 nas listas de
plataformas. Como os outros títulos da sequência 46
(Chuckie Egg, Lunar Jetman e Atic Atac) já estavam
ocupados, entra em seu lugar **Traffic**, clássico
ZX81 confirmado e ainda não convertido: as
descrições públicas registram "Traffic 1984" para o
ZX81, jogo de telas fixas em que se atravessa faixas
cheias de veículos que andam para a esquerda ou
para a direita, subindo pelos vãos sem ser atingido
(ser atingido encerra o jogo), descer diminui os
pontos, com **3 níveis de habilidade** e velocidade
escolhível de 1 a 255 (**1 a mais rápida**). Fontes
públicas consultadas:
<https://en.wikipedia.org/wiki/Bruce_Lee_(video_game)>
(plataformas sem ZX81) e
<https://steam-games.org/platform/373/sinclair-zx81/popular>
(Traffic 1984 no ZX81 e suas regras).

Conversão homebrew em implementação original a partir
dessas descrições públicas. Nenhuma ROM foi baixada e
nenhum código, desenho ou som do original foi copiado;
os veículos, o pedestre e os sons foram criados para o
hardware do MC-1000.

Preparado por Marcelo Coelho Silva.

Sequência 46 do conjunto ZX 81 - MC 1000. Não publicado
no GitHub.

## O jogo

Você é um pedestre na calçada de baixo e precisa
atravessar **8 faixas** de veículos que andam para a
esquerda e para a direita em sentidos alternados,
subindo pelos vãos até a calçada de cima. **Ser
atingido encerra o jogo**, como no original. Subir
para uma faixa nova dá **10 pontos**; **descer tira
10 pontos** (sem ficar negativo), também como no
original; completar a travessia dá **100 pontos** e
abre a tela seguinte, mais rápida e, a partir da
quarta, mais cheia. Recorde guardado na sessão. No
título, **V** escolhe o nível de habilidade **1 a 3**
(mais veículos e mais velocidade) e **B** a
velocidade **1 a 9** (1 a mais rápida, como no
original).

Adaptações declaradas: as descrições públicas
confirmam as faixas de veículos nos dois sentidos,
subir pelos vãos, o atropelamento encerrando o jogo,
descer tirando pontos, os 3 níveis e a velocidade
escolhível com 1 a mais rápida. São escolhas desta
conversão: as **8 faixas** por tela, as telas
seguintes mais rápidas/cheias, a velocidade
**comprimida de 1–255 para 1–9**, a pontuação por
faixa/tela e os controles abaixo. O ZX81 não tinha
som; os efeitos pelo AY-3-8910 são acréscimo desta
versão. Na SG6 o placar vai em letras de bloco
(`P` pontos, `T` tela, `N` nível, `V` velocidade),
cada faixa tem a altura de uma célula de blocos e o
desenho é bem mais grosseiro.

## Controles

Quem começa escolhe o modo: no título, **M**/espaço/
ENTER começam pelo **teclado** e o **fogo** do joystick
começa no modo **joystick** (não misture os dois no
meio da partida; **Q** é o baixo do joystick 1).

- **5/8** (joystick: esquerda/direita) andam para os
  lados; **7** (joystick: cima) sobe de faixa; **6**
  (joystick: baixo/Q) desce, tirando pontos.
- No título: **V** nível 1–3, **B** velocidade 1–9,
  **H** ajuda. Na partida: **ENTER** pausa/retoma,
  **A** abandona para o título.

## Versões e fitas

Três versões do mesmo fonte (`src/traffic.c`), cada
uma com fita principal **gaming** (`TLOAD`) e
alternativa **BASIC** (`LOAD` + `RUN`), em WAV e CAS
gerados com `-Cz--fast` (para emulador; em hardware
real, regrave sem `--fast`):

| Versão | Modo de vídeo | Fitas |
|---|---|---|
| Colorida (principal) | CG6 128×192, 4 cores | `traffic.wav/.cas`, `traffic-basic.wav/.cas` |
| Fiel monocromática | RG6/HGR 256×192, preto sobre branco | `traffic-mono.wav/.cas`, `traffic-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 elementos | `traffic-sg6.wav/.cas`, `traffic-sg6-basic.wav/.cas` |

Na versão SG6 a tela é toda em blocos (A/S global na
porta $80, sem mistura de texto com blocos): o placar
vai em letras de bloco e os veículos em blocos
coloridos, bem mais grosseiro que nas outras versões.
O **EMU1000 não renderiza SG6**; essa versão foi
conferida no harness de teste próprio, sem teste em
hardware real.

Tamanhos (binário / BSS_END, limite duro de 16 KB com
BSS abaixo de $4000, conferido no `build.sh`):
colorida 10178 B / $28C2 (BASIC 9931 B / $2AA0);
mono 10193 B / $28D1 (BASIC 9946 B / $2AAF);
SG6 10458 B / $29DA (BASIC 10211 B / $2BB8).

Motor no padrão do conjunto: modo de jogo do MC-1000
(página de variáveis reinicializada, placar espelhado,
IRQ da ROM não encadeada, tick próprio de 368 Hz),
matriz do teclado direto pelo AY-3-8910 com o
registrador 7 reescrito a cada varredura e desenho
incremental (só a faixa exposta de cada veículo, o
jogador quando anda e o placar quando muda; na SG6 o
veículo inteiro é apagado e redesenhado, pois a faixa
exposta em elementos deixava rastro).

## Como carregar

Copie o WAV para a pasta `roms`, ao lado do
`mc1000.zip`. Inicie a máquina até o prompt do BASIC,
monte e rebobine a fita (Gerenciador de Arquivos →
Cassete), digite `TLOAD`, aperte Play no Controle da
Fita e aguarde. Alternativa BASIC: monte o arquivo
`-basic`, digite `LOAD`, Play, depois `RUN` (rebobine
antes de tentar de novo).

## Testes

`tests/smoke_z80.py` roda o binário gaming num
emulador Z80 com AY, porta $80 e interrupt de 368 Hz
simulados, digitando de verdade na matriz, com o mesmo
roteiro nas três versões: título, V nível, B
velocidade, ajuda, partida pelo teclado, lados, subir
pontuando, descer tirando pontos, veículos andando,
pausa com ENTER congelando o quadro, travessia para a
tela 2 (fileira ajustada por poke só para encurtar o
roteiro, subida final pela tecla), atropelamento
encerrando o jogo, recomeço limpo, abandono com A e,
em máquina fresca, joystick (fogo começa, Y/1 lados,
I sobe pontuando, Q desce tirando pontos, ENTER
pausa/retoma).
Resultado: **31/31 verificações em cada versão** (CG6,
RG6/HGR e SG6).

Isso não prova: carregamento real da fita, cores e
ritmo exatos, leitura do teclado/joystick no aparelho
nem a renderização SG6 fora do harness — falta o teste
no MAME4droid/hardware. As previews (`preview*.png`)
saíram do harness de teste e foram conferidas
visualmente.

## Reconstruir

`./build.sh` recompila as seis fitas com o z88dk
(`+mc1000`) e confere o BSS de cada uma.
