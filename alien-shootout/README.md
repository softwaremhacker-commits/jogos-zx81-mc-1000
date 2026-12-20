# Alien Shootout - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o titulo cogitado
One Two Buckle My Shoe nao tem
edicao ZX81/TS1000 confirmada nas
buscas (NVG/WOS, Sinclair Library,
Timex/Sinclair Computers,
zx81stuff, INDEX TSLIB/NVG); e a
cantiga infantil de contagem. A
pasta reservada foi renomeada de
`one-two-buckle-my-shoe/` para
`alien-shootout/`, slug conferido
livre no catalogo, no repo e na
sequencia 160 antes de fixar o
substituto e de novo antes de
escrever.

Substituto: Alien Shootout,
listagem da secao ZX81 de Sinclair
Programs, outubro de 1984, p. 9,
conforme o sumario da edicao.

Mecanica recriada do titulo, sem
ROM, codigo ou arte copiados.
Adaptacoes declaradas: o canhao na
base anda em 8 colunas e atira nos
aliens que descem; alien que pousa
ou bomba que acerta o canhao custa
uma das 3 vidas; alien vale 10,
nave-mae vale 50, combo de 5
acertos seguidos vale +25 (errar
zera o combo); niveis A (FACIL,
NORMAL, DIFICIL), modos B 30 ALIEN
(abater 30 vence) e TEMPO (90
segundos; 400 pontos vencem),
baixo freia a descida, ESPACO pausa
(na pausa, R recomeca e T volta ao
titulo), H ajuda. Textos pt-BR
proprios, sem acentos.

## Controles

Quem comeca escolhe o controle; nao
misture teclado e joystick na mesma
partida.

- Teclado: O/P move o canhao, M
  atira. Q e inerte no teclado (e o
  baixo do joystick 1). No titulo, A
  muda o nivel, B muda o modo, H
  ajuda, ENTER comeca.
- Joystick 1: esquerda/direita move,
  baixo freia a descida, fogo atira.

## Versoes e fitas

Tres versoes, cada uma com a fita
principal (modo de jogo, TLOAD) e a
alternativa BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS.

- CG6 colorida: `alien-shootout` e
  `alien-shootout-basic`.
- RG6 fiel monocromatica, preto
  sobre branco (conferido no
  preview): `alien-shootout-mono` e
  `alien-shootout-mono-basic`.
- SG6 em blocos (tela toda em
  blocos, placar em blocos; o
  SG4/SG6 do MC-1000 e global pela
  porta $80, sem mistura de texto e
  blocos celula a celula):
  `alien-shootout-sg6` e
  `alien-shootout-sg6-basic`.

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

- alien-shootout.bin BSS_END=$2A6A
- alien-shootout-basic.bin BSS_END=$2C48
- alien-shootout-mono.bin BSS_END=$2A87
- alien-shootout-mono-basic.bin BSS_END=$2C65
- alien-shootout-sg6.bin BSS_END=$2A4A
- alien-shootout-sg6-basic.bin BSS_END=$2C28

Fonte unica em `src/alien-shootout.c`
(C original, modo de jogo, IRQ
propria, teclado direto da matriz
AY com reg7 reescrito, desenho
incremental sem flicker).

## Smoke

`tests/smoke_z80.py` roda o binario
num emulador Z80 generico, sem
pokes (so leitura de variaveis):
opcoes de nivel e modo, ajuda,
aliens surgindo, Q inerte no
teclado, direcao O/P ate as colunas
extremas, piloto automatico mirando
e atirando ate abater 3 aliens,
pontos e score espelhado, perder
vida sem atirar, pausa, recomecar,
modo TEMPO com relogio e joystick
(baixo freia, move e fogo atira).
Resultado: 52/52 na CG6, 53/53 na
RG6 mono (checagem extra de preto
sobre branco) e 52/52 na SG6.

O smoke nao prova: carregamento da
fita, cores exatas, ritmo e leitura
de teclado/joystick no MAME4droid
real - isso e teste de Marcelo no
aparelho. A versao SG6 nao tem
teste em hardware real e o EMU1000
nao renderiza SG6; ela foi
conferida so no harness proprio.
