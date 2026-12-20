# Beethoven - ZX81/TS1000 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Troca declarada: Twinkle Twinkle Little Star -> Beethoven

O titulo cogitado, Twinkle Twinkle Little Star, nao tem
edicao ZX81/TS1000 confirmada nas buscas (NVG/WOS, Sinclair
Library, Timex/Sinclair Computers, zx81stuff): e cantiga
infantil, sem programa de ZX81 localizado. Tambem nao
consta do catalogo do conjunto nem do repo.

Substituto: **Beethoven**, programa de musica para
ZX81/TS1000 de Stephane Crainic, publicado na Sinclair
User de fevereiro de 1983 (p. 54, listagem para o ZX81) e
descrito no Timex/Sinclair Computers (Timex Sinclair User
n. 1): permite produzir musica no T/S1000/ZX81, ligando
valores aos tons da escala musical. O slug `beethoven`
estava livre no catalogo, no repo e nas pastas da
sequencia 141 (conferido antes de fixar o substituto e de
novo antes de escrever); a pasta reservada
`twinkle-twinkle` foi renomeada para `beethoven`.

Mecanica recriada da descricao publica, sem ROM, codigo,
arte ou textos copiados. Adaptacoes declaradas: piano de
8 teclas (DO, RE, MI, FA, SOL, LA, SI, DO agudo) tocado
no AY-3-8910, com pauta desenhada na tela; no modo REPITA
o computador mostra e toca uma melodia (4 notas no nivel
1, uma a mais por nivel) e o jogador repete na ordem -
nota certa vale 10, melodia completa vale 50 por nivel,
nota errada perde uma das vezes (3 ou 5) e a melodia e
mostrada de novo; vencer e completar o nivel 13. No modo
LIVRE, tocar a vontade, 1 ponto por nota. Opcoes no
titulo: A modo (repita/livre), B ritmo (lento, normal,
rapido) e C erros (3 ou 5). Textos em pt-BR sem acentos.

## Controles

- Teclado: A S D F G H J K tocam as 8 notas. Q e inerte
  no teclado (e o baixo do joystick 1).
- Joystick 1: esquerda/direita move o cursor sobre as
  teclas, fogo toca a nota do cursor.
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
| CG6 colorida | `beethoven` | `beethoven-basic` |
| RG6 fiel monocromatica (preto sobre branco) | `beethoven-mono` | `beethoven-mono-basic` |
| SG6 em blocos (tela toda em blocos) | `beethoven-sg6` | `beethoven-sg6-basic` |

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

- `beethoven.bin` BSS_END=$21B7
- `beethoven-basic.bin` BSS_END=$2395
- `beethoven-mono.bin` BSS_END=$220F
- `beethoven-mono-basic.bin` BSS_END=$23ED
- `beethoven-sg6.bin` BSS_END=$235B
- `beethoven-sg6-basic.bin` BSS_END=$2539

Modo de jogo com IRQ propria, teclado lido direto da
matriz pelo AY-3-8910 (reg7 reescrito a cada varredura),
desenho incremental sem apagar a cena inteira. Fonte
original em C em `src/beethoven.c`, sem os padroes que o
sccz80 miscompila (ex.: soma de comparacoes booleanas e
elemento de array direto em expressao/chamada).

## Smoke

`tests/smoke_z80.py` roda o mesmo roteiro nas tres
versoes, sem pokes (so leitura de variaveis; a sequencia
da melodia e lida da memoria para o roteiro repetir as
notas certas): titulo, opcoes A/B/C, ajuda, inicio por
teclado, melodia mostrada, Q inerte, nota errada tirando
vez e ouvindo de novo, melodia repetida pontuando e
subindo de nivel, relogio, pausa, recomecar, inicio por
joystick com cursor nas duas direcoes e fogo tocando a
nota certa, e AY reg7 sem violacao.
Resultado: **31/31 verificacoes em cada versao**
(CG6, RG6 e SG6), com os previews gerados pelo proprio
smoke.

O smoke nao prova carga de fita, cores exatas, ritmo nem
leitura de teclado/joystick no MAME4droid real: isso e
teste de Marcelo no aparelho. Se algo parecer errado,
uma foto da tela ajuda a diagnosticar.
