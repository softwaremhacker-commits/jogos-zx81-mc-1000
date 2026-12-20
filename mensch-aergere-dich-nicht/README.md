# Mensch Ärgere Dich Nicht — ZX81 → CCE MC-1000

Sequência 124 do conjunto ZX 81 - MC 1000.

Preparado por Marcelo Coelho Silva.

## Confirmação

**Troca declarada:** o título pedido para esta pasta era **Sorry**, mas
nenhuma edição ZX81 de Sorry se confirmou nas buscas públicas (listas
NVG/WOS de snaps ZX81, Sinclair Library, Timex/Sinclair Computers,
zx81stuff e Spectrum Computing). Sorry é o jogo de tabuleiro físico
clássico (Waddingtons/Parker Brothers, desde os anos 1930); as edições
de computador conhecidas são de outras máquinas (DOS, 1988; Windows,
1998). O slug `sorry` também não constava no `CATALOGO-ZX81.md` nem no
repo do conjunto. A pasta foi renomeada de `sorry/` para
`mensch-aergere-dich-nicht/`.

Substituto confirmado: **Mensch Ärgere Dich Nicht**, para **ZX81 16K**,
**1987**, editora não registrada (Sinclair Library). É o clássico alemão
de corrida de peões da mesma família do Sorry/Ludo, mas distinto do
Ludo já convertido no conjunto: aqui não há casas seguras e valem as
obrigações de sair com o 6 e de liberar o campo A. O slug
`mensch-aergere-dich-nicht` estava ausente do catálogo, do repo e das
pastas paralelas da sequência 124 (`snap`, `old-maid`, `parcheesi`,
`penny-shoot`).

Recriação original das regras públicas clássicas, em C com z88dk
`+mc1000`: sem ROM, código, tabuleiro ou arte copiados. Textos em
pt-BR sem acentos (charset da máquina).

## Como se joga

Você (peões **V**, embaixo) contra 1 a 3 CPUs (peões **1**, **2** e
**3**), em 3 níveis. Cada jogador tem 4 peões: um começa no campo **A**
e três esperam na base do canto. A pista tem 40 casas em cruz; depois
da volta completa, o peão entra na meta da sua cor (4 casas, a–d).
Vence quem colocar os 4 peões na meta.

Regras clássicas aplicadas:

- Peão da base só sai com **6**, para o campo A — e sair é
  **obrigatório** quando o A está livre.
- Enquanto houver peão esperando na base, nenhum peão pode ficar
  parado no próprio campo A: ele tem de liberar a porta.
- **Sem casas seguras**: cair na casa de um peão adversário captura —
  ele volta para a base, inclusive no campo A adversário.
- Peões próprios nunca dividem casa; lance que cairia sobre peão
  próprio é ilegal para aquele peão.
- Tirar **6** joga de novo (sem penalidade por três seis seguidos).
- Sem nenhum peão na pista, são **3 tentativas** para tirar o 6.
- A meta pede **chegada exata**: passar da última casa não vale.
- Havendo lance legal, é obrigatório mover.

Na sua vez, aperte **M** (ou fogo) para rolar o dado, escolha o peão
com **O/P** ou **A/Z** (o peão escolhido ganha destaque) e confirme
com **M** (ou fogo). **D** desiste (teclado).

Níveis da CPU: **1** escolhe ao acaso entre os lances legais, **2**
ganancioso (captura, sai da base, entra na meta e avança), **3** como
o 2 e ainda evita parar a 1–6 casas à frente de um adversário e foge
do perigo quando pode.

## Adaptações declaradas

- Na meta, o peão pode **pular** peão próprio (só o destino bloqueia);
  a variante que proíbe pular na meta ficou fora.
- Com 2 jogadores, a CPU é a do lado oposto (cima); com 3, entram as
  CPUs da esquerda e de cima. Você sempre começa a partida.
- Se a obrigação (sair com 6 / liberar o A) não tiver lance possível
  (por exemplo, destino ocupado por peão próprio), os demais lances
  voltam a valer.
- Sem salvar partida e sem placar de vitórias entre sessões além do
  contador interno da sessão.

