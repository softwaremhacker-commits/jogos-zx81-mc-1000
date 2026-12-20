# Scales - TS1000/ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o titulo cogitado
The Farmer in the Dell nao tem
edicao ZX81/TS1000 confirmada nas
buscas (NVG/WOS, Sinclair Library,
Timex/Sinclair Computers,
zx81stuff, INDEX TSLIB/NVG); e so
a cantiga infantil. A pasta
reservada foi renomeada de
`the-farmer-in-the-dell/` para
`scales/`, slug conferido livre no
catalogo, no repo e na sequencia
160 antes de fixar o substituto e
de novo antes de escrever.

Substituto: Scales, de Christian
Culpepper, type-in para
Timex/Sinclair 1000 em Family
Computing, fevereiro de 1985,
conforme o acervo Timex/Sinclair
Computers: 25 pesos sorteados para
equilibrar em quatro balancas; se
a diferenca entre balancas for
grande demais, elas tombam.

Mecanica recriada da descricao
publica, sem ROM, codigo ou arte
copiados. Adaptacoes declaradas:
3 vidas; niveis A (FACIL, NORMAL,
DIFICIL) mudam a tolerancia da
diferenca (16, 12, 9) e a faixa
dos pesos; modos B 25 PESOS (sem
relogio) e TEMPO (90 segundos
para os 25); o proximo peso fica
visivel; diferenca pequena vale
bonus e combo de equilibrio; a
balanca que tomba perde uma vida
e metade da carga; ESPACO pausa
(na pausa, R recomeca e T volta
ao titulo), H ajuda. Textos pt-BR
proprios, sem acentos.

## Controles

Quem comeca escolhe o controle; nao
misture teclado e joystick na mesma
partida.

- Teclado: O/P escolhe a balanca,
  M poe o peso. Q e inerte no
  teclado (e o baixo do joystick
  1). No titulo, A muda o nivel, B
  muda o modo, H ajuda, ENTER
  comeca.
- Joystick 1: esquerda/direita
  escolhe a balanca, fogo poe o
  peso.

## Versoes e fitas

Tres versoes, cada uma com a fita
principal (modo de jogo, TLOAD) e a
alternativa BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS.

- CG6 colorida: `scales` e
  `scales-basic`.
- RG6 fiel monocromatica, preto
  sobre branco: `scales-mono` e
  `scales-mono-basic`.
- SG6 em blocos (tela toda em
  blocos, placar em blocos; o
  SG4/SG6 do MC-1000 e global pela
  porta $80, sem mistura de texto e
  blocos celula a celula):
  `scales-sg6` e `scales-sg6-basic`.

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

- scales.bin BSS_END=$290A
- scales-basic.bin BSS_END=$2AE8
- scales-mono.bin BSS_END=$2936
- scales-mono-basic.bin BSS_END=$2B14
- scales-sg6.bin BSS_END=$2A06
- scales-sg6-basic.bin BSS_END=$2BE4

Fonte unica em `src/scales.c`
(C original, modo de jogo, IRQ
propria, teclado direto da matriz
AY com reg7 reescrito, desenho
incremental sem flicker).

## Smoke

`tests/smoke_z80.py` roda o binario
num emulador Z80 generico, sem
pokes (so leitura de variaveis):
opcoes de nivel e modo, ajuda, Q
inerte no teclado, O/P ate as
balancas extremas, piloto poe 10 e
depois os 25 pesos sempre na
balanca mais leve e vence sem
tombar, tombo de proposito pondo
tudo numa balanca so e perdendo
vida, pausa, recomecar, modo TEMPO
com relogio e joystick (baixo,
escolhe e fogo poe o peso).
Resultado: 60/60 na CG6, 61/61 na
RG6 mono (checagem extra de preto
sobre branco) e 60/60 na SG6.

O smoke nao prova: carregamento da
fita, cores exatas, ritmo e leitura
de teclado/joystick no MAME4droid
real - isso e teste de Marcelo no
aparelho. A versao SG6 nao tem
teste em hardware real e o EMU1000
nao renderiza SG6; ela foi
conferida so no harness proprio.
