# JetPac'81 — CCE MC-1000

**Troca declarada.** O título pedido para esta vaga era
*Columns*, mas as buscas em descrições públicas **não
confirmaram edição ZX81 de Columns**: as edições
catalogadas são do ZX Spectrum (1991 em diante — Piter,
HMSoft, Impellent, Computer Emuzone). No lugar entrou um
clássico confirmado do ZX81 ainda não convertido no
conjunto: **JetPac'81**.

**Edição ZX81 confirmada.** Os catálogos públicos
registram *JetPac'81*, **1983**, para **ZX81 16K**, a
edição Chroma de **Paul Farrow**, **2017**, para ZX81
16K, e *JetPac*, da Bukster Games, **2018**, para ZX81
16K — a versão ZX81 do clássico *Jetpac* (Ultimate,
1983, ZX Spectrum/VIC-20/BBC). As regras públicas do
clássico: tela única com plataformas e rolagem
horizontal circular; o astronauta voa com a mochila a
jato e atira nos aliens; recolhe as **peças do foguete**
que caem do céu e as monta, depois recolhe os **tanques
de combustível**, entra no foguete e **decola** para o
planeta seguinte; a cada quatro níveis um foguete novo
precisa ser montado (com vida extra) e os aliens mudam
e aceleram. Fontes públicas consultadas:
<https://www.zx-spectrum-archive.uk/titles?genre=arcade-game&page=109>
(catálogo: *JetPac'81* 1983 ZX81 16K, *JetPac'81 -
Chroma Edition* 2017 Paul Farrow ZX81 16K, *JetPac*
2018 Bukster Games ZX81 16K),
<https://spectrumcomputing.co.uk/alt/0009362> (Jetpac,
Ultimate, 1983, com JetPac'81 entre os inspirados) e
<https://en.wikipedia.org/wiki/Jetpac> (regras: montar o
foguete, abastecer, decolar, novo foguete a cada quatro
níveis).

Conversão homebrew em implementação original a partir
dessas descrições públicas. Nenhuma ROM foi baixada e
nenhum código, desenho ou som do original foi copiado;
a tela, os desenhos e os sons foram criados para o
hardware do MC-1000.

Preparado por Marcelo Coelho Silva.

Sequência 39 do conjunto ZX 81 - MC 1000. Não publicado
no GitHub.

## O jogo

Tela única com **três plataformas**, o solo e o foguete
à direita, com medidor de combustível ao lado. Voe com
a **mochila a jato**, pouse nas plataformas e **atire o
laser** nos aliens que cruzam a tela (a tela **rola em
círculo**: sair por um lado entra pelo outro). As
**peças do foguete caem do céu** e pousam onde caírem:
encoste para recolher (o astronauta carrega uma por
vez, sobre a cabeça) e leve até o foguete para montar —
são **3 peças**. Montado, caem os **tanques de
combustível**: leve **6 tanques** ao foguete e, com ele
pronto, **encoste no foguete no chão para entrar e
decolar** (+250 pontos). No planeta seguinte o foguete
já vem montado e é só abastecer; **a cada 4 níveis**
vem um foguete novo para montar e uma **vida extra**
(até 6). Os aliens aumentam (2 a 4) e aceleram com o
nível; encostar num alien custa uma das **3 vidas** (e
derruba o que estiver carregando). De vez em quando cai
um **bônus** de 150 pontos. Pontos: peça 100, tanque
50, alien 25 + 5 por nível, decolagem 250. O recorde
fica guardado só na sessão.

Adaptações declaradas: as descrições públicas registram
o ciclo montar–abastecer–decolar, os quatro níveis por
foguete e os aliens, mas não detalham valores nem
quantidades desta edição — 3 peças, 6 tanques, os
pontos, o bônus ocasional, a entrega por encostar no
foguete (sem soltar a peça de cima) e o laser instantâneo
em toda a linha são escolhas desta conversão. O ZX81
não tinha som; os efeitos pelo AY-3-8910 são acréscimo
desta versão. O ritmo medido no harness é de cerca de
17 quadros/s na versão colorida e bem menos na SG6
(desenho por elementos); na SG6 o placar vai em letras
de bloco, sem linha de dicas.

## Controles

Quem começa escolhe o modo: no título, **M**/espaço/
ENTER começam pelo **teclado** e o **fogo** do joystick
começa no modo **joystick** (não misture os dois no
meio da partida; **Q** é o baixo do joystick 1).

- **5/8** (joystick: esquerda/direita) andam e voam
  para os lados; o astronauta encara a direção.
- **7** (joystick: cima) aciona o **jato**; soltar cai
  com a gravidade; **6** (joystick: baixo/Q) desce mais
  rápido.
- **Fogo** atira o laser na direção encarada (teclado:
  **M**, **F** ou espaço; joystick: fogo).
- **H** no título abre a ajuda; **ENTER** pausa/retoma;
  **T** abandona para o título.

## Versões e fitas

Três versões do mesmo fonte (`src/jetpac-81.c`), cada
uma com fita principal **gaming** (`TLOAD`) e
alternativa **BASIC** (`LOAD` + `RUN`), em WAV e CAS
gerados com `-Cz--fast` (para emulador; em hardware
real, regrave sem `--fast`):

| Versão | Modo de vídeo | Fitas |
|---|---|---|
| Colorida (principal) | CG6 128×192, 4 cores | `jetpac.wav/.cas`, `jetpac-basic.wav/.cas` |
| Fiel monocromática | RG6/HGR 256×192, preto sobre branco | `jetpac-mono.wav/.cas`, `jetpac-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 elementos | `jetpac-sg6.wav/.cas`, `jetpac-sg6-basic.wav/.cas` |

Na versão SG6 a tela é toda em blocos (A/S global na
porta $80, sem mistura de texto com blocos): o placar
vai em letras de bloco e os desenhos em blocos
coloridos, bem mais grosseiro e lento que nas outras
versões. O **EMU1000 não renderiza SG6**; essa versão
foi conferida no harness de teste próprio, sem teste em
hardware real.

Tamanhos (binário / BSS_END, limite duro de 16 KB com
BSS abaixo de $4000, conferido no `build.sh`):
colorida 13755 B / $36BB (BASIC 13508 B / $3899);
mono 13792 B / $36E0 (BASIC 13545 B / $38BE);
SG6 13961 B / $3789 (BASIC 13714 B / $3967).

Motor no padrão do conjunto: modo de jogo do MC-1000
(página de variáveis reinicializada, placar espelhado,
IRQ da ROM não encadeada, tick próprio de 368 Hz),
matriz do teclado direto pelo AY-3-8910 com o
registrador 7 reescrito a cada varredura e desenho
incremental (só astronauta, aliens, item e laser são
apagados e redesenhados a cada quadro).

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
teclado (nível 1, 3 vidas, no chão, 3 peças a montar),
andar 5/8 encarando a direção, jato 7 subindo e pouso
pela gravidade, laser M matando o alien alinhado,
recolher a peça e entregar no foguete montando e
pontuando, foguete pronto sem decolar sozinho, entrar
e decolar para o nível 2 sem remontar, alien encostando
explodindo e custando vida com renascimento no chão,
pausa com ENTER congelando o quadro, abandono com T,
nova partida restaurando nível/vidas/peças, fim de jogo
ao perder a última vida e, em máquina fresca, joystick
(fogo começa, I aciona o jato, Q desce e pousa, 1/Y
andam, fogo atira e mata, ENTER pausa).
Resultado: **34/34 verificações em cada versão** (CG6,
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
