# Skittles — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 72 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Hollow Knight**, mas as descrições públicas
**não confirmam edição ZX81**: Hollow Knight é de 2017 (Team
Cherry), para Windows, Linux, macOS e consoles modernos; no ZX
Spectrum existe apenas o tributo Hallowed Knight (2021). O
substituto é **Skittles**, confirmado para o ZX81 na fita
**Super Programs 1** da Sinclair/ICL (1981, junto de Invasion
from Jupiter, Magic Square, Doodle e Kim) e ainda não convertido
neste conjunto. Recriação original a partir das regras públicas
do skittles tradicional, sem ROM, código ou arte copiados.

## O jogo

Nove **pinos em losango** (1-2-3-2-1) no fim da pista:

- Mire a bola para a esquerda/direita (ela começa fora do centro)
  e ajuste o **efeito** de −3 a +3: a bola sobe a pista curvando
  para o lado do efeito, com guia pontilhado da trajetória.
- Pino atingido cai e pode **derrubar os vizinhos em cadeia**.
  Bola que sai da pista é **canaleta** e não derruba nada.
- **3 bolas por rodada, 6 rodadas**; os pinos que sobram ficam
  para a bola seguinte e só são repostos na rodada nova (ou ao
  derrubar todos).
- Pontos: **10 por pino**, **strike** (os 9 na primeira bola)
  **+100**, **spare** (todos até a segunda) **+50**. A partir de
  400 pontos, título de campeão.
- Nível 1–3 (tecla `A` no título): o raio de acerto nos pinos
  diminui e, no nível 3, a bola ainda desvia um pouco no caminho.

## Controles

Quem começa escolhe o controle, e não se mistura no meio do jogo:

- `M` (ou espaço/ENTER) começa pelo **teclado**: `O`/`P` miram,
  `I`/`Q` aumentam/reduzem o efeito, `M` lança a bola.
- Fogo do **joystick 1** começa pelo joystick: esquerda/direita
  miram, cima/baixo ajustam o efeito (baixo é a linha do `Q`) e
  o fogo lança.
- `H` ajuda no título, `T` volta ao título durante o jogo.

## Versões

Três versões, cada uma com fita principal (modo de jogo, `TLOAD`) e
alternativa BASIC (`LOAD` + `RUN`), em WAV e CAS (`-Cz--fast`, para
emulador; para hardware real, regrave sem o `--fast`):

| Versão | Arquivos | Vídeo |
|---|---|---|
| Colorida | `skittles-zx81`, `skittles-zx81-basic` | CG6 128×192, porta `$80=$98` |
| Monocromática fiel | `skittles-zx81-mono`, `skittles-zx81-mono-basic` | RG6/HGR 256×192, porta `$80=$9E` |
| Blocos | `skittles-zx81-sg6`, `skittles-zx81-sg6-basic` | SG6 64×48, porta `$80=$60` |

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
pinos, placar e mensagem só redesenham quando mudam), sem soma de
comparações booleanas. `./build.sh` recompila os seis builds e
confere `BSS < $4000` em todos (última conferência: `$270B`,
`$28E9`, `$2778`, `$2956`, `$27DD`, `$29BB`).

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 com a matriz de
teclado simulada, o mesmo roteiro nas três versões, jogando de
verdade e sem pokes: título, `A` girando o nível 1→2→3→1, ajuda,
início pelo teclado com 9 pinos de pé, mira com `O`/`P`, efeito com
`I`/`Q`, lançamento pelo centro derrubando pinos, partida completa
de 6 rodadas com placar coerente (pontos = pinos×10 + bônus),
volta ao título; depois início pelo fogo do joystick, direita/
esquerda mirando, `Q` (baixo do joystick 1) reduzindo o efeito e
fogo lançando e derrubando pinos. Para rodar, use um Python com os
módulos `z80` e `pillow` (venv próprio, se o sistema não tiver).
Resultado: **22/22 verificações nas três versões** (CG6, RG6 e SG6),
com previews de título e de jogo gerados do próprio teste e
conferidos visualmente (`preview*.png`).

O que o smoke **não** prova: carregamento real da fita, cores e
ritmo exatos no MAME4droid/hardware, leitura do joystick físico e
a renderização SG6 fora do harness (o EMU1000 não renderiza SG6).
Isso só o teste na máquina/emulador do usuário confirma.
