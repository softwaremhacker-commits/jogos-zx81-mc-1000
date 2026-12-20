# Poker — CCE MC-1000

Conversão homebrew em implementação original do **Poker**
(draw poker de cinco cartas) para o CCE MC-1000, sequência
21 do conjunto ZX 81 - MC 1000. Não publicado no GitHub.

**Preparado por Marcelo Coelho Silva.**

> **Ressalva de confirmação:** a busca em descrições públicas
> falhou na sessão desta conversão, então a edição ZX81 do
> Poker e as regras exatas dela **não foram confirmadas** —
> nada foi presumido pelo nome. O que está implementado são
> as regras clássicas do draw poker de cinco cartas
> (abaixo), em código, desenhos e sons 100% originais;
> nenhuma ROM foi baixada e nenhum código ou arte de
> qualquer original foi copiado. Antes de publicar,
> confirmar a edição ZX81 e, se as regras dela diferirem,
> ajustar ou trocar o título.

## O jogo

Um jogador contra a banca. **Saldo inicial 100, meta 500**;
apostas de **5/10/25/50** por mão. Cinco cartas para cada
lado, as da banca ocultas. O jogador marca **até 3 cartas
para trocar** (ou segura a mão) e confirma; a banca troca
pela própria leitura: segura dois pares ou melhor, troca
os kickers de par/trinca, segura quatro para flush ou
sequência, ou as duas cartas mais altas. Depois vem o
showdown, com as categorias clássicas e desempate carta a
carta:

- Carta alta, par, dois pares, trinca, **sequência** (a
  roda A-2-3-4-5 vale sequência de 5), flush, full house,
  quadra, straight flush e royal flush.
- Vitória paga **lucro igual à aposta**; **full house e
  quadra pagam o dobro do lucro** e **straight/royal flush
  o triplo**.
- **Empate devolve a aposta.**

A categoria da sua mão aparece na tela durante a troca. A
sessão termina ao bater a meta de 500, ficar sem saldo
para a aposta mínima ou encerrar com **Q** (na aposta ou
no resultado).

Adaptações declaradas: uma única rodada de troca sem
rodadas de aposta (a aposta é feita antes da distribuição),
bônus de full house/quadra/straight flush sobre o lucro,
leitura automática da banca como acima, baralho de 52
embaralhado a cada mão, e meta de 500/encerramento com Q
como moldura da sessão.

## As três versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `poker.wav/.cas`, `poker-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Blocos SG6** | Semigráfico 6, 64×48 blocos, 4 cores (CSS=0) + preto, porta `$80=$60` | `poker-sg6.wav/.cas`, `poker-sg6-basic.wav/.cas` | `preview-sg6.png`, `preview-title-sg6.png` |
| **Fiel monocromática** | RG6/HGR 256×192, preto sobre branco, porta `$80=$9E` | `poker-mono.wav/.cas`, `poker-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |

Escolha de vídeo: a **CG6** é a paralela colorida — feltro
verde, cartas amarelas, naipes vermelhos (copas/ouros) e
azuis (espadas/paus), cartas marcadas para troca com barra
vermelha. A **monocromática RG6** é a fiel ao ZX81, preto
sobre branco. A **SG6** é a leitura em blocos sobre fundo
preto, com HUD e rótulos em fonte mini 3×3 de blocos e
cartas em bloco com o valor em letra de bloco.

Ressalvas do semigráfico no MC-1000 de fábrica: o A/S é
**global** na porta `$80` — a tela inteira é texto, SG4 ou
SG6, **sem misturar texto com blocos**. Por isso título e
ajuda da versão SG6 vão em letras de bloco. Cada célula de
caractere do SG6 (2×3 blocos) tem uma cor só, então objetos
vizinhos podem herdar a cor um do outro nas células
compartilhadas. O **EMU1000 não renderiza SG6**: a versão
foi testada em harness próprio que decodifica o SG6
(`tests/smoke_z80.py poker-sg6`) e ainda não foi conferida
no MAME4droid nem em hardware real.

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

- Teclado: **O/P** muda a aposta, **ENTER** dá as cartas,
  **1–5** marca/desmarca a carta para troca (máx. 3),
  **ENTER** troca e mostra o resultado, **ENTER** avança
  para a próxima mão, **Q** encerra a sessão.
- Joystick 1: esquerda/direita muda a aposta e passeia pelo
  cursor (cartas 1–5 e a posição TROCA, sublinhados na
  tela), **fogo** confirma a aposta, marca/desmarca a
  carta do cursor, confirma a troca em TROCA e avança para
  a próxima mão.

## Construção e testes

Fonte único em `src/poker.c` (as três versões saem de
`-DMONO` e `-DSG6`), compilado com z88dk `+mc1000`, modo de
jogo do MC-1000 (IRQ da ROM não encadeada, tick próprio de
368 Hz, matriz lida direto pelo AY-3-8910 com o registrador
7 reescrito a cada varredura). `./build.sh` recompila as
três versões nas duas fitas (WAV+CAS com `-Cz--fast`) e
confere o limite duro de 16 KB. Sem soma de comparações
booleanas no fonte (o sccz80 miscompila esse padrão).

Tamanhos (binário / fim do BSS, limite de 16 KB com BSS <
`$4000`): CG6 gaming 14358 bytes / `$3916`, CG6 BASIC
14111 / `$3AF4`; mono gaming 14348 / `$390C`, mono BASIC
14101 / `$3AEA`; SG6 gaming 12812 / `$330C`, SG6 BASIC
12565 / `$34EA`.

Smoke tests em emulador Z80 genérico (`tests/smoke_z80.py`,
mesmo roteiro nas três versões; precisa do pacote Python
`z80`, disponível no venv em
`~/workspace/projects/mc1000-rom-analise/.venv`): título,
ajuda e volta, início por teclado, aposta O/P e seis mãos
jogadas de verdade na matriz simulada — com o baralho
arranjado pelo harness antes de confirmar cada aposta —
cobrindo **troca de 3 formando trinca contra par da banca
(que também troca 3), royal flush pagando o triplo, roda
perdendo para flush, empate de dois pares devolvendo a
aposta, quarta troca recusada com desmarcação e full house
pagando o dobro, e quadra da banca**, com saldo conferido
mão a mão (100 → 140) e fim de sessão com Q; volta ao
título e, em máquina fresca, início por fogo (joystick)
com aposta, cursor, marcação e troca pelo fogo. **36/36
verificações em cada versão** (CG6, SG6 e mono RG6).
Previews de título e de jogo (três cartas marcadas para
troca) das três versões gerados pelo harness e conferidos
visualmente.

O que os testes não provam: carga por fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso só
o teste no MAME4droid do Marcelo confirma (e, para o SG6,
se o driver do MAME renderiza o modo). Se algo sair errado,
uma foto da tela ajuda a diagnosticar.
