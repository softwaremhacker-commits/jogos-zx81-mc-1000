# Crazy Kong — CCE MC-1000

**Edição distinta confirmada (troca declarada).** O
título pedido para esta vaga era *Donkey Kong*, mas as
descrições públicas **não confirmam edição ZX81 oficial
de Donkey Kong**: as edições catalogadas são o arcade e
outras máquinas (inclusive ZX Spectrum). No ZX81 o tema
veio em clones — e *Krazy Kong* e *Kongs Revenge* já
foram convertidos neste conjunto. Entrou a edição
distinta confirmada ainda não convertida: **Crazy
Kong**, para **ZX81 16K**, **1983**, de **Christoph
Zwerschke**. As descrições públicas registram: versão
inspirada em Donkey Kong com gráficos grandes e campo
várias telas de altura, com rolagem ao subir; o herói
(na descrição, sete blocos de altura) corre, sobe
escadas, pula e usa os **martelos** espalhados para
esmagar barris, entre perigos, itens coletáveis,
elevadores e pisos que desabam, até alcançar o topo;
sem som, como num ZX81 comum com 16K. Fontes públicas
consultadas:
<https://www.lvlupscore.com/score/152443> (Crazy Kong,
ZX81 16K, 1983, Christoph Zwerschke; campo com rolagem,
correr/subir/pular, martelos, elevadores e pisos que
desabam) e <https://en.wikipedia.org/wiki/Donkey_Kong_(1981_video_game)>
(plataformas catalogadas do Donkey Kong oficial, sem
ZX81).

Conversão homebrew em implementação original a partir
dessas descrições públicas. Nenhuma ROM foi baixada e
nenhum código, desenho ou som do original foi copiado;
a tela, os desenhos e os sons foram criados para o
hardware do MC-1000.

Preparado por Marcelo Coelho Silva.

Sequência 40 do conjunto ZX 81 - MC 1000. Não publicado
no GitHub.

## O jogo

Tela única com **cinco vigas** ligadas por escadas, o
macaco no alto à esquerda e a moça no topo à direita.
Ele **joga barris** que rolam viga abaixo, caem nas
pontas e às vezes descem pelas escadas. Suba pelas
**escadas** até a moça, **pulando ou desviando** dos
barris: pular um barril vale **100 pontos**. No caminho
há um **martelo**: pegue para **esmagar barris por
alguns segundos** (300 pontos cada; com o martelo não
dá para pular nem subir escada). O **bônus de 5000 cai
com o tempo** e é somado ao resgatar a moça; se zerar,
custa uma vida. São **3 vidas**; encostar num barril
custa uma. A cada resgate o nível sobe: mais barris ao
mesmo tempo e, do nível 3 em diante, barris mais
rápidos. O recorde fica guardado só na sessão.

Adaptações declaradas: o campo com rolagem de várias
telas do original virou **uma tela de cinco vigas**;
elevadores, pisos que desabam e itens coletáveis além
do martelo ficaram de fora (corte de escopo para caber
nos 16 KB com as três versões); os valores de pontos,
o bônus, a quantidade de barris e os tempos são
escolhas desta conversão. O ZX81 não tinha som; os
efeitos pelo AY-3-8910 são acréscimo desta versão. Na
SG6 o placar vai em letras de bloco e o desenho é bem
mais grosseiro e lento.

## Controles

Quem começa escolhe o modo: no título, **M**/espaço/
ENTER começam pelo **teclado** e o **fogo** do joystick
começa no modo **joystick** (não misture os dois no
meio da partida; **Q** é o baixo do joystick 1).

- **5/8** (joystick: esquerda/direita) correm pela viga.
- **7/6** (joystick: cima/baixo) sobem e descem as
  escadas, junto a uma delas.
- **M**, **F** ou espaço (joystick: fogo) **pulam**.
- **H** no título abre a ajuda; **ENTER** pausa/retoma;
  **T** abandona para o título.

## Versões e fitas

Três versões do mesmo fonte (`src/crazy-kong.c`), cada
uma com fita principal **gaming** (`TLOAD`) e
alternativa **BASIC** (`LOAD` + `RUN`), em WAV e CAS
gerados com `-Cz--fast` (para emulador; em hardware
real, regrave sem `--fast`):

| Versão | Modo de vídeo | Fitas |
|---|---|---|
| Colorida (principal) | CG6 128×192, 4 cores | `crazy-kong.wav/.cas`, `crazy-kong-basic.wav/.cas` |
| Fiel monocromática | RG6/HGR 256×192, preto sobre branco | `crazy-kong-mono.wav/.cas`, `crazy-kong-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 elementos | `crazy-kong-sg6.wav/.cas`, `crazy-kong-sg6-basic.wav/.cas` |

Na versão SG6 a tela é toda em blocos (A/S global na
porta $80, sem mistura de texto com blocos): o placar
vai em letras de bloco e os desenhos em blocos
coloridos, bem mais grosseiro e lento que nas outras
versões. O **EMU1000 não renderiza SG6**; essa versão
foi conferida no harness de teste próprio, sem teste em
hardware real.

Tamanhos (binário / BSS_END, limite duro de 16 KB com
BSS abaixo de $4000, conferido no `build.sh`):
colorida 13027 B / $33E3 (BASIC 12780 B / $35C1);
mono 13064 B / $3408 (BASIC 12817 B / $35E6);
SG6 13748 B / $36B4 (BASIC 13501 B / $3892).

Motor no padrão do conjunto: modo de jogo do MC-1000
(página de variáveis reinicializada, placar espelhado,
IRQ da ROM não encadeada, tick próprio de 368 Hz),
matriz do teclado direto pelo AY-3-8910 com o
registrador 7 reescrito a cada varredura e desenho
incremental (só herói e barris são apagados e
redesenhados a cada quadro, com vigas e escadas
repostas).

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
roteiro nas três versões: título, ajuda, partida pelo
teclado (nível 1, 3 vidas, no chão, bônus cheio),
andar 5/8 encarando a direção, subir e descer a escada
com 7/6, pulo com M e pouso, pular o barril pontuando,
pegar o martelo e esmagar o barril pontuando, barril
nascendo no topo, resgate somando o bônus e subindo de
nível, barril encostando custando vida com renascimento
no chão, pausa com ENTER congelando o quadro, abandono
com T, nova partida restaurando nível e vidas, fim de
jogo ao perder a última vida e, em máquina fresca,
joystick (fogo começa, 1/Y andam, I sobe a escada, Q
desce, fogo pula, ENTER pausa).
Resultado: **35/35 verificações em cada versão** (CG6,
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
