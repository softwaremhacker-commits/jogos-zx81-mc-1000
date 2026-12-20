# Between the Stars - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o cogitado Rain Rain Go Away nao
tem edicao ZX81/TS1000 confirmada nas buscas
(NVG/WOS, Sinclair Library, Timex/Sinclair
Computers, zx81stuff); e cantiga infantil.
Substituto: **Between the Stars**, listagem em
*70 Games for the Timex/Sinclair 1000 and 1500*
(Tim Hartnell, Addison-Wesley, 1983, p. 73), na
secao de jogos de tabuleiro e simulacoes. O slug
`between-the-stars` estava livre no catalogo, no
repo e na sequencia 147 (conferido antes de fixar
e de novo antes de escrever), e a pasta foi
renomeada de `rain-rain-go-away/` para
`between-the-stars/`.

A descricao publica do livro apresenta um cubo de
espaco 10x10x10 sob guarda da nave do jogador,
com coordenadas norte/sul, leste/oeste e
frente/tras. A mecanica foi recriada dessa
descricao, sem ROM, codigo, arte ou textos
copiados, com adaptacoes declaradas: a tela
mostra a grade 10x10 da camada atual; invasores
na mesma camada aparecem inteiros, os da camada
vizinha como ponto palido e os demais so no
scanner (distancia e sinal da camada do mais
proximo, na linha inferior junto das coordenadas
N/L/C da nave). Os invasores rumam a base no
canto 0,0,0 e atiram quando alinhados na mesma
camada. O torpedo vai reto na direcao para onde
a nave se moveu por ultimo e so acerta alvo na
mesma camada (senao avisa OUTRA CAMADA).
Derrubar vale 100, o dourado vale 250; a cada 4
derrubados sobe o nivel (invasores mais rapidos
e mais numerosos); 10 derrubados vencem. Base
atingida, tiro inimigo ou colisao tira 1 de
energia. Opcoes no titulo: A velocidade
(lenta/normal/rapida), B energia (3/5), H ajuda.

## Controles

- Teclado: O/P leste/oeste, A/Z norte/sul,
  K/L desce/sobe a camada, M dispara o torpedo,
  T pausa, R recomeca, ENTER comeca/volta.
- Joystick 1: direcoes movem, fogo dispara e
  comeca; fogo segurado + cima/baixo muda a
  camada.
- Quem comeca escolhe o controle; nao misture
  teclado e joystick no meio do jogo. Q e o baixo
  do joystick 1 e fica inerte no teclado.

## Versoes e fitas

Tres versoes, cada uma com fita principal
(TLOAD, modo de jogo/gaming) e alternativa
(BASIC LOAD+RUN), WAV e CAS: 12 fitas no total.

- Colorida CG6 128x192:
  `between-the-stars.wav/.cas`,
  `between-the-stars-basic.wav/.cas` (previews
  `preview.png`, `preview-title.png`).
- Fiel monocromatica RG6/HGR, preto sobre branco
  (conferido visualmente no preview):
  `between-the-stars-mono.wav/.cas`,
  `between-the-stars-mono-basic.wav/.cas`
  (previews `preview-mono.png`,
  `preview-title-mono.png`).
- Semigrafica de blocos SG6, tela toda em blocos
  (A/S global na porta $80, sem mistura
  texto+blocos celula a celula; placar em letras
  de bloco): `between-the-stars-sg6.wav/.cas`,
  `between-the-stars-sg6-basic.wav/.cas` (previews
  `preview-sg6.png`, `preview-title-sg6.png`).

Carregamento: copie o WAV para a pasta `roms` ao
lado do `mc1000.zip`, ligue ate o prompt do BASIC,
monte e rebobine a fita (Gerenciador de Arquivos >
Cassete), digite `TLOAD`, depois Play no Controle
da Fita e aguarde. Alternativa `-basic`: monte,
digite `LOAD`, Play, depois `RUN` (rebobine antes
de tentar de novo).

## Build

`./build.sh` recompila os 6 builds com o z88dk
`+mc1000` local do projeto do Freeway (ou o do
PATH) e confere BSS_END < $4000 (16 KB) em todos:

- between-the-stars.bin BSS_END=$339B
- between-the-stars-basic.bin BSS_END=$3579
- between-the-stars-mono.bin BSS_END=$33BE
- between-the-stars-mono-basic.bin BSS_END=$359C
- between-the-stars-sg6.bin BSS_END=$35B9
- between-the-stars-sg6-basic.bin BSS_END=$3797

Fonte unica em `src/between-the-stars.c` (C
original, modo de jogo, IRQ propria, teclado
direto da matriz AY com reg7 reescrito, desenho
incremental sem flicker).

## Smoke

`tests/smoke_z80.py` roda o binario num emulador
Z80 generico, sem pokes (so leitura de
variaveis): opcoes, ajuda, Q inerte no teclado,
nave nas 4 direcoes, camadas K/L, invasores
ativos e avancando, scanner, disparo do torpedo
(teclado e joystick), fogo+seta mudando a camada
no joystick, pausa, recomecar e relogio.
Resultado: 39/39 verificacoes em cada uma das
tres versoes (CG6, RG6 mono e SG6).

O smoke nao prova: carregamento da fita, cores
exatas, ritmo e leitura de teclado/joystick no
MAME4droid real - isso e teste de Marcelo no
aparelho. A versao SG6 nao tem teste em hardware
real e o EMU1000 nao renderiza SG6; ela foi
conferida so no harness proprio.
