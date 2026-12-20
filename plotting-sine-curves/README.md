# Plotting Sine Curves - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o cogitado
The Duel nao tem edicao
ZX81/TS1000 confirmada nas
buscas (NVG/WOS, Sinclair Library,
Timex/Sinclair Computers,
zx81stuff, INDEX TSLIB/NVG); e
cantiga infantil. Substituto:
**Plotting Sine Curves**, listagem
educacional em *70 Games for the
Timex/Sinclair 1000 and 1500*
(Tim Hartnell, 1983, p. 188). O
slug `plotting-sine-curves` estava
livre no catalogo, no repo e na
sequencia 155 (conferido antes de
fixar e de novo antes de
escrever), e a pasta foi renomeada
de `the-duel/` para
`plotting-sine-curves/`.

Mecanica recriada do titulo, sem
ROM, codigo, arte ou textos
copiados: a curva senoidal alvo
aparece por alguns segundos e
some; o jogador monta outra com a
mesma amplitude, frequencia e
fase, de memoria, e confirma.
Exata vale 100 mais bonus de
tempo; perto vale pontos pela
proximidade dos tres parametros.
Adaptacoes declaradas: 10
rodadas, vence com 5 exatas ou
mais, espiar com D custa 25
pontos (so teclado), niveis A
(facil amplitude 1-4/frequencia
1-2, normal 1-6/1-3, dificil
2-6/2-5, com tempo de vista
menor e fase mais fina), modos B
TEMPO (relogio por rodada, 3
vidas) e LIVRE (sem relogio),
H ajuda.

## Controles

- Teclado: O/P escolhe o parametro
  (AMP, FR ou FA no placar), A/Z
  muda o valor, ENTER confirma,
  D espia o alvo, T pausa,
  R recomeca.
- Joystick 1: esquerda/direita
  escolhe o parametro, cima/baixo
  muda o valor, fogo confirma e
  comeca.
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
  `plotting-sine-curves.wav/.cas`,
  `plotting-sine-curves-basic.wav/.cas`
  (previews `preview.png`,
  `preview-title.png`).
- Fiel monocromatica RG6/HGR, preto
  sobre branco (conferido
  visualmente no preview):
  `plotting-sine-curves-mono.wav/.cas`,
  `plotting-sine-curves-mono-basic.wav/.cas`
  (previews `preview-mono.png`,
  `preview-title-mono.png`).
- Semigrafica de blocos SG6, tela
  toda em blocos (A/S global na
  porta $80, sem mistura
  texto+blocos celula a celula;
  placar em letras de bloco):
  `plotting-sine-curves-sg6.wav/.cas`,
  `plotting-sine-curves-sg6-basic.wav/.cas`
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

- plotting-sine-curves.bin BSS_END=$28A1
- plotting-sine-curves-basic.bin BSS_END=$2A7F
- plotting-sine-curves-mono.bin BSS_END=$28C5
- plotting-sine-curves-mono-basic.bin BSS_END=$2AA3
- plotting-sine-curves-sg6.bin BSS_END=$29E1
- plotting-sine-curves-sg6-basic.bin BSS_END=$2BBF

Fonte unica em
`src/plotting-sine-curves.c` (C
original, modo de jogo, IRQ
propria, teclado direto da matriz
AY com reg7 reescrito, desenho
incremental sem flicker; seno de
tabela propria de 32 pontos).

## Smoke

`tests/smoke_z80.py` roda o binario
num emulador Z80 generico, sem
pokes (so leitura de variaveis):
opcoes de nivel e modo, ajuda, Q
inerte no teclado, vista do alvo,
escolha e ajuste dos tres
parametros, espiada, montagem
exata lendo `pat[]`, pontos e
score espelhado, nova rodada,
pausa, recomecar, tempo esgotado
custando vida, modo livre
resolvendo e joystick (escolhe e
ajusta nas quatro direcoes e
confirma com fogo). Resultado:
60/60 na CG6, 61/61 na RG6 mono
(checagem extra de preto sobre
branco) e 60/60 na SG6.

O smoke nao prova: carregamento da
fita, cores exatas, ritmo e leitura
de teclado/joystick no MAME4droid
real - isso e teste de Marcelo no
aparelho. A versao SG6 nao tem
teste em hardware real e o EMU1000
nao renderiza SG6; ela foi
conferida so no harness proprio.
