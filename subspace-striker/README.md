# Subspace Striker — CCE MC-1000

**Troca declarada.** O título pedido para esta vaga era
*1942*, mas as descrições públicas **não confirmam
edição ZX81 de 1942**: o *1942* da Capcom (arcade,
1984) foi convertido para NES, MSX, Amstrad CPC,
Commodore 64 e **ZX Spectrum** (Elite Systems, 1986),
sem versão ZX81. Entrou um clássico ZX81 confirmado
ainda não convertido neste conjunto: **Subspace
Striker**, para **ZX81 16K**, **Pixel Productions**,
**1982** (relançado pela Quicksilva). As descrições
públicas registram: você é o capitão da **Swordfish**,
escondida no subespaço/hiperespaço, **emergindo para
mirar e destruir com torpedos antimat os navios da
Federação** — **quatro tipos** de navio — e
**mergulhando de volta para fugir do fogo inimigo**;
**dez torpedos antimat por partida**. Fontes públicas
consultadas:
<https://en.wikipedia.org/wiki/1942_(video_game)>
(1942: plataformas sem ZX81, Spectrum pela Elite em
1986),
<https://www.zx-spectrum-archive.uk/titles/25306-subspace-striker>
(Subspace Striker, ZX81 16K, Pixel Productions, 1982),
<https://sinclairuser.com/006/softwre.htm>
(resenha: Swordfish no hiperespaço, emergir/mergulhar
para evitar o fogo) e
<https://spectrumcomputing.co.uk/zxsr.php?id=29329>
(resenha: quatro tipos de navio da Federação, mira,
dez torpedos antimat por partida).

Conversão homebrew em implementação original a partir
dessas descrições públicas. Nenhuma ROM foi baixada e
nenhum código, desenho ou som do original foi copiado;
a tela, os desenhos e os sons foram criados para o
hardware do MC-1000.

Preparado por Marcelo Coelho Silva.

Sequência 42 do conjunto ZX 81 - MC 1000. Não publicado
no GitHub.

## O jogo

Você comanda a **Swordfish** escondida no
**subespaço**: mergulhado, o fogo inimigo não alcança
você, mas também não dá para atirar. **Emerja** para a
superfície, mire nos navios da Federação que cruzam a
tela e dispare **torpedos antimat** — são **10 por
partida**. Na superfície, os navios atiram na sua mira:
**mergulhe de volta** ou saia da linha de fogo para
não perder **casco** (3 pontos; casco zero acaba o
jogo, e acabar os torpedos também). São **quatro tipos
de navio**: batedor (100 pontos, 1 acerto), cruzador
(200, 2 acertos), dardo rápido (300, 1 acerto, veloz)
e couraçado (500, 3 acertos, lento); cada acerto vale
50 pontos extras. A cada **4 abates** o nível sobe e
chegam **+2 torpedos**; a cada **8 abates**, um ponto
de casco é reparado. Navio que cruza a tela inteira
escapa sem punição. O recorde fica guardado só na
sessão.

Adaptações declaradas: a mira livre na tela com a
Swordfish embaixo seguindo a mira, o casco de 3
pontos, os pontos e a resistência de cada tipo, o
nível com recarga de torpedos e o reparo de casco são
escolhas desta conversão — as descrições públicas
confirmam o emergir/mergulhar, os quatro tipos de
navio e os dez torpedos, sem detalhar pontos nem
vidas. O ZX81 não tinha som; os efeitos pelo
AY-3-8910 são acréscimo desta versão. Na SG6 o placar
vai em letras de bloco, a mensagem cobre
temporariamente a fileira da Swordfish e o desenho é
bem mais grosseiro.

## Controles

Quem começa escolhe o modo: no título, **M**/espaço/
ENTER começam pelo **teclado** e o **fogo** do joystick
começa no modo **joystick** (não misture os dois no
meio da partida; **Q** é o baixo do joystick 1).

- **5/8/7/6** (joystick: esquerda/direita/cima/baixo)
  movem a **mira**.
- **S** **emerge/mergulha**; **direção + fogo** também.
- **M**/espaço/**F** (joystick: **fogo** sozinho)
  disparam um **torpedo antimat** — só na superfície.
- **H** no título abre a ajuda; **ENTER** pausa/retoma;
  **A** abandona para o título.

## Versões e fitas

Três versões do mesmo fonte
(`src/subspace-striker.c`), cada uma com fita
principal **gaming** (`TLOAD`) e alternativa **BASIC**
(`LOAD` + `RUN`), em WAV e CAS gerados com `-Cz--fast`
(para emulador; em hardware real, regrave sem `--fast`):

| Versão | Modo de vídeo | Fitas |
|---|---|---|
| Colorida (principal) | CG6 128×192, 4 cores | `subspace-striker.wav/.cas`, `subspace-striker-basic.wav/.cas` |
| Fiel monocromática | RG6/HGR 256×192, preto sobre branco | `subspace-striker-mono.wav/.cas`, `subspace-striker-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 elementos | `subspace-striker-sg6.wav/.cas`, `subspace-striker-sg6-basic.wav/.cas` |

Na versão SG6 a tela é toda em blocos (A/S global na
porta $80, sem mistura de texto com blocos): o placar
vai em letras de bloco e os desenhos em blocos
coloridos, bem mais grosseiro que nas outras versões.
O **EMU1000 não renderiza SG6**; essa versão foi
conferida no harness de teste próprio, sem teste em
hardware real.

Tamanhos (binário / BSS_END, limite duro de 16 KB com
BSS abaixo de $4000, conferido no `build.sh`):
colorida 12958 B / $339E (BASIC 12711 B / $357C);
mono 12964 B / $33A4 (BASIC 12717 B / $3582);
SG6 13335 B / $3517 (BASIC 13088 B / $36F5).

Motor no padrão do conjunto: modo de jogo do MC-1000
(página de variáveis reinicializada, placar espelhado,
IRQ da ROM não encadeada, tick próprio de 368 Hz),
matriz do teclado direto pelo AY-3-8910 com o
registrador 7 reescrito a cada varredura e desenho
incremental (só os sprites que mudaram de posição ou
de estado são apagados e redesenhados a cada quadro).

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
teclado (10 torpedos, casco 3, mergulhado), mira nas
quatro direções, tiro mergulhado recusado,
emergir/mergulhar com S, mirar com realimentação da
RAM e abater o primeiro navio pontuando, próximo navio
entrando, mergulhar para escapar do fogo inimigo sem
perder casco, ficar na superfície e levar o tiro no
casco, pausa com ENTER congelando o quadro, fim de
jogo ao acabar os torpedos (estoque ajustado por poke
só para encurtar o roteiro), recomeço limpo, abandono
com A e, em máquina fresca, joystick (fogo começa,
I/Q/Y/1 miram, direção+fogo emerge/mergulha, fogo
sozinho atira, ENTER pausa).
Resultado: **37/37 verificações em cada versão** (CG6,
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
