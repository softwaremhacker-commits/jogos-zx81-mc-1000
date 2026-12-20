# Flip - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o cogitado
Tweedledum and Tweedledee nao tem
edicao ZX81/TS1000 confirmada nas
buscas (NVG/WOS, Sinclair Library,
Timex/Sinclair Computers,
zx81stuff, INDEX TSLIB/NVG); e
cantiga infantil. Substituto:
**Flip**, listagem em *70 Games for
the Timex/Sinclair 1000 and 1500*
(Tim Hartnell, Addison-Wesley,
1983, p. 131), na secao de jogos
de raciocinio. O slug `flip` estava
livre no catalogo, no repo (o
`flipper` existente e outro jogo) e
na sequencia 153 (conferido antes
de fixar e de novo antes de
escrever), e a pasta foi renomeada
de `tweedledum-and-tweedledee/`
para `flip/`.

Regras recriadas da descricao
publica do livro, sem ROM, codigo,
arte ou textos copiados: grade 3x3
de asteriscos e quadrados cheios;
a meta e terminar com 8 asteriscos
cercando o quadrado preto do
centro. So se vira um asterisco, e
virar inverte a peca e as vizinhas
ortogonais. Adaptacoes declaradas:
niveis pela distancia minima da
solucao (facil 3-5, normal 6-8,
dificil 9-11 jogadas, mostrada no
placar como MIN), modos LIMITE
(limite de jogadas por grade,
3 vidas) e LIVRE (sem limite),
8 grades certas vencem, dica com
D (marca uma jogada certa, custa
25 pontos) e desfazer com U (custa
5), opcoes no titulo A nivel,
B modo, H ajuda. Resolver vale
100 mais bonus pelas jogadas que
sobraram, com 50 extras se for no
minimo exato.

## Controles

- Teclado: 1-9 vira a casa direto,
  ou O/P/A/Z move o cursor e
  ENTER vira; D dica, U desfaz,
  T pausa, R recomeca.
- Joystick 1: direcoes movem o
  cursor, fogo vira e comeca.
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
  `flip.wav/.cas`,
  `flip-basic.wav/.cas`
  (previews `preview.png`,
  `preview-title.png`).
- Fiel monocromatica RG6/HGR, preto
  sobre branco (conferido
  visualmente no preview):
  `flip-mono.wav/.cas`,
  `flip-mono-basic.wav/.cas`
  (previews `preview-mono.png`,
  `preview-title-mono.png`).
- Semigrafica de blocos SG6, tela
  toda em blocos (A/S global na
  porta $80, sem mistura
  texto+blocos celula a celula;
  placar em letras de bloco):
  `flip-sg6.wav/.cas`,
  `flip-sg6-basic.wav/.cas`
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

- flip.bin BSS_END=$2BF1
- flip-basic.bin BSS_END=$2DCF
- flip-mono.bin BSS_END=$2C18
- flip-mono-basic.bin BSS_END=$2DF6
- flip-sg6.bin BSS_END=$2D0A
- flip-sg6-basic.bin BSS_END=$2EE8

Fonte unica em `src/flip.c` (C
original, modo de jogo, IRQ
propria, teclado direto da matriz
AY com reg7 reescrito, desenho
incremental sem flicker; distancia
minima de cada grade vem de tabela
pre-calculada de 512 estados).

## Smoke

`tests/smoke_z80.py` roda o binario
num emulador Z80 generico, sem
pokes (so leitura de variaveis):
opcoes de nivel e modo, ajuda, Q
inerte no teclado, quadrado cheio
que nao vira, dica e desfazer,
resolucao da grade lendo `pat[]`
e escolhendo jogadas por busca em
largura no proprio teste, pontos e
score espelhado, nova grade,
pausa, recomecar, limite de
jogadas custando vida, modo livre
resolvendo e joystick (move o
cursor nas quatro direcoes e vira
com fogo). Resultado: 55/55 na
CG6, 56/56 na RG6 mono (checagem
extra de preto sobre branco) e
55/55 na SG6.

O smoke nao prova: carregamento da
fita, cores exatas, ritmo e leitura
de teclado/joystick no MAME4droid
real - isso e teste de Marcelo no
aparelho. A versao SG6 nao tem
teste em hardware real e o EMU1000
nao renderiza SG6; ela foi
conferida so no harness proprio.
