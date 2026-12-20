# Barricade — ZX81/TS1000 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 126 do conjunto **ZX 81 - MC 1000**.

## Confirmação do título (troca declarada)

**Aggravation não se confirmou como edição
ZX81/TS1000**: buscas nas listas NVG/WOS de snaps
ZX81, no INDEX TSLIB/NVG, na Sinclair Library, no
Timex/Sinclair Computers e no zx81stuff só
trouxeram o jogo de tabuleiro físico (1962, bolinhas
em corrida tipo Ludo — família já convertida em
Ludo, Mensch Ärgere Dich Nicht e Parcheesi). Sem
edição ZX81 confirmada, o slug não foi usado.

Substituto: **Barricade**, da **Small System
Software**, para **TS1000 16K**, catalogado no
Timex/Sinclair Computers: "rompa a barricada de 5
muros com a bola veloz e a raquete controlada pelo
teclado; prenda a bola entre os muros e veja-a
destruir os 100 blocos". O slug `barricade` estava
ausente do `CATALOGO-ZX81.md`, do `repo/` e das
pastas paralelas da sequência 126 (candy-land,
farkle, mille-bornes).

Recriação original a partir da descrição pública:
sem ROM, código ou arte copiados. Textos do jogo em
pt-BR sem acentos.

## O jogo

Quebra-blocos com barricada: **100 blocos** (10×10)
no topo, protegidos por **5 muros** horizontais de
8 segmentos com resistência 1–3 (cor indica) e um
vão por muro, em posição alternada. A bola precisa
romper os muros — ou achar os vãos — e ficar
**presa entre os muros e os blocos**, destruindo-os
sem precisar da raquete, até abrir caminho de volta.

- Bloco: **10 pontos**. Segmento de muro: **5**.
  Limpar os 100: **+100** e próximo nível (muros
  reconstruídos, vãos deslocados, bola mais rápida).
- Rebote na raquete com ângulo conforme o ponto de
  contato; bola que cai custa uma vida.
- **Adaptações declaradas:** resistência e vãos dos
  muros, pontuação, níveis sem fim, opções de
  velocidade/largura/vidas/nível inicial — a
  descrição pública só fixa 5 muros, 100 blocos,
  bola veloz e raquete pelo teclado.

## Controles e opções

No título: **A** velocidade da bola 1–3, **Z**
largura da raquete (32/24/16), **N** vidas 3/5,
**2** nível inicial 1–3, **H** ajuda.

- **Teclado:** **O/P** move a raquete, **M** (ou
  espaço) saca; **ENTER** pausa; **T** volta ao
  título.
- **Joystick 1:** esquerda/direita move, fogo saca
  (**Q** é o baixo do joystick 1).

Quem começa escolhe o controle (M/espaço = teclado,
fogo = joystick); **não misture** teclado e joystick
na mesma partida.

## Versões e fitas

Três versões, cada uma com fita principal
(`TLOAD`/gaming) e alternativa (BASIC `LOAD+RUN`):
6 builds, 12 fitas WAV/CAS com `.bin`/`.map`.

| Versão | Fitas | BSS_END gaming / BASIC |
|---|---|---|
| CG6 colorida | `barricade`, `barricade-basic` | $25EF / $27CD |
| RG6 fiel mono (pretas sobre branco) | `barricade-mono`, `barricade-mono-basic` | $25DA / $27B8 |
| SG6 blocos (tela toda em blocos, placar em blocos) | `barricade-sg6`, `barricade-sg6-basic` | $28CC / $2AAA |

Todos com BSS_END < $4000 (cabem em 16 KB).
`./build.sh` recompila os seis e confere o limite.

Modo de jogo, desenho incremental sem flicker,
teclado direto da matriz AY (reg7 reescrito a cada
varredura). No MC-1000 o SG6 é global via porta
$80, sem mistura texto+blocos célula a célula — o
placar SG6 é desenhado em blocos.

## Smoke test

`tests/smoke_z80.py <binário>` roda o mesmo roteiro
sem pokes nas 3 versões: opções A/Z/N/2, ajuda,
campo inicial (100 blocos, 35 segmentos), saque,
bot seguindo a bola com O/P (invariantes de
posição/placar amostradas), muros e blocos
atingidos, rebote na raquete, pausa, perda de vida
fugindo da bola, e joystick 1 sem misturar teclado.

Resultado: **37/37 nas três versões** (CG6, mono,
SG6). Previews conferidos visualmente:
`preview.png`, `preview-mono.png`, `preview-sg6.png`
e os três `preview-title*.png`.

O smoke **não prova**: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no MAME4droid
real — isso é teste de Marcelo. A SG6 não tem
teste em hardware e o EMU1000 não renderiza SG6;
a versão SG6 foi conferida só no harness do smoke.

Preparado por Marcelo Coelho Silva.
