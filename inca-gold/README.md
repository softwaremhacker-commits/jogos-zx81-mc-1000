# Inca Gold - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o titulo cogitado
Sleeping Beauty nao tem edicao
ZX81/TS1000 confirmada nas buscas
(NVG/WOS, Sinclair Library,
Timex/Sinclair Computers,
zx81stuff e indices de type-ins
como The Type Fantastic); e o
conto infantil da Bela Adormecida.
A pasta reservada foi renomeada de
`sleeping-beauty/` para
`inca-gold/`, slug conferido livre
no catalogo, no repo e na
sequencia 166 antes de fixar o
substituto e de novo antes de
escrever (distinto do Adventure B:
Inca Curse ja convertido).

Substituto: Inca Gold, type-in
para ZX81 publicado na secao ZX-81
de Sinclair Programs, dezembro de
1983, p. 34, conforme o sumario da
edicao (texto integral no
archive.org). Nao foi localizada
descricao publica alem de titulo e
pagina.

Mecanica recriada do titulo, sem
ROM, codigo ou arte copiados.
Adaptacoes declaradas: o
explorador anda pelo salao do
templo recolhendo barras de ouro
(100 pontos) e gemas (250, a cada
sexta reposicao), cinco tesouros
por vez, repostos em lugares
novos; vence quem completar a
cota de 10 ou 15 antes do tempo,
com bonus do tempo restante e das
vidas; dois escorpioes patrulham
as fileiras 3 e 7 e a picada
custa uma vida (3 vidas, volta a
entrada com invencibilidade
curta); o chicote atordoa o
escorpiao vizinho por alguns
segundos e vale 50; os espinhos
barram a passagem e custam 50;
pilares e paredes bloqueiam;
niveis A (FACIL 120 s, NORMAL
100 s, DIFICIL 80 s, com patrulha
mais rapida, que acelera a cada
tres tesouros); B cota 10 ou 15;
ESPACO pausa (na pausa, R
recomeca e T volta ao titulo), H
ajuda. Textos pt-BR proprios, sem
acentos.

## Controles

Quem comeca escolhe o controle; nao
misture teclado e joystick na mesma
partida.

- Teclado: O/P/A/Z move o
  explorador, M chicote. Q e inerte
  no teclado (e o baixo do joystick
  1). No titulo, A muda o nivel, B
  muda a cota, H ajuda, ENTER
  comeca.
- Joystick 1: direcoes movem o
  explorador, fogo chicote.

## Versoes e fitas

Tres versoes, cada uma com a fita
principal (modo de jogo, TLOAD) e a
alternativa BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS.

- CG6 colorida: `inca-gold` e
  `inca-gold-basic`.
- RG6 fiel monocromatica, preto
  sobre branco: `inca-gold-mono` e
  `inca-gold-mono-basic`.
- SG6 em blocos (tela toda em
  blocos, placar em blocos; o
  SG4/SG6 do MC-1000 e global pela
  porta $80, sem mistura de texto e
  blocos celula a celula):
  `inca-gold-sg6` e
  `inca-gold-sg6-basic`.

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

- inca-gold.bin BSS_END=$2F06
- inca-gold-basic.bin BSS_END=$30E4
- inca-gold-mono.bin BSS_END=$2F25
- inca-gold-mono-basic.bin BSS_END=$3103
- inca-gold-sg6.bin BSS_END=$2DA6
- inca-gold-sg6-basic.bin BSS_END=$2F84

Fonte unica em `src/inca-gold.c` (C
original, modo de jogo, IRQ
propria, teclado direto da matriz
AY com reg7 reescrito, desenho
incremental sem flicker).

## Smoke

`tests/smoke_z80.py` roda o binario
num emulador Z80 generico, sem
pokes (so leitura de variaveis):
opcoes de nivel e cota, ajuda, Q
inerte no teclado, piloto BFS que
recolhe os ouros desviando dos
escorpioes, parede bloqueando,
espinhos barrando e custando 50,
chicote, cota completa vencendo,
derrota procurando o escorpiao
(picadas), pausa, recomecar, cota
15 e joystick (direita, sobe,
baixo e recolhe ouro). Resultado:
65/65 na CG6, 66/66 na RG6 mono
(checagem extra de preto sobre
branco) e 65/65 na SG6.

O smoke nao prova: carregamento da
fita, cores exatas, ritmo e leitura
de teclado/joystick no MAME4droid
real - isso e teste de Marcelo no
aparelho. A versao SG6 nao tem
teste em hardware real e o EMU1000
nao renderiza SG6; ela foi
conferida so no harness proprio.
