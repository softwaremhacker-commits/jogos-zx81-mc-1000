# Advertising Display - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o cogitado The Lion
and the Unicorn nao tem edicao
ZX81/TS1000 confirmada nas buscas
(NVG/WOS, Sinclair Library,
Timex/Sinclair Computers, zx81stuff,
INDEX TSLIB/NVG); e cantiga infantil.
Substituto: **Advertising Display**,
listagem em *70 Games for the
Timex/Sinclair 1000 and 1500* (Tim
Hartnell, Addison-Wesley, 1983,
p. 203), na secao de utilitarios. O
slug `advertising-display` estava
livre no catalogo, no repo e na
sequencia 153 (conferido antes de
fixar e de novo antes de escrever;
`calendar` e `chopper-checkers`, do
mesmo livro, ja tinham sido tomados
por outros conversores da sequencia),
e a pasta foi renomeada de
`the-lion-and-the-unicorn/` para
`advertising-display/`.

A mecanica foi recriada do titulo, sem
ROM, codigo, arte ou textos copiados:
um letreiro luminoso rola letras (ou
digitos) sem parar; aperte no momento
em que a letra necessaria do anuncio
estiver na janela central para
captura-la, na ordem, ate montar a
palavra inteira. Letra vale 10,
anuncio pronto vale 100 mais bonus do
tempo que sobrou, erro tira 20. Sao
3 vidas: 3 erros no mesmo anuncio ou
o tempo esgotado custam uma vida;
8 anuncios prontos vencem.
Adaptacoes declaradas: opcoes no
titulo A nivel (facil, normal,
dificil - velocidade do letreiro e
tempo), B modo (palavra ou preco de
4 digitos), H ajuda; palavras de
loja em pt-BR sem acentos.

## Controles

- Teclado: ENTER (ou M/espaco) captura
  a letra da janela, T pausa, R
  recomeca.
- Joystick 1: fogo captura e comeca.
- Quem comeca escolhe o controle; nao
  misture teclado e joystick no meio do
  jogo. Q e o baixo do joystick 1 e fica
  inerte no teclado.

## Versoes e fitas

Tres versoes, cada uma com fita principal
(TLOAD, modo de jogo/gaming) e alternativa
(BASIC LOAD+RUN), WAV e CAS: 12 fitas no
total.

- Colorida CG6 128x192:
  `advertising-display.wav/.cas`,
  `advertising-display-basic.wav/.cas`
  (previews `preview.png`,
  `preview-title.png`).
- Fiel monocromatica RG6/HGR, preto sobre
  branco (conferido visualmente no
  preview): `advertising-display-mono.wav/.cas`,
  `advertising-display-mono-basic.wav/.cas`
  (previews `preview-mono.png`,
  `preview-title-mono.png`).
- Semigrafica de blocos SG6, tela toda em
  blocos (A/S global na porta $80, sem
  mistura texto+blocos celula a celula;
  placar em letras de bloco):
  `advertising-display-sg6.wav/.cas`,
  `advertising-display-sg6-basic.wav/.cas`
  (previews `preview-sg6.png`,
  `preview-title-sg6.png`).

Carregamento: copie o WAV para a pasta
`roms` ao lado do `mc1000.zip`, ligue ate
o prompt do BASIC, monte e rebobine a
fita (Gerenciador de Arquivos > Cassete),
digite `TLOAD`, depois Play no Controle
da Fita e aguarde. Alternativa `-basic`:
monte, digite `LOAD`, Play, depois `RUN`
(rebobine antes de tentar de novo).

## Build

`./build.sh` recompila os 6 builds com o
z88dk `+mc1000` local do projeto do
Freeway (ou o do PATH) e confere
BSS_END < $4000 (16 KB) em todos:

- advertising-display.bin BSS_END=$228F
- advertising-display-basic.bin BSS_END=$246D
- advertising-display-mono.bin BSS_END=$22B6
- advertising-display-mono-basic.bin BSS_END=$2494
- advertising-display-sg6.bin BSS_END=$2390
- advertising-display-sg6-basic.bin BSS_END=$256E

Fonte unica em `src/advertising-display.c`
(C original, modo de jogo, IRQ propria,
teclado direto da matriz AY com reg7
reescrito, desenho incremental sem
flicker).

## Smoke

`tests/smoke_z80.py` roda o binario num
emulador Z80 generico, sem pokes (so
leitura de variaveis): opcoes de nivel
e modo, ajuda, Q inerte no teclado,
captura errada contando erro, captura
certa lendo a janela do letreiro,
anuncio completado, pontos e score
espelhado, nova rodada, pausa,
recomecar, 3 erros custando vida, modo
preco com digitos e joystick (fogo
comeca e captura). Resultado: 49/49 na
CG6, 50/50 na RG6 mono (checagem extra
de preto sobre branco) e 49/49 na SG6.

O smoke nao prova: carregamento da fita,
cores exatas, ritmo e leitura de
teclado/joystick no MAME4droid real -
isso e teste de Marcelo no aparelho. A
versao SG6 nao tem teste em hardware
real e o EMU1000 nao renderiza SG6;
ela foi conferida so no harness proprio.
