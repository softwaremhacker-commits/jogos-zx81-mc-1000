# Cat and Mouse - ZX81/TS1000 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Troca declarada: Here We Go Round the Mulberry Bush -> Cat and Mouse

O titulo cogitado, Here We Go Round the Mulberry Bush, nao tem
edicao ZX81/TS1000 confirmada nas buscas (NVG/WOS, Sinclair
Library, Timex/Sinclair Computers, zx81stuff): e cantiga e
brincadeira de roda infantil, sem jogo de ZX81 localizado.
Tambem nao consta do catalogo do conjunto nem do repo.

Substituto: **Cat and Mouse**, da Biocal Software para o
Timex/Sinclair 1000, descrito no Timex/Sinclair Computers:
dois gatos perseguem um rato por um labirinto; o jogador
controla o rato e pontua a caminho do queijo. O slug
`cat-and-mouse` estava livre no catalogo, no repo e nas
pastas da sequencia 140 (conferido antes de fixar o
substituto e de novo antes de escrever); a pasta reservada
`mulberry-bush` foi renomeada para `cat-and-mouse`.

Mecanica recriada da descricao publica, sem ROM, codigo,
arte ou textos copiados. Adaptacoes declaradas: labirinto
proprio de 16x12; pedacos de queijo espalhados valem 10
pontos cada; o queijo grande, no canto superior direito,
so abre depois de coletar todos os pedacos, vale 100 e
sobe de nivel (vence ao completar o nivel 5); os dois
gatos perseguem pelo caminho mais curto com um pouco de
acaso e aceleram a cada nivel; gato que alcanca o rato
tira uma vida; M/fogo da um arranque curto com recarga.
Opcoes no titulo: A velocidade dos gatos (lenta, normal,
rapida) e B vidas (3 ou 5). Textos em pt-BR sem acentos.

## Controles

- Teclado: O/P/A/Z move o rato, M arranca. Q e inerte no
  teclado (e o baixo do joystick 1).
- Joystick 1: direcoes movem, fogo arranca.
- Quem comeca escolhe o controle: ENTER/M comeca no
  teclado, fogo comeca no joystick. Nao misture os dois
  no meio do jogo.
- H ajuda no titulo; T pausa, ENTER volta; R recomeca
  (so no teclado).

## Versoes e fitas

Tres versoes, cada uma com fita principal (modo de jogo,
`TLOAD`) e reserva BASIC (`LOAD` + `RUN`), em WAV e CAS
(12 fitas, com `.bin`/`.map` de cada build):

| Versao | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `cat-and-mouse` | `cat-and-mouse-basic` |
| RG6 fiel monocromatica (preto sobre branco) | `cat-and-mouse-mono` | `cat-and-mouse-mono-basic` |
| SG6 em blocos (tela toda em blocos) | `cat-and-mouse-sg6` | `cat-and-mouse-sg6-basic` |

Para carregar: copie o WAV para a pasta `roms` ao lado do
`mc1000.zip`, ligue a maquina ate o prompt do BASIC, monte
e rebobine a fita (Gerenciador de Arquivos > Cassette),
digite `TLOAD`, depois Play no Controle da Fita e espere;
a tela parada depois do `TLOAD` e normal enquanto a
maquina escuta. Reserva: monte o WAV `-basic`, `LOAD`,
Play, depois `RUN`; rebobine antes de tentar de novo.

Notas de video: CG6 porta $98; RG6 `-DMONO` porta $9E,
preto sobre branco (conferido no preview); SG6 `-DSG6`
porta $60 - no MC-1000 o semigrafico e global via porta
$80 (pino A/S), sem mistura texto+blocos celula a celula,
por isso placar e mensagens da SG6 tambem sao desenhados
em blocos. A SG6 nao foi testada em hardware real e o
EMU1000 nao renderiza SG6.

Previews: `preview.png`, `preview-mono.png`,
`preview-sg6.png` e os de titulo `preview-title.png`,
`preview-title-mono.png`, `preview-title-sg6.png`.

## Build

`./build.sh` compila os seis builds com z88dk `+mc1000`
(toolchain local do Freeway, se existir) e confere
BSS_END < $4000 (16 KB) em todos:

- `cat-and-mouse.bin` BSS_END=$2AC2
- `cat-and-mouse-basic.bin` BSS_END=$2CA0
- `cat-and-mouse-mono.bin` BSS_END=$2AEC
- `cat-and-mouse-mono-basic.bin` BSS_END=$2CCA
- `cat-and-mouse-sg6.bin` BSS_END=$2C67
- `cat-and-mouse-sg6-basic.bin` BSS_END=$2E45

Modo de jogo com IRQ propria, teclado lido direto da
matriz pelo AY-3-8910 (reg7 reescrito a cada varredura),
desenho incremental sem apagar a cena inteira. Fonte
original em C em `src/cat-and-mouse.c`, sem os padroes
que o sccz80 miscompila (ex.: soma de comparacoes
booleanas).

## Smoke

`tests/smoke_z80.py` roda o mesmo roteiro nas tres
versoes, sem pokes (so leitura de variaveis): titulo,
opcoes A/B, ajuda, inicio por teclado, gato perseguindo,
Q inerte, rato nas quatro direcoes, arranque, pontos,
relogio, pausa, recomecar, inicio por joystick com as
quatro direcoes e fogo, e AY reg7 sem violacao.
Resultado: **33/33 verificacoes em cada versao**
(CG6, RG6 e SG6), com os previews gerados pelo proprio
smoke.

O smoke nao prova carga de fita, cores exatas, ritmo nem
leitura de teclado/joystick no MAME4droid real: isso e
teste de Marcelo no aparelho. Se algo parecer errado,
uma foto da tela ajuda a diagnosticar.
