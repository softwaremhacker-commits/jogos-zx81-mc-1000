# Bowling — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 70 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Bloodborne**, mas as descrições públicas
**não confirmam edição ZX81**: Bloodborne é de 2015 (FromSoftware),
para PlayStation 4. O substituto é **Bowling**, confirmado para o
ZX81 (LOG, 1982, na lista pública de jogos do ZX81) e ainda não
convertido neste conjunto. Recriação original a partir das regras
públicas do boliche de dez pinos, sem ROM, código ou arte copiados.

## O jogo

Boliche de **dez pinos em 10 frames**, com placar oficial:

- Mire a posição de saída e ajuste o **efeito** (curva) da bola.
- O fogo trava a mira e abre o **medidor de força** oscilante;
  o fogo de novo lança. Força maior derruba mais pinos na
  propagação; mira/efeito errados levam à calha.
- **Strike** (10 na primeira bola): 10 + as 2 bolas seguintes.
- **Spare** (10 em duas bolas): 10 + a bola seguinte.
- **10º frame**: strike ou spare dá bola extra (até 3 bolas),
  com pinos repostos conforme a regra. Máximo: 300 pontos.
- Nível 1–3 (tecla `A` no título): o medidor de força oscila
  mais rápido.

## Controles

Quem começa escolhe o controle, e não se mistura no meio do jogo:

- `M` (ou espaço/ENTER) começa pelo **teclado**: `O`/`P` movem a
  mira, `I`/`Q` aumentam/reduzem o efeito, `M` trava a mira e
  depois lança.
- Fogo do **joystick 1** começa pelo joystick: esquerda/direita
  movem a mira, cima/baixo ajustam o efeito (baixo é a linha do
  `Q`) e o fogo trava/lança.
- `H` ajuda no título, `T` volta ao título durante o jogo.

## Versões

Três versões, cada uma com fita principal (modo de jogo, `TLOAD`) e
alternativa BASIC (`LOAD` + `RUN`), em WAV e CAS (`-Cz--fast`, para
emulador; para hardware real, regrave sem o `--fast`):

| Versão | Arquivos | Vídeo |
|---|---|---|
| Colorida | `bowling-zx81`, `bowling-zx81-basic` | CG6 128×192, porta `$80=$98` |
| Monocromática fiel | `bowling-zx81-mono`, `bowling-zx81-mono-basic` | RG6/HGR 256×192, porta `$80=$9E` |
| Blocos | `bowling-zx81-sg6`, `bowling-zx81-sg6-basic` | SG6 64×48, porta `$80=$60` |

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
(reg 7) reescrito a cada varredura, desenho incremental (bola,
mira, medidor, pinos, placar e mensagem só redesenham quando
mudam), sem soma de comparações booleanas. `./build.sh` recompila
os seis builds e confere `BSS < $4000` em todos (última conferência:
`$2BB9`, `$2D97`, `$2BDE`, `$2DBC`, `$2B79`, `$2D57`).

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 com a matriz de
teclado simulada, o mesmo roteiro nas três versões, jogando de
verdade e sem pokes: título, `A` girando o nível 1→2→3→1, ajuda,
início pelo teclado, mira com `O`/`P`, efeito com `Q`/`I`, primeira
bola derrubando pinos, partida completa de 10 frames com placar
coerente (12–21 bolas, até 300 pontos), volta ao título; depois
início pelo fogo do joystick, `Q` (baixo do joystick 1) reduzindo o
efeito, `I` restaurando, direita movendo a mira, fogo abrindo o
medidor e lançando com pinos derrubados. Resultado: **22/22
verificações nas três versões** (CG6, RG6 e SG6), com previews de
título e de jogo gerados do próprio teste e conferidos visualmente
(`preview*.png`).

O que o smoke **não** prova: carregamento real da fita, cores e
ritmo exatos no MAME4droid/hardware, leitura do joystick físico e
a renderização SG6 fora do harness (o EMU1000 não renderiza SG6).
Isso só o teste na máquina/emulador do usuário confirma.
