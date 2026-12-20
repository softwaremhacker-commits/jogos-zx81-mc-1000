# 3 Card Brag — ZX81 → CCE MC-1000

Sequência 122 do conjunto ZX 81 - MC 1000.

Preparado por Marcelo Coelho Silva.

## Confirmação

**Troca declarada:** o título pedido para esta pasta era **Spades**, mas
nenhuma edição ZX81 de Spades se confirmou nas buscas públicas (listas
NVG/WOS de snaps ZX81, índice MIA do zx81stuff, Sinclair Library,
Timex/Sinclair Computers e Spectrum Computing — só aparecem menções ao
naipe de espadas em outros contextos). O slug `spades` também não constava
no `CATALOGO-ZX81.md` nem no repo do conjunto. A pasta foi renomeada de
`spades/` para `3-card-brag/`.

Substituto confirmado: **3 Card Brag**, da **Newline**, anunciado na
*Sinclair User* nº 3 (junho de 1982) e resenhado na nº 5 (agosto de 1982,
"Playing for high stakes: 3 Card Brag & Craps from Newline Software");
consta no índice MIA do zx81stuff (entrada 249, referência Sinclair User 3).
O slug `3-card-brag` estava ausente do catálogo, do repo e das pastas
paralelas da sequência 122 (`uno`, `euchre`, `canasta`).

Recriação original das regras públicas do brag de 3 cartas, em C com
z88dk `+mc1000`: sem ROM, código ou arte copiados. Textos em pt-BR sem
acentos (charset da máquina).

## Como se joga

Você contra 3 rivais da CPU, 500 fichas cada. Cada mão: ante de 10 de
cada jogador com fichas, 3 cartas para cada um (as suas abertas, as dos
rivais viradas, `XX`). Naipes E C O P (espadas, copas, ouros, paus);
X vale 10.

Ranking das mãos, da maior para a menor:

1. **Prial** — trinca; 3-3-3 é a maior de todas, depois A-A-A, K-K-K...
2. **Sequência de naipe** (running flush);
3. **Sequência** — A-2-3 é a maior, depois A-K-Q, K-Q-J...
4. **Flush** — 3 cartas do mesmo naipe;
5. **Par**;
6. **Carta alta**.

Na sua vez, escolha a ação com O/P e confirme com M:

- **COBRIR** — iguala a aposta atual;
- **SUBIR** — aumenta a aposta em 10 (teto de 80);
- **DESISTIR** — sai da mão e perde o que já apostou;
- **VER** — só com 2 jogadores ativos: paga o dobro da aposta atual e
  mostra as mãos; em empate, quem pagou para ver perde.

A mão termina quando resta 1 ativo (leva o pote sem mostrar), quando
alguém paga para ver, ou quando todos os ativos cobriram a aposta após a
última subida (mostra as mãos). A partida termina quando você fica sem
fichas para o ante ou quando os 3 rivais quebram.

## Adaptações declaradas

- Sem **blind** (aposta às cegas): todos jogam abertos, com as cartas dos
  rivais ocultas até a mostra.
- Sem **all-in** nem potes laterais: quem não tem fichas para cobrir só
  pode desistir; quem tem menos de 10 fichas fica fora das mãos seguintes.
- Aposta inicial de 10, subidas de 10 e teto de 80 (valores fixos, para
  caber na tela e no ritmo do jogo).
- Empate na mostra sem "ver" (teto coberto) favorece quem não fez a
  última subida, pela mesma lógica do "ver".
- Rivais com limiares simples por força da mão; no nível fácil cobrem
  quase sempre e só sobem com mão forte, no normal desistem de mão fraca
  conforme a aposta e pagam para ver com mão forte.
- A linha `F490 490 490 490` mostra as fichas suas e dos rivais, nessa
  ordem; `>` marca de quem é a vez.

## Controles

Título: **A** rival fácil/normal, **Z** velocidade, **2** som ligado/
desligado, **H** ajuda. **M**/ENTER/espaço começa no teclado; fogo (ou
qualquer direção) do joystick 1 começa no joystick. Quem começa escolhe:
não misture teclado e joystick na mesma partida. No joystick, Q é o
baixo (mesma linha da matriz), por isso Q não é tecla de jogo.

