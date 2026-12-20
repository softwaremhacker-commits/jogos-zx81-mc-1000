# Reaction — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 120 do conjunto **ZX 81 - MC 1000**.

## Confirmação e troca declarada

**Senso não tem edição ZX81 confirmada**: nas
buscas (listas NVG/WOS de snaps ZX81, INDEX
TSLIB/NVG, Sinclair Library, Timex/Sinclair
Computers, zx81stuff), *Senso* e *Senso Plus*
constam só como **ZX Spectrum 48K** na Sinclair
Library (editora não registrada), e o *Senso*
de 1984 da CP Software é do Spectrum. O jogo de
memória tipo Simon no ZX81 é o *Simon* da
coleção *10 Games* (1981), e *Memory Game*
também já foi convertido — os dois já existem
no conjunto (`simon-zx81` e `memory-game`), logo
não servem de substituto com o mesmo nome. Por
isso houve troca, declarada aqui e no código, e
a pasta foi renomeada de `senso` para o slug
final.

Substituto confirmado: **"Reaction"**, programa
**ZX81** de **outubro de 1982** catalogado no
Timex/Sinclair Computers (timexsinclair.com;
editora não consta na ficha). Slug `reaction`
conferido com `grep -i reaction` contra o
`CATALOGO-ZX81.md` e contra o `repo/`: ausente
dos dois.

Recriação original a partir da descrição
pública, sem ROM, código ou arte copiados.
Mecânica do original: teste de reação e memória
em **9 níveis**, começando no **5**; em cada
rodada aparecem **5 números de 5 dígitos**, um
por vez, por pouco tempo e em posição vertical
sorteada, no formato `ciclo-número`; o jogador
digita o **1º dígito do 1º número**, depois o
**2º do 2º**, e assim por diante; **5 acertos**
sobem de nível, **qualquer erro desce**; nível
**0 ou 10 encerra**; exibição e janela de
resposta encurtam conforme o nível sobe.

Adaptações declaradas: tempos em quadros
(exibição e resposta encurtam com o nível, como
no original), **pontos por acerto** (nível × 10
mais bônus pela rapidez da resposta) com
recorde, opções de **nível inicial (5/7/9/3)**,
**velocidade (lenta/normal/rápida)** e **som**
no título, marcadores dos 5 ciclos no rodapé,
escolha do dígito no **joystick** (esquerda/
direita ±1, cima/baixo ±5, fogo confirma, com
janela de resposta 3× maior porque selecionar
leva mais tempo que teclar) e **pausa**. Textos
em pt-BR sem acentos (charset).

## O jogo

Memorize o número que pisca e, quando ele
some, digite o dígito pedido antes de a janela
fechar. Acerto, erro e tempo esgotado são
mostrados com o dígito certo; no fim da rodada,
5 acertos sobem de nível e qualquer erro desce.
Chegar ao **nível 10** é a vitória; cair ao
**nível 0** encerra. Na tela de fim, **M** joga
de novo e **T** volta ao título. No título:
**A** nível inicial, **Z** velocidade, **2**
som sim/não, **H** ajuda.

## Controles

Quem começa escolhe o controle — não misture
no meio do jogo:

- **Teclado**: teclas **0 a 9** respondem,
  **:** pausa (na pausa, **:** volta e **T** sai
  para o título). Começa com **M**, espaço ou
  ENTER.
- **Joystick 1**: **esquerda/direita** mudam o
  dígito de ±1, **cima/baixo** de ±5 e o
  **fogo** confirma; na exibição do número, o
  fogo pausa/volta. Começa com fogo ou uma
  direção. O **Q** é o baixo do joystick 1.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas
WAV+CAS, com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `reaction.wav/.cas` | `reaction-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `reaction-mono.wav/.cas` | `reaction-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `reaction-sg6.wav/.cas` | `reaction-sg6-basic.wav/.cas` |

Na colorida, fundo azul, número amarelo grande
e avisos vermelhos; na fiel mono, tudo preto
sobre fundo branco, como no ZX81 (conferido no
`preview-mono.png`); na SG6 o fundo é preto, o
número vai em blocos amarelos grandes e o
placar em letras de bloco. Na SG6 o A/S é
global na porta `$80` (tela toda em blocos, sem
mistura de texto com blocos) e o **EMU1000 não
renderiza SG6** — use o MAME4droid ou hardware
real para essa versão.

Carregar: monte o WAV, rebobine, digite
`TLOAD` (fitas gaming) e aperte Play; ou, nas
fitas `-basic`, `LOAD`, Play e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com
z88dk `+mc1000` (modo de jogo, IRQ própria sem
encadear a da ROM, matriz de teclado via AY
com reg7 reescrito a cada varredura e desenho
incremental — cada fase redesenha só a sua
tela) e confere **BSS < $4000** (limite de
16 KB) nos seis: CG6 `$251A`/`$26F8`, RG6
`$253A`/`$2718`, SG6 `$2774`/`$2952`
(gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo
roteiro em emulador Z80 genérico nas três
versões, sem pokes (só leitura de variáveis —
inclusive ler o dígito-alvo para responder:
opções A/Z/2, ajuda, pausa congelando o
relógio, ciclo certo/errado/tempo esgotado,
rodada com erro descendo de nível, rodada
perfeita subindo, recorde, três rodadas
errando tudo até o nível 0 encerrar, volta ao
título e o mesmo pelo joystick 1 — selecionar
o dígito com as direções, Q=baixo valendo −5,
fogo confirmando e pausando na exibição,
rodada perfeita no nível 9 vencendo no 10 e
reinício) e gera os previews PNG: **40/40
verificações em cada uma das três versões**
(CG6, RG6 fiel e SG6), com os 6 previews
conferidos visualmente. Precisa dos módulos
Python `z80` e `pillow` (venv em
`~/workspace/.venvs/life-smoke`).

O que **não** foi provado: carga de fita,
cores exatas, ritmo e leitura de
teclado/joystick no aparelho — isso fica para
o teste de Marcelo no MAME4droid ou em
hardware real, e a versão SG6 não teve teste
em hardware (e o EMU1000 não renderiza SG6).
Também não foram conferidos os detalhes finos
do original além da descrição pública do
Timex/Sinclair Computers; tempos exatos,
pontos, opções e o modo joystick aqui são
adaptação declarada.

Preparado por Marcelo Coelho Silva.