## Controles

Título: **A** jogadores 2–4, **Z** nível 1–3, **2** som
ligado/desligado, **H** ajuda. **M**/ENTER/espaço começa no teclado;
fogo (ou qualquer direção) do joystick 1 começa no joystick. Quem
começa escolhe: não misture teclado e joystick na mesma partida. No
joystick, Q é o baixo (mesma linha da matriz), por isso Q não é tecla
de jogo — no joystick, cima/baixo e esquerda/direita ciclam o peão e o
fogo rola/confirma.

Jogo: **M** rola o dado e confirma o peão, **O/P/A/Z** escolhem o
peão, **D** desiste (teclado). **:** pausa no teclado (**:** volta,
**T** título); esquerda+direita pausa e volta no joystick. No fim da
partida, **M** (ou fogo) começa outra e **T** volta ao título
(teclado).

Modo de jogo do MC-1000, IRQ própria de ticks, teclado lido direto da
matriz pelo AY-3-8910 com o registrador 7 reescrito a cada varredura,
desenho incremental (só as casas que mudam) sem flicker.

## Versões e fitas

Três versões, cada uma com a fita principal (gaming, `TLOAD`) e a
reserva BASIC (`LOAD` + `RUN`) — 6 builds, 12 fitas WAV/CAS:

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida (128×192, 4 cores) | `mensch-aergere-dich-nicht.wav/.cas` | `mensch-aergere-dich-nicht-basic.wav/.cas` |
| RG6 fiel monocromática (256×192, preto sobre branco) | `mensch-aergere-dich-nicht-mono.wav/.cas` | `mensch-aergere-dich-nicht-mono-basic.wav/.cas` |
| SG6 em blocos (64×48 elementos, tela toda em blocos) | `mensch-aergere-dich-nicht-sg6.wav/.cas` | `mensch-aergere-dich-nicht-sg6-basic.wav/.cas` |

Na CG6 você é amarelo, as CPUs são vermelha, azul e verde (letra
amarela); na RG6, placa preta é você e as CPUs alternam placa
preta/branca com a letra invertida; na SG6, tabuleiro, peões e placar
são desenhados em blocos. Na SG6 o A/S do MC-1000 é global (porta
$80): não há mistura de texto com blocos célula a célula.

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

- `mensch-aergere-dich-nicht.bin` 13907 bytes, BSS_END=$3753
- `mensch-aergere-dich-nicht-basic.bin` 13660 bytes, BSS_END=$3931
- `mensch-aergere-dich-nicht-mono.bin` 13807 bytes, BSS_END=$36EF
- `mensch-aergere-dich-nicht-mono-basic.bin` 13560 bytes, BSS_END=$38CD
- `mensch-aergere-dich-nicht-sg6.bin` 13981 bytes, BSS_END=$379D
- `mensch-aergere-dich-nicht-sg6-basic.bin` 13734 bytes, BSS_END=$397B

Smoke test Z80 sem pokes (só leitura de variáveis), mesmo roteiro nas 3
versões: `tests/smoke_z80.py <binário>` com o Python do venv
`~/workspace/zacman-smoke-venv`. Resultado: **38/38 verificações em cada
versão** (CG6, RG6 mono e SG6). O roteiro cobre opções A/Z/2, ajuda,
pausa, posição inicial (1 no A e 3 na base por jogador) e uma partida
longa em que cada rolagem humana confere o dado e a máscara de lances
legais contra um modelo independente das regras em Python (sair só com
6 obrigatório, liberar o A, sem casa segura, captura voltando à base,
chegada exata na meta), com invariantes de conservação e de casas não
divididas, até haver captura, saídas da base e peão na meta; depois
desistência, nova partida e joystick (fogo rola/confirma, Q/I ciclam o
peão, esquerda+direita pausa), sem violação do registrador 7 do AY.

O que o smoke **não** prova: carga de fita, cores exatas, ritmo e
teclado/joystick no MAME4droid e no hardware real são teste de
Marcelo. A versão SG6 não tem teste em hardware e o EMU1000 não
renderiza SG6.
