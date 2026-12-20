# ZX Chess II — ZX81 → CCE MC-1000

Sequência 123 do conjunto ZX 81 - MC 1000.

Preparado por Marcelo Coelho Silva.

## Confirmação

**Troca declarada:** o título pedido para esta pasta era **Diplomacy**,
mas nenhuma edição ZX81 de Diplomacy se confirmou nas buscas públicas
(listas NVG/WOS de snaps ZX81, Sinclair Library/ZXDB, Timex/Sinclair
Computers, zx81stuff e Spectrum Computing). As edições conhecidas são
de outras máquinas: ZX Spectrum (Virgin/Leisure Genius), IBM PC, TRS-80
e Commodore 64 (Avalon Hill, 1984) e o *Diplomacy Games Master* do
Sinclair QL. O slug `diplomacy` também não constava no
`CATALOGO-ZX81.md` nem no repo do conjunto. A pasta foi renomeada de
`diplomacy/` para `zx-chess-ii/`.

Substituto confirmado: **ZX Chess II**, da **Artic Computing**, **1981**,
para ZX81 16K (Sinclair Library/ZXDB; resenhado na *ZX Computing* nº 3,
outubro de 1982, ao lado do xadrez da Psion, e citado na *Sinclair
User*). É distinto dos xadrezes já convertidos no conjunto (1K ZX Chess,
Psion Chess e Super Chess). O slug `zx-chess-ii` estava ausente do
catálogo, do repo e das pastas paralelas da sequência 123 (`risk`,
`jeopardy`, `family-quiz`).

Recriação original das regras públicas do xadrez, em C com z88dk
`+mc1000`: sem ROM, código ou arte copiados. Textos em pt-BR sem
acentos (charset da máquina).

## Como se joga

Você contra a CPU, de brancas ou de pretas, em 3 níveis. Peças pelas
iniciais em português: **P** peão, **C** cavalo, **B** bispo, **T**
torre, **D** dama, **R** rei. Na CG6 as brancas são amarelas e as
pretas vermelhas sobre casas verdes/azuis; na RG6, placa clara é peça
branca e placa escura é peça preta; na SG6, placa amarela é branca e
vermelha é preta, com a letra em preto.

Mova o cursor até a sua peça, aperte **M** (ou fogo) para selecionar,
mova até a casa de destino e aperte **M** de novo. Lance ilegal é
recusado com aviso. Valem as regras completas: roque (só sem xeque e
sem passar por casa atacada), en passant, xeque, xeque-mate e
afogamento (empate). **D** desiste (teclado).

Níveis da CPU: **1** ganancioso com ruído (captura o que pode, erra
bastante), **2** olha a sua melhor resposta antes de mover, **3** como
o 2, sem o ruído. A CPU avalia material e avanço dos peões.

## Adaptações declaradas

- **Promoção automática a dama**: peão que chega à última fileira vira
  dama, sem escolha de peça (subpromoção fica fora).
- **Empate por 100 meios-lances** sem captura nem movimento de peão;
  repetição tripla não é detectada.
- Sem relógio de xadrez, sem análise, sem montar posição e sem salvar
  partida — o original tinha níveis e opções que aqui viram os 3 níveis
  e a escolha de cor.
- Lista de lances gerada com teto de 71 lances pseudo-legais por
  posição (suficiente nas posições normais; posições artificiais com
  muitas damas podem truncar a lista da CPU).
- A linha `VOCE BRANCAS 0` mostra a sua cor e o total de capturas da
  partida (suas e da CPU somadas).

## Controles

Título: **A** cor (brancas/pretas), **Z** nível 1–3, **2** som
ligado/desligado, **H** ajuda. **M**/ENTER/espaço começa no teclado;
fogo (ou qualquer direção) do joystick 1 começa no joystick. Quem
começa escolhe: não misture teclado e joystick na mesma partida. No
joystick, Q é o baixo (mesma linha da matriz), por isso Q não é tecla
de jogo.

