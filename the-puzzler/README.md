# The Puzzler — ZX81 → CCE MC-1000

Sequência 132 do conjunto ZX 81 - MC 1000.
Preparado por Marcelo Coelho Silva.

## Troca declarada (Freeze Tag → The Puzzler)

O cogitado **Freeze Tag** não tem edição ZX81/TS1000
confirmada: as buscas (NVG/WOS, Sinclair Library,
Timex/Sinclair Computers, zx81stuff) só encontram a
brincadeira infantil de pega-pega de congelar e jogos
modernos com esse nome — nada de ZX81, nem de ZX
Spectrum clássico. Por isso ele foi substituído por um
clássico confirmado ainda não convertido: **The
Puzzler**, da Timex Computer Corporation, para o
TS1000 (1982; consta da lista de jogos do ZX81 e do
catálogo Timex/Sinclair Computers, que o descreve como
duas variantes de quebra-cabeça de peças deslizantes
de larguras variadas, para rearranjar até casar com a
solução, com sistema de senha para proteger o
progresso salvo). Slug `the-puzzler` conferido livre no
catálogo, no `repo/` e nas pastas da sequência 132
antes de fixar o substituto e de novo antes de
escrever; a pasta reservada `freeze-tag/` foi
renomeada para `the-puzzler/`. Mecânica recriada dessa
descrição pública; código e arte próprios, sem ROM,
listagem ou arte copiados. Textos em pt-BR sem acentos.

## Como jogar

As peças numeradas começam embaralhadas, com um espaço
vazio. Deslize peças para o vazio até pôr tudo em
ordem (1, 2, 3, … da esquerda para a direita, de cima
para baixo), com o vazio no canto inferior direito. O
placar conta movimentos e tempo e mostra quantas peças
já estão no lugar certo; com o guia ligado, peça certa
muda de cor. A senha de 4 dígitos mostrada na partida
(primeiro dígito = grade, resto = semente) recria o
mesmo embaralhamento: no título, **S** e digite a
senha para retomar/desafiar alguém no mesmo tabuleiro.

- Teclado: **O/P** move o vazio para esquerda/direita,
  **A/Z** para cima/baixo, **M** embaralha de novo,
  **T** pausa (ENTER volta, T no pause vai ao título),
  **H** ajuda no título. No fim: **M** joga de novo,
  **T** título.
- Joystick 1: **Y/1** esquerda/direita, **I** sobe,
  **Q** desce o vazio, **fogo** embaralha de novo e
  joga de novo no fim (Q é o baixo só do joystick; é
  inerte no teclado). Não misture teclado e joystick na
  mesma partida — quem começa define o modo.
- Opções no título: **A** grade (3x3, 4x4 ou 5x3 — as
  larguras variadas do original), **Z** embaralhamento
  (20/60/150 movimentos), **2** guia de peças certas
  sim/não, **S** senha.

## Adaptações declaradas

As peças são numeradas e as grades são 3x3, 4x4 e 5x3;
o embaralhamento é feito por movimentos válidos a
partir da solução, então o tabuleiro é sempre solúvel
e nunca começa resolvido. O guia de cor nas peças
certas, a contagem de movimentos/tempo e a melhor
marca são acréscimos desta conversão. A senha do
original (proteção do progresso salvo) virou senha de
4 dígitos que recria grade e embaralhamento. Na SG6 o
tabuleiro inteiro vai em blocos, com placar e mensagens
em letras de bloco. Nenhum dado do programa original
foi usado.

## Versões e fitas

3 versões × 2 cargas = 6 builds, 12 fitas WAV/CAS:

- CG6 colorida (fundo azul, peças amarelas com número
  azul, peça certa verde, texto amarelo/vermelho):
  `the-puzzler` (gaming/`TLOAD`) e `the-puzzler-basic`
  (reserva BASIC `LOAD`+`RUN`).
- RG6 fiel monocromática (preta sobre branco):
  `the-puzzler-mono` e `the-puzzler-mono-basic`.
- SG6 em blocos (tela toda em blocos, placar em
  letras de bloco): `the-puzzler-sg6` e
  `the-puzzler-sg6-basic`.

Cada build tem `.bin`/`.map` ao lado das fitas.
BSS_END abaixo de $4000 (cabe em 16 KB) nos 6: CG6
$296E, CG6-basic $2B4C, RG6 $2A33, RG6-basic $2C11,
SG6 $2B4D, SG6-basic $2D2B. `./build.sh` recompila
tudo e confere.

Carga: copie o WAV para a pasta das ROMs, inicie no
BASIC, monte e rebobine a fita, digite `TLOAD` e dê
Play. Na reserva `-basic`: `LOAD`, Play, depois `RUN`
(rebobine antes de repetir).

Modo de jogo com IRQ própria, desenho incremental sem
flicker (só as duas peças do movimento são
redesenhadas), teclado direto da matriz AY (reg7
reescrito a cada varredura). Na SG6 a tela toda é em
blocos (A/S global na porta $80, sem mistura
texto+blocos célula a célula); placar e mensagens vão
em letras de bloco.

## Testes

Smoke test Z80 sem pokes (só leitura de variáveis),
mesmo roteiro nas 3 versões, com o venv
`~/workspace/.venvs/life-smoke`:
`tests/smoke_z80.py <binário>` — **36/36 na CG6,
36/36 na RG6 e 36/36 na SG6**. O roteiro confere
título/opções/ajuda, entrada por senha (1000) gerando
tabuleiro 3x3 válido e não resolvido, Q inerte no
teclado, movimento ilegal na borda contando, resolução
completa da partida (solução calculada por A* sobre o
tabuleiro lido, 20 movimentos) com vitória e melhor
marca, jogar de novo, pausa e volta ao título, grade
4x4 com peças 0–15, joystick deslizando nos quatro
sentidos (Y/1/I/Q) com O inerte e AY sem violação de
direção. Os 6 previews (`preview*.png`) saem do
próprio smoke e foram conferidos visualmente (RG6
preta sobre branco; números legíveis nas 3 versões).

O que o smoke **não** prova: carga de fita, cores
exatas, ritmo e teclado/joystick no MAME4droid real
são teste de Marcelo. A SG6 não tem teste em hardware
e o EMU1000 não renderiza SG6.

## Arquivos

- `src/the-puzzler.c` — fonte C original (z88dk
  `+mc1000`)
- `build.sh` — recompila os 6 builds e confere
  BSS < $4000
- `tests/smoke_z80.py` — smoke test Z80
- `the-puzzler*` — binários `.bin`/`.map` e fitas
  `.wav`/`.cas`
- `preview*.png` — 6 previews (jogo e título ×
  3 versões)
