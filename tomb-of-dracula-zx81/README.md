# The Tomb of Dracula — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 73 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Dead Cells**, mas as descrições públicas
**não confirmam edição ZX81**: Dead Cells é de 2018 (Motion
Twin/Evil Empire), para PC, consoles e celular modernos. O
substituto é **The Tomb of Dracula**, confirmado para o ZX81 (e
ZX Spectrum) em 1982, da Felix Software — depois relançado pela
K-Tel — e ainda não convertido neste conjunto. Recriação
original a partir das regras de descrições públicas, sem ROM,
código ou arte copiados.

## O jogo

Explore a tumba de Drácula em busca do **tesouro do vampiro**
(meio milhão de libras), por **3 níveis de 300 criptas** (20×15):

- No começo de cada nível o **mapa aparece por tempo limitado**
  (ou até apertar `M`/fogo): memorize obstáculos, monstros, poços
  de limo, pilhas de estacas e a escada/tesouro. Depois a
  exploração é **em primeira pessoa**, movendo norte/sul/leste/
  oeste, e cada cripta diz o que contém.
- **Zumbi custa 1 estaca, carniça 2, poço de limo 1**; pilha de
  estacas dá **+5**. Sem estacas diante do perigo, é o fim.
- **Ver o mapa de novo custa 2 estacas** (`M`/fogo).
- A **escada** desce ao nível seguinte (+5 estacas); no 3º nível,
  no lugar dela está o **tesouro** (+5000 pontos e vitória).
- Após **180 movimentos** (escala declarada dos 30 minutos do
  original) **Drácula acorda**, passa a seguir você de cripta em
  cripta limpando as pilhas de estacas por onde passa; entrar na
  cripta dele custa **3 estacas** e ele renasce ao seu lado.
- Pontos: zumbi 100, carniça 200, limo 50, pilha 25, escada 500,
  Drácula ferido 300, tesouro 5000.
- Nível de dificuldade 1–3 (tecla `A` no título): estacas
  iniciais 12/9/6 e mais obstáculos nos níveis maiores.

## Controles

Quem começa escolhe o controle, e não se mistura no meio do jogo:

- `M` (ou espaço/ENTER) começa pelo **teclado**: `O`/`P`
  oeste/leste, `I`/`Q` norte/sul, `M` sai do mapa / vê o mapa
  por −2 estacas.
- Fogo do **joystick 1** começa pelo joystick: direções movem
  (baixo é a linha do `Q`) e o fogo sai do mapa / vê o mapa.
- `H` ajuda no título, `T` volta ao título durante o jogo.

## Versões

Três versões, cada uma com fita principal (modo de jogo, `TLOAD`) e
alternativa BASIC (`LOAD` + `RUN`), em WAV e CAS (`-Cz--fast`, para
emulador; para hardware real, regrave sem o `--fast`):

| Versão | Arquivos | Vídeo |
|---|---|---|
| Colorida | `tomb-of-dracula-zx81`, `tomb-of-dracula-zx81-basic` | CG6 128×192, porta `$80=$98` |
| Monocromática fiel | `tomb-of-dracula-zx81-mono`, `tomb-of-dracula-zx81-mono-basic` | RG6/HGR 256×192, porta `$80=$9E` |
| Blocos | `tomb-of-dracula-zx81-sg6`, `tomb-of-dracula-zx81-sg6-basic` | SG6 64×48, porta `$80=$60` |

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
(reg 7) reescrito a cada varredura, desenho incremental (mapa,
cripta, placar e mensagem só redesenham quando mudam), sem soma de
comparações booleanas. `./build.sh` recompila os seis builds e
confere `BSS < $4000` em todos (última conferência: `$2E57`,
`$3035`, `$2E7A`, `$3058`, `$2D69`, `$2F47`).

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 com a matriz de
teclado simulada, o mesmo roteiro nas três versões, jogando de
verdade e sem pokes (só leitura do mapa, como o jogador que
memorizou): título, `A` girando o nível 1→2→3→1, ajuda, início pelo
teclado no mapa de 300 criptas, sair do mapa, leste coletando
pilha de estacas (+5), sul matando o zumbi (−1 estaca), mapa pago
(−2), os **3 níveis até o tesouro** com placar coerente, volta ao
título; depois início pelo fogo do joystick, direita coletando
estacas, `Q` (baixo do joystick 1) matando o zumbi ao sul e fogo
vendo o mapa. Para rodar, use um Python com os módulos `z80` e
`pillow` (venv próprio, se o sistema não tiver).
Resultado: **26/26 verificações nas três versões** (CG6, RG6 e SG6),
com previews de título e de jogo gerados do próprio teste e
conferidos visualmente (`preview*.png`).

O que o smoke **não** prova: carregamento real da fita, cores e
ritmo exatos no MAME4droid/hardware, leitura do joystick físico e
a renderização SG6 fora do harness (o EMU1000 não renderiza SG6).
Isso só o teste na máquina/emulador do usuário confirma.
