# Tower of Brahma — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 66 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Grand Theft Auto III**, mas as descrições
públicas **não confirmam edição ZX81**: Grand Theft Auto III é de
2001 (DMA Design, PlayStation 2; depois Windows, Xbox e outras
plataformas modernas). O substituto é **Tower of Brahma** (Scan Bit
Software), confirmado na lista pública de jogos do ZX81/Lambda 8300
e ainda não convertido neste conjunto. As regras seguem as
descrições públicas do quebra-cabeça da Torre de Hanói/Brahma, em
recriação original, sem ROM, código ou arte copiados.

## O jogo

Três pinos e uma torre de discos de tamanhos diferentes no pino 1.
Transfira a torre inteira para o **pino 3**, obedecendo às regras
clássicas:

- mover **um disco de cada vez**, sempre o disco do topo;
- **nunca** colocar um disco maior sobre um menor (a tentativa é
  recusada e o disco continua na sua mão).

São 3 torres seguidas: **3 discos** (mínimo de 7 movimentos),
**4 discos** (mínimo 15) e **5 discos** (mínimo 31) — o mínimo é
sempre 2^n − 1. O limite é **3× o mínimo**; estourar o limite custa
1 vida (3 vidas). Cada disco colocado vale 10 pontos e resolver a
torre rende bônus de 1000 × torre, descontados 10 por movimento
acima do mínimo. Resolver as 3 torres vence o jogo.

- Nível 1–3 (tecla `A` no título): escolhe em qual torre começar.

## Controles

Quem começa escolhe o controle, e não se mistura no meio do jogo:

- `M` (ou espaço/ENTER) começa pelo **teclado**: `A`/`L` move o
  cursor entre os pinos, `K` pega o disco do topo, `S` solta o
  disco, `M` pega/solta.
- Fogo do **joystick 1** começa pelo joystick: esquerda/direita move
  o cursor, cima pega, baixo solta (baixo é a linha do `Q`), fogo
  pega/solta.
- `H` ajuda no título, `T` volta ao título durante o jogo.

## Versões

Três versões, cada uma com fita principal (modo de jogo, `TLOAD`) e
alternativa BASIC (`LOAD` + `RUN`), em WAV e CAS (`-Cz--fast`, para
emulador; para hardware real, regrave sem o `--fast`):

| Versão | Arquivos | Vídeo |
|---|---|---|
| Colorida | `tower-of-brahma`, `tower-of-brahma-basic` | CG6 128×192, porta `$80=$98` |
| Monocromática fiel | `tower-of-brahma-mono`, `tower-of-brahma-mono-basic` | RG6/HGR 256×192, porta `$80=$9E` |
| Blocos | `tower-of-brahma-sg6`, `tower-of-brahma-sg6-basic` | SG6 64×48, porta `$80=$60` |

Na versão SG6 a tela inteira é de blocos (o pino A/S é global na
porta `$80`, sem misturar texto com blocos): placar, painel e
mensagens são desenhados em letras de bloco. **O EMU1000 não
renderiza SG6**; essa versão foi conferida no harness próprio do
smoke test, pelo datasheet do MC6847.

Para carregar: copie o WAV para a pasta das ROMs, inicie a máquina
vazia até o prompt do BASIC, monte e rebobine a fita (Gerenciador de
Arquivos → Cassette), digite `TLOAD`, aperte Play no Controle da
Fita e aguarde. Alternativa: monte o WAV `-basic`, digite `LOAD`,
aperte Play e depois `RUN` (rebobine antes de tentar de novo).

## Técnica

z88dk `+mc1000`, modo de jogo (gaming), IRQ própria de tick, matriz
de teclado lida direto pelo AY-3-8910 com o registrador de direção
(reg 7) reescrito a cada varredura, desenho incremental (só a faixa
dos pinos, o placar e a mensagem são redesenhados quando mudam),
sem soma de comparações booleanas. `./build.sh` recompila os seis
builds e confere `BSS < $4000` em todos (última conferência:
`$22E2`, `$24C0`, `$230E`, `$24EC`, `$2234`, `$2412`).

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 com a matriz de
teclado simulada, o mesmo roteiro nas três versões, jogando de
verdade e sem pokes: título, `A` girando a torre 1→2→3→1, ajuda,
início pelo teclado, pegar com `K`, mover o cursor com `A`/`L`,
soltar com `S`, tentativa ilegal de disco maior sobre menor
recusada, resolução da torre de 3 discos e avanço para a torre de
4 discos com pontos, estouro do limite de movimentos 3 vezes
encerrando o jogo e volta ao título; depois início pelo fogo do
joystick, cursor com esquerda/direita, pegar com cima, soltar com
baixo (`Q` = baixo do joystick 1) e resolução da torre em 7
movimentos ótimos pelo joystick. Resultado: **27/27 verificações
nas três versões** (CG6, RG6 e SG6), com previews de título e de
jogo gerados do próprio teste e conferidos visualmente
(`preview*.png`).

O que o smoke **não** prova: carregamento real da fita, cores e
ritmo exatos no MAME4droid/hardware, leitura do joystick físico e
a renderização SG6 fora do harness (o EMU1000 não renderiza SG6).
Isso só o teste na máquina/emulador do usuário confirma.
