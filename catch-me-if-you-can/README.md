# Catch Me If You Can — ZX81 → MC-1000

Preparado por Marcelo Coelho Silva.

## Original (troca declarada)

O cogitado **Musical Chairs** (dança das cadeiras) não tem
edição ZX81/TS1000 confirmada nas buscas (NVG/WOS, INDEX
TSLIB/NVG, Sinclair Library, Timex/Sinclair Computers,
zx81stuff) — só a brincadeira de festa e versões modernas
de outras plataformas. Substituto: **Catch Me If You Can**,
do pacote **1K Games** da Artic Computing para ZX81/TS1000
sem expansão (1982; consta na lista de jogos do
Timex/Sinclair Computers). Na descrição pública do pacote,
o jogador move um **X** para pegar um **O** que anda pela
tela. Slug `catch-me-if-you-can` conferido livre no
catálogo, no `repo/` e na sequência 133 antes de fixar e
antes de escrever (a pasta reservada `musical-chairs/` foi
renomeada). Recriação original das regras públicas, sem
ROM, código, arte ou textos copiados.

## Mecânica

Arena fechada: você é o X e o O anda pela arena, fugindo
quando você chega perto (e vagando quando está longe).
Encostar no O pega: 100 pontos mais bônus de 5 por segundo
restante. Cada pegada tem tempo (cerca de 35 s no normal,
menos a cada pegada e na velocidade rápida); estourar o
tempo custa uma das 3 vidas e o O reaparece longe. O O
acelera a cada pegada. Vence quem pegar a cota da opção Z
(10/15/5 pegadas) antes de perder as vidas.

Opções no título: **A** velocidade (lento/normal/rápido),
**Z** meta (10/15/5), **2** som ligado/desligado,
**H** ajuda, **M**/ENTER joga no teclado, fogo do
joystick 1 joga no joystick. No jogo: **O/P/A/Z** move,
**M** corre (joystick: direções + fogo corre), **D**
desiste, **:** pausa (joystick: esquerda+direita
pausa/volta). Teclado e joystick não se misturam; **Q** é
o baixo do joystick 1, não é tecla de movimento.

Adaptações declaradas: do original de 1K só sobrevivem nas
descrições públicas o X, o O e a perseguição; cota de
pegadas, tempo por pegada, 3 vidas, bônus, fuga do O,
corrida com fogo/M e aceleração progressiva são acréscimos
desta conversão para dar partida completa.

## Versões e builds

Três versões, cada uma com fita principal (modo de jogo,
`TLOAD`) e reserva BASIC (`LOAD` + `RUN`): 6 builds,
12 fitas WAV/CAS.

- CG6 colorida: `catch-me-if-you-can` (+ `-basic`)
- RG6 fiel monocromática, pretas sobre branco:
  `catch-me-if-you-can-mono` (+ `-mono-basic`)
- SG6 em blocos (tela toda em blocos; no MC-1000 o
  SG4/SG6 é global via porta $80, sem mistura
  texto+blocos célula a célula; placar em letras de bloco):
  `catch-me-if-you-can-sg6` (+ `-sg6-basic`)

`./build.sh` recompila os seis com o z88dk `+mc1000`
(toolchain local do Freeway) e confere BSS_END < $4000
(cabe em 16 KB) em todos:

| build | BSS_END |
|---|---|
| catch-me-if-you-can | $23A1 |
| catch-me-if-you-can-basic | $257F |
| catch-me-if-you-can-mono | $23C7 |
| catch-me-if-you-can-mono-basic | $25A5 |
| catch-me-if-you-can-sg6 | $2562 |
| catch-me-if-you-can-sg6-basic | $2740 |

Modo de jogo, desenho incremental sem flicker, teclado
direto da matriz AY (reg7 reescrito a cada varredura),
textos em pt-BR sem acentos. Previews: `preview.png`,
`preview-mono.png`, `preview-sg6.png` e os três
`preview-title*.png`, conferidos visualmente (mono preto
sobre branco; SG6 em blocos com X e O visíveis).

## Smoke

`tests/smoke_z80.py` (sem pokes, mesmo roteiro nas três
versões): **32/32** em CG6, **32/32** em RG6 e **32/32**
em SG6 — opções do título, ajuda, perseguição adaptativa
até pegar o O e vencer a cota de 5, movimentos, pausa,
desistência, volta ao título e joystick 1 pegando o O
(Q = baixo), sem violação de direção do AY reg7.

O smoke não prova: carga de fita, cores exatas, ritmo e
leitura de teclado/joystick no MAME4droid real são teste
de Marcelo; a versão SG6 não tem teste em hardware e o
EMU1000 não renderiza SG6. O caminho de tempo esgotado
(perda de vida) não é exercitado pelo smoke, que vence
pela cota; ele segue o mesmo interlúdio das pegadas.
