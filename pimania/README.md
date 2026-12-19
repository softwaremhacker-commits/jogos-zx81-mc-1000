# Pimania — CCE MC-1000

Clássico confirmado: **Pimania** (Automata, Sinclair
ZX81, 1982; depois ZX Spectrum, BBC e Dragon), a aventura
de humor da caça ao relógio de sol dourado de verdade.
Nas descrições públicas: o buscador está diante do
Portão de Pi e entra digitando o símbolo π; anda pelo
mundo do PiMan com **direções pelo relógio** (números de
1 a 12, como os ponteiros), visita **21 locais**, carrega
**até 5 objetos**, encontra o PiMan em **humores**
diferentes (com fome, com medo, entediado) pedindo
presentes, passa pela **Porta Verde** e busca o
**Portão Final** e o relógio de sol dourado.

Implementação original a partir dessas descrições:
nenhuma ROM foi baixada e nenhum código, texto, desenho
ou som do original foi copiado; mapa de 21 locais,
descrições em português, objetos, enigmas, desenhos e
sons foram criados para o MC-1000. Adaptações declaradas:
as frases digitadas do original viram teclas (número da
hora + M anda, T pega, V escolhe o objeto, G entrega, D
solta); o π do portão vira digitar **P**, **I** e **M**;
o PiMan espera em três pontos fixos, um por humor, na
ordem fome → medo → tédio; o Portão Final pede o código
**314** (o começo do π); pontos e recorde são desta
conversão. Não há prêmio de verdade escondido — o
relógio de sol é só o da tela.

**Preparado pelo Dr. Marcelo Coelho Silva, advogado
OAB-ES 28266.**

Sequência 15 do conjunto ZX 81 - MC 1000. Não publicado
no GitHub.

## O jogo

Você começa na **Arena**, diante de um céu estrelado.
Explore os 21 locais (campo, colina, rio, ponte, bosque,
lago, gruta, mercadinho, praça, torre, jardim, moinho,
observatório, areia, oásis e além da Porta Verde),
pegando objetos pelo caminho — no máximo **5** na
mochila. Duas iscas (chave falsa e pedra brilhante) só
ocupam espaço e o PiMan as recusa.

O PiMan aparece em três pontos, sempre com um humor:

- **Ponte Velha — com fome:** quer comida (pão de
  queijo, sopa quente ou bolo de milho).
- **Mercadinho — com medo:** quer conforto (lanterna,
  cobertor ou urso de pano).
- **Observatório — entediado:** quer diversão (ioiô,
  rádio ou pipa).

Presente errado é recusado e custa 20 pontos; o certo
some da mochila e vale 100. Com os **3 presentes**, a
**Porta Verde** (a leste do oásis, pelo moinho) abre:
corredor, câmara do sol e o **Portão Final**, onde **C**
pede o código — digite **314** e **M** para achar o
relógio de sol dourado e vencer.

Pontos desta conversão: **local novo 10, objeto pego 5,
presente certo 100, presente errado −20, relógio de sol
500** mais bônus de rapidez (400 − movimentos, se
positivo). Recorde mantido entre partidas, um jogador.
O placar do modo de jogo espelha pontos÷10 e recorde÷10.

Uma solução curta (há outras, com os objetos
equivalentes): pegue o pão de queijo na Arena; 12, 3, 3
até a Ponte e entregue (G); volte 9, 9, 9, 9 à Clareira,
6 ao Lago, pegue a lanterna; 5 ao Mercadinho e entregue;
3, 3 à Torre, pegue o ioiô; 12 ao Observatório e
entregue; 3 ao Moinho, 2 à Porta Verde, 3, 12, 3 ao
Portão Final; C, 314, M.

