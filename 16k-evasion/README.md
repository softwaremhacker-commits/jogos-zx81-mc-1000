# 16K Evasion - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o titulo cogitado
Taffy Was a Welshman nao tem edicao
ZX81/TS1000 confirmada nas buscas
(NVG/WOS, Sinclair Library,
Timex/Sinclair Computers,
zx81stuff, INDEX TSLIB/NVG); e a
cantiga infantil, e Taffy Turner e
jogo de ZX Spectrum (Silversoft,
1985). A pasta reservada foi
renomeada de `taffy-was-a-welshman/`
para `16k-evasion/`, slug conferido
livre no catalogo, no repo e na
sequencia 163 antes de fixar o
substituto e de novo antes de
escrever.

Substituto: 16K Evasion, de Peter
Hawkin, type-in ZX81 em Sinclair
Programs, maio de 1983, p. 24,
conforme a lista The Type Fantastic
dos type-ins da revista (programa
de jogo, BASIC, ZX81).

Mecanica recriada do tema, sem ROM,
codigo ou arte copiados. Adaptacoes
declaradas: grade 8x6; blocos caem
do teto em colunas sorteadas; bloco
que chega ao solo conta desvio
(+10, combo de 5 desvios vale +25);
estrela bonus vale +50 e recarrega
o escudo; M/fogo liga escudo breve
(3 por partida); tocar bloco sem
escudo custa uma vida; niveis A
(FACIL 15, NORMAL 20, DIFICIL 30
desvios, com queda e ritmo maiores);
B vidas 3 ou 5; ESPACO pausa (na
pausa, R recomeca e T volta ao
titulo), H ajuda. Textos pt-BR
proprios, sem acentos.

## Controles

Quem comeca escolhe o controle; nao
misture teclado e joystick na mesma
partida.

- Teclado: O/P/A/Z move o corredor,
  M liga o escudo. Q e inerte no
  teclado (e o baixo do joystick 1).
  No titulo, A muda o nivel, B muda
  as vidas, H ajuda, ENTER comeca.
- Joystick 1: direcoes movem, fogo
  liga o escudo.

## Versoes e fitas

Tres versoes, cada uma com a fita
principal (modo de jogo, TLOAD) e a
alternativa BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS.

- CG6 colorida: `16k-evasion` e
  `16k-evasion-basic`.
- RG6 fiel monocromatica, preto
  sobre branco: `16k-evasion-mono`
  e `16k-evasion-mono-basic`.
- SG6 em blocos (tela toda em
  blocos, placar em blocos; o
  SG4/SG6 do MC-1000 e global pela
  porta $80, sem mistura de texto e
  blocos celula a celula):
  `16k-evasion-sg6` e
  `16k-evasion-sg6-basic`.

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

- 16k-evasion.bin BSS_END=$27B3
- 16k-evasion-basic.bin BSS_END=$2991
- 16k-evasion-mono.bin BSS_END=$27D9
- 16k-evasion-mono-basic.bin BSS_END=$29B7
- 16k-evasion-sg6.bin BSS_END=$270C
- 16k-evasion-sg6-basic.bin BSS_END=$28EA

Fonte unica em `src/16k-evasion.c`
(C original, modo de jogo, IRQ
propria, teclado direto da matriz
AY com reg7 reescrito, desenho
incremental sem flicker).

## Smoke

`tests/smoke_z80.py` roda o binario
num emulador Z80 generico, sem
pokes (so leitura de variaveis):
opcoes de nivel e vidas, ajuda, Q
inerte no teclado, movimentos,
escudo, piloto desvia 15 blocos e
vence, derrota ficando embaixo dos
blocos, pausa, recomecar, vidas 5 e
joystick (baixo, sobe/desce e fogo
liga escudo).
Resultado: 59/59 na CG6, 60/60 na
RG6 mono (checagem extra de preto
sobre branco) e 59/59 na SG6.

O smoke nao prova: carregamento da
fita, cores exatas, ritmo e leitura
de teclado/joystick no MAME4droid
real - isso e teste de Marcelo no
aparelho. A versao SG6 nao tem
teste em hardware real e o EMU1000
nao renderiza SG6; ela foi
conferida so no harness proprio.
