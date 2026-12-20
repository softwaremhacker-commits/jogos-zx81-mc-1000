# Connect Four — CCE MC-1000

Conversão homebrew em implementação original do **Connect
Four** (quatro em linha clássico) para o CCE MC-1000,
sequência 23 do conjunto ZX 81 - MC 1000. Não publicado no
GitHub.

**Preparado por Marcelo Coelho Silva.**

> **Confirmação da edição ZX81:** descrições públicas
> confirmam o título no ZX81 — *Dodgems and Connect 4*
> (CDS Microsystems, 1982, ZX81 16K, na lista de jogos do
> ZX81 e no índice ZXDB) e o anúncio do *3D O & X +
> Connect Four* da Macronics na *Sinclair User* de 1982
> (também no índice de fitas perdidas do ZX81 Stuff). As
> regras exatas daquelas edições não foram lidas, então o
> que está implementado é a regra clássica do quatro em
> linha (abaixo), em código, desenhos e sons 100%
> originais; nenhuma ROM foi baixada e nenhum código ou
> arte de qualquer original foi copiado. Antes de
> publicar, vale conferir se alguma daquelas edições tinha
> grade ou regra diferente da clássica.

## O jogo

Um jogador contra a CPU numa grade de **7 colunas por 6
linhas**. Na sua vez, solte uma ficha numa coluna: ela cai
na casa livre mais baixa. Vence a rodada quem alinhar
**quatro fichas** na horizontal, na vertical ou na
diagonal — a linha vencedora fica emoldurada. Grade cheia
(42 fichas) sem linha é **empate**. Coluna cheia recusa a
ficha **sem perder a vez**.

As rodadas se sucedem com placar de vitórias e empates, e
**quem abre alterna** a cada rodada (na rodada 1 é você).
Encerrar a partida com **Q** mostra o placar final.

A CPU é determinista: joga para vencer se puder, bloqueia
a sua vitória imediata, procura criar **ameaça dupla**
(duas colunas vencedoras, das quais você só bloqueia uma),
evita entregar vitória ou ameaça dupla a você e, no
restante, escolhe a coluna de melhor avaliação das
janelas de quatro casas, com desempate do centro para
fora. Ela leva cerca de um segundo e meio pensando em
cada jogada.

Adaptações declaradas: grade clássica 7×6, rodadas em
sequência com alternância de abertura e a leitura da CPU
como acima.

## As três versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `connect-four.wav/.cas`, `connect-four-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Blocos SG6** | Semigráfico 6, 64×48 blocos, 4 cores (CSS=0) + preto, porta `$80=$60` | `connect-four-sg6.wav/.cas`, `connect-four-sg6-basic.wav/.cas` | `preview-sg6.png`, `preview-title-sg6.png` |
| **Fiel monocromática** | RG6/HGR 256×192, preto sobre branco, porta `$80=$9E` | `connect-four-mono.wav/.cas`, `connect-four-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |

Escolha de vídeo: a **CG6** é a paralela colorida — grade
azul sobre fundo verde, suas fichas amarelas e as da CPU
vermelhas. A **monocromática RG6** é a fiel ao ZX81, preto
sobre branco, com suas fichas cheias e as da CPU vazadas
com ponto central. A **SG6** é a leitura em blocos sobre
fundo preto, com HUD em fonte mini 3×3 de blocos.

Ressalvas do semigráfico no MC-1000 de fábrica: o A/S é
**global** na porta `$80` — a tela inteira é texto, SG4 ou
SG6, **sem misturar texto com blocos**. Por isso título e
ajuda da versão SG6 vão em letras de bloco. Cada célula de
caractere do SG6 (2×3 blocos) tem uma cor só, então objetos
vizinhos podem herdar a cor um do outro nas células
compartilhadas. O **EMU1000 não renderiza SG6**: a versão
foi testada em harness próprio que decodifica o SG6
(`tests/smoke_z80.py connect-four-sg6`) e ainda não foi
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

- Teclado: **ENTER** começa a rodada, **1–7** solta a
  ficha direto na coluna, **Z/X** (ou **O/P**) passeia
  pelo cursor sobre a grade, **ENTER** solta na coluna do
  cursor, **Q** encerra a partida.
- Joystick 1: **fogo** começa a rodada e solta a ficha na
  coluna do cursor; esquerda/direita passeia pelo cursor.

## Construção e testes

Fonte único em `src/connect-four.c` (as três versões saem
de `-DMONO` e `-DSG6`), compilado com z88dk `+mc1000`,
modo de jogo do MC-1000 (IRQ da ROM não encadeada, tick
próprio de 368 Hz, matriz lida direto pelo AY-3-8910 com o
registrador 7 reescrito a cada varredura). `./build.sh`
recompila as três versões nas duas fitas (WAV+CAS com
`-Cz--fast`) e confere o limite duro de 16 KB. Sem soma de
comparações booleanas no fonte (o sccz80 miscompila esse
padrão).

Tamanhos (binário / fim do BSS, limite de 16 KB com BSS <
`$4000`): CG6 gaming 12834 bytes / `$3322`, CG6 BASIC
12587 / `$3500`; mono gaming 13086 / `$341E`, mono BASIC
12839 / `$35FC`; SG6 gaming 12504 / `$31D8`, SG6 BASIC
12257 / `$33B6`.

Smoke tests em emulador Z80 genérico (`tests/smoke_z80.py`,
mesmo roteiro nas três versões; precisa do pacote Python
`z80`, disponível no venv em
`~/workspace/projects/mc1000-rom-analise/.venv`): título,
ajuda e volta, início por teclado, cursor com Z/X e
**partida completa contra a CPU** — jogador guloso lido do
estado (vence, bloqueia, avalia janelas e ameaça dupla),
tudo digitado na matriz simulada — terminando em
**vitória do jogador com 33 fichas na grade**, com o
resultado conferido contra a grade (linha de quatro,
contagem de fichas e alturas das colunas) e o placar
espelhado no modo de jogo; rodada 2 aberta pela CPU;
posição arranjada pelo harness com **coluna cheia recusada
sem perder a vez** e **diagonal de quatro** do jogador
vencendo a rodada; rodada 3 anunciada, encerramento com Q,
volta ao título e, em máquina fresca, início por fogo
(joystick) com cursor pelas direções e duas fichas pelo
fogo, a CPU respondendo às duas. **28/28 verificações em
cada versão** (CG6, SG6 e mono RG6). Previews de título e
de jogo (grade com 10 fichas) das três versões gerados
pelo harness e conferidos visualmente.

O que os testes não provam: carga por fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso só
o teste no MAME4droid do Marcelo confirma (e, para o SG6,
se o driver do MAME renderiza o modo). Se algo sair errado,
uma foto da tela ajuda a diagnosticar.
