# Tardis Lander - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o titulo cogitado
The Shepherdess and the Chimney Sweep
e o conto de Hans Christian Andersen
(duas figurinhas de porcelana que fogem
pela chamine); nao tem edicao
ZX81/TS1000 confirmada nas buscas
(NVG/WOS, Sinclair Library,
Timex/Sinclair Computers, zx81stuff e
indice The Type Fantastic). A pasta
reservada foi renomeada de
`the-shepherdess-and-the-chimney-sweep/`
para `tardis-lander/`, slug conferido
livre no catalogo, no repo e na
sequencia 174 antes de fixar o
substituto e de novo antes de escrever.

Substituto: Tardis Lander, type-in para
o ZX81 de 1K de Terry Bishop, secao
ZX-81 de Sinclair Programs, fevereiro
de 1984, p. 15. Descricao publica da
revista: como o Doutor, guiar a nave
com as teclas 5 e 8 ate a plataforma
do planeta, evitando as estrelas e
planetas que aparecem, cujo campo
gravitacional derruba a nave; pouso
seguro vale 30 pontos e passa a
proxima folha.

Mecanica recriada dessa descricao, sem
ROM, codigo ou arte copiados.
Adaptacoes declaradas: grade 16x11; a
nave larga no topo e desce sozinha, um
passo por vez; O/P guia para os lados
(no original, 5/8); A/M freia, subindo
uma casa e gastando combustivel (12
por folha, adaptacao nova); a
plataforma tem 3 casas e e sorteada a
cada folha, junto de 5 corpos (estrelas
e planetas sorteados); ficar vizinho de
um corpo puxa a nave uma casa extra
para baixo (a gravidade da descricao);
bater num corpo ou pousar fora da
plataforma custa uma vida (3 vidas) e
sorteia folha nova; pouso seguro vale
+30 (como no original) mais o bonus do
combustivel restante; cota de 6 ou 10
folhas, com bonus de 50 por vida
restante; niveis A mudam o ritmo da
descida (FACIL, NORMAL, DIFICIL) e
cada folha acelera um pouco; B cota 6
ou 10; ESPACO pausa (na pausa, R
recomeca e T volta ao titulo), H
ajuda. Textos pt-BR proprios, sem
acentos.

## Controles

Quem comeca escolhe o controle; nao
misture teclado e joystick na mesma
partida.

- Teclado: O/P guia, M ou A freia.
  Q e inerte no teclado (e o baixo do
  joystick 1). No titulo, A muda o
  nivel, B muda a cota, H ajuda,
  ENTER comeca.
- Joystick 1: esquerda/direita guia,
  cima ou fogo freia, baixo e
  registrado sem efeito na descida.

## Versoes e fitas

Tres versoes, cada uma com a fita
principal (modo de jogo, TLOAD) e a
alternativa BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS.

- CG6 colorida: `tardis-lander` e
  `tardis-lander-basic`.
- RG6 fiel monocromatica, preto sobre
  branco: `tardis-lander-mono` e
  `tardis-lander-mono-basic`.
- SG6 em blocos (tela toda em blocos,
  placar em blocos; o SG4/SG6 do
  MC-1000 e global pela porta $80, sem
  mistura de texto e blocos celula a
  celula): `tardis-lander-sg6` e
  `tardis-lander-sg6-basic`.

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

- tardis-lander.bin BSS_END=$2A20
- tardis-lander-basic.bin
  BSS_END=$2BFE
- tardis-lander-mono.bin
  BSS_END=$2A42
- tardis-lander-mono-basic.bin
  BSS_END=$2C20
- tardis-lander-sg6.bin
  BSS_END=$2A74
- tardis-lander-sg6-basic.bin
  BSS_END=$2C52

Fonte unica em `src/tardis-lander.c`
(C original, modo de jogo, IRQ
propria, teclado direto da matriz AY
com reg7 reescrito, desenho
incremental sem flicker).

## Smoke

`tests/smoke_z80.py` roda o binario num
emulador Z80 generico, sem pokes (so
leitura de variaveis): opcoes de nivel
e cota, ajuda, Q inerte no teclado,
guia para os dois lados, freio gastando
combustivel, piloto que desvia dos
corpos e pousa na plataforma ate
completar a cota de 6 vencendo, derrota
pousando fora da plataforma (3 vidas),
pausa, recomecar, cota 10 e joystick
(baixo registrado, pousa na base).
Resultado: 60/60 na CG6, 61/61 na RG6
mono (checagem extra de preto sobre
branco, conferida tambem no
preview-mono) e 60/60 na SG6.

O smoke nao prova: carregamento da
fita, cores exatas, ritmo e leitura de
teclado/joystick no MAME4droid real -
isso e teste de Marcelo no aparelho. A
versao SG6 nao tem teste em hardware
real e o EMU1000 nao renderiza SG6;
ela foi conferida so no harness
proprio.