## As três versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `pimania.wav/.cas`, `pimania-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Blocos SG6** | Semigráfico 6, 64×48 blocos, 4 cores (CSS=0) + preto, porta `$80=$60` | `pimania-sg6.wav/.cas`, `pimania-sg6-basic.wav/.cas` | `preview-sg6.png`, `preview-title-sg6.png` |
| **Fiel monocromática** | RG6/HGR 256×192, preto sobre branco, porta `$80=$9E` | `pimania-mono.wav/.cas`, `pimania-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |

Escolha de vídeo: a **CG6** é a paralela colorida — céu
azul, chão verde, texto amarelo e o PiMan vermelho (o
símbolo π com olhos, desenho desta conversão). A
**monocromática RG6** é a fiel ao ZX81, preto sobre
branco. A **SG6** é a leitura em blocos sobre fundo
preto, com nomes de objeto abreviados e o PiMan na faixa
inferior.

Ressalvas do semigráfico no MC-1000 de fábrica: o A/S é
**global** na porta `$80` — a tela inteira é texto, SG4
ou SG6, **sem misturar texto com blocos**. Cada célula
de caractere do SG6 (2×3 blocos) tem uma cor só. O
**EMU1000 não renderiza SG6**: a versão foi testada em
harness próprio que decodifica o SG6
(`tests/smoke_z80.py pimania-sg6`) e ainda não foi
conferida no MAME4droid nem em hardware real.

## Como carregar

Fita principal (gaming, `TLOAD`): copie o `.wav` da
versão escolhida para a pasta `roms`, ao lado de
`mc1000.zip`; inicie a máquina até o prompt do BASIC;
monte e rebobine a fita (Gerenciador de Arquivos →
Cassete); digite `TLOAD` e aperte Play no Controle da
Fita. A tela fica parada depois do `TLOAD` enquanto a
máquina escuta — é esperado.

Alternativa (BASIC): monte o `.wav` com `-basic` no
nome, digite `LOAD`, aperte Play e depois `RUN`.
Rebobine antes de tentar de novo.

As fitas foram geradas com `--fast` (para emulador); em
hardware real pode ser preciso regenerar sem essa opção
pelo `build.sh`.

## Controles

No título: **M** (ou espaço) começa pelo teclado, **H**
ajuda, **fogo** começa pelo joystick (não misture no
meio da partida; a tecla 9 divide a linha do fogo). No
Portão de Pi, digite **P**, **I**, **M** (pelo joystick,
o fogo abre).

- **Andar:** digite a hora do relógio — **12** norte,
  **3** leste, **6** sul, **9** oeste, **2/5/8/11** nas
  diagonais (1, 4, 7 e 10 valem pela diagonal vizinha) —
  e aperte **M** ou espaço. As saídas do local aparecem
  na tela ("SAIDAS ...") e a hora escolhida fica em
  "H=...".
- **T** pega o objeto do local, **V** gira o objeto
  selecionado da mochila, **G** entrega o selecionado ao
  PiMan, **D** solta o selecionado no local, **C** pede
  o código no Portão Final, **H** ajuda, **R** recomeça.
- Joystick 1: a direção aponta a hora (cima 12, direita
  3, baixo 6, esquerda 9, diagonais combinando) e o
  **fogo** anda; **T/V/G/D/C/H** continuam no teclado.

## Construção e testes

Fonte único em `src/pimania.c` (as três versões saem de
`-DMONO` e `-DSG6`), compilado com z88dk `+mc1000`, modo
de jogo do MC-1000 (IRQ da ROM não encadeada, tick
próprio de 368 Hz, matriz lida direto pelo AY-3-8910,
redesenho da faixa de status ao digitar). `./build.sh`
recompila as três versões nas duas fitas e confere o
limite de 16 KB. Sem soma de comparações booleanas no
fonte (o sccz80 miscompila esse padrão).

Tamanhos (binário / fim do BSS, limite de 16 KB com BSS
< `$4000`): CG6 gaming 11727 bytes / `$2ECF`, CG6 BASIC
11480 / `$30AD`; mono gaming 11735 / `$2ED7`, mono BASIC
11488 / `$30B5`; SG6 gaming 11114 / `$2C6A`, SG6 BASIC
10867 / `$2E48`.

Smoke tests em emulador Z80 genérico
(`tests/smoke_z80.py`, mesmo roteiro nas três versões,
teclas digitadas de verdade na matriz): título, ajuda e
volta, Portão de Pi (tecla errada não abre, P-I-M abre),
pegar o pão, saída inexistente recusada, isca no rio,
PiMan com fome recusando a pedra, soltar a isca,
presente aceito com placar espelhado, lanterna no lago,
PiMan com medo no mercadinho, ioiô na torre, PiMan
entediado no observatório, Porta Verde aberta após os 3
presentes, código errado recusado e 314 com vitória
(1337 pontos em 18 movimentos no roteiro); em máquina
fresca, mochila cheia com 5 objetos recusando o sexto e
Porta Verde trancada sem os presentes; e joystick (fogo
começa e abre o portão, direção pelo relógio, fogo anda,
T/G pelo teclado, ajuda no jogo). **57/57 verificações em
cada versão** (CG6, SG6 e mono RG6) — a vitória é
alcançável pelo roteiro completo.

O que os testes não provam: carga por fita, cores
exatas, ritmo e leitura de teclado/joystick no aparelho
— isso só o teste no MAME4droid do Marcelo confirma (e,
para o SG6, se o driver do MAME renderiza o modo). Se
algo sair errado, uma foto da tela ajuda a diagnosticar.
