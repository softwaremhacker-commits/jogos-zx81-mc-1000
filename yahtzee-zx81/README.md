# Yahtzee — CCE MC-1000

Conversão homebrew em implementação original a partir de
descrições públicas do **Yahtzee** para Sinclair ZX81 16K
(listagem na *Sinclair Programs* de junho de 1983; edição
de Carlo Delhez, 1983; a descrição da *Sync* de 1983 fala
em 1 a 4 jogadores, 5 dados, melhorar a rolada rerolando
dados e marcar numa folha de 13 linhas). Nenhuma ROM foi
baixada e nenhum código, desenho ou som do original foi
copiado; desenhos e sons foram criados para o hardware do
MC-1000.

**Preparado pelo Dr. Marcelo Coelho Silva, advogado OAB-ES 28266.**

Sequência 14 do conjunto ZX 81 - MC 1000. Não publicado no GitHub.

## O jogo

O clássico jogo de dados de pôquer: **1 a 4 jogadores** no
mesmo aparelho, **13 rodadas**, **5 dados** e até **3
roladas por turno**, segurando os dados que quiser entre
elas. Ao fim do turno, marca-se uma das **13 categorias**
ainda livres da folha do jogador da vez; a folha mostra,
em verde (entre parênteses), quanto cada casa livre
valeria com os dados atuais:

- **A–F**: uns, dois, três, quatro, cinco e seis (soma dos
  dados daquele valor). Somando **63 ou mais** na parte de
  cima, **bônus de 35**.
- **G trinca** e **H quadra**: soma de todos os dados, se
  houver 3 (ou 4) iguais.
- **I full house** 25, **J sequência menor** 30,
  **K sequência maior** 40, **L Yahtzee** (cinco iguais)
  50, **M chance** (soma dos dados).
- **Yahtzee extra** com a casa L já em 50 vale **+100**.

Vence o maior total ao fim das 13 rodadas; empate é
declarado na tela.

Adaptação declarada: **sem a regra joker** — full house e
sequências valem só na forma natural, mesmo com um
Yahtzee na mão (o +100 do Yahtzee extra continua valendo
em qualquer casa que se marque).

## As três versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `yahtzee.wav/.cas`, `yahtzee-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Blocos SG6** | Semigráfico 6, 64×48 blocos, 4 cores (CSS=0) + preto, porta `$80=$60` | `yahtzee-sg6.wav/.cas`, `yahtzee-sg6-basic.wav/.cas` | `preview-sg6.png`, `preview-title-sg6.png` |
| **Fiel monocromática** | RG6/HGR 256×192, preto sobre branco, porta `$80=$9E` | `yahtzee-mono.wav/.cas`, `yahtzee-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |

Escolha de vídeo: a **CG6** é a paralela colorida — fundo
azul, dados amarelos de pontos vermelhos, dado segurado e
cursor em verde, prévias da folha em verde. A
**monocromática RG6** é a fiel ao ZX81, preto sobre
branco, com a casa do cursor invertida. A **SG6** é a
leitura em blocos sobre fundo preto; como a folha de 13
casas não cabe em letras de bloco junto dos dados, ela
vai em fonte mini 3×3 (letra da casa, valor e **P** de
prévia nas casas livres), com a casa do cursor sublinhada
em vermelho.

Ressalvas do semigráfico no MC-1000 de fábrica: o A/S é
**global** na porta `$80` — a tela inteira é texto, SG4 ou
SG6, **sem misturar texto com blocos**. Por isso título e
ajuda da versão SG6 vão em letras de bloco. Cada célula
de caractere do SG6 (2×3 blocos) tem uma cor só, então
objetos vizinhos podem herdar a cor um do outro nas
células compartilhadas. O **EMU1000 não renderiza SG6**: a
versão foi testada em harness próprio que decodifica o
SG6 (`tests/smoke_z80.py yahtzee-sg6`) e ainda não foi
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
título, **H** abre a ajuda e **O/P** ou **1–4** escolhem
o número de jogadores.

- Teclado: **1–5** segura/solta cada dado, **R** ou
  **espaço** rerola os dados soltos, **A–M** marca a
  categoria da letra. Também dá para passear com **O/P**
  pelo cursor (dados, rerolada e casas) e confirmar com
  **ENTER**.
- Joystick 1: esquerda/direita passeia pelo cursor,
  cima/baixo salta entre dados e folha, **fogo** segura o
  dado, rerola ou marca a casa do cursor.

## Construção e testes

Fonte único em `src/yahtzee.c` (as três versões saem de
`-DMONO` e `-DSG6`), compilado com z88dk `+mc1000`, modo
de jogo do MC-1000 (IRQ da ROM não encadeada, tick próprio
de 368 Hz, matriz lida direto pelo AY-3-8910). O texto da
folha é desenhado por um blitter em assembly (o laço em C
do sccz80 levava segundos por redesenho). `./build.sh`
recompila as três versões nas duas fitas. Sem soma de
comparações booleanas no fonte (o sccz80 miscompila esse
padrão).

Tamanhos (binário / fim do BSS, limite de 16 KB com BSS <
`$4000`): CG6 gaming 12177 bytes / `$3091`, CG6 BASIC
11930 / `$326F`; mono gaming 12211 / `$30B3`, mono BASIC
11964 / `$3291`; SG6 gaming 11029 / `$2C15`, SG6 BASIC
10782 / `$2DF3`.

Smoke tests em emulador Z80 genérico (`tests/smoke_z80.py`,
mesmo roteiro nas três versões; precisa do pacote Python
`z80` no `PYTHONPATH`): título, ajuda e volta, escolha de
2 jogadores, início por teclado, segurar dado, duas
reroladas mantendo o dado segurado, quarta rolada
recusada, e a **partida completa dos 2 jogadores digitada
turno a turno** (13 rodadas, categorias A–M na ordem, um
turno pelo cursor O/P+ENTER), com os pontos de cada marca
conferidos contra os dados lidos da memória e os totais
finais (incl. bônus superior e Yahtzee extra) recalculados
em Python; volta ao título e, em máquina fresca, início
por fogo (joystick) com cursor, segurar dado e marcar pelo
fogo. **50/50 verificações em cada versão** (CG6, SG6 e
mono RG6).

O que os testes não provam: carga por fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso só
o teste no MAME4droid do Marcelo confirma (e, para o SG6,
se o driver do MAME renderiza o modo). Se algo sair
errado, uma foto da tela ajuda a diagnosticar.
