# Duck Duck Goose — ZX81 → MC-1000

Preparado por Marcelo Coelho Silva.

## Original (sem troca)

Edição ZX81 confirmada: jogo BASIC de reação **"Duck, Duck,
Goose"** para ZX81, de Steven Reid (reids4fun.com, janeiro de
2026). Na descrição pública dele, o computador passa pelos
patos ("duck... duck...") e em ponto aleatório grita "goose";
aí sorteia uma tecla vencedora e abre uma janela curta de
reação — apertar a tecla certa a tempo vence, senão perde.
É uma edição ZX81 moderna (homebrew), não um clássico
comercial dos anos 80; fica declarado. Slug `duck-duck-goose`
conferido livre no catálogo, no `repo/` e na sequência 132
antes de fixar e antes de escrever. Recriação original das
regras públicas, sem ROM, código, arte ou textos copiados.

## Mecânica

Roda de 12 patos. O tocador anda de pato em pato ("PATO...")
e, depois de 3 a 10 patos, grita "GANSO!": o pato da vez fica
vermelho e aparece a tecla sorteada (18 letras possíveis) com
uma barra de tempo no meio da roda. Apertar a tecla certa
antes de a barra acabar pega o ganso e pontua pela rapidez
(50 + 2 por unidade de tempo restante). Tecla errada, largada
falsa (apertar durante os patos) ou tempo esgotado custam
uma das 3 vidas. A janela encolhe a cada rodada. Vence quem
pegar a cota de gansos (5/10/15 rodadas, opção Z); perde sem
vidas ou estourando o limite de rodadas (cota + 6).

Opções no título: **A** velocidade (lento/normal/rápido),
**Z** rodadas (10/15/5), **2** som ligado/desligado,
**H** ajuda, **M**/ENTER joga no teclado, fogo do joystick 1
joga no joystick. No jogo: **D** desiste, **:** pausa
(joystick: esquerda+direita pausa/volta).

Teclado e joystick não se misturam: quem começa no teclado
responde com a tecla sorteada; quem começa no joystick 1
responde com a direção ou o fogo sorteados (CIMA/BAIXO/ESQ/
DIR/FOGO) — Q é o "baixo" do joystick 1, não tecla de jogo.

## Adaptações declaradas

- O original é texto corrido com rolagem; aqui virou roda de
  12 patos desenhada, com tocador, ganso destacado e barra
  de tempo — apresentação nova, regras de reação mantidas.
- Estrutura de partida (3 vidas, cota de gansos, pontos,
  opções de velocidade/rodadas, janela encolhendo) é acréscimo
  desta conversão; o original é uma rodada por vez.
- No joystick, a "tecla sorteada" vira direção/fogo sorteados,
  já que joystick não tem letras.
- Textos em pt-BR sem acentos (limite da fonte do conjunto).

## Versões e builds

Três versões, cada uma com fita principal gaming/`TLOAD` e
reserva BASIC `LOAD+RUN` — 6 builds, 12 fitas WAV/CAS:

| build | BSS_END |
|---|---|
| duck-duck-goose | $2347 |
| duck-duck-goose-basic | $2525 |
| duck-duck-goose-mono | $236D |
| duck-duck-goose-mono-basic | $254B |
| duck-duck-goose-sg6 | $2501 |
| duck-duck-goose-sg6-basic | $26DF |

Todos com BSS_END < $4000 (cabem em 16 KB). CG6 colorida
(porta $80 = $98), RG6 monocromática fiel preta sobre branco
($9E) e SG6 em blocos ($60; no MC-1000 o SG4/SG6 é global
via porta $80, sem mistura texto+blocos célula a célula —
placar e mensagens também em blocos). Modo de jogo, desenho
incremental sem flicker, teclado direto da matriz AY com o
reg7 reescrito. `./build.sh` recompila tudo e confere o BSS.

Previews: `preview.png`, `preview-mono.png`, `preview-sg6.png`
(janela do ganso) e `preview-title*.png` (título), conferidos
visualmente.

## Smoke test

`tests/smoke_z80.py <binário>` roda o mesmo roteiro nas três
versões, sem pokes: opções, ajuda, patos, ganso com tecla
sorteada, acerto, largada falsa, tecla errada, tempo
esgotado, nova partida, pausa, desistência e joystick
(direção/fogo, largada falsa, pausa esq+dir), com conferência
do reg7 do AY. Resultado: **39/39** em CG6, **39/39** em RG6
mono e **39/39** em SG6.

O smoke não prova carga de fita, cores exatas, ritmo nem
teclado/joystick no MAME4droid real — isso é teste de
Marcelo. A versão SG6 não tem teste em hardware e o EMU1000
não renderiza SG6; ela foi conferida no emulador Z80 do
smoke e no preview em blocos.
