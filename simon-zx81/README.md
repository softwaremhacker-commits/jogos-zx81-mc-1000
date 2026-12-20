# Simon — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 68 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **God of War (2018)**, mas as descrições
públicas **não confirmam edição ZX81**: God of War (2018) é do
PlayStation 4 (Santa Monica Studio; depois Windows). O substituto
é **Simon**, confirmado para o ZX81: consta da coleção **10 Games**
(1981), descrita como o jogo em que o computador mostra uma
sequência de cores e o jogador a repete, com mais uma cor entrando
na mesma sequência a cada acerto; também há um Simon ZX81 de 1K em
catálogos do ZX81. Ainda não convertido neste conjunto. Recriação
original a partir dessas regras públicas, sem ROM, código ou arte
copiados.

## O jogo

Quatro pads em losango — **cima (1), esquerda (2), direita (3),
baixo (4)** — cada um com sua cor e seu tom. O ZX81 acende os pads
um a um mostrando a sequência; repita na mesma ordem.

- Acertou a sequência inteira: **mais um pad** entra na mesma
  sequência, e ela é mostrada de novo, um pouco mais rápida.
- Completar a **sequência de 10 pads** vence a partida.
- Errar custa **1 vida** (3 vidas) e a sequência é mostrada de novo.
- Pontos: 10 por pad acertado, mais 10 × tamanho da sequência ao
  completá-la.
- Nível 1–3 (tecla `A` no título): começa com sequência de
  **1, 4 ou 7** pads.

## Controles

Quem começa escolhe o controle, e não se mistura no meio do jogo:

- `M` (ou espaço/ENTER) começa pelo **teclado**: `K` pad de cima,
  `A` esquerda, `L` direita, `S` baixo; `M` mostra a sequência
  de novo.
- Fogo do **joystick 1** começa pelo joystick: as quatro direções
  apertam os pads (baixo é a linha do `Q`) e o fogo mostra a
  sequência de novo.
- `H` ajuda no título, `T` volta ao título durante o jogo.

## Versões

Três versões, cada uma com fita principal (modo de jogo, `TLOAD`) e
alternativa BASIC (`LOAD` + `RUN`), em WAV e CAS (`-Cz--fast`, para
emulador; para hardware real, regrave sem o `--fast`):

| Versão | Arquivos | Vídeo |
|---|---|---|
| Colorida | `simon-zx81`, `simon-zx81-basic` | CG6 128×192, porta `$80=$98` |
| Monocromática fiel | `simon-zx81-mono`, `simon-zx81-mono-basic` | RG6/HGR 256×192, porta `$80=$9E` |
| Blocos | `simon-zx81-sg6`, `simon-zx81-sg6-basic` | SG6 64×48, porta `$80=$60` |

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
(reg 7) reescrito a cada varredura, desenho incremental (só o pad
que acende/apaga, o placar e a mensagem são redesenhados quando
mudam), sem soma de comparações booleanas. `./build.sh` recompila
os seis builds e confere `BSS < $4000` em todos (última conferência:
`$2479`, `$2657`, `$23AC`, `$258A`, `$2256`, `$2434`).

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 com a matriz de
teclado simulada, o mesmo roteiro nas três versões, jogando de
verdade e sem pokes (só lê a sequência da memória para repetir como
um jogador que memorizou): título, `A` girando o nível 1→2→3→1,
ajuda, início pelo teclado com sequência de 1, exibição que passa a
vez, acerto crescendo para 2, `M` mostrando de novo, pad errado
custando 1 vida, repetição e acertos até a sequência de 4, volta ao
título com `T`, nível 3 começando com 7 e vitória completando a
sequência de 10; depois início pelo fogo do joystick, `Q` (baixo do
joystick 1) apertando o pad de baixo, repetição correta pelo
joystick e pad de cima com `I`. Resultado: **27/27 verificações nas
três versões** (CG6, RG6 e SG6), com previews de título e de jogo
gerados do próprio teste e conferidos visualmente (`preview*.png`).

O que o smoke **não** prova: carregamento real da fita, cores e
ritmo exatos no MAME4droid/hardware, leitura do joystick físico e
a renderização SG6 fora do harness (o EMU1000 não renderiza SG6).
Isso só o teste na máquina/emulador do usuário confirma.
