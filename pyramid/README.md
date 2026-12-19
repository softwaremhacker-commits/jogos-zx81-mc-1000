# Pyramid — CCE MC-1000

Conversão homebrew em implementação original a partir de
descrições públicas do **Pyramid** (J.K. Greye Software,
Sinclair ZX81 16K, segundo programa da Games Tape 2, com
Starfighter e Artist): o clássico quebra-cabeça em que a
pirâmide de **nove camadas** tem de ser movida da base **A**
para a base **B** passando pela **C**, peça por peça; as
teclas das bases comandam o movimento da camada do topo e
o mínimo é de **511 movimentos**. Nenhuma ROM foi baixada e
nenhum código, desenho ou som do original foi copiado;
desenhos e sons foram criados para o hardware do MC-1000.

**Preparado pelo Dr. Marcelo Coelho Silva, advogado OAB-ES 28266.**

Sequência 13 do conjunto ZX 81 - MC 1000. Não publicado no GitHub.

## O jogo

A pirâmide começa inteira na base **A** e o objetivo é
reconstruí-la na base **B**, usando a **C** como apoio:

- Uma camada por vez, sempre a do topo da base escolhida:
  aperte a letra da origem (a camada sobe) e a do destino.
- **Nunca uma camada maior sobre uma menor** — o movimento
  é recusado com um som grave e a seleção se mantém, para
  escolher outro destino. Base vazia também é recusada.
- O placar mostra movimentos feitos, o mínimo da partida
  (2^camadas − 1) e o número de camadas; vencer no mínimo
  é "PERFEITO!", senão a tela mostra o excesso, e o menor
  excesso fica guardado entre partidas.

Adaptacões declaradas em relação ao original de 9 camadas:
no título dá para escolher de **3 a 9 camadas** (o padrão
ao ligar é o fiel, 9 camadas / 511 movimentos; partidas
menores são o treino), **U desfaz** o último movimento
(até 1024 movimentos guardados) e **R recomeça** a partida.

## As três versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `pyramid.wav/.cas`, `pyramid-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Blocos SG6** | Semigráfico 6, 64×48 blocos, 4 cores (CSS=0) + preto, porta `$80=$60` | `pyramid-sg6.wav/.cas`, `pyramid-sg6-basic.wav/.cas` | `preview-sg6.png`, `preview-title-sg6.png` |
| **Fiel monocromática** | RG6/HGR 256×192, preto sobre branco, porta `$80=$9E` | `pyramid-mono.wav/.cas`, `pyramid-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |

Escolha de vídeo: a **CG6** é a paralela colorida — fundo
azul, camadas verde/vermelho/amarelo em ciclo, hastes e
texto amarelos, bases verdes e marcador vermelho. A
**monocromática RG6** é a fiel ao ZX81, preto sobre
branco, com faixa branca nas camadas ímpares. A **SG6** é
a leitura em blocos sobre fundo preto.

Ressalvas do semigráfico no MC-1000 de fábrica: o A/S é
**global** na porta `$80` — a tela inteira é texto, SG4 ou
SG6, **sem misturar texto com blocos**. Por isso placar e
mensagens da versão SG6 vão em letras de bloco. Cada célula
de caractere do SG6 (2×3 blocos) tem uma cor só, então
objetos vizinhos podem herdar a cor um do outro nas células
compartilhadas. O **EMU1000 não renderiza SG6**: a versão foi
testada em harness próprio que decodifica o SG6
(`tests/smoke_z80.py pyramid-sg6`) e ainda não foi
conferida no MAME4droid nem em hardware real.

## Como carregar

Fita principal (gaming, `TLOAD`): copie o `.wav` da versão
escolhida para a pasta `roms`, ao lado de `mc1000.zip`;
inicie a máquina até o prompt do BASIC; monte e rebobine a
fita (Gerenciador de Arquivos → Cassete); digite `TLOAD` e
aperte Play no Controle da Fita. A tela fica parada depois
do `TLOAD` enquanto a máquina escuta — é esperado.

Alternativa (BASIC): monte o `.wav` com `-basic` no nome,
digite `LOAD`, aperte Play e depois `RUN`. Rebobine antes
de tentar de novo.

As fitas foram geradas com `--fast` (para emulador); em
hardware real pode ser preciso regenerar sem essa opção
pelo `build.sh`.

## Controles

Quem começa escolhe o modo: **M/espaço** = teclado,
**fogo** = joystick (não misture no meio do jogo). No
título, **H** abre a ajuda, **O/P** diminui/aumenta as
camadas (3 a 9) e as teclas **3 a 8** escolhem direto.

- Teclado, como no original: **A**, **B** e **C** escolhem
  origem e destino (ou **1**, **2** e **3**); apertar a
  origem de novo cancela. **O/P** move o cursor entre as
  bases e **M/espaço** confirma a base do cursor. **U**
  desfaz, **R** recomeça.
- Joystick 1: esquerda/direita move o cursor entre as
  bases, **fogo** ergue e solta a camada.

## Construção e testes

Fonte único em `src/pyramid.c` (as três versões saem de
`-DMONO` e `-DSG6`), compilado com z88dk `+mc1000`, modo de
jogo do MC-1000 (IRQ da ROM não encadeada, tick próprio de
368 Hz, matriz lida direto pelo AY-3-8910). `./build.sh`
recompila as três versões nas duas fitas. Sem soma de
comparações booleanas no fonte (o sccz80 miscompila esse
padrão).

Tamanhos (binário / fim do BSS, limite de 16 KB com BSS <
`$4000`): CG6 gaming 10401 bytes / `$29A1`, CG6 BASIC
10154 / `$2B7F`; mono gaming 10401 / `$29A1`, mono BASIC
10154 / `$2B7F`; SG6 gaming 10279 / `$2927`, SG6 BASIC
10032 / `$2B05`.

Smoke tests em emulador Z80 genérico (`tests/smoke_z80.py`,
mesmo roteiro nas três versões; precisa do pacote Python
`z80` no `PYTHONPATH`): título com 9 camadas e mínimo 511,
ajuda e volta, escolha de 3 camadas, início por teclado,
base vazia recusada, camada erguida, movimento A→B com
placar espelhado, maior-sobre-menor recusado mantendo a
seleção, A→C, desfazer e refazer, solução ótima de 3
camadas em 7 movimentos com vitória perfeita em B, volta
ao título, retorno a 9 camadas com movimento e recomeço
por R, e em máquina fresca início por fogo (joystick) com
cursor e movimento pelo fogo. **28/28 verificações em cada
versão** (CG6, SG6 e mono RG6).

O que os testes não provam: carga por fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso só o
teste no MAME4droid do Marcelo confirma (e, para o SG6, se
o driver do MAME renderiza o modo). Se algo sair errado,
uma foto da tela ajuda a diagnosticar.
