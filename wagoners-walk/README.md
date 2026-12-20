# Wagoner's Walk - ZX81/TS1000 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Troca declarada: Baa Baa Black Sheep -> Wagoner's Walk

O titulo cogitado, Baa Baa Black Sheep, nao tem edicao
ZX81/TS1000 confirmada nas buscas (NVG/WOS, Sinclair
Library, Timex/Sinclair Computers, zx81stuff): e cantiga
infantil, com jogos de tabuleiro e apps modernos, sem
jogo de ZX81 localizado. Sheepwalk (Virgin, 1983) e
Sheep Dog Trials sao de ZX Spectrum/TS2068, nao ZX81.
Tambem nao consta do catalogo do conjunto nem do repo.

Substituto: **Wagoner's Walk**, listagem em *70 Games
for the Timex/Sinclair 1000 and 1500* (Tim Hartnell,
Addison-Wesley, 1983, p. 44), secao de jogos graficos em
movimento. O slug `wagoners-walk` estava livre no
catalogo, no repo e nas pastas da sequencia 141
(conferido antes de fixar o substituto e de novo antes
de escrever); a pasta reservada `baa-baa-black-sheep`
foi renomeada para `wagoners-walk`.

Mecanica recriada do titulo/genero, sem ROM, codigo,
arte ou textos copiados. Adaptacoes declaradas: a
carroca anda por um campo cercado de 16x11 (tres
tracados que rodam por nivel), recolhe sacos de la
(maximo 3 por viagem, 10 pontos cada) e entrega no
celeiro (25 pontos por saco); 6 sacos entregues fecham
o nivel, com bonus de 100; dois lobos perseguem pelo
caminho mais curto, com um pouco de acaso, e aceleram
a cada nivel; lobo que alcanca a carroca tira uma vida;
M/fogo e uma chicotada com recarga que atordoa lobo
proximo. Opcoes no titulo: A velocidade dos lobos
(lenta, normal, rapida) e B vidas (3 ou 5). Textos em
pt-BR sem acentos.

## Controles

- Teclado: O/P/A/Z move a carroca, M chicoteia. Q e
  inerte no teclado (e o baixo do joystick 1).
- Joystick 1: direcoes movem, fogo chicoteia.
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
| CG6 colorida | `wagoners-walk` | `wagoners-walk-basic` |
| RG6 fiel monocromatica (preto sobre branco) | `wagoners-walk-mono` | `wagoners-walk-mono-basic` |
| SG6 em blocos (tela toda em blocos) | `wagoners-walk-sg6` | `wagoners-walk-sg6-basic` |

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

- `wagoners-walk.bin` BSS_END=$2E69
- `wagoners-walk-basic.bin` BSS_END=$3047
- `wagoners-walk-mono.bin` BSS_END=$2E86
- `wagoners-walk-mono-basic.bin` BSS_END=$3064
- `wagoners-walk-sg6.bin` BSS_END=$2E4A
- `wagoners-walk-sg6-basic.bin` BSS_END=$3028

Modo de jogo com IRQ propria, teclado lido direto da
matriz pelo AY-3-8910 (reg7 reescrito a cada varredura),
desenho incremental sem apagar a cena inteira. Fonte
original em C em `src/wagoners-walk.c`, sem os padroes
que o sccz80 miscompila (ex.: soma de comparacoes
booleanas).

## Smoke

`tests/smoke_z80.py` roda o mesmo roteiro nas tres
versoes, sem pokes (so leitura de variaveis): titulo,
opcoes A/B, ajuda, inicio por teclado, lobos
perseguindo, Q inerte, carroca nas quatro direcoes,
chicotada, pontos/carga coerentes, relogio, vidas,
pausa, recomecar, inicio por joystick com as quatro
direcoes e fogo, e AY reg7 sem violacao.
Resultado: **35/35 verificacoes em cada versao**
(CG6, RG6 e SG6), com os previews gerados pelo proprio
smoke.

O smoke nao prova carga de fita, cores exatas, ritmo nem
leitura de teclado/joystick no MAME4droid real: isso e
teste de Marcelo no aparelho. Se algo parecer errado,
uma foto da tela ajuda a diagnosticar.
