# Fastermind - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o cogitado Pat-a-Cake nao tem
edicao ZX81/TS1000 confirmada nas buscas
(NVG/WOS, Sinclair Library, Timex/Sinclair
Computers, zx81stuff); e cantiga infantil.
Substituto: **Fastermind**, listagem em
*70 Games for the Timex/Sinclair 1000 and 1500*
(Tim Hartnell, Addison-Wesley, 1983, p. 157,
secao de jogos de raciocinio). O slug
`fastermind` estava livre no catalogo, no repo
e na sequencia 146 (conferido antes de fixar e
de novo antes de escrever), e a pasta foi
renomeada de `pat-a-cake/` para `fastermind/`.

Nao ha descricao publica detalhada das regras;
a mecanica foi recriada do titulo (quebra-codigo
tipo Mastermind), sem ROM, codigo, arte ou
textos copiados, com adaptacoes declaradas:
codigo secreto de 4 pinos com digito/cor de 1
ate N (repeticao permitida), N = 4, 6 ou 8
pela opcao A; 8 ou 12 tentativas pela opcao B.
A resposta de cada palpite vem em pinos
pequenos: cheio = certo no lugar, vazado =
certo fora do lugar. Pontos: 10 por certo,
5 por trocado e bonus ao quebrar o codigo
(50 + 20 por tentativa restante). Ao fim, o
codigo secreto e revelado. Na versao SG6 nao
cabe o digito no pino: o risco apagado na
posicao v-1 indica o numero do pino.

## Controles

- Teclado: O/P move o cursor, A/Z troca o
  pino sob o cursor, M envia o palpite,
  T pausa, R recomeca, ENTER comeca/volta.
- Joystick 1: esquerda/direita move o cursor,
  cima/baixo troca o pino, fogo envia e comeca.
- Quem comeca escolhe o controle; nao misture
  teclado e joystick no meio do jogo. Q e o
  baixo do joystick 1 e fica inerte no teclado.
- No titulo: A cores (4/6/8), B tentativas
  (8/12), H ajuda.

## Versoes e fitas

Tres versoes, cada uma com fita principal
(TLOAD, modo de jogo/gaming) e alternativa
(BASIC LOAD+RUN), WAV e CAS: 12 fitas no total.

- Colorida CG6 128x192:
  `fastermind.wav/.cas`,
  `fastermind-basic.wav/.cas` (previews
  `preview.png`, `preview-title.png`).
- Fiel monocromatica RG6/HGR, preto sobre
  branco (conferido visualmente no preview):
  `fastermind-mono.wav/.cas`,
  `fastermind-mono-basic.wav/.cas`
  (previews `preview-mono.png`,
  `preview-title-mono.png`).
- Semigrafica de blocos SG6, tela toda em
  blocos (A/S global na porta $80, sem mistura
  texto+blocos celula a celula; placar em
  letras de bloco):
  `fastermind-sg6.wav/.cas`,
  `fastermind-sg6-basic.wav/.cas`
  (previews `preview-sg6.png`,
  `preview-title-sg6.png`).

Carregamento: copie o WAV para a pasta `roms`
ao lado do `mc1000.zip`, ligue ate o prompt do
BASIC, monte e rebobine a fita (Gerenciador de
Arquivos > Cassete), digite `TLOAD`, depois
Play no Controle da Fita e aguarde. Alternativa
`-basic`: monte, digite `LOAD`, Play, depois
`RUN` (rebobine antes de tentar de novo).

## Build

`./build.sh` recompila os 6 builds com o z88dk
`+mc1000` local do projeto do Freeway (ou o do
PATH) e confere BSS_END < $4000 (16 KB) em
todos:

- fastermind.bin BSS_END=$25A6
- fastermind-basic.bin BSS_END=$2784
- fastermind-mono.bin BSS_END=$25B5
- fastermind-mono-basic.bin BSS_END=$2793
- fastermind-sg6.bin BSS_END=$2747
- fastermind-sg6-basic.bin BSS_END=$2925

Fonte unica em `src/fastermind.c` (C original,
modo de jogo, IRQ propria, teclado direto da
matriz AY com reg7 reescrito, desenho so nas
acoes, sem flicker).

## Smoke

`tests/smoke_z80.py` roda o binario num
emulador Z80 generico, sem pokes (so leitura
de variaveis): opcoes de cores e tentativas,
ajuda, Q inerte no teclado, cursor e pino nas
4 direcoes, palpite enviado com resposta
coerente, pausa, recomecar, relogio e joystick
completo. Resultado: 34/34 verificacoes em
cada uma das tres versoes (CG6, RG6 mono e
SG6).

O smoke nao prova: carregamento da fita, cores
exatas, ritmo e leitura de teclado/joystick no
MAME4droid real - isso e teste de Marcelo no
aparelho. A versao SG6 nao tem teste em
hardware real e o EMU1000 nao renderiza SG6;
ela foi conferida so no harness proprio.
