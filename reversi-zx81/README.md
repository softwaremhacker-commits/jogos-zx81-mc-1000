# Reversi — CCE MC-1000

Conversão homebrew em implementação original a partir de
descrições públicas do **Reversi** para Sinclair ZX81 16K
(Sinclair Research, 1982, Mine of Information: tabuleiro
8×8 com coordenadas A–H na horizontal e 1–8 na vertical,
tabela de pontos e nove níveis de jogo, também conhecido
como Othello). Nenhuma ROM foi baixada e nenhum código,
desenho ou som do original foi copiado; desenhos, sons e
o adversário foram criados para o hardware do MC-1000.

**Preparado pelo Dr. Marcelo Coelho Silva, advogado OAB-ES 28266.**

Sequência 16 do conjunto ZX 81 - MC 1000. Não publicado no GitHub.

## O jogo

Reversi/Othello 8×8, como no original: quatro discos no
centro (D4/E5 brancas, E4/D5 pretas), **pretas começam**
— no modo contra o computador, você é as pretas.

- Lance só vale se **prender** um ou mais discos do
  adversário em linha reta (horizontal, vertical ou
  diagonal) entre o disco novo e outro disco seu; todos
  os presos **viram** para a sua cor, em todas as
  direções ao mesmo tempo.
- Os **lances legais ficam marcados** no tabuleiro;
  tentar jogar fora das marcas é recusado com som de
  erro, sem perder a vez.
- Sem lance legal, a vez **passa** (o cabeçalho avisa
  quem passou) e o adversário joga de novo.
- Sem lance dos dois lados — ou com o tabuleiro cheio —
  vence quem tiver **mais discos**; igualdade é empate.
  Casas vazias no fim não contam para ninguém.

Modos (teclas **1–3** no título): **1** contra o
computador, **2** dois jogadores no mesmo aparelho e
**3** demonstração CPU × CPU. Nível do computador com
**D**: 1 fácil (busca de 2 lances e às vezes joga um
lance legal qualquer), 2 normal (4 lances) e 3 forte
(6 lances; pode pensar alguns segundos no meio do jogo).
Nos níveis 2–3, com até 8 casas vazias a busca vai até o
fim da partida. O adversário é um negamax com poda
alfa-beta, tabela posicional (cantos valem muito, casas
ao lado de canto vazio são ruins), mobilidade na raiz e
contagem de discos no fim, escrito para esta conversão.

Adaptações declaradas: cursor com lances legais marcados
no lugar de digitar coordenadas como no original (as
coordenadas A–H/1–8 seguem desenhadas nas bordas e o
último lance é mostrado, ex. "ULTIMO F6 VIROU 1"); três
níveis no lugar dos nove do original; modos de 2
jogadores e demonstração acrescentados.

## As três versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `reversi.wav/.cas`, `reversi-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Blocos SG6** | Semigráfico 6, 64×48 blocos, 4 cores (CSS=0) + preto, porta `$80=$60` | `reversi-sg6.wav/.cas`, `reversi-sg6-basic.wav/.cas` | `preview-sg6.png`, `preview-title-sg6.png` |
| **Fiel monocromática** | RG6/HGR 256×192, preto sobre branco, porta `$80=$9E` | `reversi-mono.wav/.cas`, `reversi-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |

Escolha de vídeo: a **CG6** é a paralela colorida —
tabuleiro verde sobre fundo azul, seus discos vermelhos,
os do computador amarelos, cursor amarelo e marcas
vermelhas nos lances legais. A **monocromática RG6** é a
fiel ao ZX81, preto sobre branco, suas pretas brancas de
contorno e miolo pretos e as brancas do computador
pretas de miolo branco. A **SG6** é a leitura em blocos
sobre fundo preto: tabuleiro verde, disco em pílula
central (vermelha/amarela) para não fundir com o vizinho,
placar e vez em fonte mini nos painéis laterais.

Ressalvas do semigráfico no MC-1000 de fábrica: o A/S é
**global** na porta `$80` — a tela inteira é texto, SG4 ou
SG6, **sem misturar texto com blocos**. Por isso título e
ajuda da versão SG6 vão em letras de bloco. O **EMU1000 não
renderiza SG6**: a versão foi testada em harness próprio que
decodifica o SG6 (`tests/smoke_z80.py reversi-sg6`) e ainda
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
  **Q/A** para cima/baixo, **ENTER** (ou M/espaço) joga
  na casa do cursor. **T** abandona e volta ao título.
- Joystick 1: direções movem o cursor e **fogo** joga.

Ao trocar a vez, o cursor já vai para o primeiro lance
legal de quem joga.

## Construção e testes

Fonte único em `src/reversi.c` (as três versões saem de
`-DMONO` e `-DSG6`), compilado com z88dk `+mc1000`, modo
de jogo do MC-1000 (IRQ da ROM não encadeada, tick próprio
de 368 Hz, matriz lida direto pelo AY-3-8910). O cursor
redesenha só as casas afetadas. `./build.sh` recompila as
três versões nas duas fitas. Sem soma de comparações
booleanas no fonte (o sccz80 miscompila esse padrão).

Tamanhos (binário / fim do BSS, limite de 16 KB com BSS <
`$4000`): CG6 gaming 14822 bytes / `$3AE6`, CG6 BASIC
14575 / `$3CC4`; mono gaming 14850 / `$3B02`, mono BASIC
14603 / `$3CE0`; SG6 gaming 13510 / `$35C6`, SG6 BASIC
13263 / `$37A4`.

Smoke tests em emulador Z80 genérico (`tests/smoke_z80.py`,
mesmo roteiro nas três versões; precisa do pacote Python
`z80` no `PYTHONPATH`): título, ajuda e volta, nível fácil,
início 2×2 no centro com as pretas começando e os quatro
lances legais conferidos, lance ilegal recusado, F5 e
resposta da CPU; posições montadas na memória para virada
em três direções, passagem de vez sem lance legal (e o
outro lado seguindo e fechando a partida) e tabuleiro
cheio empatando 32×32; **partida completa em demonstração**
(CPU × CPU no nível fácil, 60 lances) até o fim, com
vencedor, contagem de discos e ausência de lances legais
conferidos por um motor de regras em Python; em máquina
fresca, início por fogo (joystick) com cursor, lance e
resposta da CPU no nível normal.
**26/26 verificações em cada versão** (CG6, SG6 e mono RG6).

O que os testes não provam: carga por fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso só
o teste no MAME4droid do Marcelo confirma (e, para o SG6,
se o driver do MAME renderiza o modo). Se algo sair
errado, uma foto da tela ajuda a diagnosticar.
