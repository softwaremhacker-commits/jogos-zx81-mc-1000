# Shooting Gallery — ZX 81 para MC-1000 (sequência 203)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The Wise
Folks**. Não foi confirmada edição ZX81/TS1000
distinta desse título nas buscas: é conto dos
Grimm, sem jogo ZX81 localizado com esse nome.

Substituto: **Shooting Gallery**, de Deepak
Damania, type-in para o ZX81 de 16K em *Sinclair
Programs*, julho de 1984, p. 17 (seção ZX-81 da
revista). O slug `shooting-gallery` estava livre no
catálogo, no repositório e nas sequências
(conferido antes de fixar); a pasta reservada
`the-wise-folks/` foi renomeada para
`shooting-gallery/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir do título
(galeria de tiro de feira), com as adaptações
declaradas abaixo. Textos em pt-BR sem acentos.

## Como jogar

Barraca de tiro ao alvo: três fileiras de alvos
(patos, garrafas e estrelas) deslizam sem parar,
cada fileira num sentido e numa velocidade — a do
topo é a mais rápida e vale mais. Mova a mira e
atire quando ela estiver sobre o alvo; o alvo
atingido cai e outro entra pelo lado da fileira.
De vez em quando entra uma garrafa dourada rara.

- Pontos: fileira de baixo 50, do meio 80, do topo
  120; estrela +50, garrafa dourada +200.
- Cota de 10 ou 16 acertos; bônus de 100 por vida
  restante e 10 por bala que sobrar.
- Balas limitadas (cota + 14/10/6 conforme o
  nível); sem balas, perde uma vida (3 no total) e
  ganha 6 balas novas.
- Título: **A** muda o nível (velocidade dos alvos
  e balas: fácil/normal/difícil), **B** muda a cota
  (10/16), **H** mostra a ajuda.
- Teclado: **O/P** move a mira para os lados,
  **A/Z** sobe e desce, **M** atira. A tecla **Q**
  é inerte no teclado (é o "baixo" do joystick 1).
- Joystick 1: direções movem a mira, fogo atira.
- Quem começa a partida escolhe o controle (ENTER/M =
  teclado; fogo ou direção do joystick = joystick).
  Não misture os dois no meio do jogo.
- **ESPAÇO** pausa (ENTER volta, **R** recomeça, **T**
  volta ao título).

## Versões e fitas

Três versões, cada uma com a fita principal (modo de
jogo, `TLOAD`) e a reserva BASIC (`LOAD` + `RUN`): 6
builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida (barraca azul, patos e estrelas amarelos, garrafas verdes, mira vermelha) | `shooting-gallery.wav/.cas` | `shooting-gallery-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `shooting-gallery-mono.wav/.cas` | `shooting-gallery-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos) | `shooting-gallery-sg6.wav/.cas` | `shooting-gallery-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $2C48, CG6-BASIC $2E26, RG6
$2C6F, RG6-BASIC $2E4D, SG6 $2C1C, SG6-BASIC $2DFA.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura de
texto com blocos célula a célula — por isso o placar
e as mensagens também são desenhados em blocos.

Para carregar: copie o WAV para a pasta das ROMs ao
lado de `mc1000.zip`, inicie a máquina até o prompt
BASIC, monte e rebobine a fita no Gerenciador de
Arquivos > Cassette, digite `TLOAD`, aperte Play no
Controle da Fita e aguarde. Na reserva BASIC, monte
a fita `-basic`, digite `LOAD`, aperte Play e depois
`RUN` (rebobine antes de repetir).

## Testes

Smoke Z80 sem pokes (`tests/smoke_z80.py`), nas três
versões: opções de nível/cota, ajuda, alvos andando,
Q inerte no teclado, mira nas quatro direções, tiro
errado gastando bala, piloto que persegue os alvos
móveis e acerta até fechar a cota de 10, derrota
gastando balas até zerar as vidas no difícil,
pausa/recomeçar/título, cota 16 e joystick
(inclusive o "baixo" em Q movendo a mira). Tudo
verde: CG6 66/66, RG6 67/67 (checagem extra de preto
sobre branco), SG6 66/66. Os 6 previews PNG
(`preview`, `preview-mono`, `preview-sg6` e os três
de título) saem desse smoke e foram conferidos
visualmente.

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/shooting-gallery.c` — fonte C original (z88dk
  +mc1000), modo de jogo, IRQ própria, teclado direto
  da matriz AY (reg7 reescrito), desenho incremental
  sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
