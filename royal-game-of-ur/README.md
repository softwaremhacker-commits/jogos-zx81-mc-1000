# Royal Game of Ur — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 125 do conjunto **ZX 81 - MC 1000**.

## Confirmação do título (troca declarada)

**Renju não se confirmou como edição ZX81 distinta**:
buscas nas listas NVG/WOS de snaps ZX81, no INDEX
TSLIB/NVG, na Sinclair Library, no Timex/Sinclair
Computers e no zx81stuff só trouxeram o **Gomoku**
(já convertido na sequência 121) e edições de Renju
de outras máquinas (arcade, Famicom, CoCo). O slug
`renju` não consta no `CATALOGO-ZX81.md` nem no
`repo/`, mas sem edição ZX81 confirmada ele não foi
usado.

Substituto: **The Royal Game of Ur**, com **versão
ZX81 16K confirmada** no manual catalogado no
ZXDB/SpectrumComputing (a mesma família tem versões
Altair 8800, ZX Spectrum 48K, Sinclair QL e
Cambridge Z88, com o mesmo motor em BASIC; editora
e ano não constam do manual). O slug
`royal-game-of-ur` estava ausente do catálogo, do
`repo/` e das pastas paralelas da sequência 125.

Recriação original das regras públicas do manual da
edição: sem ROM, código ou arte copiados. Textos do
jogo em pt-BR sem acentos.

## O jogo

Corrida de tabuleiro para **2 jogadores** (humanos
1/2, o resto CPU), **7 peças** cada (opção 4 para
partida rápida) e **4 dados piramidais** binários:
cada rolagem vale **0 a 4**.

Rota de cada peça: reserva → casas **1–4** na
fileira própria → **5–12** na fileira do meio
(compartilhada) → **13–14** na fileira própria →
fora do tabuleiro, só com **rolagem exata**.

- Uma peça por casa; não pousa em peça própria.
- Pousar em adversário na fileira do meio
  **captura**: ele volta à reserva.
- A **casa 8** (flor do meio) é **segura**: quem
  está nela não é capturado nem pode ser pousado
  por cima.
- **Flores (rosetas) 4, 8 e 14** dão **rolagem
  extra**, com qualquer peça.
- Rolagem **0** ou sem jogada legal: passa a vez.
- Vence quem tirar **todas as peças**.

**Adaptações declaradas:** opção de 4 peças, níveis
de CPU (heurística: sair > capturar > flor > casa 8
> entrar > avançar, com ruído por nível) e
velocidade da CPU. O resto segue o manual.

## Controles e opções

No título: **A** nível da CPU (fácil/normal/difícil),
**Z** peças 7/4, **N** humanos 1/2, **2** velocidade
da CPU 1–4, **H** ajuda.

- **Teclado:** **M** ou espaço rola os dados e
  confirma a peça; **O/P** escolhe entre as peças
  com jogada legal (a escolhida ganha moldura);
  **ENTER** pausa; **T** volta ao título.
- **Joystick 1:** fogo rola/confirma,
  esquerda/direita escolhe a peça (Q é o baixo do
  joystick 1).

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
| CG6 colorida | `royal-game-of-ur.wav/.cas` | `royal-game-of-ur-basic.wav/.cas` |
| RG6 fiel monocromática (pretas sobre branco) | `royal-game-of-ur-mono.wav/.cas` | `royal-game-of-ur-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos) | `royal-game-of-ur-sg6.wav/.cas` | `royal-game-of-ur-sg6-basic.wav/.cas` |

Modo de jogo, desenho incremental (só as casas que
mudam), teclado direto da matriz AY (reg7 reescrito a
cada varredura). No MC-1000, SG4/SG6 é global via
porta $80, sem mistura texto+blocos célula a célula:
a SG6 é tela toda em blocos, com placar em letras de
bloco.

Para carregar: copie o WAV para a pasta `roms` ao
lado do `mc1000.zip`, inicie a máquina até o prompt
BASIC, monte e rebobine a fita (Gerenciador de
Arquivos → Cassete), digite `TLOAD`, depois Play no
Controle da Fita e aguarde. Reserva: monte o
`-basic`, `LOAD`, Play, depois `RUN` (rebobine antes
de repetir).

## Build e teste

`./build.sh` recompila as três variantes nas duas
fitas (z88dk `+mc1000` local do Freeway, se existir)
e confere o BSS dos seis builds.

`tests/smoke_z80.py <binário>` roda o mesmo roteiro
nas três versões, **sem pokes, só leitura de
variáveis**: opções A/Z/N/2, ajuda, reserva inicial,
pausa, bot jogando a partida inteira (4 peças)
conferindo a cada passo posições 0–15, dados 0–4,
uma peça por casa própria/compartilhada, entradas,
capturas/flores/casa segura nas estatísticas,
vencedor com todas fora; joystick 1 sem misturar
teclado. **32/32 verificações em cada uma das três
versões** (CG6, RG6 e SG6), com os 6 previews
conferidos visualmente. Precisa dos módulos Python
`z80` e `pillow` (venv em `~/workspace/.venvs/life-smoke`).

O que o smoke **não prova**: carga de fita, cores
exatas, ritmo e leitura de teclado/joystick no
aparelho — isso é teste de Marcelo no MAME4droid ou
em hardware real. A versão SG6 não tem teste em
hardware e o EMU1000 não renderiza SG6.
