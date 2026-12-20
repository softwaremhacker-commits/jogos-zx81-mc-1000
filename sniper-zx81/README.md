# Sniper — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 69 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Mass Effect 2**, mas as descrições públicas
**não confirmam edição ZX81**: Mass Effect 2 é de 2010 (BioWare),
para Windows, Xbox 360 e depois PlayStation 3. O substituto é
**Sniper**, confirmado para o ZX81: consta da **Cassette 1: Games**
(Sinclair, 1981), descrita como o jogo em que 40 inimigos cercam
você e aparecem a intervalos irregulares em uma de dez posições,
por instantes — é preciso calcular qual tecla de número corresponde
à posição e apertar a tempo. Ainda não convertido neste conjunto.
Recriação original a partir dessas regras públicas, sem ROM, código
ou arte copiados.

## O jogo

Dez janelas numeradas **1–9 e 0** em duas fileiras. Um inimigo de
cada vez aparece numa delas, a intervalos irregulares, e fica à
vista por instantes cada vez mais breves (a barra vermelha mostra o
tempo que resta).

- Acertar rende **100 pontos + o tempo que restava**.
- Tiro na posição errada custa **25 pontos** e o inimigo foge de
  volta ao cerco.
- Se o tempo acabar, ele atira primeiro: **menos 1 vida** (3 vidas)
  e ele volta ao cerco.
- **40 acertos** vencem o cerco.
- Nível 1–3 (tecla `A` no título): exposição inicial cada vez mais
  curta; ela também encurta a cada 8 acertos.

## Controles

Quem começa escolhe o controle, e não se mistura no meio do jogo:

- `M` (ou espaço/ENTER) começa pelo **teclado**: aperte a **tecla de
  número da posição** onde o inimigo apareceu (`1`–`9`, `0`), como
  no original.
- Fogo do **joystick 1** começa pelo joystick: as direções movem a
  mira (moldura vermelha) entre as dez posições — baixo é a linha do
  `Q` — e o fogo atira.
- `H` ajuda no título, `T` volta ao título durante o jogo.

## Versões

Três versões, cada uma com fita principal (modo de jogo, `TLOAD`) e
alternativa BASIC (`LOAD` + `RUN`), em WAV e CAS (`-Cz--fast`, para
emulador; para hardware real, regrave sem o `--fast`):

| Versão | Arquivos | Vídeo |
|---|---|---|
| Colorida | `sniper-zx81`, `sniper-zx81-basic` | CG6 128×192, porta `$80=$98` |
| Monocromática fiel | `sniper-zx81-mono`, `sniper-zx81-mono-basic` | RG6/HGR 256×192, porta `$80=$9E` |
| Blocos | `sniper-zx81-sg6`, `sniper-zx81-sg6-basic` | SG6 64×48, porta `$80=$60` |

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
(reg 7) reescrito a cada varredura, desenho incremental (só a janela
que muda, a mira, a barra de tempo, o placar e a mensagem são
redesenhados quando mudam), sem soma de comparações booleanas.
`./build.sh` recompila os seis builds e confere `BSS < $4000` em
todos (última conferência: `$2378`, `$2556`, `$239C`, `$257A`,
`$2258`, `$2436`).

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 com a matriz de
teclado simulada, o mesmo roteiro nas três versões, jogando de
verdade e sem pokes (só lê a posição do inimigo da memória, como um
jogador que viu onde ele apareceu): título, `A` girando o nível
1→2→3→1, ajuda, início pelo teclado, inimigo numa das 10 posições,
tiro errado custando o erro e fazendo ele fugir, acerto pela tecla
do número pontuando, tempo esgotado custando 1 vida, acertos até os
40 e vitória, volta ao título; depois início pelo fogo do joystick,
`Q` (baixo do joystick 1) descendo a mira, `I` subindo, mira no
inimigo e acerto com fogo. Resultado: **21/21 verificações nas três
versões** (CG6, RG6 e SG6), com previews de título e de jogo gerados
do próprio teste e conferidos visualmente (`preview*.png`).

O que o smoke **não** prova: carregamento real da fita, cores e
ritmo exatos no MAME4droid/hardware, leitura do joystick físico e
a renderização SG6 fora do harness (o EMU1000 não renderiza SG6).
Isso só o teste na máquina/emulador do usuário confirma.
