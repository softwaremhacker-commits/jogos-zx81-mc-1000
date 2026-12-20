# Checkbook Balance - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o cogitado
The Owl and the Pussycat nao tem
edicao ZX81/TS1000 confirmada nas
buscas (NVG/WOS, Sinclair Library,
Timex/Sinclair Computers,
zx81stuff, INDEX TSLIB/NVG); e
cantiga infantil de Edward Lear.
Substituto: **Checkbook Balance**,
listagem em *70 Games for the
Timex/Sinclair 1000 and 1500*
(Tim Hartnell, Addison-Wesley,
1983, p. 208), na secao de
utilidades. O slug
`checkbook-balance` estava livre
no catalogo, no repo e na
sequencia 154 (conferido antes
de fixar e de novo antes de
escrever; o Etchasketch do mesmo
livro ja constava convertido como
`etch-a-sketch`), e a pasta foi
renomeada de
`the-owl-and-the-pussycat/` para
`checkbook-balance/`.

Mecanica recriada do titulo, sem
ROM, codigo, arte ou textos
copiados; adaptacao de jogo
declarada: o utilitario de saldo
de talao de cheques vira desafio
de contas. Saldo inicial 500;
cada lancamento e deposito (+)
ou cheque (-) e o jogador
escolhe o novo saldo entre 3
opcoes embaralhadas. Acerto vale
100 mais bonus do tempo que
sobrou; erro ou tempo esgotado
custa 1 de 3 vidas (o saldo
segue pelo valor certo). Sao 10
lancamentos por mes, fechar o
mes vale 200 extras e fechar 3
meses vence. Niveis mudam os
valores, a distancia das opcoes
erradas e o tempo por
lancamento (facil 20 s, normal
15 s, dificil 10 s); modos
LIMITE (com relogio) e LIVRE
(sem relogio), opcoes no titulo
A nivel, B modo, H ajuda.

## Controles

- Teclado: 1-3 escolhe direto,
  ou O/P move o cursor e ENTER
  confirma; T pausa, R recomeca.
- Joystick 1: esquerda/direita
  move o cursor, fogo confirma
  e comeca.
- Quem comeca escolhe o controle;
  nao misture teclado e joystick
  no meio do jogo. Q e o baixo do
  joystick 1 e fica inerte no
  teclado.

## Versoes e fitas

Tres versoes, cada uma com fita
principal (TLOAD, modo de
jogo/gaming) e alternativa (BASIC
LOAD+RUN), WAV e CAS: 12 fitas no
total.

- Colorida CG6 128x192:
  `checkbook-balance.wav/.cas`,
  `checkbook-balance-basic.wav/.cas`
  (previews `preview.png`,
  `preview-title.png`).
- Fiel monocromatica RG6/HGR, preto
  sobre branco (conferido
  visualmente no preview):
  `checkbook-balance-mono.wav/.cas`,
  `checkbook-balance-mono-basic.wav/.cas`
  (previews `preview-mono.png`,
  `preview-title-mono.png`).
- Semigrafica de blocos SG6, tela
  toda em blocos (A/S global na
  porta $80, sem mistura
  texto+blocos celula a celula;
  placar em letras de bloco):
  `checkbook-balance-sg6.wav/.cas`,
  `checkbook-balance-sg6-basic.wav/.cas`
  (previews `preview-sg6.png`,
  `preview-title-sg6.png`).

Carregamento: copie o WAV para a
pasta `roms` ao lado do
`mc1000.zip`, ligue ate o prompt do
BASIC, monte e rebobine a fita
(Gerenciador de Arquivos >
Cassete), digite `TLOAD`, depois
Play no Controle da Fita e aguarde.
Alternativa `-basic`: monte, digite
`LOAD`, Play, depois `RUN`
(rebobine antes de tentar de novo).

## Build

`./build.sh` recompila os 6 builds
com o z88dk `+mc1000` local do
projeto do Freeway (ou o do PATH)
e confere BSS_END < $4000 (16 KB)
em todos:

- checkbook-balance.bin BSS_END=$24D5
- checkbook-balance-basic.bin BSS_END=$26B3
- checkbook-balance-mono.bin BSS_END=$24F8
- checkbook-balance-mono-basic.bin BSS_END=$26D6
- checkbook-balance-sg6.bin BSS_END=$25FA
- checkbook-balance-sg6-basic.bin BSS_END=$27D8

Fonte unica em
`src/checkbook-balance.c` (C
original, modo de jogo, IRQ
propria, teclado direto da matriz
AY com reg7 reescrito, desenho
incremental sem flicker).

## Smoke

`tests/smoke_z80.py` roda o binario
num emulador Z80 generico, sem
pokes (so leitura de variaveis):
opcoes de nivel e modo, ajuda, Q
inerte no teclado, cursor O/P,
opcao certa conferida contra a
conta (saldo +/- valor), erro
custando vida, acertos lendo
`sel_x` ate fechar o mes, pontos
e score espelhado, pausa,
recomecar, tempo esgotado
custando vida no modo limite,
modo livre sem relogio e
joystick (move o cursor e fogo
confirma). Resultado: 50/50 na
CG6, 51/51 na RG6 mono (checagem
extra de preto sobre branco) e
50/50 na SG6.

O smoke nao prova: carregamento da
fita, cores exatas, ritmo e leitura
de teclado/joystick no MAME4droid
real - isso e teste de Marcelo no
aparelho. A versao SG6 nao tem
teste em hardware real e o EMU1000
nao renderiza SG6; ela foi
conferida so no harness proprio.
