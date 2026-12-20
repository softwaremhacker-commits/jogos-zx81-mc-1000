# Equations of Motion — ZX 81 para MC-1000 (sequência 226)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era
**Belling the Cat**. Não foi confirmada edição
ZX81/TS1000 desse título nas buscas: é a fábula
de Esopo, sem jogo ZX81 localizado com esse
nome.

Substituto: **Equations of Motion**, de
T Lewis, type-in para o ZX81 1K em *Sinclair
Programs*, agosto de 1984, p. 16 (seção
Beginners). Pela descrição da revista, é um
programa curto para alunos de física resolverem
problemas com as quatro equações do movimento:
escolhe-se a incógnita, entram três valores
conhecidos em unidades SI (velocidade em m/s,
aceleração em m/s2, tempo em segundos,
distância em metros) e o computador escolhe a
equação adequada e dá a resposta. O slug
`equations-of-motion` estava livre no catálogo,
no repositório e nas sequências (conferido antes
de fixar, incluindo variantes com/sem hífen e a
fonte revista + edição + página); a pasta
reservada `belling-the-cat/` foi renomeada para
`equations-of-motion/`.

Nenhuma ROM, código, arte ou listagem original
foi copiada. A mecânica foi recriada a partir da
descrição pública, com as adaptações declaradas
abaixo. Textos em pt-BR sem acentos.

## Como jogar

Adaptação de jogo declarada: o utilitário vira
prova contra o relógio. A tela mostra 3 valores
conhecidos em SI e a incógnita (U, V, S, A ou
T), com a equação escolhida (V=U+A.T,
S=U.T+A.T.T/2, A=V-U/T, T=V-U/A, U=V-A.T).
O cursor anda pelos 4 cartões de resposta e
**M**/fogo confirma. Acerto vale 50 pontos e
cumpre a cota; erro ou tempo esgotado custa uma
das 3 vidas. O nível manda no tempo por
problema (fácil 30 s, normal 20 s, difícil
10 s); na metade da cota o tempo cai para 3/4 e
os números crescem. O carrinho na pista avança
conforme a aceleração do problema. Bônus de
100 por vida restante e 2 por segundo que
sobrar no último acerto.

- Cota de 8 ou 12 acertos; bônus de 100 por
  vida restante e 2 por segundo restante.
- Título: **A** muda o nível (tempo por
  problema: fácil, normal, difícil), **B** muda
  a cota (8/12), **H** mostra a ajuda.
- Teclado: **O/P** esquerda/direita, **A/Z**
  sobe/desce entre os cartões, **M** confirma.
  A tecla **Q** é inerte no teclado (é o "baixo"
  do joystick 1).
- Joystick 1: direções movem o cursor, fogo
  confirma.
- Quem começa a partida escolhe o controle
  (ENTER/M = teclado; fogo ou direção do
  joystick = joystick). Não misture os dois no
  meio do jogo.
- **ESPAÇO** pausa (ENTER volta, **R** recomeça,
  **T** volta ao título).

## Versões e fitas

Três versões, cada uma com a fita principal
(modo de jogo, `TLOAD`) e a reserva BASIC
(`LOAD` + `RUN`): 6 builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida (fundo azul, texto amarelo, cartão escolhido vermelho) | `equations-of-motion.wav/.cas` | `equations-of-motion-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `equations-of-motion-mono.wav/.cas` | `equations-of-motion-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos) | `equations-of-motion-sg6.wav/.cas` | `equations-of-motion-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos
cabem em 16 KB (BSS_END < $4000 nos seis
builds; ver `./build.sh`): CG6 $2C68, CG6-BASIC
$2E46, RG6 $2C8D, RG6-BASIC $2E6B, SG6 $2D4D,
SG6-BASIC $2F2B.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura
de texto com blocos célula a célula — por isso o
placar e as mensagens também são desenhados em
blocos e a cor é por byte (a cor do cartão
escolhido pode tingir a casa vizinha).

Para carregar: copie o WAV para a pasta das ROMs
ao lado de `mc1000.zip`, inicie a máquina até o
prompt BASIC, monte e rebobine a fita no
Gerenciador de Arquivos > Cassette, digite
`TLOAD`, aperte Play no Controle da Fita e
aguarde. Na reserva BASIC, monte a fita `-basic`,
digite `LOAD`, aperte Play e depois `RUN`
(rebobine antes de repetir).

## Testes

Smoke Z80 sem pokes (`tests/smoke_z80.py`), nas
três versões: opções de nível/cota, ajuda, Q
inerte no teclado, cursor nas quatro direções,
consistência de cada problema gerado
(V=U+A.T e S=U.T+A.T.T/2, cartão certo com o
valor da incógnita e 4 valores distintos), erro
custando vida, piloto respondendo pelo cartão
certo até cumprir a cota de 8 e vencer, metade
da cota acelerando, tempo esgotado até zerar as
vidas, pausa/recomeçar/título, cota 12 e
joystick (inclusive o "baixo" em Q e cota
completa pelo joystick). Tudo verde: CG6 70/70,
RG6 71/71 (checagem extra de preto sobre
branco), SG6 70/70. Os 6 previews PNG
(`preview`, `preview-mono`, `preview-sg6` e os
três de título) saem desse smoke e foram
conferidos visualmente.

O que o smoke **não** prova: carregamento da
fita, cores exatas, ritmo e leitura do
teclado/joystick no MAME4droid real são teste de
Marcelo. A versão SG6 não tem teste em hardware
e o EMU1000 não renderiza SG6.

## Arquivos

- `src/equations-of-motion.c` — fonte C original
  (z88dk +mc1000), modo de jogo, IRQ própria,
  teclado direto da matriz AY (reg7 reescrito),
  desenho incremental sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título,
  nas três versões).