Jogo: **O/P** escolhe a ação, **M** confirma; no joystick, esquerda/
direita e cima/baixo escolhem (cima/baixo pulam uma linha do menu) e o
fogo confirma. **:** pausa no teclado (**:** volta, **T** título);
esquerda+direita pausa e volta no joystick. No fim da mão, **M** (ou
fogo) distribui a próxima e **T** volta ao título.

Modo de jogo do MC-1000, IRQ própria de ticks, teclado lido direto da
matriz pelo AY-3-8910 com o registrador 7 reescrito a cada varredura,
desenho incremental sem flicker.

## Versões e fitas

Três versões, cada uma com a fita principal (gaming, `TLOAD`) e a
reserva BASIC (`LOAD` + `RUN`) — 6 builds, 12 fitas WAV/CAS:

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida (128×192, 4 cores) | `3-card-brag.wav/.cas` | `3-card-brag-basic.wav/.cas` |
| RG6 fiel monocromática (256×192, preto sobre branco) | `3-card-brag-mono.wav/.cas` | `3-card-brag-mono-basic.wav/.cas` |
| SG6 em blocos (64×48 elementos, tela toda em blocos) | `3-card-brag-sg6.wav/.cas` | `3-card-brag-sg6-basic.wav/.cas` |

Na SG6 o A/S do MC-1000 é global (porta $80): não há mistura de texto com
blocos célula a célula, então placar, cartas e menu são desenhados em
blocos, como no restante do conjunto.

Para carregar: copie o `.wav` para a pasta `roms` ao lado do
`mc1000.zip`, ligue a máquina até o prompt do BASIC, monte e rebobine a
fita (Gerenciador de Arquivos → Cassette), digite `TLOAD` e aperte Play
no Controle da Fita — a tela fica parada enquanto a máquina escuta, isso
é esperado. Reserva: monte a fita `-basic`, digite `LOAD`, Play, depois
`RUN` (rebobine antes de tentar de novo).

Previews: `preview.png`, `preview-mono.png`, `preview-sg6.png` (mesa) e
`preview-title.png`, `preview-title-mono.png`, `preview-title-sg6.png`
(título), conferidos visualmente — a mono é preta sobre branco.

## Construção e teste

`./build.sh` recompila os 6 builds com o z88dk local do projeto do
Freeway (ou o do PATH) e confere `BSS_END < $4000` (16 KB) em todos:

- `3-card-brag.bin` 13158 bytes, BSS_END=$3466
- `3-card-brag-basic.bin` 12911 bytes, BSS_END=$3644
- `3-card-brag-mono.bin` 13186 bytes, BSS_END=$3482
- `3-card-brag-mono-basic.bin` 12939 bytes, BSS_END=$3660
- `3-card-brag-sg6.bin` 13650 bytes, BSS_END=$3652
- `3-card-brag-sg6-basic.bin` 13403 bytes, BSS_END=$3830

Smoke test Z80 sem pokes (só leitura de variáveis), mesmo roteiro nas 3
versões: `tests/smoke_z80.py <binário>` com o Python do venv
`~/workspace/.venvs/life-smoke`. Resultado: **37/37 verificações em cada
versão** (CG6, RG6 mono e SG6). O roteiro cobre opções A/Z/2, ajuda,
pausa, baralho de 52 sem repetição, 12 cartas distintas, avaliação das 4
mãos recomputada em Python (prial/sequência/flush/par/alta), ação ilegal
recusada (ver com mais de 2 ativos), mão completa com conservação das
2000 fichas, vencedor conforme o ranking, próxima mão e joystick
(Q desce no menu, fogo confirma, esquerda+direita pausa), sem violação
do registrador 7 do AY.

O que o smoke **não** prova: carga de fita, cores exatas, ritmo e
teclado/joystick no MAME4droid e no hardware real são teste de Marcelo.
A versão SG6 não tem teste em hardware e o EMU1000 não renderiza SG6.
