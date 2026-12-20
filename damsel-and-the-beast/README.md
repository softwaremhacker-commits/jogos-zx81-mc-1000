# The Damsel and the Beast — CCE MC-1000

**Troca declarada.** O título pedido para esta vaga era
*Popeye*, mas as descrições públicas **não confirmam
edição ZX81 de Popeye**: o *Popeye* da DK'Tronics, de
Don Priestley (1985), é do **ZX Spectrum 48K** (depois
Amstrad CPC e Commodore 64). Entrou um clássico ZX81
confirmado ainda não convertido neste conjunto:
**The Damsel and the Beast**, para **ZX81 16K**,
**Bug-Byte**, **1981**, de **Don Priestley**. As
descrições públicas registram: palácio escuro de **35
salas** com portas aleatórias; o herói deve **achar a
donzela, matar a fera e só então guiá-la até a saída**
antes que ela morra; **tochas** de uso único iluminam
uma linha até a parede; **clavas** de uso único
derrubam parede ou matam a fera a distância; **buracos**
custam clavas e tochas; a fera se move sozinha e
persegue o herói; três dificuldades mudam o estoque
inicial de clavas e tochas. Fontes públicas consultadas:
<https://www.zx-spectrum-archive.uk/titles/2634-popeye>
(Popeye, ZX-Spectrum 48K, DK'Tronics, 1985),
<https://www.mobygames.com/game/66563/the-damsel-and-the-beast/reviews/>
(regras do Damsel and the Beast no ZX81 16K),
<https://spectrumcomputing.co.uk/zxdb/sinclair/entries/0028797/DamselAndTheBeastThe(EN).pdf>
(instruções originais: 35 salas, portas, tochas, clavas,
buracos, saída) e
<https://en.wikipedia.org/wiki/Don_Priestley>
(The Damsel and the Beast, 1981, Bug-Byte, ZX81).

Conversão homebrew em implementação original a partir
dessas descrições públicas. Nenhuma ROM foi baixada e
nenhum código, desenho ou som do original foi copiado;
a tela, os desenhos e os sons foram criados para o
hardware do MC-1000.

Preparado por Marcelo Coelho Silva.

Sequência 41 do conjunto ZX 81 - MC 1000. Não publicado
no GitHub.

## O jogo

Palácio escuro de **35 salas (7×5)** gerado a cada
nível, com portas aleatórias. Você começa no canto
inferior esquerdo e a **saída fica na parede inferior,
à direita**. Ache a **donzela** (200 pontos), mate a
**fera** com uma clava (500 pontos) e só então volte a
ela: ela passa a seguir você e é preciso guiá-la até a
saída **antes que os passos acabem** (resgate vale
1000 + 10 por passo restante). **Tochas** iluminam uma
linha na direção encarada até a parede; **clavas**
voam na direção encarada, derrubando a primeira parede
interna (50 pontos) ou matando a fera. **Buracos**
custam uma tocha e uma clava. A fera anda sozinha,
persegue você quando perto (aviso **FERA PERTO**) e
encostar nela custa uma vida. São **3 vidas**; a cada
resgate o nível sobe, com menos estoque, mais buracos
e fera mais rápida. O recorde fica guardado só na
sessão.

Adaptações declaradas: as salas são geradas com
ligação garantida entre todas (sem sala isolada, como
podia acontecer no original); as células visitadas e
iluminadas **ficam lembradas no mapa** (no original o
palácio permanecia preto, só com o marcador); a fera
só aparece quando está perto; vidas, pontos, valores
de estoque/passos e a velocidade da fera são escolhas
desta conversão, no lugar das três dificuldades do
original. O ZX81 não tinha som; os efeitos pelo
AY-3-8910 são acréscimo desta versão. Na SG6 o placar
vai em letras de bloco, a mensagem cobre temporariamente
a fileira inferior do mapa e o desenho é bem mais
grosseiro.

## Controles

Quem começa escolhe o modo: no título, **M**/espaço/
ENTER começam pelo **teclado** e o **fogo** do joystick
começa no modo **joystick** (não misture os dois no
meio da partida; **Q** é o baixo do joystick 1).

- **5/8/7/6** (joystick: esquerda/direita/cima/baixo)
  andam pelo palácio; a última direção é a encarada.
- **T** acende uma **tocha** na direção encarada.
- **C** joga uma **clava** na direção encarada.
- **M**/espaço (joystick: **fogo**) jogam clava;
  **direção + fogo** acende tocha naquela direção.
- **H** no título abre a ajuda; **ENTER** pausa/retoma;
  **A** abandona para o título.

## Versões e fitas

Três versões do mesmo fonte
(`src/damsel-and-the-beast.c`), cada uma com fita
principal **gaming** (`TLOAD`) e alternativa **BASIC**
(`LOAD` + `RUN`), em WAV e CAS gerados com `-Cz--fast`
(para emulador; em hardware real, regrave sem `--fast`):

| Versão | Modo de vídeo | Fitas |
|---|---|---|
| Colorida (principal) | CG6 128×192, 4 cores | `damsel-and-the-beast.wav/.cas`, `damsel-and-the-beast-basic.wav/.cas` |
| Fiel monocromática | RG6/HGR 256×192, preto sobre branco | `damsel-and-the-beast-mono.wav/.cas`, `damsel-and-the-beast-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 elementos | `damsel-and-the-beast-sg6.wav/.cas`, `damsel-and-the-beast-sg6-basic.wav/.cas` |

Na versão SG6 a tela é toda em blocos (A/S global na
porta $80, sem mistura de texto com blocos): o placar
vai em letras de bloco e os desenhos em blocos
coloridos, bem mais grosseiro que nas outras versões.
O **EMU1000 não renderiza SG6**; essa versão foi
conferida no harness de teste próprio, sem teste em
hardware real.

Tamanhos (binário / BSS_END, limite duro de 16 KB com
BSS abaixo de $4000, conferido no `build.sh`):
colorida 15165 B / $3C3D (BASIC 14918 B / $3E1B);
mono 15203 B / $3C63 (BASIC 14956 B / $3E41);
SG6 15173 B / $3C45 (BASIC 14926 B / $3E23).
As três grades do palácio (paredes, visto, buracos)
são empacotadas em bits para caber nos 16 KB.

Motor no padrão do conjunto: modo de jogo do MC-1000
(página de variáveis reinicializada, placar espelhado,
IRQ da ROM não encadeada, tick próprio de 368 Hz),
matriz do teclado direto pelo AY-3-8910 com o
registrador 7 reescrito a cada varredura e desenho
incremental (só as células do herói, da fera e da
donzela são redesenhadas a cada quadro).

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
teclado (nível 1, 3 vidas, estoque cheio), andar nas
quatro direções, parede bloqueando, tocha T revelando
a linha, clava C derrubando parede e matando a fera
pontuando, donzela achada com a fera viva não seguindo,
com a fera morta seguindo com passos contados, buraco
custando estoque, resgate na saída subindo de nível,
fera encostando custando vida com recomeço do nível,
pausa com ENTER congelando o quadro, abandono com A,
nova partida restaurando nível e vidas, fim de jogo ao
perder a última vida e, em máquina fresca, joystick
(fogo começa, 1/Y/I/Q andam, fogo sozinho joga clava,
direção+fogo acende tocha, ENTER pausa).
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
