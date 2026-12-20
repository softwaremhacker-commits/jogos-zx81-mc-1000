# Badger - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o titulo cogitado
Ride a Cock Horse nao tem edicao
ZX81/TS1000 confirmada nas buscas
(NVG/WOS, Sinclair Library,
Timex/Sinclair Computers,
zx81stuff, INDEX TSLIB/NVG); e so
a cantiga infantil. A pasta
reservada foi renomeada de
`ride-a-cock-horse/` para
`badger/`, slug conferido livre no
catalogo, no repo e na sequencia
161 antes de fixar o substituto e
de novo antes de escrever.

Substituto: Badger, de Marcel
Fidler, listagem para o ZX81 16K
em Sinclair Programs, setembro de
1983, p. 24. A descricao publica
da revista: voce e um texugo
inquieto se movendo por cavernas
e tuneis subterraneos, guiado com
as teclas M e N; quanto mais longe
voce vai, maior o placar.

Mecanica recriada da descricao
publica, sem ROM, codigo ou arte
copiados. Adaptacoes declaradas:
tunel lateral com rolagem continua
e paredes que serpenteiam; 3
vidas (parede ou pedra tiram uma);
larvas no tunel valem 25 pontos;
niveis A (FACIL, NORMAL, DIFICIL)
mudam a largura do tunel e a
velocidade, que tambem sobe com a
distancia e o tunel estreita
depois de 120; modos B META 200
(chegar a distancia 200) e TEMPO
(sobreviver 90 segundos); impulso
acelera a rolagem e dobra o ponto
de distancia; ESPACO pausa (na
pausa, R recomeca e T volta ao
titulo), H ajuda. Textos pt-BR
proprios, sem acentos.

## Controles

Quem comeca escolhe o controle; nao
misture teclado e joystick na mesma
partida.

- Teclado: N sobe, M desce (como
  no original; A/Z tambem servem),
  P impulso. Q e inerte no teclado
  (e o baixo do joystick 1). No
  titulo, A muda o nivel, B muda o
  modo, H ajuda, ENTER comeca.
- Joystick 1: cima/baixo guia o
  texugo, fogo e o impulso.

## Versoes e fitas

Tres versoes, cada uma com a fita
principal (modo de jogo, TLOAD) e a
alternativa BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS.

- CG6 colorida: `badger` e
  `badger-basic`.
- RG6 fiel monocromatica, preto
  sobre branco: `badger-mono` e
  `badger-mono-basic`.
- SG6 em blocos (tela toda em
  blocos, placar em blocos; o
  SG4/SG6 do MC-1000 e global pela
  porta $80, sem mistura de texto e
  blocos celula a celula):
  `badger-sg6` e `badger-sg6-basic`.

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

- badger.bin BSS_END=$2C88
- badger-basic.bin BSS_END=$2E66
- badger-mono.bin BSS_END=$2CAE
- badger-mono-basic.bin BSS_END=$2E8C
- badger-sg6.bin BSS_END=$2CBF
- badger-sg6-basic.bin BSS_END=$2E9D

Fonte unica em `src/badger.c`
(C original, modo de jogo, IRQ
propria, teclado direto da matriz
AY com reg7 reescrito, desenho
incremental sem flicker: so as
faixas de parede que mudam sao
repintadas a cada rolagem).

## Smoke

`tests/smoke_z80.py` roda o binario
num emulador Z80 generico, sem
pokes (so leitura de variaveis):
opcoes de nivel e modo, ajuda, Q
inerte no teclado, N sobe e M
desce, piloto segue o centro do
tunel sem bater, impulso avanca
mais rapido, piloto chega a meta
200 e vence, batida de proposito
segurando N e perdendo vida,
pausa, recomecar, modo TEMPO com
relogio e joystick (baixo, sobe e
piloto com impulso).
Resultado: 56/56 na CG6, 57/57 na
RG6 mono (checagem extra de preto
sobre branco, conferido tambem no
preview) e 56/56 na SG6.

O smoke nao prova: carregamento da
fita, cores exatas, ritmo e leitura
de teclado/joystick no MAME4droid
real - isso e teste de Marcelo no
aparelho. A versao SG6 nao tem
teste em hardware real e o EMU1000
nao renderiza SG6; ela foi
conferida so no harness proprio.
