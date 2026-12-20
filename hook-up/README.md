# Hook-Up - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o titulo cogitado
The Ugly Duckling nao tem edicao
ZX81/TS1000 confirmada nas buscas
(NVG/WOS, Sinclair Library,
Timex/Sinclair Computers e
zx81stuff); e o conto infantil do
patinho feio. A pasta reservada foi
renomeada de `the-ugly-duckling/`
para `hook-up/`, slug conferido
livre no catalogo, no repo e na
sequencia 165 antes de fixar o
substituto e de novo antes de
escrever.

Substituto: Hook-Up, de Andrew
Evans e Ian Williams, type-in para
ZX81 1K em Sinclair Programs,
dezembro de 1983, p. 20. Descricao
publica: decola-se de helicoptero
para resgatar Sam, preso numa
plataforma de petroleo em mar
crescente; baixa-se o gancho ate o
"S" que representa Sam e tenta-se
ica-lo; nao se pode voar direto
para a frente.

Mecanica recriada da descricao, sem
ROM, codigo ou arte copiados.
Adaptacoes declaradas: o voo e so
na diagonal (teclas combinadas
O+A, P+A, O+Z, P+Z; joystick nas
diagonais), como o "nao voa direto
para a frente" do original; o
gancho desce e sobe com M/fogo,
prende Sam na ponta (50 pontos),
recolhe e entrega na base a
esquerda baixando o cabo ate o
conves (200 pontos); Sam reaparece
na plataforma em posicao sorteada;
vence quem completar a cota (3 ou
5 resgates) antes do tempo, com
bonus do tempo e dos helicopteros;
mar, torre de perfuracao e conveses
derrubam o helicoptero (3 no
total); rajadas de vento empurram
o helicoptero de lado; niveis A
(FACIL 120 s e vento raro, NORMAL
90 s, DIFICIL 60 s e vento
frequente); B cota 3 ou 5; ESPACO
pausa (na pausa, R recomeca e T
volta ao titulo), H ajuda. Textos
pt-BR proprios, sem acentos.

## Controles

Quem comeca escolhe o controle; nao
misture teclado e joystick na mesma
partida.

- Teclado: O+A, P+A, O+Z e P+Z
  voam nas diagonais, M desce/sobe
  o gancho. Q e inerte no teclado
  (e o baixo do joystick 1). No
  titulo, A muda o nivel, B muda a
  cota, H ajuda, ENTER comeca.
- Joystick 1: diagonais voam, fogo
  desce/sobe o gancho.

## Versoes e fitas

Tres versoes, cada uma com a fita
principal (modo de jogo, TLOAD) e a
alternativa BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS.

- CG6 colorida: `hook-up` e
  `hook-up-basic`.
- RG6 fiel monocromatica, preto
  sobre branco: `hook-up-mono` e
  `hook-up-mono-basic`.
- SG6 em blocos (tela toda em
  blocos, placar em blocos; o
  SG4/SG6 do MC-1000 e global pela
  porta $80, sem mistura de texto e
  blocos celula a celula):
  `hook-up-sg6` e
  `hook-up-sg6-basic`.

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

- hook-up.bin BSS_END=$2CA0
- hook-up-basic.bin BSS_END=$2E7E
- hook-up-mono.bin BSS_END=$2CCF
- hook-up-mono-basic.bin BSS_END=$2EAD
- hook-up-sg6.bin BSS_END=$2C58
- hook-up-sg6-basic.bin BSS_END=$2E36

Fonte unica em `src/hook-up.c`
(C original, modo de jogo, IRQ
propria, teclado direto da matriz
AY com reg7 reescrito, desenho
incremental sem flicker).

## Smoke

`tests/smoke_z80.py` roda o binario
num emulador Z80 generico, sem
pokes (so leitura de variaveis):
opcoes de nivel e cota, ajuda, Q
inerte no teclado, tecla reta sem
voo, diagonais, gancho descendo e
subindo, piloto que resgata Sam
tres vezes e completa a cota
vencendo, derrota com 3 quedas no
mar, pausa, recomecar, cota 5,
vento no dificil e joystick
(diagonal, baixo e resgate).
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
