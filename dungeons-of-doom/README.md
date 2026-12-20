# DUNGEONS OF DOOM — Sinclair ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 31 do conjunto **ZX 81 - MC 1000**. Recriação original,
escrita do zero em C (z88dk, alvo `+mc1000`), a partir de
descrições públicas do jogo. Nenhuma ROM foi baixada e nenhum
código, desenho ou som do original foi copiado.

## Confirmação da edição ZX81

*Dungeons of Doom* teve edição ZX81 confirmada: a lista de jogos
do ZX81 registra o título em 1982 pela Temptation Software Ltd
(https://en.wikipedia.org/wiki/List_of_ZX81_games), e o arquivo
Sinclair lista separadamente a edição **ZX81 16K de 1982** e a
conversão posterior ZX Spectrum 48K de 1984
(https://www.zx-spectrum-archive.uk/titles?letter=D&availability=available&page=30).
Uma resenha da época do pacote ZX81 da Temptation descreve o jogo
de labirinto para até quatro jogadores, com cerca de 400 salas e
600 corredores, quadrados pretos ao norte, sul, leste, oeste,
acima e abaixo, escrito em BASIC
(https://spectrumcomputing.co.uk/zxsr.php?id=31509). As regras
detalhadas seguem o manual público da conversão para o Spectrum
48K do mesmo jogo — as resenhas notam o ar de jogo ZX81 convertido
rapidamente — em
https://worldofspectrum.net/pub/sinclair/games-info/d/DungeonsOfDoom.txt

## O jogo

Aventura de labirinto para **1 a 4 jogadores** em turnos, num cubo
de **10×10×10 = 1.000 locais** gerado a cada partida: salas (6
tipos) e corredores (12 tipos), em média cerca de 400 salas e 600
corredores. Cada sala guarda um **tesouro ou um monstro** e fica
vazia depois de recolhido/morto. A tela mostra o local central e
os vizinhos — frente acima, trás abaixo, esquerda, direita, o
local acima no canto superior esquerdo e o de baixo no inferior
direito. Quadrado cheio é local **inexplorado**; o limite do cubo
é marcado. Cada jogador começa com **100 pontos de vida e 10
magias**.

Dois jogos, como no original: **DUNGEONS** (descer aos níveis
fundos, onde estão os tesouros maiores) e **ESCAPE** (*Escape
from the Underworld*: começar no nível 10 e subir até o solo).
O objetivo é fazer mais pontos que os outros e continuar vivo,
matando monstros e recolhendo tesouro — o tesouro é recolhido
automaticamente ao entrar na sala.

O movimento só acontece por saída existente. **U/D** sobem e
descem apenas onde há escada (o aviso aparece na tela), e ao usar
a escada a **porta secreta bate atrás**: não se volta por ela do
novo local. Subir do nível 1 chega ao solo e encerra a expedição
daquele jogador (no ESCAPE, quem sai primeiro vence). Monstro na
sala exige reação rápida — quanto mais fundo, menor o prazo:
**C** combate (geralmente mata, mas pode ferir mesmo matando),
**S** magia da morte (nem sempre funciona; confira o estoque) ou
**R** recuo ao local anterior (quase sempre sem ataque). Hesitar
é ser atacado. **S** fora de combate mostra o status sem gastar o
turno; **E** mata o jogador, para quando ficar preso sem saída ou
quando todos decidirem encerrar. Ao fim, vence quem tiver mais
pontos.

## Controles

Quem começa escolhe o controle, e não se mistura no meio da
partida. No título: `1`–`4` ou `O`/`P` escolhem o número de
jogadores, `G` alterna DUNGEONS/ESCAPE, `H` abre a ajuda.

- **Teclado** (começa com `M` ou `ESPAÇO`): `O`/`P`/`I`/`Q` ou
  `5`/`8`/`7`/`6` movem (esquerda/direita/frente/trás, como as
  setas 5–8 do original); `U` sobe e `D` desce a escada; no
  combate `C`/`S`/`R`; `S` fora de combate mostra o status; `E`
  mata o jogador da vez; `ENTER` pausa; `T` abandona para o
  título.
- **Joystick 1** (começa com o **fogo**; `Q` é o baixo do
  joystick 1 na matriz): direções movem; cima+fogo sobe a escada,
  baixo+fogo desce, fogo sozinho mostra o status; no combate,
  fogo é combate (C), direita+fogo é magia (S) e esquerda+fogo é
  recuo (R). A tecla `E` continua só no teclado.

A entrada é lida direto da matriz do teclado pelo AY-3-8910, com
o registrador 7 reescrito a cada varredura. No MAME, o joystick
só entra na matriz com a opção de mapeamento JOYSTICK A ligada
nas configurações da máquina.

## Versões e fitas

Três versões do mesmo fonte (`src/dungeons-of-doom.c`), cada uma
em modo de jogo (principal, `TLOAD`) e BASIC (alternativa,
`LOAD` + `RUN`), com fitas WAV e CAS geradas com `-Cz--fast`:

| Versão | Modo de vídeo | Gaming (TLOAD) | BASIC (LOAD+RUN) |
| --- | --- | --- | --- |
| Colorida | CG6 128×192, 4 cores, porta `$80=$98` | `dungeons-of-doom.wav/.cas` | `dungeons-of-doom-basic.wav/.cas` |
| Fiel | RG6/HGR 256×192 monocromática, `$80=$9E` | `dungeons-of-doom-mono.wav/.cas` | `dungeons-of-doom-mono-basic.wav/.cas` |
| Blocos | SG6 64×48, `$80=$60` | `dungeons-of-doom-sg6.wav/.cas` | `dungeons-of-doom-sg6-basic.wav/.cas` |

Tamanhos dos binários e fim do BSS (limite duro de 16 KB, BSS
abaixo de `$4000` conferido no `build.sh`):

| Binário | Bytes | BSS_END |
| --- | ---: | --- |
| `dungeons-of-doom.bin` | 15407 | `$3D2F` |
| `dungeons-of-doom-basic.bin` | 15160 | `$3F0D` |
| `dungeons-of-doom-mono.bin` | 15440 | `$3D50` |
| `dungeons-of-doom-mono-basic.bin` | 15193 | `$3F2E` |
| `dungeons-of-doom-sg6.bin` | 15517 | `$3D9D` |
| `dungeons-of-doom-sg6-basic.bin` | 15270 | `$3F7B` |

Na versão SG6 o A/S do MC6847 é global no MC-1000 de fábrica: não
há mistura de texto com blocos célula a célula, então o placar
SG6 usa letras de bloco 3×3 e as telas de texto usam linhas de
bloco. O EMU1000 não renderiza SG6; a versão de blocos foi
conferida pelo datasheet do MC6847 no smoke test.

Para carregar: copie o WAV para a pasta `roms` ao lado do
`mc1000.zip`, inicie a máquina até o prompt do BASIC, monte e
rebobine a fita (Gerenciador de Arquivos → Cassete), digite
`TLOAD`, aperte Play no Controle da Fita e espere (a tela fica
parada enquanto a máquina escuta). Alternativa BASIC: monte o
WAV `-basic`, digite `LOAD`, Play, depois `RUN`; rebobine antes
de repetir. As fitas usam `-Cz--fast`, pensado para emulador;
para hardware real, recompilar sem esse parâmetro.

## Adaptações e limites

- O cubo é empacotado em 1 byte por local (saídas + conteúdo),
  explorados em bitset e sala/corredor por hash determinístico
  (~40% de salas); os 6 tipos de sala e 12 de corredor do manual
  viram o desenho sala larga × corredor estreito, sem subtipos.
- A geração garante uma espinha de ligação em cada nível e a
  escada do canto entre níveis; a geração do original era falha e
  podia prender o jogador num trecho sem saída (daí a tecla E).
  Aqui prender-se só acontece pela porta que bate atrás.
- O mapa de explorados é compartilhado entre os jogadores; os
  jogadores largam lado a lado na fileira da frente do nível
  inicial.
- Onde o manual não dá números, os valores são desta conversão:
  pontos de tesouro/monstro crescendo com a profundidade, bônus
  de saída para o solo, probabilidades e danos do combate, da
  magia e do recuo, e o prazo de reação (cerca de 8 s no nível 1
  caindo até cerca de 3,5 s no nível 10). Nomes de monstros
  seguem as resenhas (basilisco, hobgoblin etc.); desenhos, sons
  e textos são próprios.
- Cores: no CG6 não há preto, então o inexplorado é azul cheio e
  o limite do cubo é vermelho (no original, preto e cinza); na
  fiel monocromática o inexplorado é preto cheio e o limite é
  contornado; no SG6, preto e vermelho.
- Desenho incremental: diagrama e HUD só são redesenhados quando
  mudam (movimento, combate, mensagem), nunca a cada quadro.
- Modo de jogo do MC-1000: página de variáveis reinicializada,
  placar do jogador da vez espelhado nas variáveis do modo, IRQ
  da ROM não encadeada, tick próprio de 368 Hz.

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 genérico,
simulando AY-3-8910 (com a direção do registrador 7 errada de
propósito) e a porta `$80`, digitando de verdade na matriz
simulada, com o mesmo roteiro nas três versões: título, escolha
de jogadores, modo fuga/descer, ajuda, início pelo teclado com 2
jogadores e passagem de turno, parede, status sem gastar turno,
tesouro, combate C, magia S consumindo estoque, recuo R, ataque
por hesitação, escada com porta que bate, saída para o solo,
fuga completa, morte pela tecla E, pausa, abandono e, em máquina
fresca, início, movimento, combate e escada pelo joystick.

Resultado: **48/48 verificações nas três versões** (CG6, RG6 e
SG6). Os previews `preview.png`, `preview-title.png`,
`preview-mono.png`, `preview-title-mono.png`, `preview-sg6.png`
e `preview-title-sg6.png` foram gerados do framebuffer pelo
próprio smoke test e conferidos visualmente.

Não provado: carga por fita, cores, ritmo e leitura de
teclado/joystick no aparelho ou no MAME4droid, e a renderização
SG6 no MAME (o EMU1000 não renderiza SG6). Se algo parecer
errado na tela, uma foto ajuda a diagnosticar.
