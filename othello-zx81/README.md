# Othello — CCE MC-1000

Conversão homebrew em implementação original a partir de
descrições públicas do **Othello** para Sinclair ZX81 16K
(*ZX81 Othello*, Vortex Software, 1981; também CDS
Microsystems, 1982; a Sinclair publicou a versão Mine of
Information/Games of Skill como *Reversi*, 1982, anunciada
como "also known as Othello"). Nenhuma ROM foi baixada e
nenhum código, desenho ou som do original foi copiado;
desenhos, sons e o adversário foram criados para o
hardware do MC-1000.

**Preparado pelo Dr. Marcelo Coelho Silva, advogado OAB-ES 28266.**

Sequência 16 do conjunto ZX 81 - MC 1000. Não publicado no GitHub.

## O jogo

Othello é a forma padronizada do Reversi vitoriano
(1883): mesmo tabuleiro 8×8 e mesma regra de virar discos
encurralados, mas com **abertura fixa** (no Reversi
original os jogadores colocavam os 4 discos centrais, sem
posição obrigatória) e **passagem forçada** (conjuntos
antigos de Reversi podiam encerrar o jogo quando um lado
ficava sem lance). É essa a regra implementada:

- Abertura cruzada no centro: **brancas em D4/E5, pretas
  em D5/E4**; você é as **pretas** e joga primeiro.
- Cada lance coloca um disco numa casa vazia **virando
  todos** os discos adversários encurralados em linha
  reta (horizontal, vertical ou diagonal) entre o disco
  novo e um disco seu. Lance que não vira nada é ilegal e
  é recusado, sem perder a vez.
- **Sem lance legal, passa a vez** — nunca por escolha; o
  adversário joga de novo. O jogo termina quando nenhum
  dos dois pode jogar (tabuleiro cheio ou não) e **vence
  quem tiver mais discos**; empate é possível.

Modos (teclas **1–3** no título): **1** contra o
computador, **2** dois jogadores no mesmo aparelho e **3**
demonstração CPU × CPU. Nível do computador com **D**: 1
fácil (busca de 2 lances e às vezes joga um lance legal
qualquer), 2 normal (3 lances) e 3 forte (4 lances; pode
pensar alguns segundos). O adversário é um minimax com
poda alfa-beta e pesos posicionais (cantos valem muito;
casas ao lado do canto são punidas), com **busca exata**
quando restam 9 casas ou menos, escrito para esta
conversão.

Adaptações declaradas: cursor com os lances legais
marcados por pontos no tabuleiro; modos de 2 jogadores e
demonstração acrescentados; no CG6/SG6 as pretas são
vermelhas e as brancas amarelas (o CSS=0 do MC6847 não
tem preto nem branco), e a casa do último lance fica
marcada nos cantos.

## As três versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `othello.wav/.cas`, `othello-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Blocos SG6** | Semigráfico 6, 64×48 blocos, 4 cores (CSS=0) + preto, porta `$80=$60` | `othello-sg6.wav/.cas`, `othello-sg6-basic.wav/.cas` | `preview-sg6.png`, `preview-title-sg6.png` |
| **Fiel monocromática** | RG6/HGR 256×192, preto sobre branco, porta `$80=$9E` | `othello-mono.wav/.cas`, `othello-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |

Escolha de vídeo: a **CG6** é a paralela colorida — fundo
azul, casas verdes e azuis, suas pretas vermelhas e as
brancas da CPU amarelas, cursor amarelo e pontos vermelhos
nos lances legais. A **monocromática RG6** é a fiel ao
ZX81, grade preta sobre branco, discos pretos e brancos
de verdade. A **SG6** é a leitura em blocos sobre fundo
preto: casa de 4×6 blocos alinhada às células do
semigráfico (a cor é por célula de 2×3, então sob o disco
o fundo é preto), placar e vez em fonte mini nos painéis
laterais e disco com centro preto.

Ressalvas do semigráfico no MC-1000 de fábrica: o A/S é
**global** na porta `$80` — a tela inteira é texto, SG4 ou
SG6, **sem misturar texto com blocos**. Por isso título e
ajuda da versão SG6 vão em letras de bloco. O **EMU1000 não
renderiza SG6**: a versão foi testada em harness próprio que
decodifica o SG6 (`tests/smoke_z80.py othello-sg6`) e ainda
não foi conferida no MAME4droid nem em hardware real.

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

Quem começa escolhe o modo de entrada: **M/espaço** =
teclado, **fogo** = joystick (não misture no meio do jogo).
No título, **1–3** escolhem o modo de jogo, **D** o nível e
**H** abre a ajuda.

- Teclado: **O/P** move o cursor para esquerda/direita,
  **Q/A** para cima/baixo, **ENTER** (ou M/espaço) joga na
  casa do cursor. **T** abandona e volta ao título.
- Joystick 1: direções movem o cursor e **fogo** joga.

Os pontos marcam os lances legais do lado da vez; lance
ilegal é recusado com som de erro, sem perder a vez.
Depois de cada lance o cursor já nasce num lance legal do
próximo lado.

## Construção e testes

Fonte único em `src/othello.c` (as três versões saem de
`-DMONO` e `-DSG6`), compilado com z88dk `+mc1000`, modo
de jogo do MC-1000 (IRQ da ROM não encadeada, tick próprio
de 368 Hz, matriz lida direto pelo AY-3-8910). O cursor
redesenha só as casas afetadas. `./build.sh` recompila as
três versões nas duas fitas. Sem soma de comparações
booleanas no fonte (o sccz80 miscompila esse padrão).

Tamanhos (binário / fim do BSS, limite de 16 KB com BSS <
`$4000`): CG6 gaming 13883 bytes / `$373B`, CG6 BASIC
13636 / `$3919`; mono gaming 14259 / `$38B3`, mono BASIC
14012 / `$3A91`; SG6 gaming 12908 / `$336C`, SG6 BASIC
12661 / `$354A`.

Smoke tests em emulador Z80 genérico (`tests/smoke_z80.py`,
mesmo roteiro nas três versões; precisa do pacote Python
`z80` no `PYTHONPATH`): título, ajuda e volta, nível fácil,
abertura fixa 2×2 com os 4 lances legais das pretas
conferidos, lance ilegal recusado, C4 virando D4 e
resposta da CPU; posições montadas na memória para virada
em três direções de uma vez, passagem forçada das brancas
sem lance e último lance enchendo o tabuleiro em 64×0;
**partida completa em demonstração** (CPU × CPU no nível
fácil, 60 lances) até o fim, com vencedor, contagem de
discos e ausência de lances legais dos dois lados
conferidos por um motor de regras em Python; em máquina
fresca, início por fogo (joystick) com cursor, lance e
resposta da CPU no nível normal.
**25/25 verificações em cada versão** (CG6, SG6 e mono RG6).

O que os testes não provam: carga por fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso só
o teste no MAME4droid do Marcelo confirma (e, para o SG6,
se o driver do MAME renderiza o modo). Se algo sair
errado, uma foto da tela ajuda a diagnosticar.
