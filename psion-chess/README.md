# Chess (Psion) — CCE MC-1000

Conversão homebrew em implementação original a partir de
descrições públicas do **Chess** da Psion para Sinclair
ZX81 16K (Psion Software, 1981; vendido pela Sinclair
Research a partir de 1982, com o programa Chess Clock no
lado B da fita). É a edição ZX81 do xadrez da Psion,
distinta do Super Chess e do 1K ZX Chess já convertidos
neste conjunto. As resenhas da época (ZX Computing e
Computer & Video Games, outubro de 1982) descrevem:
tabuleiro com peças em letras (K, Q, B...), letras
invertidas nas peças pretas, jogador sempre embaixo,
lances em notação algébrica, montagem de posição com
cursor, desistir a qualquer hora para começar outra
partida, roque e en passant permitidos, lance ilegal
recusado e níveis de jogo ligados ao tempo de resposta
(cerca de 5 s no nível mais baixo e 35 s num nível
médio, com a tela apagada enquanto o computador pensa
no original). Nenhuma ROM foi baixada e nenhum código,
desenho ou som do original foi copiado; o motor de
xadrez, os desenhos e os sons foram criados para o
hardware do MC-1000.

**Preparado por Marcelo Coelho Silva.**

Sequência 18 do conjunto ZX 81 - MC 1000. Não publicado no GitHub.

## O jogo

Xadrez completo contra o computador (você de brancas ou
de pretas, sempre embaixo, como no original) ou a dois
jogadores no mesmo aparelho.

- Peças em letras: **K** rei, **Q** dama, **R** torre,
  **B** bispo, **N** cavalo, **P** peão; as pretas vão
  invertidas (letra clara sobre fundo escuro na versão
  monocromática; vermelha sobre amarelo na colorida).
- Lance digitado em notação algébrica de casa para
  casa: **E2E4**, roque pelo lance do rei (**E1G1**,
  **E1C1**), captura só com as casas (**E5D6** no en
  passant). Lance ilegal é recusado com som de erro,
  sem perder a vez. **DEL** apaga o que foi digitado.
- Também dá para jogar com o cursor: **O/P/W/Z** move,
  **ENTER** (ou M/espaço/fogo) seleciona a peça e depois
  a casa de destino. Joystick 1 idem, com fogo.
- Promoção pergunta a peça: **Q**, **R**, **B** ou **N**
  (ENTER promove a dama).
- Regras: xeque, xeque-mate, afogamento, roque com
  direitos e sem passar por xeque, en passant só na
  resposta imediata, promoção, empate por 50 lances sem
  captura nem peão e por material insuficiente (rei
  contra rei ou rei com uma peça menor contra rei).
  Capturar o rei nunca é lance legal, nem em posição
  montada.
- **R** desiste a qualquer hora (como no original) e
  **T** volta ao título. **D** troca o nível durante a
  partida.
- **S** monta posição com cursor, como no original:
  **O/L/W/Z** move o cursor (na montagem P põe peão,
  por isso a direita é L), **K Q R B N P** põe a peça
  da cor mostrada, **C** troca a cor, **X** limpa o
  tabuleiro, **DEL** apaga a casa e **ENTER** sai
  jogando da posição, com a vez da cor mostrada (sem
  roque nem en passant a partir da montagem; precisa
  de exatamente um rei de cada lado).

Níveis (tecla **D** no título ou na partida): **1
fácil** (busca de 1 lance, às vezes joga um lance legal
qualquer; responde em poucos segundos), **2 normal**
(2 lances; cerca de 30 s por lance na abertura, menos
no fim) e **3 forte** (3 lances; pode levar minutos
por lance no meio do jogo — é o nível "postal" da
época). O adversário é um negamax com poda alfa-beta,
busca de capturas no horizonte e avaliação material
com avanço do peão, escrito para esta conversão. A
tela não apaga enquanto ele pensa, diferente do
original.

Adaptações declaradas: cursor e joystick além da
digitação; três níveis por profundidade de busca no
lugar dos níveis por tempo de resposta; Chess Clock
do lado B não incorporado; modo de 2 jogadores
acrescentado; sem detecção de empate por tripla
repetição e lista de lances da busca limitada a 48
lances legais por ply (cortes para caber nos 16 KB;
posições com mais de 48 lances legais são raras e, se
acontecerem, lances além do limite são recusados ou
ignorados pela CPU).

