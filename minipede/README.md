# MiniPede - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o titulo cogitado
Cock a Doodle Doo nao tem edicao
ZX81/TS1000 confirmada nas buscas
(NVG/WOS, Sinclair Library,
Timex/Sinclair Computers,
zx81stuff, INDEX TSLIB/NVG); e so
a cantiga infantil. A pasta
reservada foi renomeada de
`cock-a-doodle-doo/` para
`minipede/`, slug conferido livre
no catalogo, no repo e na
sequencia 158 antes de fixar o
substituto e de novo antes de
escrever.

Substituto: MiniPede, listagem
para o ZX81 publicada em Sinclair
Programs, maio de 1983, p. 13,
conforme o sumario da revista.

Mecanica recriada do titulo e do
genero centopeia, sem ROM, codigo
ou arte copiados. Adaptacoes
declaradas: a centopeia desce
entre cogumelos, batendo e
descendo uma fileira ao encontrar
cogumelo ou borda; segmento
atingido vira cogumelo novo (10
pontos), cogumelo aguenta dois
tiros (1 ponto cada), aranha
cruza a faixa de baixo valendo
50, 3 vidas, niveis A (FACIL,
NORMAL, DIFICIL - velocidade da
centopeia), modos B 3 ONDAS (tres
ondas limpas vencem; cada onda
tem mais segmentos) e TEMPO (90
segundos; duas ondas ou mais
vencem), H ajuda, T pausa e R
recomeca. Textos pt-BR proprios,
sem acentos.

## Controles

Quem comeca escolhe o controle; nao
misture teclado e joystick na mesma
partida.

- Teclado: O/P move, A/Z sobe e
  desce na faixa de baixo, M atira.
  Q e inerte no teclado (e o baixo
  do joystick 1). No titulo, A muda
  o nivel, B muda o modo, H ajuda,
  ENTER comeca.
- Joystick 1: move nas quatro
  direcoes, fogo atira.

Nao deixe a centopeia nem a aranha
encostarem na nave: custa uma vida
e a onda recomeca.

## Versoes e fitas

Tres versoes, cada uma com a fita
principal (modo de jogo, TLOAD) e a
alternativa BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS.

- CG6 colorida: `minipede` e
  `minipede-basic`.
- RG6 fiel monocromatica, preto
  sobre branco: `minipede-mono` e
  `minipede-mono-basic`.
- SG6 em blocos (tela toda em
  blocos, placar em blocos; o
  SG4/SG6 do MC-1000 e global pela
  porta $80, sem mistura de texto e
  blocos celula a celula):
  `minipede-sg6` e
  `minipede-sg6-basic`.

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

- minipede.bin BSS_END=$2E20
- minipede-basic.bin BSS_END=$2FFE
- minipede-mono.bin BSS_END=$2E46
- minipede-mono-basic.bin BSS_END=$3024
- minipede-sg6.bin BSS_END=$2E89
- minipede-sg6-basic.bin BSS_END=$3067

Fonte unica em `src/minipede.c`
(C original, modo de jogo, IRQ
propria, teclado direto da matriz
AY com reg7 reescrito, desenho
incremental sem flicker).

## Smoke

`tests/smoke_z80.py` roda o binario
num emulador Z80 generico, sem
pokes (so leitura de variaveis):
opcoes de nivel e modo, ajuda, Q
inerte no teclado, descer com Z e
subir com A, tiro acertando
segmento com piloto que le as
variaveis e aperta as teclas,
morte perseguindo a centopeia e
perdendo vida, pausa, recomecar,
modo TEMPO com relogio e acerto, e
joystick (baixo desce e acerto com
piloto). Resultado: 50/50 na CG6,
51/51 na RG6 mono (checagem extra
de preto sobre branco) e 50/50 na
SG6.

O smoke nao prova: carregamento da
fita, cores exatas, ritmo e leitura
de teclado/joystick no MAME4droid
real - isso e teste de Marcelo no
aparelho. A versao SG6 nao tem
teste em hardware real e o EMU1000
nao renderiza SG6; ela foi
conferida so no harness proprio.
