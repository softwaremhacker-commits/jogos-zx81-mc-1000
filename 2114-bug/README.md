# 2114 Bug - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Troca declarada e confirmacao da edicao ZX81

O titulo cogitado, Bingo Was His Name-O, nao tem edicao
ZX81/TS1000 confirmada nas buscas (NVG/WOS, Sinclair
Library, Timex/Sinclair Computers, zx81stuff, INDEX
TSLIB/NVG): e cantiga infantil, e o Bingo ja consta
convertido no conjunto. Troca declarada: o substituto e
**2114 Bug**, listagem em *70 Games for the Timex/Sinclair
1000 and 1500* (Tim Hartnell, Addison-Wesley, 1983,
p. 137), na secao de jogos de raciocinio. O slug
`2114-bug` foi conferido livre no catalogo, no repo e nas
pastas da sequencia 151 antes de fixar e de novo antes de
escrever; a pasta foi renomeada de `bingo-was-his-name-o/`.

Mecanica recriada do titulo e do genero, sem ROM, codigo,
arte ou textos copiados. Adaptacoes declaradas: no ano
2114, um bug se esconde num chip de uma placa de 8x6.
Sondar um chip revela a distancia ate o bug: no modo
facil, o numero exato; no normal e no rapido, so a letra
Q (quente, distancia ate 2), M (morno, ate 4) ou F (frio).
As sondas sao limitadas (16 no facil, 12 nos demais);
esgotar as sondas - ou o relogio de 60 segundos do modo
rapido - custa uma das 3 vidas e o bug aparece. Achar o
bug vale 100 pontos mais 10 por sonda restante (e o tempo
restante, no rapido). K da dica (coluna, depois linha),
3 por partida, custando 30 pontos cada. A meta de bugs
(3 ou 5) vence a partida.

## Controles

- Titulo: A muda o modo (facil/normal/rapido), B muda a
  meta (3/5 bugs), H ajuda, ENTER comeca no teclado e
  fogo do joystick 1 comeca no joystick. Quem comeca
  escolhe o controle; nao misture os dois.
- Teclado: O/P/A/Z move o cursor, M sonda, K dica,
  T pausa, R recomeca. Q e o baixo do joystick 1 e fica
  inerte no teclado.
- Joystick 1: direcoes movem, fogo sonda, fogo+baixo
  pede dica.

## Versoes e fitas

Tres versoes, cada uma com fita principal (TLOAD, modo
de jogo) e reserva BASIC (LOAD + RUN): 6 builds e 12
fitas WAV/CAS.

- CG6 colorida: `2114-bug` e `2114-bug-basic`.
- RG6 fiel monocromatica, pretas sobre branco:
  `2114-bug-mono` e `2114-bug-mono-basic`.
- SG6 em blocos, tela toda em blocos com placar em
  blocos: `2114-bug-sg6` e `2114-bug-sg6-basic`. No
  MC-1000 o SG4/SG6 e global (porta $80), sem mistura
  de texto com blocos.

Para carregar: copie o WAV para a pasta `roms` ao lado
do `mc1000.zip`, ligue a maquina ate o prompt do BASIC,
monte e rebobine a fita (Gerenciador de Arquivos >
Cassete), digite `TLOAD` e aperte Play no Controle da
Fita. A tela parada depois do `TLOAD`, antes do Play, e
esperada. Reserva: monte a fita `-basic`, digite `LOAD`,
Play, depois `RUN`; rebobine antes de repetir.

Previews: `preview.png`, `preview-mono.png`,
`preview-sg6.png` e os tres `preview-title*.png`.

## Build

`./build.sh` compila com z88dk `+mc1000` (toolchain
local do Freeway, se existir) as 6 variantes e confere
BSS_END < $4000 (16 KB) em todas:

- 2114-bug: $24DE
- 2114-bug-basic: $26BC
- 2114-bug-mono: $24FE
- 2114-bug-mono-basic: $26DC
- 2114-bug-sg6: $24E6
- 2114-bug-sg6-basic: $26C4

## Smoke

`tests/smoke_z80.py` roda o binario num emulador Z80
generico, sem pokes (so leitura de variaveis): opcoes,
ajuda, Q inerte no teclado, cursor nas 4 direcoes, sonda
com distancia conferida na memoria, re-sonda sem custo,
dica, achar dois bugs indo ao chip lido da memoria,
pausa, recomecar, relogio, joystick e fogo+baixo dica.
Resultado: **41/41 nas tres versoes** (CG6, RG6 e SG6).

O smoke nao prova: carregamento da fita, cores exatas,
ritmo e leitura de teclado/joystick no MAME4droid real -
isso e teste de Marcelo no aparelho. A versao SG6 nao
tem teste em hardware real e o EMU1000 nao renderiza
SG6; ela foi conferida so no harness proprio.
