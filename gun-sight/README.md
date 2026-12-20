# Gun-Sight - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o titulo cogitado
Snow White nao tem edicao
ZX81/TS1000 confirmada nas buscas
(NVG/WOS, Sinclair Library,
Timex/Sinclair Computers,
zx81stuff e indice The Type
Fantastic); e o conto infantil da
Branca de Neve. A pasta reservada
foi renomeada de `snow-white/` para
`gun-sight/`, slug conferido livre
no catalogo, no repo e na
sequencia 166 antes de fixar o
substituto e de novo antes de
escrever.

Substituto: Gun-Sight, de Tom
Meagher, type-in para ZX81 em
Sinclair Programs, maio de 1983,
p. 33, conforme o indice The Type
Fantastic dos type-ins ZX80/81 da
revista (jogo BASIC para ZX81).
Nao foi localizada descricao
publica alem de titulo, autor e
pagina.

Mecanica recriada do titulo (mira),
sem ROM, codigo ou arte copiados.
Adaptacoes declaradas: a mira anda
pelo ceu e atira nos alvos que
cruzam a tela nos dois sentidos -
balao 25, pato 50, aviao 100, com
bonus de 10 por acerto seguido na
sequencia; errar o tiro custa 10,
alvo que escapa custa 25 e atirar
no passaro amigo custa uma vida
(3 vidas; amigo que sai livre vale
25); vence quem completar a cota
de acertos antes do tempo, com
bonus do tempo restante e das
vidas; os alvos aceleram a cada
tres acertos; niveis A (FACIL
100 s, NORMAL 80 s, DIFICIL 55 s,
com alvos mais rapidos); B cota 12
ou 18; ESPACO pausa (na pausa, R
recomeca e T volta ao titulo), H
ajuda. Textos pt-BR proprios, sem
acentos.

## Controles

Quem comeca escolhe o controle; nao
misture teclado e joystick na mesma
partida.

- Teclado: O/P/A/Z move a mira,
  M atira. Q e inerte no teclado
  (e o baixo do joystick 1). No
  titulo, A muda o nivel, B muda a
  cota, H ajuda, ENTER comeca.
- Joystick 1: direcoes movem a
  mira, fogo atira.

## Versoes e fitas

Tres versoes, cada uma com a fita
principal (modo de jogo, TLOAD) e a
alternativa BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS.

- CG6 colorida: `gun-sight`
  e `gun-sight-basic`.
- RG6 fiel monocromatica, preto
  sobre branco:
  `gun-sight-mono` e
  `gun-sight-mono-basic`.
- SG6 em blocos (tela toda em
  blocos, placar em blocos; o
  SG4/SG6 do MC-1000 e global pela
  porta $80, sem mistura de texto e
  blocos celula a celula):
  `gun-sight-sg6` e
  `gun-sight-sg6-basic`.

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

- gun-sight.bin BSS_END=$2B21
- gun-sight-basic.bin BSS_END=$2CFF
- gun-sight-mono.bin BSS_END=$2B44
- gun-sight-mono-basic.bin BSS_END=$2D22
- gun-sight-sg6.bin BSS_END=$2B0C
- gun-sight-sg6-basic.bin BSS_END=$2CEA

Fonte unica em `src/gun-sight.c` (C
original, modo de jogo, IRQ
propria, teclado direto da matriz
AY com reg7 reescrito, desenho
incremental sem flicker).

## Smoke

`tests/smoke_z80.py` roda o binario
num emulador Z80 generico, sem
pokes (so leitura de variaveis):
opcoes de nivel e cota, ajuda, Q
inerte no teclado, piloto que
persegue os alvos e atira alinhado,
poste bloqueando, tiro contado,
cota completa vencendo, derrota
atirando no passaro amigo, pausa,
recomecar, cota 18 e joystick
(sobe, baixo e acerta alvo).
Resultado: 65/65 na CG6, 66/66 na
RG6 mono (checagem extra de preto
sobre branco) e 65/65 na SG6.

O smoke nao prova: carregamento da
fita, cores exatas, ritmo e leitura
de teclado/joystick no MAME4droid
real - isso e teste de Marcelo no
aparelho. A versao SG6 nao tem
teste em hardware real e o EMU1000
nao renderiza SG6; ela foi
conferida so no harness proprio.
