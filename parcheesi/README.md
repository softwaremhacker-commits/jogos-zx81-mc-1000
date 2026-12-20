# Parcheesi — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 124 do conjunto **ZX 81 - MC 1000**.

## Confirmação do título

O título exato **Parcheesi/Pachisi/Parchisi não consta
para o ZX81**: o *Parchisi* catalogado no
Timex/Sinclair Computers (de Ferry Groothedde, tradução
de Cedric R. Bastiaans, "Don't Be Aggravated") é para
**TS2068 e ZX Spectrum 48K** (LISTing, ago/1987), e
nada apareceu no zx81stuff. A **mesma família** consta
no ZX81: **Mens Erger Je Niet** (1983, ZX81 16K) e
**Mensch Ärgere Dich Nicht** (1987, ZX81 16K), ambos na
Sinclair Library, editora não registrada — a variante
holandesa/alemã do Parchisi, título distinto do
**Ludo** já convertido. O slug `parcheesi` foi mantido
com esta ressalva declarada; `grep -iE
"parcheesi|pachisi"` no `CATALOGO-ZX81.md` e no `repo/`
não encontrou nada (não convertido).

Recriação original das regras públicas do
Parchís/Parcheesi: sem ROM, código, tabuleiro ou arte
copiados. Textos do jogo em pt-BR sem acentos.

## O jogo

Corrida de tabuleiro para **4 jogadores** (humanos
1/2/4, o resto CPU), **4 peças** cada (opção 2 para
partida rápida) e **1 dado** de 1 a 6.

**Tabuleiro reduzido, declarado:** anel de **40 casas**
(o clássico tem 68), reta final de 4 e centro.
Progresso de cada peça: ninho → anel → reta final →
centro, que só aceita **chegada exata** (passar não
pode).

- Sai do ninho **só com 5**.
- **Saídas e estrelas são casas seguras**: sem captura
  nelas, cabem 2 peças.
- **Duas peças do mesmo jogador** numa casa do anel
  formam **bloqueio**: adversário não passa nem pousa,
  e uma terceira peça não pousa.
- Pousar em adversário sozinho fora de casa segura
  **captura**: ele volta ao ninho.
- **Adaptação declarada:** captura, tirar 6 e chegar
  ao centro dão **vez extra** (sem o bônus clássico de
  20/10 casas nem penalidade de três 6 seguidos).
- Sem jogada legal, passa a vez. Vence quem levar
  **todas as peças ao centro**.

A CPU escolhe por heurística (centro > captura >
sair do ninho > bloqueio > casa segura > avançar),
com ruído conforme o nível.

## Controles e opções

No título: **A** nível da CPU (fácil/normal/difícil),
**Z** peças 4/2, **N** humanos 1/2/4, **2** velocidade
da CPU 1–4, **H** ajuda.

- **Teclado:** **M** ou espaço rola o dado e confirma
  a peça; **O/P** escolhe entre as peças com jogada
  legal (a escolhida ganha moldura); **ENTER** pausa;
  **T** volta ao título.
- **Joystick 1:** fogo rola/confirma, esquerda/direita
  escolhe a peça (Q é o baixo do joystick 1).

Quem começa escolhe o controle (M/espaço = teclado,
fogo = joystick); **não misture** teclado e joystick
na mesma partida.

## Versões e fitas

Três versões, cada uma com fita principal
(gaming/`TLOAD`) e reserva BASIC (`LOAD` + `RUN`):
6 builds, 12 fitas WAV/CAS, tudo em 16 KB
(`BSS_END < $4000`, conferido no `build.sh`).

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `parcheesi.wav/.cas` | `parcheesi-basic.wav/.cas` |
| RG6 fiel monocromática (pretas sobre branco) | `parcheesi-mono.wav/.cas` | `parcheesi-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos) | `parcheesi-sg6.wav/.cas` | `parcheesi-sg6-basic.wav/.cas` |

Modo de jogo, desenho incremental (só as casas que
mudam), teclado direto da matriz AY (reg7 reescrito a
cada varredura). No MC-1000, SG4/SG6 é global via porta
$80, sem mistura texto+blocos célula a célula: a SG6 é
tela toda em blocos, com placar em letras de bloco.

Para carregar: copie o WAV para a pasta `roms` ao lado
do `mc1000.zip`, inicie a máquina até o prompt BASIC,
monte e rebobine a fita (Gerenciador de Arquivos →
Cassete), digite `TLOAD`, depois Play no Controle da
Fita e aguarde. Reserva: monte o `-basic`, `LOAD`,
Play, depois `RUN` (rebobine antes de repetir).

## Build e teste

`./build.sh` recompila as três variantes nas duas
fitas (z88dk `+mc1000` local do Freeway, se existir) e
confere o BSS dos seis builds.

`tests/smoke_z80.py <binário>` roda o mesmo roteiro
nas três versões, **sem pokes, só leitura de
variáveis**: opções A/Z/N/2, ajuda, ninho inicial,
pausa, bot jogando a partida inteira (2 peças)
conferindo a cada passo posições no intervalo
ninho..centro, dado 1–6, coexistência só em casa
segura, no máximo 2 por casa do anel, saídas do
ninho, capturas/bloqueios/casas seguras nas
estatísticas, vencedor com todas no centro; joystick
1 sem misturar teclado. **32/32 verificações em cada
uma das três versões** (CG6, RG6 e SG6), com os
6 previews conferidos visualmente. Precisa dos
módulos Python `z80` e `pillow` (venv em
`~/workspace/.venvs/life-smoke`).

O que o smoke **não prova**: carga de fita, cores
exatas, ritmo e leitura de teclado/joystick no
aparelho — isso é teste de Marcelo no MAME4droid ou
em hardware real. A versão SG6 não tem teste em
hardware e o EMU1000 não renderiza SG6.
