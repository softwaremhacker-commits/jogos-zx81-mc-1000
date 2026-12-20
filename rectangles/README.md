# Rectangles — ZX81 → CCE MC-1000

Sequência 127 do conjunto ZX 81 - MC 1000.

Preparado por Marcelo Coelho Silva.

## Troca declarada

O cogitado era **Stratego** (tabuleiro de estratégia com peças
ocultas), mas não há edição ZX81/TS1000 confirmada nas buscas
(NVG/WOS, INDEX TSLIB/NVG, Sinclair Library, Timex/Sinclair
Computers e zx81stuff): a Sinclair Library lista *Stratego* só
para ZX Spectrum 48K (Accolade, não lançado) e *Stratego 2K*
(2010, também Spectrum).

Substituto confirmado: **Rectangles**, de Michael Orwin, na
*Cassette Two* (10 jogos em BASIC para ZX81 16K, anunciada na
Sinclair User de novembro de 1982, ao lado de Reversi, Awari,
Laser Bases, Word Mastermind, Crash, Roulette, Pontoon, Penny
Shoot e Gun Command — todos já convertidos neste conjunto,
exceto ele). O slug `rectangles` estava livre no
`CATALOGO-ZX81.md`, no repo do conjunto e nas pastas da
sequência 127 (conferido antes de fixar o substituto e de novo
antes de escrever).

A resenha da *Cassette Two* (Graham Charlton) diz que as
instruções do Rectangles vinham numa folha separada, que ele
não conseguiu entender como jogar nem rodando o programa, e
que o programa tinha tela cheia e um pouco de código de
máquina para acelerar. As regras originais não sobrevivem nas
descrições públicas; a mecânica abaixo é, portanto, uma
**recriação declarada** a partir do nome e da tela cheia, não
uma reprodução das regras perdidas. Sem ROM, código ou arte
copiados; C original com z88dk `+mc1000`. Textos em pt-BR sem
acentos (charset da máquina).

## Como se joga

- Tabuleiro de **12×8 casas** em tela cheia. Você e a CPU se
  alternam cercando **retângulos** de casas livres.
- Marque um **canto**, mova o cursor até o canto oposto e
  confirme: o retângulo (no máximo **5×4**, só sobre casas
  livres) fica seu e a **área vira pontos**.
- Depois de cada jogada sua, a CPU cerca o retângulo dela.
- No fim das rodadas (ou quando o tabuleiro enche), vence quem
  cercou a **maior área total**; empate é possível.

## Adaptações declaradas

- Mecânica recriada (ver acima): disputa de território por
  retângulos contra a CPU, em vez das regras originais
  desconhecidas.
- Título com opções: **nível da CPU 1–3** (1: retângulo válido
  ao acaso com área até 8; 2: maior área até 12; 3: maior área
  até 20, com desempate ao acaso) e **rodadas 6/10/14**
  (padrão 10), além de som ligado/desligado e ajuda.
- **X** cancela o canto marcado; **D** desiste da partida.
- Sem salvar partida; vitórias e derrotas são da sessão.

## Controles

Título: **A** nível 1–3, **Z** rodadas 6/10/14, **2** som
ligado/desligado, **H** ajuda. **M**/ENTER/espaço começa no
teclado; fogo (ou qualquer direção) do joystick 1 começa no
joystick. Quem começa escolhe: não misture teclado e joystick
na mesma partida. No joystick, Q é o baixo (mesma linha da
matriz), por isso Q não é tecla de jogo.

Jogo: **O/P** (ou esquerda/direita) e **A/Z** (ou cima/baixo)
movem o cursor, **M** (ou fogo) marca o canto e confirma o
retângulo, **X** cancela o canto e **D** desiste (teclado).
**:** pausa no teclado (**:** volta, **T** título);
esquerda+direita pausa e volta no joystick. No fim da partida,
**M** (ou fogo) começa outra e **T** volta ao título (teclado).

