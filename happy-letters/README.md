# Happy Letters - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o titulo cogitado
The Little Red Hen nao tem edicao
ZX81/TS1000 confirmada nas buscas
(NVG/WOS, Sinclair Library,
Timex/Sinclair Computers e
zx81stuff); e cantiga/conto
infantil, sem programa ZX81
localizado. A pasta reservada foi
renomeada de `the-little-red-hen/`
para `happy-letters/`, slug
conferido livre no catalogo, no
repo e na sequencia 164 antes de
fixar o substituto e de novo
antes de escrever.

Substituto: Happy Letters, type-in
para ZX81 ou Timex/Sinclair 1000
com pelo menos 2K, publicado em
janeiro/fevereiro de 1987 e
preservado no acervo
Timex/Sinclair Computers. A
descricao publica diz: um
caractere (letra ou numero) e
sorteado e mostrado grande na
tela; a crianca aperta a tecla
igual no teclado e e recompensada
com um rosto feliz e uma musica;
resposta errada da rosto triste e
um bipe.

Mecanica recriada dessa descricao,
sem ROM, codigo ou arte copiados.
Adaptacoes declaradas: A muda o
tipo (LETRAS, NUMEROS ou MISTO);
B muda as rodadas (10 ou 20);
10 segundos por rodada; acerto
vale 100 mais bonus do tempo
restante; 3 erros (incluindo
tempo esgotado) encerram a
partida; a letra Q nao e sorteada
(e o baixo do joystick 1, Q
inerte no teclado); no joystick,
quatro opcoes em cruz e empurrar
para a certa; ESPACO pausa (na
pausa, R recomeca e T volta ao
titulo), H ajuda. Textos pt-BR
proprios, sem acentos.

## Controles

Quem comeca escolhe o controle; nao
misture teclado e joystick na mesma
partida.

- Teclado: aperte a tecla igual ao
  caractere grande. Q e inerte no
  teclado (e o baixo do joystick
  1). No titulo, A muda o tipo, B
  muda as rodadas, H ajuda, ENTER
  comeca.
- Joystick 1: empurre na direcao
  da opcao certa entre as quatro
  em cruz (cima, esquerda,
  direita, baixo).

## Versoes e fitas

Tres versoes, cada uma com a fita
principal (modo de jogo, TLOAD) e a
alternativa BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS.

- CG6 colorida: `happy-letters` e
  `happy-letters-basic`.
- RG6 fiel monocromatica, preto
  sobre branco: `happy-letters-mono`
  e `happy-letters-mono-basic`.
- SG6 em blocos (tela toda em
  blocos, placar em blocos; o
  SG4/SG6 do MC-1000 e global pela
  porta $80, sem mistura de texto e
  blocos celula a celula):
  `happy-letters-sg6` e
  `happy-letters-sg6-basic`.

Previews: `preview.png`,
`preview-mono.png`, `preview-sg6.png`
e os de titulo `preview-title.png`,
`preview-title-mono.png`,
`preview-title-sg6.png`.

No MAME4droid, monte a fita WAV
principal (Gerenciador de Arquivos >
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

- happy-letters.bin BSS_END=$23A8
- happy-letters-basic.bin BSS_END=$2586
- happy-letters-mono.bin BSS_END=$23CE
- happy-letters-mono-basic.bin BSS_END=$25AC
- happy-letters-sg6.bin BSS_END=$24AB
- happy-letters-sg6-basic.bin BSS_END=$2689

Fonte unica em `src/happy-letters.c`
(C original, modo de jogo, IRQ
propria, teclado direto da matriz
AY com reg7 reescrito, desenho
incremental sem flicker).

## Smoke

`tests/smoke_z80.py` roda o binario
num emulador Z80 generico, sem
pokes (so leitura de variaveis):
opcoes de tipo e rodadas, ajuda, Q
inerte no teclado, erro com rosto
triste, acerto com rosto feliz e
pontos, pausa, recomecar, 20
rodadas e joystick (quatro opcoes
distintas, baixo e empurrar para a
certa). Resultado: 52/52 na CG6,
53/53 na RG6 mono (checagem extra
de preto sobre branco) e 52/52 na
SG6.

O smoke nao prova: carregamento da
fita, cores exatas, ritmo e leitura
de teclado/joystick no MAME4droid
real - isso e teste de Marcelo no
aparelho. A versao SG6 nao tem
teste em hardware real e o EMU1000
nao renderiza SG6; ela foi
conferida so no harness proprio.
