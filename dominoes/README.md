# Dominoes — CCE MC-1000

Conversão homebrew em implementação original do **Dominoes**
(dominó clássico duplo-seis de compra) para o CCE MC-1000,
sequência 22 do conjunto ZX 81 - MC 1000. Não publicado no
GitHub.

**Preparado por Marcelo Coelho Silva.**

> **Ressalva de confirmação:** a busca em descrições públicas
> falhou na sessão desta conversão, então a edição ZX81 do
> Dominoes e as regras exatas dela **não foram confirmadas**
> — nada foi presumido pelo nome. O que está implementado
> são as regras clássicas do dominó duplo-seis de compra
> (abaixo), em código, desenhos e sons 100% originais;
> nenhuma ROM foi baixada e nenhum código ou arte de
> qualquer original foi copiado. Antes de publicar,
> confirmar a edição ZX81 e, se as regras dela diferirem,
> ajustar ou trocar o título.

## O jogo

Um jogador contra a CPU, partida até **50 pontos**. Jogo
duplo-seis de 28 pedras (0-0 a 6-6): **sete pedras para
cada lado** e monte de compra com as 14 restantes. A
**maior carroça** (duplo) abre a rodada — se ninguém tiver
carroça, abre a pedra de mais pontos. Na sua vez, case uma
pedra numa das **duas pontas da mesa** (esquerda ou
direita); sem pedra jogável, **compre do monte** (uma de
cada vez) até poder jogar e, com o monte vazio, **passe**.

- Quem **bate** (esvazia a mão) soma os **pontos da mão do
  adversário**.
- Se os dois **travarem** com o monte vazio, quem tem
  **menos pontos na mão** soma a **diferença**; empate não
  pontua.
- A CPU joga a pedra jogável de **mais pontos** (empate: a
  primeira da mão), na ponta esquerda se casar nas duas, e
  compra até poder jogar ou o monte acabar.

A mesa mostra as pontas e as pedras das extremidades (com
`...` no meio quando a cadeia passa de cinco), a sua mão
com janela rolante quando passa de sete pedras, quantas
pedras a CPU tem e quantas restam no monte. Encerrar a
partida com **Q** (na tela da rodada ou durante o jogo).

Adaptações declaradas: abertura pela maior carroça (sem
carroça, maior pedra), compra uma a uma para o jogador,
pontuação de travamento pela diferença, meta de 50 e a
leitura automática da CPU como acima.

## As três versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `dominoes.wav/.cas`, `dominoes-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Blocos SG6** | Semigráfico 6, 64×48 blocos, 4 cores (CSS=0) + preto, porta `$80=$60` | `dominoes-sg6.wav/.cas`, `dominoes-sg6-basic.wav/.cas` | `preview-sg6.png`, `preview-title-sg6.png` |
| **Fiel monocromática** | RG6/HGR 256×192, preto sobre branco, porta `$80=$9E` | `dominoes-mono.wav/.cas`, `dominoes-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |

Escolha de vídeo: a **CG6** é a paralela colorida — mesa
verde, pedras amarelas com pips e bordas vermelhos, versos
da CPU azuis. A **monocromática RG6** é a fiel ao ZX81,
preto sobre branco. A **SG6** é a leitura em blocos sobre
fundo preto, com HUD em fonte mini 3×3 de blocos e os
valores das pedras em algarismos vazados na pedra.

Ressalvas do semigráfico no MC-1000 de fábrica: o A/S é
**global** na porta `$80` — a tela inteira é texto, SG4 ou
SG6, **sem misturar texto com blocos**. Por isso título e
ajuda da versão SG6 vão em letras de bloco. Cada célula de
caractere do SG6 (2×3 blocos) tem uma cor só, então objetos
vizinhos podem herdar a cor um do outro nas células
compartilhadas. O **EMU1000 não renderiza SG6**: a versão
foi testada em harness próprio que decodifica o SG6
(`tests/smoke_z80.py dominoes-sg6`) e ainda não foi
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
título, **H** abre a ajuda.

- Teclado: **ENTER** distribui a rodada, **1–9/0** escolhe
  a pedra (ou **Z/X** passeia pelo cursor, incluindo a
  posição COMPRAR/PASSAR), **O/P** escolhe a ponta
  (esquerda/direita), **ENTER** joga a pedra do cursor (ou
  compra/passa na posição COMPRAR/PASSAR), **D**
  compra/passa direto, **Q** encerra a partida.
- Joystick 1: **fogo** distribui, joga a pedra do cursor
  (ou compra/passa na posição COMPRAR/PASSAR) e avança no
  fim da rodada; esquerda/direita passeia pelo cursor,
  cima = ponta esquerda, baixo = ponta direita.

## Construção e testes

Fonte único em `src/dominoes.c` (as três versões saem de
`-DMONO` e `-DSG6`), compilado com z88dk `+mc1000`, modo de
jogo do MC-1000 (IRQ da ROM não encadeada, tick próprio de
368 Hz, matriz lida direto pelo AY-3-8910 com o registrador
7 reescrito a cada varredura). `./build.sh` recompila as
três versões nas duas fitas (WAV+CAS com `-Cz--fast`) e
confere o limite duro de 16 KB. Sem soma de comparações
booleanas no fonte (o sccz80 miscompila esse padrão).

Tamanhos (binário / fim do BSS, limite de 16 KB com BSS <
`$4000`): CG6 gaming 14489 bytes / `$3999`, CG6 BASIC
14242 / `$3B77`; mono gaming 14524 / `$39BC`, mono BASIC
14277 / `$3B9A`; SG6 gaming 13217 / `$34A1`, SG6 BASIC
12970 / `$367F`.

Smoke tests em emulador Z80 genérico (`tests/smoke_z80.py`,
mesmo roteiro nas três versões; precisa do pacote Python
`z80`, disponível no venv em
`~/workspace/projects/mc1000-rom-analise/.venv`): título,
ajuda e volta, início por teclado e **partida completa até
a meta de 50** — com o monte arranjado pelo harness antes
de distribuir, todo o jogo digitado na matriz simulada —
cobrindo **compra e abertura sem a carroça recusadas, CPU
comprando 12 pedras no caminho, jogador batendo e somando
59 pontos da mão da CPU e o fim da partida**; segunda
partida com **rodada que trava** (jogador comprando 7
pedras com D) somando a **diferença de 4** e encerramento
com Q; volta ao título e, em máquina fresca, início por
fogo (joystick) com distribuição, carroça, cursor, escolha
de ponta, jogada ilegal recusada e jogada pelo fogo.
**30/30 verificações em cada versão** (CG6, SG6 e mono
RG6). Previews de título e de jogo (mesa com seis pedras)
das três versões gerados pelo harness e conferidos
visualmente.

O que os testes não provam: carga por fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso só
o teste no MAME4droid do Marcelo confirma (e, para o SG6,
se o driver do MAME renderiza o modo). Se algo sair errado,
uma foto da tela ajuda a diagnosticar.
