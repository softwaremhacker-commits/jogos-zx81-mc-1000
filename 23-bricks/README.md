# 23 Bricks — ZX 81 - MC 1000

Preparado por Marcelo Coelho Silva.

## Troca declarada

O cogitado **Hot Potato** (brincadeira de passar o objeto) nao tem
edicao ZX81/TS1000 confirmada nas buscas (NVG/WOS, Sinclair Library,
Timex/Sinclair Computers, zx81stuff): so aparecem a brincadeira de
festa e o *Hot Potato!* de Game Boy Advance (2001). Por isso ele foi
substituido por **23 Bricks**, de P. Nethercot e R. Rackstraw,
listado no banco de software ZX81/TS1000 do Timex/Sinclair Computers
como jogo de estrategia matematica: uma pilha de 23 tijolos, da qual
cada jogador tira 1, 2 ou 3 por vez. O slug `23-bricks` estava livre
no catalogo, no repo e nas pastas da sequencia 134 (conferido antes
de fixar o substituto e de novo antes de escrever). A pasta reservada
`hot-potato/` foi renomeada para `23-bricks/`.

Codigo e arte sao proprios, recriados da descricao publica da
mecanica; nenhuma ROM, codigo ou arte do original foi copiado.
Textos em pt-BR sem acentos.

## Mecanica e adaptacoes

- Pilha de 23 tijolos em piramide (3+4+5+5+6). Na sua vez, escolha
  tirar 1, 2 ou 3 tijolos (os selecionados acendem na pilha).
- **Quem tira o ultimo tijolo perde** (regra classica do jogo dos
  23; adaptacao declarada, pois a descricao localizada nao detalha
  a condicao de vitoria).
- Opcoes no titulo: **A** modo (contra o computador ou 2 jogadores
  no mesmo controle), **Z** nivel do computador (1 sorteia quase
  sempre, 2 erra metade das vezes, 3 joga otimo deixando 1, 5, 9,
  13, 17 ou 21), **2** quem comeca (voce/JOG 1 ou CPU/JOG 2),
  **H** ajuda, **M** joga.
- Placar: vitorias, derrotas e pontos (100 por vitoria mais 5 por
  tijolo tirado pelo jogador 1).
- Controles: teclado **O/P** escolhe quantos tirar, **M** ou
  **ENTER** confirma, **R** recomeca, **T** pausa (ENTER volta,
  T no pause volta ao titulo). Joystick 1: **Y/1** escolhe, fogo
  confirma e comeca; Q e o baixo do joystick e nao tem uso aqui
  (inerte, conferido no smoke). Nao misture teclado e joystick:
  quem comeca pelo fogo joga de joystick, quem comeca pelo M joga
  de teclado.
- Modo de jogo (gaming) com IRQ propria, teclado lido direto da
  matriz pelo AY-3-8910 (reg7 reescrito a cada varredura), desenho
  incremental sem flicker (so tijolos e linhas do placar que mudam
  sao redesenhados) e som pelo AY.

## Versoes e fitas

Tres versoes, cada uma com fita principal (gaming, `TLOAD`) e
reserva BASIC (`LOAD` + `RUN`): 6 builds, 12 fitas WAV/CAS.

| Versao | Fita principal | Reserva BASIC | BSS_END |
|---|---|---|---|
| CG6 colorida (128x192, 4 cores) | `23-bricks` | `23-bricks-basic` | $22DB / $24B9 |
| RG6 fiel monocromatica (pretas sobre branco) | `23-bricks-mono` | `23-bricks-mono-basic` | $2373 / $2551 |
| SG6 em blocos (tela toda em blocos, placar em blocos) | `23-bricks-sg6` | `23-bricks-sg6-basic` | $2431 / $260F |

Todos os BSS_END abaixo de $4000: cabe em 16 KB. Cada build tem
`.bin`, `.cas`, `.wav` e `.map` com o mesmo nome base.

Para carregar: copie o WAV para a pasta `roms` ao lado do
`mc1000.zip`, inicie a maquina ate o prompt do BASIC, monte e
rebobine a fita no Gerenciador de Arquivos > Cassette, digite
`TLOAD` e aperte Play no Controle da Fita. Reserva: monte a fita
`-basic`, digite `LOAD`, Play, depois `RUN` (rebobine antes de
tentar de novo).

Na SG6 o semigrafico e global (porta $80): nao ha mistura de texto
com blocos celula a celula, entao o placar tambem e desenhado em
blocos. O EMU1000 nao renderiza SG6 e nao ha teste em hardware.

## Build

`./build.sh` recompila os 6 builds com o z88dk `+mc1000` local do
projeto do Freeway (ou o do PATH), gera as 12 fitas e confere
BSS_END < $4000 em todos.

## Smoke test

`tests/smoke_z80.py <binario>` — **36/36 na CG6, 36/36 na RG6 e
36/36 na SG6**, sem pokes: titulo e opcoes (A/Z/2), ajuda, inicio,
Q inerte no teclado, escolha com O/P e limite ilegal, pausa e
retorno, partida otima completa (deixar 21, 17, 13, 9, 5, 1 ate a
CPU tirar o ultimo e perder), placar, jogar de novo, R recomeca,
volta ao titulo e joystick (fogo comeca, Y/1 escolhem, O e Q
inertes, fogo tira, CPU responde), sem violacao do reg7 do AY.
Os 6 previews (`preview*.png`) sao gerados pelo smoke e foram
conferidos visualmente, inclusive a RG6 preta sobre branco.

O smoke nao prova: carga de fita, cores exatas, ritmo e leitura de
teclado/joystick no MAME4droid real — isso e teste de Marcelo no
aparelho. A SG6 tambem nao tem prova em hardware nem no EMU1000
(que nao a renderiza); o preview SG6 vem da simulacao Z80.

## Arquivos

- `src/23-bricks.c` — fonte C original (z88dk `+mc1000`).
- `build.sh` — recompila tudo e confere o limite de 16 KB.
- `tests/smoke_z80.py` — smoke test Z80 sem pokes.
- `preview.png`, `preview-mono.png`, `preview-sg6.png` e os tres
  `preview-title*.png` — telas de jogo e de titulo das 3 versoes.
