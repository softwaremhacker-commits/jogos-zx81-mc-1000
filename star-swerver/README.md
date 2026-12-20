# Star Swerver - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o titulo cogitado
The Princess and the Pea nao tem
edicao ZX81/TS1000 confirmada nas
buscas (NVG/WOS, Sinclair Library,
Timex/Sinclair Computers, zx81stuff
e indice The Type Fantastic); e o
conto de Andersen, sem jogo ZX81
localizado. A pasta reservada foi
renomeada de
`the-princess-and-the-pea/` para
`star-swerver/`, slug conferido livre
no catalogo, no repo e na sequencia
169 antes de fixar o substituto e de
novo antes de escrever.

Substituto: Star Swerver, type-in de
Tim Rogers na Sinclair User numero 1,
abril de 1982, p. 32; a Sinclair
Library lista a edicao ZX81 1K. Nao
foi localizada descricao publica alem
de titulo, autor e pagina.

Mecanica recriada do titulo (desviar
das estrelas), sem ROM, codigo ou
arte copiados. Adaptacoes declaradas:
a nave voa pela grade 16x11 desviando
das estrelas que descem; estrela que
passa vale +10, cometa (a cada 6
nascimentos) +30 e passar raspando na
coluna vizinha +20; completar a cota
de estrelas passadas vence, com bonus
de 50 por vida restante; batida custa
uma vida (3 vidas) e da
invencibilidade curta piscando;
segurar M ou o fogo liga o turbo, que
dobra a velocidade de queda e os
pontos; a queda acelera a cada 10
estrelas passadas; niveis A (FACIL,
NORMAL, DIFICIL, ritmo de queda e de
nascimento); B cota 30 ou 50; ESPACO
pausa (na pausa, R recomeca e T volta
ao titulo), H ajuda. Textos pt-BR
proprios, sem acentos.

## Controles

Quem comeca escolhe o controle; nao
misture teclado e joystick na mesma
partida.

- Teclado: O/P/A/Z move a nave, M
  segura o turbo. Q e inerte no
  teclado (e o baixo do joystick 1).
  No titulo, A muda o nivel, B muda a
  cota, H ajuda, ENTER comeca.
- Joystick 1: direcoes movem a nave,
  fogo segura o turbo.

## Versoes e fitas

Tres versoes, cada uma com a fita
principal (modo de jogo, TLOAD) e a
alternativa BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS.

- CG6 colorida: `star-swerver` e
  `star-swerver-basic`.
- RG6 fiel monocromatica, preto sobre
  branco: `star-swerver-mono` e
  `star-swerver-mono-basic`.
- SG6 em blocos (tela toda em blocos,
  placar em blocos; o SG4/SG6 do
  MC-1000 e global pela porta $80, sem
  mistura de texto e blocos celula a
  celula): `star-swerver-sg6` e
  `star-swerver-sg6-basic`.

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

- star-swerver.bin BSS_END=$282D
- star-swerver-basic.bin BSS_END=$2A0B
- star-swerver-mono.bin BSS_END=$2850
- star-swerver-mono-basic.bin
  BSS_END=$2A2E
- star-swerver-sg6.bin BSS_END=$2833
- star-swerver-sg6-basic.bin
  BSS_END=$2A11

Fonte unica em `src/star-swerver.c`
(C original, modo de jogo, IRQ
propria, teclado direto da matriz AY
com reg7 reescrito, desenho
incremental sem flicker).

## Smoke

`tests/smoke_z80.py` roda o binario num
emulador Z80 generico, sem pokes (so
leitura de variaveis): opcoes de nivel
e cota, ajuda, Q inerte no teclado,
parede bloqueando, turbo liga e
desliga, piloto que desvia das
estrelas ate passarem, batida custando
vida, pausa, recomecar, cota 50,
piloto com turbo vencendo a cota 30 e
joystick (move, Q desce, fogo turbo).
Resultado: 40/40 na CG6, 40/40 na RG6
mono (checagem de preto sobre branco,
conferida tambem no preview-mono) e
40/40 na SG6.

O smoke nao prova: carregamento da
fita, cores exatas, ritmo e leitura de
teclado/joystick no MAME4droid real -
isso e teste de Marcelo no aparelho. A
versao SG6 nao tem teste em hardware
real e o EMU1000 nao renderiza SG6;
ela foi conferida so no harness
proprio.