## As três versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `psion-chess.wav/.cas`, `psion-chess-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Blocos SG6** | Semigráfico 6, 64×48 blocos, 4 cores (CSS=0) + preto, porta `$80=$60` | `psion-chess-sg6.wav/.cas`, `psion-chess-sg6-basic.wav/.cas` | `preview-sg6.png`, `preview-title-sg6.png` |
| **Fiel monocromática** | RG6/HGR 256×192, preto sobre branco, porta `$80=$9E` | `psion-chess-mono.wav/.cas`, `psion-chess-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |

Escolha de vídeo: a **CG6** é a paralela colorida —
tabuleiro verde/azul, suas peças amarelas sobre azul,
as do computador vermelhas sobre amarelo, cursor
amarelo e peça selecionada com borda vermelha. A
**monocromática RG6** é a fiel ao ZX81, preto sobre
branco, brancas em letra preta sobre branco e pretas
em letra branca sobre preto (o inverso do original).
A **SG6** é a leitura em blocos sobre fundo preto:
casas vazias no xadrez verde/azul, peça em letra de
bloco sobre preto (amarela as brancas, vermelha as
pretas) e painéis laterais com vez, último lance e
nível em fonte de bloco.

Ressalvas do semigráfico no MC-1000 de fábrica: o A/S é
**global** na porta `$80` — a tela inteira é texto, SG4 ou
SG6, **sem misturar texto com blocos**. Por isso título e
painéis da versão SG6 vão em letras de bloco. O **EMU1000 não
renderiza SG6**: a versão foi testada em harness próprio que
decodifica o SG6 (`tests/smoke_z80.py psion-chess-sg6`) e ainda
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
No título, **1–2** escolhem o modo de jogo (1 contra o
computador, 2 dois jogadores), **D** o nível, **C** a sua
cor e **S** abre a montagem de posição.

- Teclado: digite o lance (**E2E4**), ou **O/P/W/Z**
  move o cursor e **ENTER** (ou M/espaço) seleciona e
  joga. **DEL** apaga/cancela, **R** desiste, **S**
  monta posição, **D** troca o nível, **T** volta ao
  título.
- Joystick 1: direções movem o cursor e **fogo**
  seleciona e joga (as teclas de comando seguem
  valendo no teclado).
- Na montagem: **O/L/W/Z** cursor, **KQBNRP** põe
  peça, **C** cor, **X** limpa, **DEL** apaga,
  **ENTER** joga da posição, **T** título.

## Construção e testes

Fonte único em `src/psion-chess.c` (as três versões saem de
`-DMONO` e `-DSG6`), compilado com z88dk `+mc1000`, modo
de jogo do MC-1000 (IRQ da ROM não encadeada, tick próprio
de 368 Hz, matriz lida direto pelo AY-3-8910 com o
registrador 7 reescrito a cada varredura). Tabuleiro
0x88, redesenho só das casas afetadas pelo lance.
`./build.sh` recompila as três versões nas duas fitas e
confere o limite duro de 16 KB (fim do BSS abaixo de
`$4000` nas seis). Sem soma de comparações booleanas no
fonte (o sccz80 miscompila esse padrão).

Tamanhos (binário / fim do BSS, limite de 16 KB com BSS <
`$4000`): CG6 gaming 15340 bytes / `$3CEC`, CG6 BASIC
15093 / `$3ECA`; mono gaming 15342 / `$3CEE`, mono BASIC
15095 / `$3ECC`; SG6 gaming 15101 / `$3BFD`, SG6 BASIC
14854 / `$3DDB`.

Smoke tests em emulador Z80 genérico (`tests/smoke_z80.py`,
mesmo roteiro nas três versões; precisa do pacote Python
`z80` no `PYTHONPATH`): título, nível fácil, posição
inicial, lance ilegal E2E5 recusado, E2E4 digitado e
resposta da CPU, desistência; em 2 jogadores, en
passant real (E4 A6 E5 D5 EXD6), roque pequeno dos
dois lados digitado e xeque-mate do pastor (F3 E5 G4
DH4); posições montadas na memória para promoção a
cavalo com escolha da peça e afogamento; montagem de
posição pelo cursor (limpar, pôr reis e dama, trocar
a cor, sair jogando, captura do rei recusada, dama
movendo); jogador de pretas com a CPU abrindo; em
máquina fresca, início por fogo (joystick) com cursor
selecionando E2–E4 e resposta da CPU no nível normal
(cerca de 31 s simulados na abertura).
**34/34 verificações em cada versão** (CG6, SG6 e mono RG6).

O que os testes não provam: carga por fita, cores exatas,
ritmo (inclusive o tempo real de pensamento da CPU em
cada nível) e leitura de teclado/joystick no aparelho —
isso só o teste no MAME4droid do Marcelo confirma (e, para o SG6,
se o driver do MAME renderiza o modo). Se algo sair
errado, uma foto da tela ajuda a diagnosticar.