Modo de jogo do MC-1000, IRQ própria de ticks, teclado lido
direto da matriz pelo AY-3-8910 com o registrador 7 reescrito
a cada varredura, desenho incremental (cursor, seleção e
placar) sem flicker.

## Versões e fitas

Três versões, cada uma com a fita principal (gaming, `TLOAD`)
e a reserva BASIC (`LOAD` + `RUN`) — 6 builds, 12 fitas
WAV/CAS:

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida (128×192, 4 cores) | `rectangles.wav/.cas` | `rectangles-basic.wav/.cas` |
| RG6 fiel monocromática (256×192, preto sobre branco) | `rectangles-mono.wav/.cas` | `rectangles-mono-basic.wav/.cas` |
| SG6 em blocos (64×48 elementos, tela toda em blocos) | `rectangles-sg6.wav/.cas` | `rectangles-sg6-basic.wav/.cas` |

Na CG6, seus retângulos são azuis, os da CPU vermelhos e a
seleção amarela sobre fundo verde; na RG6, os seus são pretos
sólidos e os da CPU contornos pretos com ponto, sobre branco;
na SG6, tabuleiro, retângulos e placar são desenhados em
blocos. Na SG6 o A/S do MC-1000 é global (porta $80): não há
mistura de texto com blocos célula a célula.

Para carregar: copie o `.wav` para a pasta `roms` ao lado do
`mc1000.zip`, ligue a máquina até o prompt do BASIC, monte e
rebobine a fita (Gerenciador de Arquivos → Cassette), digite
`TLOAD` e aperte Play no Controle da Fita — a tela fica parada
enquanto a máquina escuta, isso é esperado. Reserva: monte a
fita `-basic`, digite `LOAD`, Play, depois `RUN` (rebobine
antes de tentar de novo).

Previews: `preview.png`, `preview-mono.png`, `preview-sg6.png`
(jogo) e `preview-title.png`, `preview-title-mono.png`,
`preview-title-sg6.png` (título), conferidos visualmente — a
mono é preta sobre branco.

## Construção e teste

`./build.sh` recompila os 6 builds com o z88dk local do
projeto do Freeway (ou o do PATH) e confere `BSS_END < $4000`
(16 KB) em todos:

- `rectangles.bin` 10799 bytes, BSS_END=$2B2F
- `rectangles-basic.bin` 10552 bytes, BSS_END=$2D0D
- `rectangles-mono.bin` 11149 bytes, BSS_END=$2C8D
- `rectangles-mono-basic.bin` 10902 bytes, BSS_END=$2E6B
- `rectangles-sg6.bin` 11133 bytes, BSS_END=$2C7D
- `rectangles-sg6-basic.bin` 10886 bytes, BSS_END=$2E5B

Smoke test Z80 sem pokes (só leitura de variáveis), mesmo
roteiro nas 3 versões: `tests/smoke_z80.py <binário>` com o
Python do venv `~/workspace/zacman-smoke-venv`. Resultado:
**41/41 verificações em cada versão** (CG6, RG6 mono e SG6).
O roteiro cobre opções A/Z/2, ajuda, cursor nas quatro
direções, marcação de canto, seleção 5×4 de área 20 válida,
confirmação pontuando 20 com as 20 casas do jogador no
tabuleiro, resposta da CPU pontuando a própria área, canto em
casa ocupada recusado, cancelamento com X, pausa, desistência,
partida completa de 6 rodadas conferida contra o tabuleiro
(placar, casas de cada lado e resultado coerentes) e joystick
(cursor nas quatro direções com Q de baixo, fogo marca e
confirma, esquerda+direita pausa), sem violação do
registrador 7 do AY.

O smoke não prova carga de fita, cores exatas, ritmo nem
leitura de teclado/joystick no MAME4droid real — isso é teste
de Marcelo no aparelho. A versão SG6 não tem como ser
conferida em hardware por aqui e o EMU1000 não renderiza SG6;
ela foi conferida só pelo smoke e pelo preview em blocos.
