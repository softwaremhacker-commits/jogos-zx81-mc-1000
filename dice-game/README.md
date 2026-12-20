# Dice Game — ZX81 → CCE MC-1000

Sequência 126 do conjunto ZX 81 - MC 1000.

Preparado por Marcelo Coelho Silva.

## Troca declarada

O cogitado era **Farkle** (jogo de dados), mas não há edição
ZX81/TS1000 confirmada nas buscas (NVG/WOS, INDEX TSLIB/NVG, Sinclair
Library, Timex/Sinclair Computers e zx81stuff): o Farkle só aparece em
versões modernas. O primeiro substituto cogitado, *Another Dice Game*,
colidiu com outro conversor da sequência 126 que escolheu o mesmo
título, e foi abandonado para não duplicar a conversão.

Substituto confirmado: **Dice Game**, programa ZX81/TS1000 (198x)
registrado no Timex/Sinclair Computers: banca inicial de 30, aposta de
até a banca num número de 1 a 6, três dados rolados e cada dado igual
ao número escolhido paga o valor da aposta. O slug `dice-game` estava
livre no `CATALOGO-ZX81.md`, no repo do conjunto e nas pastas da
sequência 126.

Recriação original das regras públicas, em C com z88dk `+mc1000`: sem
ROM, código ou arte copiados. Textos em pt-BR sem acentos (charset da
máquina).

## Como se joga

- Escolha um **número de 1 a 6** e uma **aposta**; role os **três
  dados**.
- A aposta é descontada da banca e **cada dado igual ao número paga a
  aposta** de volta: 0 acertos perde a aposta, 1 acerto empata, 2
  acertos lucram uma aposta e o **triplo** lucra duas.
- A partida acaba quando a banca atinge a **meta** (vitória) ou
  **zera**.

## Adaptações declaradas

- Aposta de **1 a 10** (limitada à banca), em vez de qualquer valor até
  a banca como no original.
- Título com opções: banca inicial **30/60/100** (padrão fiel 30) e
  meta **60/100/200**; meta atingida ou banca zerada encerra a partida
  (o original só encerrava na falência).
- **D** encerra a partida com a banca atual (desistência).
- Sem salvar partida; contadores de rolagens, acertos e triplos são da
  sessão.

## Controles

Título: **A** banca 30/60/100, **Z** meta 60/100/200, **2** som
ligado/desligado, **H** ajuda. **M**/ENTER/espaço começa no teclado;
fogo (ou qualquer direção) do joystick 1 começa no joystick. Quem
começa escolhe: não misture teclado e joystick na mesma partida. No
joystick, Q é o baixo (mesma linha da matriz), por isso Q não é tecla
de jogo.

Jogo: **O/P** (ou esquerda/direita) escolhe o número, **A/Z** (ou
cima/baixo) ajusta a aposta, **dígitos 1–6** escolhem o número direto
(teclado), **M** (ou fogo) rola os três dados, **D** desiste
(teclado). **:** pausa no teclado (**:** volta, **T** título);
esquerda+direita pausa e volta no joystick. No fim da partida, **M**
(ou fogo) começa outra e **T** volta ao título (teclado).

Modo de jogo do MC-1000, IRQ própria de ticks, teclado lido direto da
matriz pelo AY-3-8910 com o registrador 7 reescrito a cada varredura,
desenho incremental (só número, dados e placar que mudam) sem flicker.

## Versões e fitas

Três versões, cada uma com a fita principal (gaming, `TLOAD`) e a
reserva BASIC (`LOAD` + `RUN`) — 6 builds, 12 fitas WAV/CAS:

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida (128×192, 4 cores) | `dice-game.wav/.cas` | `dice-game-basic.wav/.cas` |
| RG6 fiel monocromática (256×192, preto sobre branco) | `dice-game-mono.wav/.cas` | `dice-game-mono-basic.wav/.cas` |
| SG6 em blocos (64×48 elementos, tela toda em blocos) | `dice-game-sg6.wav/.cas` | `dice-game-sg6-basic.wav/.cas` |

Na CG6, o número escolhido e os dados que acertaram ficam vermelhos;
na RG6, placas brancas de contorno preto sobre fundo branco (escolhido
e acertos invertem para preto, com pontos brancos); na SG6, números,
dados e placar são desenhados em blocos. Na SG6 o A/S do MC-1000 é
global (porta $80): não há mistura de texto com blocos célula a
célula.

Para carregar: copie o `.wav` para a pasta `roms` ao lado do
`mc1000.zip`, ligue a máquina até o prompt do BASIC, monte e rebobine a
fita (Gerenciador de Arquivos → Cassette), digite `TLOAD` e aperte Play
no Controle da Fita — a tela fica parada enquanto a máquina escuta,
isso é esperado. Reserva: monte a fita `-basic`, digite `LOAD`, Play,
depois `RUN` (rebobine antes de tentar de novo).

Previews: `preview.png`, `preview-mono.png`, `preview-sg6.png` (jogo) e
`preview-title.png`, `preview-title-mono.png`,
`preview-title-sg6.png` (título), conferidos visualmente — a mono é
preta sobre branco.

## Construção e teste

`./build.sh` recompila os 6 builds com o z88dk local do projeto do
Freeway (ou o do PATH) e confere `BSS_END < $4000` (16 KB) em todos:

- `dice-game.bin` 8124 bytes, BSS_END=$20BC
- `dice-game-basic.bin` 7877 bytes, BSS_END=$229A
- `dice-game-mono.bin` 8320 bytes, BSS_END=$2180
- `dice-game-mono-basic.bin` 8073 bytes, BSS_END=$235E
- `dice-game-sg6.bin` 8535 bytes, BSS_END=$2257
- `dice-game-sg6-basic.bin` 8288 bytes, BSS_END=$2435

Smoke test Z80 sem pokes (só leitura de variáveis), mesmo roteiro nas 3
versões: `tests/smoke_z80.py <binário>` com o Python do venv
`~/workspace/zacman-smoke-venv`. Resultado: **41/41 verificações em cada
versão** (CG6, RG6 mono e SG6). O roteiro cobre opções A/Z/2, ajuda,
pausa, escolha de número e aposta (inclusive tetos), 10 rolagens
conferidas contra um modelo independente das regras em Python (dados
de 1 a 6, acertos contados no número alvo, líquido de
(acertos − 1) × aposta e banca resultante), desistência, nova partida
e joystick (escolha, aposta com Q de baixo, fogo rola,
esquerda+direita pausa), sem violação do registrador 7 do AY.

O que o smoke **não** prova: carga de fita, cores exatas, ritmo e
teclado/joystick no MAME4droid e no hardware real são teste de
Marcelo. A versão SG6 não tem teste em hardware e o EMU1000 não
renderiza SG6.