Jogo: **O/P/A/Z** movem o cursor e **M** seleciona/move; no joystick,
as direções movem e o fogo seleciona/move. **D** desiste (teclado).
**:** pausa no teclado (**:** volta, **T** título); esquerda+direita
pausa e volta no joystick. No fim da partida, **M** (ou fogo) começa
outra e **T** volta ao título (teclado).

Modo de jogo do MC-1000, IRQ própria de ticks, teclado lido direto da
matriz pelo AY-3-8910 com o registrador 7 reescrito a cada varredura,
desenho incremental (só as casas que mudam) sem flicker.

## Versões e fitas

Três versões, cada uma com a fita principal (gaming, `TLOAD`) e a
reserva BASIC (`LOAD` + `RUN`) — 6 builds, 12 fitas WAV/CAS:

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida (128×192, 4 cores) | `zx-chess-ii.wav/.cas` | `zx-chess-ii-basic.wav/.cas` |
| RG6 fiel monocromática (256×192, preto sobre branco) | `zx-chess-ii-mono.wav/.cas` | `zx-chess-ii-mono-basic.wav/.cas` |
| SG6 em blocos (64×48 elementos, tela toda em blocos) | `zx-chess-ii-sg6.wav/.cas` | `zx-chess-ii-sg6-basic.wav/.cas` |

Na SG6 o A/S do MC-1000 é global (porta $80): não há mistura de texto
com blocos célula a célula, então tabuleiro, peças e placar são
desenhados em blocos (casas de 4×3 elementos, alinhadas às linhas de
byte da SG6), como no restante do conjunto.

Para carregar: copie o `.wav` para a pasta `roms` ao lado do
`mc1000.zip`, ligue a máquina até o prompt do BASIC, monte e rebobine a
fita (Gerenciador de Arquivos → Cassette), digite `TLOAD` e aperte Play
no Controle da Fita — a tela fica parada enquanto a máquina escuta,
isso é esperado. Reserva: monte a fita `-basic`, digite `LOAD`, Play,
depois `RUN` (rebobine antes de tentar de novo).

Previews: `preview.png`, `preview-mono.png`, `preview-sg6.png`
(tabuleiro) e `preview-title.png`, `preview-title-mono.png`,
`preview-title-sg6.png` (título), conferidos visualmente — a mono é
preta sobre branco.

## Construção e teste

`./build.sh` recompila os 6 builds com o z88dk local do projeto do
Freeway (ou o do PATH) e confere `BSS_END < $4000` (16 KB) em todos:

- `zx-chess-ii.bin` 15006 bytes, BSS_END=$3B9E
- `zx-chess-ii-basic.bin` 14759 bytes, BSS_END=$3D7C
- `zx-chess-ii-mono.bin` 15130 bytes, BSS_END=$3C1A
- `zx-chess-ii-mono-basic.bin` 14883 bytes, BSS_END=$3DF8
- `zx-chess-ii-sg6.bin` 15436 bytes, BSS_END=$3D4C
- `zx-chess-ii-sg6-basic.bin` 15189 bytes, BSS_END=$3F2A

Smoke test Z80 sem pokes (só leitura de variáveis), mesmo roteiro nas 3
versões: `tests/smoke_z80.py <binário>` com o Python do venv
`~/workspace/zacman-smoke-venv`. Resultado: **39/39 verificações em cada
versão** (CG6, RG6 mono e SG6). O roteiro cobre opções A/Z/2, ajuda,
pausa, posição inicial (32 peças, 2 reis, 20 lances legais, direitos de
roque), lance ilegal recusado (e2–e5), e2–e4 com resposta da CPU e
vários lances seguintes conferindo `legal_no` e xeque contra um gerador
de lances independente em Python (com roque, en passant e promoção nas
regras), conservação de peças/reis contra o contador de capturas,
desistência, nova partida e joystick (Q desce o cursor, fogo
seleciona/move, esquerda+direita pausa), sem violação do registrador 7
do AY.

O que o smoke **não** prova: carga de fita, cores exatas, ritmo (a CPU
nos níveis 2–3 pensa mais) e teclado/joystick no MAME4droid e no
hardware real são teste de Marcelo. A versão SG6 não tem teste em
hardware e o EMU1000 não renderiza SG6.
