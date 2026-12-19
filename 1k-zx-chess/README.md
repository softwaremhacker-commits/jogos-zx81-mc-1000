# 1K ZX Chess — CCE MC-1000

Conversão homebrew do clássico **1K ZX Chess** (David Horne,
1982; xadrez em 1 KB para o Sinclair ZX81) para o CCE MC-1000,
em implementação original: nenhuma ROM foi baixada e nenhum
código, desenho ou som do original foi copiado. Motor,
tabuleiro, peças desenhadas e sons foram criados para o
hardware do MC-1000 a partir das regras publicamente descritas
do xadrez e do jogo.

**Preparado pelo Dr. Marcelo Coelho Silva, advogado OAB-ES 28266.**

Sequência 04 do conjunto ZX 81 - MC 1000. Não publicado no GitHub.

## O jogo

Xadrez completo contra o computador, com as regras essenciais
inteiras: movimentos e capturas de todas as peças, xeque,
xeque-mate, afogamento (stalemate), **roque** pequeno e grande
(com as casas de passagem livres de ataque), captura **en
passant**, **promoção com escolha da peça** (dama, torre, bispo
ou cavalo) e empate pela regra dos 50 lances, por material
insuficiente e por tripla repetição (declarado automaticamente).

Você pode jogar de brancas ou de pretas (teclas **W**/**B** no
título; de pretas o tabuleiro já abre virado e o computador faz
o primeiro lance). O painel mostra nível, sua cor, último lance
em notação portuguesa curta (CF3, EXD5, O-O, D8=D, com + e #),
saldo de material, peças capturadas, casa do cursor e modo de
entrada. Casas de destino da peça selecionada são marcadas, bem
como o último lance e a dica.

Três níveis de força (busca negamax com poda alfa-beta,
avaliação material + posicional):

| Nível | Busca | Tempo típico na abertura* |
|---|---|---|
| 1 Fácil | 1 lance, com ruído (erra de propósito) | ~1 s |
| 2 Médio | 2 lances + busca de capturas | ~4 s |
| 3 Forte | 3 lances + busca de capturas | ~23 s |

\* Medido em emulador Z80 genérico após 1.e4; em posições de
meio-jogo com muitas capturas o nível 3 pode levar minutos
(há um teto de nós que encerra a busca e joga o melhor lance
encontrado até ali).

## As três versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `1k-zx-chess.wav/.cas`, `1k-zx-chess-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Fiel-colorida SG6** | Semigráfico 6, 64×48 blocos, 4 cores (CSS=0) + preto, porta `$80=$60` | `1k-zx-chess-sg6.wav/.cas`, `1k-zx-chess-sg6-basic.wav/.cas` | `preview-sg6.png`, `preview-title-sg6.png` |
| **Fiel monocromática** | RG6 256×192, preto sobre branco, porta `$80=$9E` | `1k-zx-chess-mono.wav/.cas`, `1k-zx-chess-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |

Escolha de vídeo: tabuleiro é grade, então as três leituras
cabem. Na **CG6** (paralela colorida) as casas são verdes e
azuis sobre fundo azul, brancas amarelas com contorno azul e
pretas vermelhas com contorno verde, peças desenhadas. Na
**RG6** (fiel ao ZX81) casas brancas e pretas, peças brancas
com contorno preto e pretas com contorno branco, também
desenhadas. Na **SG6** (fiel já colorida, no espírito dos
blocos do ZX81) cada casa é um bloco de 6×4 elementos sobre
preto, casa clara marcada por barra verde à esquerda e a peça
é a letra de bloco da notação portuguesa (**P** peão, **C**
cavalo, **B** bispo, **T** torre, **D** dama, **R** rei),
amarela nas brancas e vermelha nas pretas; coordenadas e
mensagens também em letras de bloco.

Ressalvas do semigráfico no MC-1000 de fábrica: o A/S é
**global** na porta `$80` — a tela inteira é texto, SG4 ou SG6,
**sem misturar texto com blocos** (a mistura é fiação
CoCo/Dragon). Por isso a versão SG6 não tem painel lateral
(material/capturas ficam só nas versões em pixel) e o crédito
no título dela vai abreviado em letras de bloco. Cada célula
de caractere do SG6 (2×3 blocos) tem uma cor só, então blocos
vizinhos podem herdar a cor um do outro. O **EMU1000 só
renderiza SG4**: a versão SG6 nele aparece como SG4; ela foi
testada em harness próprio que decodifica o SG6
(`tests/smoke_z80.py 1k-zx-chess-sg6`) e ainda não foi conferida
no MAME4droid nem em hardware real.

## Como carregar

Fita principal (gaming, `TLOAD`): copie o `.wav` da versão
escolhida para a pasta `roms`, ao lado de `mc1000.zip`; inicie
a máquina até o prompt do BASIC; monte e rebobine a fita
(Gerenciador de Arquivos → Cassete); digite `TLOAD` e aperte
Play no Controle da Fita. A tela fica parada depois do `TLOAD`
enquanto a máquina escuta — é esperado.

Alternativa (BASIC): monte o `.wav` com `-basic` no nome,
digite `LOAD`, aperte Play e depois `RUN`. Rebobine antes de
tentar de novo.

As fitas foram geradas com `--fast` (para emulador); em
hardware real pode ser preciso regenerar sem essa opção pelo
`build.sh`. O programa ocupa até cerca de `$7200` na RAM
(código, dados e buffers), ou seja, precisa de RAM além dos
16 KB básicos, como as demais conversões do conjunto.

## Controles

No título: **1/2/3** começa no nível (teclado), **W/B** escolhe
a cor, **M/espaço** começa no nível 2 pelo teclado e o **fogo
do joystick 1** começa no nível 2 em modo joystick (não misture
os modos no meio do jogo — o Q é o "baixo" do joystick).

- **Cursor**: **O/P** esquerda/direita, **Q** sobe, **A** desce,
  **M/espaço/ENTER** seleciona a peça e confirma o destino
  (joystick 1: direções e fogo fazem o mesmo). Selecionar outra
  peça sua troca a seleção; confirmar na própria casa cancela.
- **T** alterna para digitar coordenadas (ex.: `E2E4`, `G1F3`);
  **DEL** apaga o último caractere. No modo joystick a
  digitação fica desligada.
- **Promoção**: quando o peão chega à última fileira, escolha
  **D** dama, **T** torre, **B** bispo, **C** cavalo (fogo/M =
  dama, DEL cancela).
- **U** desfaz o par de lances (o seu e o do computador),
  **H** pede uma dica (busca no nível atual, sem jogar),
  **F** vira o tabuleiro, **N** volta ao título. No fim da
  partida, **M** volta ao título e **U** desfaz para continuar.

## Construção e testes

Fonte único em `src/1k-zx-chess.c` (as três versões saem de
`-DMONO` e `-DSG6`), compilado com z88dk `+mc1000`, modo de
jogo do MC-1000 (IRQ da ROM não encadeada, tick próprio de
368 Hz, matriz lida direto pelo AY-3-8910 nas 8 linhas). O
núcleo do motor (ataques, geração de lances, fazer/desfazer,
ordenação) é assembly Z80 escrito para o projeto — em C o
sccz80 fazia cerca de 24 nós/s na busca e o nível 2 levava
~17 s já na abertura. `./build.sh` recompila as três versões
nas duas fitas.

Smoke tests em emulador Z80 genérico (`tests/smoke_z80.py`,
mesmo roteiro nas três versões): título e porta de vídeo da
variante, matriz completa varrida sem violação de direção do
AY, início no nível 2 com 20 lances legais, seleção e lance
ilegal recusado, E2E4 pelo cursor com resposta do computador,
G1F3 digitado, dica, desfazer, captura, roque, en passant,
promoção a cavalo com escolha, xeque detectado, **mate em 1
conhecido achado pelo computador (D1D8#)**, afogamento como
empate, nível 3 respondendo, fogo começando em modo joystick
e jogando E2E4, e jogador de pretas com o computador abrindo.
**30/30 verificações em cada versão** (CG6, SG6 e mono RG6).

O que os testes não provam: carga por fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso só o
teste no MAME4droid do Marcelo confirma (e, para o SG6, se o
driver do MAME renderiza o modo). Se algo sair errado, uma foto
da tela ajuda a diagnosticar.

Limites conhecidos: a geração de lances guarda no máximo 192
lances por posição (o máximo teórico do xadrez é 218, só em
posições artificiais com muitas damas; em partida normal não
se chega perto); partidas muito longas são declaradas empate
ao se aproximar de 176 meios-lances, para proteger os buffers
de histórico/desfazer; sem relógio de partida, sem oferta de
empate e sem modo de dois jogadores — é você contra o
computador, como no original de 1 KB.
