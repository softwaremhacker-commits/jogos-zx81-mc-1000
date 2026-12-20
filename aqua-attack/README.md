# Aqua Attack - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o titulo cogitado
Tom Tom the Piper's Son nao tem
edicao ZX81/TS1000 confirmada nas
buscas (NVG/WOS, Sinclair Library,
Timex/Sinclair Computers,
zx81stuff, INDEX TSLIB/NVG); e so
a cantiga infantil. A pasta
reservada foi renomeada de
`tom-tom-the-pipers-son/` para
`aqua-attack/`, slug conferido livre
no catalogo, no repo e na sequencia
161 antes de fixar o substituto e
de novo antes de escrever.

Substituto: Aqua-Attack, de Roy
Spencer, type-in para ZX81 em
Sinclair Programs, maio de 1983,
p. 47, conforme o indice The Type
Fantastic (lista de type-ins da
Sinclair Programs, ZX80/81) e o
sumario da revista.

Mecanica recriada do titulo e do
genero, sem ROM, codigo ou arte
copiados. Adaptacoes declaradas:
submarino no fundo do mar atira
torpedos nas criaturas que descem
(peixe, polvo que deriva de lado e
caranguejo que vale mais); criatura
que chega ao fundo custa uma das
3 vidas e limpa a tela; niveis A
(FACIL, NORMAL, DIFICIL) mudam o
ritmo de descida e de surgimento;
modos B 20 ALVOS (abater 20) e
TEMPO (sobreviver 90 segundos);
combo de acertos seguidos da bonus;
ESPACO pausa (na pausa, R recomeca
e T volta ao titulo), H ajuda.
Textos pt-BR proprios, sem acentos.

## Controles

Quem comeca escolhe o controle; nao
misture teclado e joystick na mesma
partida.

- Teclado: O/P move o submarino,
  M atira o torpedo. Q e inerte no
  teclado (e o baixo do joystick
  1). No titulo, A muda o nivel, B
  muda o modo, H ajuda, ENTER
  comeca.
- Joystick 1: esquerda/direita
  move, fogo atira.

## Versoes e fitas

Tres versoes, cada uma com a fita
principal (modo de jogo, TLOAD) e a
alternativa BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS.

- CG6 colorida: `aqua-attack` e
  `aqua-attack-basic`.
- RG6 fiel monocromatica, preto
  sobre branco: `aqua-attack-mono` e
  `aqua-attack-mono-basic`.
- SG6 em blocos (tela toda em
  blocos, placar em blocos; o
  SG4/SG6 do MC-1000 e global pela
  porta $80, sem mistura de texto e
  blocos celula a celula):
  `aqua-attack-sg6` e
  `aqua-attack-sg6-basic`.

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

- aqua-attack.bin BSS_END=$2583
- aqua-attack-basic.bin BSS_END=$2761
- aqua-attack-mono.bin BSS_END=$25A7
- aqua-attack-mono-basic.bin BSS_END=$2785
- aqua-attack-sg6.bin BSS_END=$2652
- aqua-attack-sg6-basic.bin BSS_END=$2830

Fonte unica em `src/aqua-attack.c`
(C original, modo de jogo, IRQ
propria, teclado direto da matriz
AY com reg7 reescrito, desenho
incremental sem flicker).

## Smoke

`tests/smoke_z80.py` roda o binario
num emulador Z80 generico, sem
pokes (so leitura de variaveis):
opcoes de nivel e modo, ajuda, Q
inerte no teclado, O/P move o
submarino, surgimento das
criaturas, piloto mira na criatura
mais baixa e abate 5 e depois os
20 alvos e vence, dano de proposito
deixando a criatura chegar ao fundo
e perdendo vida, pausa, recomecar,
modo TEMPO com relogio e joystick
(baixo, move e fogo abate).
Resultado: 56/56 na CG6, 57/57 na
RG6 mono (checagem extra de preto
sobre branco) e 56/56 na SG6.

O smoke nao prova: carregamento da
fita, cores exatas, ritmo e leitura
de teclado/joystick no MAME4droid
real - isso e teste de Marcelo no
aparelho. A versao SG6 nao tem
teste em hardware real e o EMU1000
nao renderiza SG6; ela foi
conferida so no harness proprio.
