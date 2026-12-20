# Nim — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 71 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Yakuza 0**, mas as descrições públicas
**não confirmam edição ZX81**: Yakuza 0 é de 2015 (Sega), para
PlayStation 3/4 e outras plataformas modernas. O substituto é
**Nim**, confirmado para o ZX81 na Cassette 4 da Sinclair/ICL
(1982, junto de Racetrack Chase, Tower of Hanoi, Docking the
Spaceship e Golf) e ainda não convertido neste conjunto.
Recriação original a partir das regras públicas do Nim, sem ROM,
código ou arte copiados.

## O jogo

Quatro **pilhas de palitos** (A, B, C, D) contra o computador:

- Na sua vez, escolha **uma** pilha e tire **1 ou mais** palitos
  dela — nunca de duas pilhas na mesma jogada. Os palitos que
  serão tirados ficam destacados.
- Quem tira o **último palito** vence a rodada (jogo normal).
- Partida em **melhor de 5 rodadas**, com pilhas variando por
  rodada (1-3-5-7, 2-4-5-6, 3-3-5-7, 1-4-6-7, 2-3-7-7) e quem
  começa alternando entre você e o computador.
- Pontos: 100 por rodada vencida + 5 por palito tirado por você.
- Nível 1–3 (tecla `A` no título): o computador usa a estratégia
  ótima da **soma nim** (xor dos tamanhos das pilhas, deixando
  soma zero para o adversário) com frequência crescente — no
  nível 3 ele nunca erra quando há jogada vencedora.

## Controles

Quem começa escolhe o controle, e não se mistura no meio do jogo:

- `M` (ou espaço/ENTER) começa pelo **teclado**: `O`/`P` escolhem
  a pilha, `I`/`Q` aumentam/reduzem quantos palitos tirar, `M`
  confirma a jogada.
- Fogo do **joystick 1** começa pelo joystick: esquerda/direita
  escolhem a pilha, cima/baixo ajustam quantos tirar (baixo é a
  linha do `Q`) e o fogo confirma.
- `H` ajuda no título, `T` volta ao título durante o jogo.

## Versões

Três versões, cada uma com fita principal (modo de jogo, `TLOAD`) e
alternativa BASIC (`LOAD` + `RUN`), em WAV e CAS (`-Cz--fast`, para
emulador; para hardware real, regrave sem o `--fast`):

| Versão | Arquivos | Vídeo |
|---|---|---|
| Colorida | `nim-zx81`, `nim-zx81-basic` | CG6 128×192, porta `$80=$98` |
| Monocromática fiel | `nim-zx81-mono`, `nim-zx81-mono-basic` | RG6/HGR 256×192, porta `$80=$9E` |
| Blocos | `nim-zx81-sg6`, `nim-zx81-sg6-basic` | SG6 64×48, porta `$80=$60` |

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
(reg 7) reescrito a cada varredura, desenho incremental (pilhas,
placar e mensagem só redesenham quando mudam), sem soma de
comparações booleanas. `./build.sh` recompila os seis builds e
confere `BSS < $4000` em todos (última conferência: `$25E8`,
`$27C6`, `$266B`, `$2849`, `$25CF`, `$27AD`).

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 com a matriz de
teclado simulada, o mesmo roteiro nas três versões, jogando de
verdade e sem pokes: título, `A` girando o nível 1→2→3→1, ajuda,
início pelo teclado com pilhas 1-3-5-7, escolha de pilha com
`O`/`P`, quantidade com `I`/`Q`, jogada tirando 2 palitos, resposta
do computador, partida completa em melhor de 5 com placar coerente,
volta ao título; depois início pelo fogo do joystick, direita/
esquerda escolhendo pilha, `Q` (baixo do joystick 1) reduzindo a
quantidade, fogo tirando o palito e resposta do computador.
Resultado: **24/24 verificações nas três versões** (CG6, RG6 e SG6),
com previews de título e de jogo gerados do próprio teste e
conferidos visualmente (`preview*.png`).

O que o smoke **não** prova: carregamento real da fita, cores e
ritmo exatos no MAME4droid/hardware, leitura do joystick físico e
a renderização SG6 fora do harness (o EMU1000 não renderiza SG6).
Isso só o teste na máquina/emulador do usuário confirma.
