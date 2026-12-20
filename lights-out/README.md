# Lights Out — CCE MC-1000

**Edição ZX81 confirmada.** Os catálogos públicos
registram *Lights Out*, de **Andrew Rea**, **2007**, para
**ZX81 16K** (e também *Lights-Out 1K*, de Dancresp,
2014, para ZX81 1K). A página de downloads ZX81 da RWAP
descreve *Lightsout*, de Andy Rea, como um puzzle em que
se apresenta uma grade de luzes e é preciso apagar todas
— com o problema de que apagar algumas acende outras —
achando o melhor caminho no tempo dado. A regra clássica
do puzzle 5×5: apertar uma luz inverte ela e as vizinhas
ortogonais (cima, baixo, esquerda e direita, nunca as
diagonais); vence quem apaga o quadro inteiro, de
preferência com o menor número de apertos. Fontes
públicas consultadas:
<https://www.zx-spectrum-archive.uk/titles?letter=L&tag=1565&page=3>
(catálogo: *Lights Out*, 2007, Andrew Rea, ZX81 16K),
<https://rwapsoftware.co.uk/zx81/zx81_software.html>
(descrição do *Lightsout* de Andy Rea para ZX81: grade
de luzes, apagar todas no tempo dado) e
<https://en.wikipedia.org/wiki/Lights_Out_(game)>
(regra do 5×5: apertar inverte a luz e as adjacentes;
objetivo apagar tudo com poucos apertos).

Conversão homebrew em implementação original a partir
dessas descrições públicas. Nenhuma ROM foi baixada e
nenhum código, desenho ou som do original foi copiado;
o quadro, os desenhos e os sons foram criados para o
hardware do MC-1000.

Preparado por Marcelo Coelho Silva.

Sequência 38 do conjunto ZX 81 - MC 1000. Não publicado
no GitHub.

## O jogo

Quadro de **5×5 luzes** (amarelas acesas, moldura verde
apagadas na versão colorida; cursor vermelho piscando).
Mova o cursor e **aperte** uma luz: ela e as vizinhas
ortogonais invertem — acesa apaga, apagada acende.
**Apague o quadro inteiro antes do tempo acabar.** O
placar mostra pontos, nível, vidas, tempo, jogadas/meta
e quantas luzes restam acesas.

Cada quadro é embaralhado a partir do quadro apagado
com apertos distintos, então **sempre tem solução**; a
**meta** é esse número de apertos do embaralhamento. O
**nível 1** embaralha com 3 apertos e dá 100 segundos;
cada quadro resolvido sobe o nível, com um aperto a
mais no embaralhamento (até 12) e 5 segundos a menos
(até o mínimo de 45). Resolver vale 200 pontos, mais 50
por aperto da meta, mais 2 por segundo restante, mais
bônus de 200 se resolver dentro da meta (100 se ficar
até 3 apertos acima). Se o **tempo esgota**, perde-se
uma das **3 vidas** e o mesmo quadro recomeça; sem
vidas, fim de jogo. O recorde fica guardado só na
sessão.

Adaptações declaradas: as descrições públicas do título
no ZX81 registram a grade de luzes, o objetivo de apagar
todas e o tempo dado, mas não detalham tamanho do
quadro, comandos, níveis nem pontuação — o 5×5 e a
regra de inversão são a forma clássica do puzzle, e os
níveis, a meta, os valores de tempo e de pontos, as 3
vidas, o desfazer/refazer/novo quadro e o cursor são
escolhas desta conversão. O ZX81 não tinha som; os
efeitos pelo AY-3-8910 são acréscimo desta versão. Na
versão SG6 o placar vai em letras de bloco e não há
linha de dicas no rodapé (o placar ocupa o espaço).

## Controles

Quem começa escolhe o modo: no título, **M**/espaço/
ENTER começam pelo **teclado** e o **fogo** do joystick
começa no modo **joystick** (não misture os dois no
meio da partida; **Q** é o baixo do joystick 1).

- Direções movem o **cursor** (teclado: **5** esquerda,
  **6** baixo, **7** cima, **8** direita; joystick:
  direções). Segurar repete o movimento.
- **Fogo** aperta a luz do cursor (teclado: **M**, **F**
  ou espaço; joystick: fogo).
- **R** refaz o quadro inicial (o relógio continua),
  **U** desfaz o último aperto, **N** sorteia um novo
  quadro no mesmo nível.
- **H** no título abre a ajuda; **ENTER** pausa/retoma;
  **T** abandona para o título.

## Versões e fitas

Três versões do mesmo fonte (`src/lights-out.c`), cada
uma com fita principal **gaming** (`TLOAD`) e
alternativa **BASIC** (`LOAD` + `RUN`), em WAV e CAS
gerados com `-Cz--fast` (para emulador; em hardware
real, regrave sem `--fast`):

| Versão | Modo de vídeo | Fitas |
|---|---|---|
| Colorida (principal) | CG6 128×192, 4 cores | `lights.wav/.cas`, `lights-basic.wav/.cas` |
| Fiel monocromática | RG6/HGR 256×192, preto sobre branco | `lights-mono.wav/.cas`, `lights-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 elementos | `lights-sg6.wav/.cas`, `lights-sg6-basic.wav/.cas` |

Na versão SG6 a tela é toda em blocos (A/S global na
porta $80, sem mistura de texto com blocos): o placar
vai em letras de bloco e as luzes em blocos coloridos,
mais grosseiro que nas outras versões. O **EMU1000 não
renderiza SG6**; essa versão foi conferida no harness de
teste próprio, sem teste em hardware real.

Tamanhos (binário / BSS_END, limite duro de 16 KB com
BSS abaixo de $4000, conferido no `build.sh`):
colorida 10613 B / $2A75 (BASIC 10366 B / $2C53);
mono 10646 B / $2A96 (BASIC 10399 B / $2C74);
SG6 10455 B / $29D7 (BASIC 10208 B / $2BB5).

Motor no padrão do conjunto: modo de jogo do MC-1000
(página de variáveis reinicializada, placar espelhado,
IRQ da ROM não encadeada, tick próprio de 368 Hz),
matriz do teclado direto pelo AY-3-8910 com o
registrador 7 reescrito a cada varredura e desenho
incremental (só as luzes afetadas e o cursor são
redesenhados a cada quadro).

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
teclado (nível 1, 3 vidas, cursor no centro, meta 3,
quadro aceso e guardado), cursor 5/8/7/6 com trava na
borda, apertar o centro de quadro apagado invertendo
ele e as 4 vizinhas (diagonais intactas), apertar de
novo apagando tudo, pontuando e subindo ao nível 2 com
novo quadro, apertar o canto invertendo só 3 luzes,
desfazer com U (e U sem histórico), refazer com R,
novo quadro com N, pausa com ENTER congelando quadro e
relógio, tempo esgotado custando uma vida e refazendo
o quadro, abandono com T, nova partida restaurando
nível e vidas, fim de jogo ao perder a última vida e,
em máquina fresca, joystick (fogo começa, Y/1/I/Q
movem o cursor, fogo aperta a luz, ENTER pausa).
Resultado: **36/36 verificações em cada versão** (CG6,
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
