# Docking the Spaceship — ZX81 → MC-1000

Preparado por Marcelo Coelho Silva.

## Original (troca declarada)

O cogitado **Four Square** (jogo de bola de rua, quatro
quadrados e um rei) não tem edição ZX81/TS1000 confirmada
nas buscas (NVG/WOS, INDEX TSLIB/NVG, Sinclair Library,
Timex/Sinclair Computers, zx81stuff) — só a brincadeira
tradicional. Substituto: **Docking the Spaceship**, da ICL,
na fita **Super Programs 7** do ZX81 (1982, ao lado de
Racetrack, Chase, NIM, Tower of Hanoi e Golf; registro no
National Museum of American History e na imprensa da
época). Na descrição pública, o jogador manobra a nave ao
redor da estação espacial e entra na baia de acoplagem,
com o momento (inércia) complicando a manobra. Slug
`docking-the-spaceship` conferido livre no catálogo, no
`repo/` e na sequência 135 antes de fixar e antes de
escrever (a pasta reservada `four-square/` foi renomeada).
Recriação original das regras públicas, sem ROM, código,
arte ou textos copiados.

## Mecânica

A nave começa à esquerda, alinhada com a baia aberta no
lado esquerdo da estação (à direita). **O/P/A/Z** (ou as
direções do joystick 1) disparam os jatos e aceleram a
nave; sem empurrão ela segue derivando com o momento, que
decai bem devagar — frear é empurrar para o lado contrário.
Entrar fundo na baia, no meio da abertura e devagar,
acopla e pontua (500 + combustível restante × 5 + tempo
restante × 2). Bater nos blocos da estação, nos detritos
que derivam (a partir do nível 2 e das rodadas seguintes),
ficar sem combustível parado longe da baia ou estourar o
tempo de 90 segundos da rodada custa uma das 3 vidas.
Três acoplagens vencem a partida; a baia muda de altura a
cada rodada.

Opções no título: **A** nível (1–3, manda nos detritos),
**Z** combustível (110/140/80), **2** som ligado/desligado,
**H** ajuda, **M**/ENTER joga no teclado, fogo do joystick
1 joga no joystick. No jogo: **D** desiste, **:** pausa.
Teclado e joystick não se misturam; **Q** é o baixo do
joystick 1, não é tecla de movimento.

Adaptações declaradas: da descrição pública sobrevivem a
manobra ao redor da estação, a entrada na baia e o momento;
combustível, tempo por rodada, 3 vidas, detritos, baia que
muda de altura, 3 acoplagens para vencer e a pontuação são
desta conversão para dar partida completa.

## Versões e builds

Três versões, cada uma com fita principal (modo de jogo,
`TLOAD`) e reserva BASIC (`LOAD` + `RUN`): 6 builds,
12 fitas WAV/CAS.

- CG6 colorida: `docking-the-spaceship` (+ `-basic`)
- RG6 fiel monocromática, pretas sobre branco:
  `docking-the-spaceship-mono` (+ `-mono-basic`)
- SG6 em blocos (tela toda em blocos; no MC-1000 o
  SG4/SG6 é global via porta $80, sem mistura
  texto+blocos célula a célula; placar em letras de bloco):
  `docking-the-spaceship-sg6` (+ `-sg6-basic`)

`./build.sh` recompila os seis com o z88dk `+mc1000`
(toolchain local do Freeway) e confere BSS_END < $4000
(cabe em 16 KB) em todos:

| build | BSS_END |
|---|---|
| docking-the-spaceship | $2A20 |
| docking-the-spaceship-basic | $2BFE |
| docking-the-spaceship-mono | $2A4A |
| docking-the-spaceship-mono-basic | $2C28 |
| docking-the-spaceship-sg6 | $2BCC |
| docking-the-spaceship-sg6-basic | $2DAA |

Modo de jogo, desenho incremental sem flicker, teclado
direto da matriz AY (reg7 reescrito a cada varredura),
textos em pt-BR sem acentos. Previews: `preview.png`,
`preview-mono.png`, `preview-sg6.png` e os três
`preview-title*.png`, conferidos visualmente (mono preto
sobre branco; SG6 em blocos com nave, estação e baia
visíveis).

## Smoke

`tests/smoke_z80.py` (sem pokes, mesmo roteiro nas três
versões): **31/31** em CG6, **31/31** em RG6 e **31/31**
em SG6 — opções do título (nível, combustível, som),
ajuda, empurrão gastando combustível, deriva por momento
sem empurrão, pilotagem por realimentação (lendo posição
e velocidade, sem pokes) até acoplar na baia e pontuar,
detrito na rodada 2, pausa, desistência, volta ao título
e joystick 1 empurrando e acoplando (Q = baixo), sem
violação de direção do AY reg7.

O smoke não prova: carga de fita, cores exatas, ritmo e
leitura de teclado/joystick no MAME4droid real são teste
de Marcelo; a versão SG6 não tem teste em hardware e o
EMU1000 não renderiza SG6. Os caminhos de batida, falta
de combustível e fim de tempo não são exercitados pelo
smoke, que acopla e desiste; eles seguem a mesma perda de
vida e reinício de rodada.
