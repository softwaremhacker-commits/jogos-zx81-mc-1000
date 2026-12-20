# Daytona — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 63 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Gran Turismo**, mas as descrições públicas
**não confirmam edição ZX81**: Gran Turismo é jogo de PlayStation
(1997). O substituto é **Daytona** (No Man's Land, ZX81 16K, 1984),
confirmado em descrições públicas (lista de jogos do ZX81 e catálogo
Sinclair Library, como arcade/esporte de 16K) e ainda não convertido
neste conjunto. As descrições públicas do original são escassas, por
isso as regras abaixo são uma recriação original de corrida
stock-car, sem ROM, código ou arte copiados.

## O jogo

Corrida vista de cima em pista que curva: acelere, freie e desvie
dos carros adversários, complete **3 voltas** e some pontos.

- Ultrapassagem: **+100**; volta completa: **+500**; pontos também
  pela velocidade; vencer rende bônus pelo tempo.
- Batida em adversário ou saída prolongada da pista **danifica** o
  carro e corta a velocidade; **3 danos** encerram a corrida.
- Fora da pista a velocidade é limitada — volte para o asfalto.
- **Fogo = turbo** curto (velocidade máxima maior por alguns
  segundos).
- Nível 1–3 (tecla `A` no título): pista mais estreita e
  adversários mais rápidos.

## Controles

Quem começa escolhe o controle, e não se mistura no meio da corrida:

- `M` (ou espaço/ENTER) começa pelo **teclado**: `K` acelera,
  `S` freia, `A`/`L` desvia, `M` turbo.
- Fogo do **joystick 1** começa pelo joystick: cima acelera, baixo
  freia (a linha do `Q`), esquerda/direita desvia, fogo turbo.
- `H` ajuda no título, `T` volta ao título durante a corrida.

## Versões

Três versões, cada uma com fita principal (modo de jogo, `TLOAD`) e
alternativa BASIC (`LOAD` + `RUN`), em WAV e CAS (`-Cz--fast`, para
emulador; para hardware real, regrave sem o `--fast`):

| Versão | Arquivos | Vídeo |
|---|---|---|
| Colorida | `daytona`, `daytona-basic` | CG6 128×192, porta `$80=$98` |
| Monocromática fiel | `daytona-mono`, `daytona-mono-basic` | RG6/HGR 256×192, porta `$80=$9E` |
| Blocos | `daytona-sg6`, `daytona-sg6-basic` | SG6 64×48, porta `$80=$60` |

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
(reg 7) reescrito a cada varredura, desenho incremental (só faixas
de zebra/centro e carros são redesenhados), sem soma de comparações
booleanas. `./build.sh` recompila os seis builds e confere
`BSS < $4000` em todos (última conferência: `$27AB`, `$2989`,
`$27CE`, `$29AC`, `$28D2`, `$2AB0`).

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 com a matriz de
teclado simulada, o mesmo roteiro nas três versões, jogando de
verdade e sem pokes: título, `A` girando o nível 1→2→3→1, ajuda,
início pelo teclado, aceleração com distância andando, desvio para
os dois lados, freio, turbo pelo fogo, encontro com adversário
(ultrapassagem ou batida), 3 danos fora da pista encerrando a
corrida e volta ao título; depois início pelo fogo do joystick e o
mesmo roteiro de direção/freio/turbo no joystick. Resultado:
**24/24 verificações nas três versões** (CG6, RG6 e SG6), com
previews de título e de corrida gerados do próprio teste e
conferidos visualmente (`preview*.png`).

O que o smoke **não** prova: carregamento real da fita, cores e
ritmo exatos no MAME4droid/hardware, leitura do joystick físico e
a renderização SG6 fora do harness (o EMU1000 não renderiza SG6).
Isso só o teste na máquina/emulador do usuário confirma.
