# Take Off - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o titulo cogitado
The Goblin and the Grocer nao tem
edicao ZX81/TS1000 confirmada nas
buscas (NVG/WOS, Sinclair Library,
Timex/Sinclair Computers, zx81stuff
e indice The Type Fantastic); e o
conto de Andersen (1852). A pasta
reservada foi renomeada de
`the-goblin-and-the-grocer/` para
`take-off/`, slug conferido livre no
catalogo, no repo e na sequencia 172
antes de fixar o substituto e de novo
antes de escrever.

Substituto: Take Off, type-in ZX-81
em Sinclair Programs, maio de 1983,
p. 27 (secao ZX-81 do sumario da
edicao, no archive.org).

Mecanica recriada do titulo
(decolagem), sem ROM, codigo ou arte
copiados. Adaptacoes declaradas:
grade 16x11, pista na fileira 9 e
cerca no fim; P/M acelera e O freia;
com velocidade 8 ou mais, A decola
(+25) antes da cerca - bater nela
custa uma vida (3 vidas); no ar o
aviao avanca sem parar e volta pela
esquerda, A/Z sobe e desce, a
velocidade cai sem acelerador (e mais
rapido sem combustivel) e abaixo de
5 ha estol; passar pelo arco vale
+100 e sorteia outro; passaro que
acerta custa vida; pouso na pista com
velocidade ate 10 vale +50 e recomeca
o voo com combustivel cheio (pouso
mais rapido ou estol na pista custa
vida); cota de 6 ou 10 arcos, com
bonus de 100 por vida restante;
niveis A mudam o ritmo dos passaros
(FACIL, NORMAL, DIFICIL) e cada voo
novo acelera um pouco; B cota 6 ou
10; ESPACO pausa (na pausa, R
recomeca e T volta ao titulo), H
ajuda. Textos pt-BR proprios, sem
acentos.

## Controles

Quem comeca escolhe o controle; nao
misture teclado e joystick na mesma
partida.

- Teclado: P ou M acelera, O freia,
  A sobe/decola, Z desce. Q e inerte
  no teclado (e o baixo do joystick
  1). No titulo, A muda o nivel, B
  muda a cota, H ajuda, ENTER comeca.
- Joystick 1: direita ou fogo acelera,
  esquerda freia, cima sobe/decola,
  baixo desce.

## Versoes e fitas

Tres versoes, cada uma com a fita
principal (modo de jogo, TLOAD) e a
alternativa BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS.

- CG6 colorida: `take-off` e
  `take-off-basic`.
- RG6 fiel monocromatica, preto sobre
  branco: `take-off-mono` e
  `take-off-mono-basic`.
- SG6 em blocos (tela toda em blocos,
  placar em blocos; o SG4/SG6 do
  MC-1000 e global pela porta $80, sem
  mistura de texto e blocos celula a
  celula): `take-off-sg6` e
  `take-off-sg6-basic`.

Previews: `preview.png`,
`preview-mono.png`, `preview-sg6.png`
e os de titulo `preview-title.png`,
`preview-title-mono.png`,
`preview-title-sg6.png`.

No MAME4droid, monte a fita WAV
principal (Gerenciador de Arquivos >
Cassete), digite `TLOAD`, depois Play
no Controle da Fita e aguarde.
Alternativa `-basic`: monte, digite
`LOAD`, Play, depois `RUN` (rebobine
antes de tentar de novo).

## Build

`./build.sh` recompila os 6 builds com
o z88dk `+mc1000` local do projeto do
Freeway (ou o do PATH) e confere
BSS_END < $4000 (16 KB) em todos:

- take-off.bin BSS_END=$2F2A
- take-off-basic.bin BSS_END=$3108
- take-off-mono.bin BSS_END=$2F53
- take-off-mono-basic.bin
  BSS_END=$3131
- take-off-sg6.bin BSS_END=$2E92
- take-off-sg6-basic.bin
  BSS_END=$3070

Fonte unica em `src/take-off.c`
(C original, modo de jogo, IRQ
propria, teclado direto da matriz AY
com reg7 reescrito, desenho
incremental sem flicker).

## Smoke

`tests/smoke_z80.py` roda o binario num
emulador Z80 generico, sem pokes (so
leitura de variaveis): opcoes de nivel
e cota, ajuda, Q inerte no teclado,
sem velocidade nao decola, piloto
acelera, decola, freia, desvia dos
passaros e atravessa arcos ate
completar a cota de 6 vencendo,
derrota batendo na cerca (3 vidas),
pausa, recomecar, cota 10, pouso
seguro e joystick (baixo no chao,
acelera, decola e atravessa arco).
Resultado: 67/67 na CG6, 68/68 na RG6
mono (checagem extra de preto sobre
branco, conferida tambem no
preview-mono) e 67/67 na SG6.

O smoke nao prova: carregamento da
fita, cores exatas, ritmo e leitura de
teclado/joystick no MAME4droid real -
isso e teste de Marcelo no aparelho. A
versao SG6 nao tem teste em hardware
real e o EMU1000 nao renderiza SG6;
ela foi conferida so no harness
proprio.
