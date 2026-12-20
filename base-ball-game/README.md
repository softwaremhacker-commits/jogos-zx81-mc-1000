# Base Ball Game — ZX81 para MC-1000

Preparado por Marcelo Coelho Silva.

## Troca declarada

O cogitado era **Kickball** (jogo de rua). Não há edição
ZX81/TS1000 confirmada nas buscas (NVG/WOS, Sinclair Library,
Timex/Sinclair Computers, zx81stuff): o Kickball conhecido é o
jogo de PC Engine de 1990, de rebater a bola com o pé e correr
as bases. O substituto temático é **Base Ball Game**, de
Hideyuki Kimura, listagem para ZX81 com 16K publicada na
revista japonesa Micom BASIC de setembro de 1982, descrita
publicamente pelo Gaming Alexandria. O slug `base-ball-game`
estava livre no catálogo, no `repo/` e na sequência 135.

## O jogo

Você contra o computador numa partida de beisebol de 5
entradas, como no original. Na sua vez de rebater, aperte
**B** para o arremesso sair e **B** de novo para rebater
quando a bola chegar perto do home. O resultado sai da tabela
de probabilidades do original: simples 1/6, dupla 1/10,
tripla 1/15, home run 1/15, foul 1/30, strikeout 1/10, fly
interno 1/6, fly externo 1/10 e grounder 1/5. Quem fizer mais
corridas vence.

Opções no título: **A** alterna CPU / 2 jogadores, **Z**
escolhe 3, 5 ou 9 entradas (5 é o padrão do original), **2**
escolhe quem rebate primeiro, **H** abre a ajuda, **M** começa
no teclado e o fogo do joystick começa no joystick. Durante o
jogo, **R** recomeça e **T** pausa (ENTER volta, T vai ao
título). No joystick, o fogo arremessa e rebate. Não misture
teclado e joystick na mesma partida; o Q é o "baixo" do
joystick 1 e não tem uso aqui.

## Adaptações declaradas

- O tempo da rebatida importa (no original, só apertar B
  sorteava o resultado): rebater no ponto certo transforma
  foul/strikeout da tabela em simples; cedo ou tarde demais é
  foul ball; não rebater é strike cantado.
- 3 strikes eliminam o rebatedor e 3 outs fecham a meia
  entrada; foul só conta strike até o segundo.
- Corredores avançam o número de bases da rebatida (simples
  avança 1, dupla 2, tripla 3, home run limpa as bases).
- Entradas 3/5/9, modo 2 jogadores no mesmo teclado/joystick
  e empate no fim vai para entrada extra.
- Código, desenho e textos próprios, em pt-BR sem acentos;
  nenhuma ROM, código ou arte do original foi copiado. Os
  defensores seguem a ideia do original (time que rebate e
  time de campo em figuras distintas), com desenho próprio.

## Versões e fitas

Três versões, cada uma com fita principal de modo de jogo
(`TLOAD`) e fita reserva BASIC (`LOAD` + `RUN`), 12 fitas
WAV/CAS no total, todas cabendo em 16 KB (BSS_END < $4000):

- Colorida CG6: `base-ball-game` e `base-ball-game-basic`
  (BSS_END $28B6 / $2A94).
- Monocromática fiel RG6, pretas sobre branco:
  `base-ball-game-mono` e `base-ball-game-mono-basic`
  (BSS_END $28D6 / $2AB4).
- Semigráfica SG6 em blocos, tela toda em blocos com placar
  em blocos: `base-ball-game-sg6` e `base-ball-game-sg6-basic`
  (BSS_END $2A4D / $2C2B). No MC-1000 o SG4/SG6 é global pela
  porta $80, sem mistura de texto e blocos célula a célula.

Cada build também deixa `.bin` e `.map` ao lado das fitas.
`./build.sh` recompila os seis builds com o z88dk local
(`+mc1000`) e confere o limite de 16 KB. Fonte em
`src/base-ball-game.c`.

## Testes

Smoke Z80 sem pokes (`tests/smoke_z80.py`), mesmo roteiro nas
três versões: **35/35 verificações em cada uma** (CG6, RG6 e
SG6), incluindo título, opções, ajuda, pausa, partida completa
de 3 entradas contra a CPU rebatendo no ponto, recomeço e
joystick. Seis previews PNG conferidos visualmente:
`preview.png`, `preview-mono.png`, `preview-sg6.png` e os três
`preview-title*.png`.

O smoke não prova carga de fita, cores exatas, ritmo nem
leitura de teclado/joystick no MAME4droid real — isso é teste
de Marcelo no aparelho. A versão SG6 não tem hardware de
referência aqui e o EMU1000 não renderiza SG6; ela foi
conferida só no smoke e no preview em blocos.
