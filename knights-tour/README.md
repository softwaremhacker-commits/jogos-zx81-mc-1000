# Knight's Tour — ZX81 → CCE MC-1000

Sequência 129 do conjunto ZX 81 - MC 1000.
Preparado por Marcelo Coelho Silva.

## Troca declarada

O cogitado era **Simon** (o jogo eletrônico
de memória), mas ele já existe convertido
no conjunto (`simon-zx81`, da coleção
10 Games, 1981). Troca declarada, como
manda o padrão do conjunto.

Substituto: **Knight's Tour**, type-in
para **Sinclair ZX81/TS1000** de Robert
J. Midura publicado na revista **SYNC**
vol. 4 n. 2 (março/abril de 1984),
catalogado no Timex/Sinclair Computers:
o cavalo do xadrez visita cada casa do
tabuleiro uma única vez, só em
movimentos em L. O slug `knights-tour`
não constava do catálogo nem do
repositório do conjunto nem das pastas
da sequência 129 (conferido antes de
fixar o substituto e de novo antes de
escrever). Recriação original pelas
regras públicas, sem ROM, código ou arte
copiados, textos em pt-BR sem acentos
pelo charset da máquina.

## O jogo e as adaptações

Você escolhe a casa inicial com o cursor
e confirma; daí o cavalo anda em L
(2 casas numa direção e 1 de lado),
passando por cada casa **uma vez só**.
As casas visitadas mostram o número da
ordem da visita. Completar o tabuleiro
vence; ficar sem movimento encerra.
Cada casa vale **10 pontos**, completar
rende **200** e fechar o passeio (a
última casa alcança a primeira em L)
rende **bônus de 500**. O placar mostra
casas visitadas, pontos, tempo e o
recorde de casas da sessão.

Adaptações declaradas: o type-in
original mostrava o computador
resolvendo o passeio; aqui **quem joga
é você** (cursor + confirma). Entram
também **desfazer** (U, ou confirmar na
casa do cavalo), **dica** sob pedido
(D, pela regra de Warnsdorff: a casa
com menos saídas livres), tabuleiros
**8x8, 6x6 e 5x5**, pontos, bônus de
passeio fechado e relógio. Seguindo só
as dicas dá para completar — o desafio
é passear sem elas. No título: **A**
tamanho do tabuleiro, **B** dicas
(mostrar ou não os pontos das casas
alcançáveis), **H** ajuda.

## Controles

- Teclado: **O/P/A/Z** move o cursor,
  **M** ou **ENTER** confirma a casa,
  **U** desfaz, **D** dica, **T** pausa,
  **R** recomeça. **Q** não faz nada no
  teclado: é o baixo do joystick 1.
- Joystick 1: direções movem o cursor,
  **fogo** confirma; fogo na casa do
  cavalo desfaz.
- Quem começa (teclado ou fogo) escolhe
  o modo; não misture os dois no meio.

## Versões e fitas

Três versões, cada uma com a fita
principal (modo de jogo, `TLOAD`) e a
reserva BASIC (`LOAD` + `RUN`): 6 builds,
12 fitas WAV/CAS.

- **CG6 colorida**: `knights-tour` e
  `knights-tour-basic` — tabuleiro
  amarelo/azul sobre feltro verde,
  cavalo e números invertidos por casa,
  casas alcançáveis com ponto vermelho.
- **RG6 fiel monocromática**:
  `knights-tour-mono` e
  `knights-tour-mono-basic` — preto
  sobre branco, como no ZX81.
- **SG6 em blocos**: `knights-tour-sg6`
  e `knights-tour-sg6-basic` — tela
  toda em blocos semigráficos (no
  MC-1000 o SG4/SG6 é global, via porta
  $80, sem misturar texto e blocos
  célula a célula; o placar vai em
  letras de bloco). O EMU1000 não
  renderiza SG6 e não há teste em
  hardware dela.

Para carregar: copie o WAV para a pasta
das ROMs, inicie a máquina até o prompt
do BASIC, monte e rebobine a fita,
digite `TLOAD` e dê Play; na reserva,
`LOAD`, Play e depois `RUN`.

## Build

`./build.sh` recompila as três versões
com o z88dk `+mc1000` local do Freeway
(ou o do PATH) e confere BSS < $4000
(cabe em 16 KB) nos seis builds.
BSS_END: CG6 $26C0 / BASIC $289E;
RG6 $26E8 / BASIC $28C6;
SG6 $277A / BASIC $2958.

## Smoke

`tests/smoke_z80.py` roda o mesmo
roteiro nas três versões num emulador
Z80 genérico, sem pokes (só leitura de
variáveis): opções do título, ajuda,
Q inerte no teclado, cursor, escolha do
início, movimento que não é L recusado,
casa visitada recusada, movimento
válido, dica, desfazer, pausa,
recomeçar, passeio 5x5 completo
seguindo as dicas, derrota por travar
em 5 casas e joystick com desfazer
pelo fogo. Resultado: 38/38
verificações em cada versão. Os
previews (`preview*.png`) saem desse
roteiro.

O que o smoke **não** prova: carga de
fita, cores exatas, ritmo e leitura do
teclado/joystick no MAME4droid real —
isso é teste de Marcelo no aparelho.
