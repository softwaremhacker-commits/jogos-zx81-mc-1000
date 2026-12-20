# Awari — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 67 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **The Witcher 3: Wild Hunt**, mas as descrições
públicas **não confirmam edição ZX81**: The Witcher 3 é de 2015
(CD Projekt Red, Windows/PlayStation 4/Xbox One; depois Nintendo
Switch, PlayStation 5 e Xbox Series). O substituto é **Awari**,
confirmado para o ZX81 de 16K (Cassette Two de Michael Orwin,
1981/82, com dez jogos em BASIC; também edição da Understanding
Ltd resenhada na época) e ainda não convertido neste conjunto.
Na descrição pública da edição ZX81, as tigelas 1 a 6 são do
jogador, a casa é a tigela 7 à direita, as tigelas 8 a 13 são do
ZX81 e a casa dele é a 14, à esquerda, semeando em sentido
anti-horário. As regras seguem essa descrição e as regras
públicas do Awari/mancala de casa, em recriação original, sem
ROM, código ou arte copiados.

## O jogo

Tabuleiro de 14 tigelas: as suas **1–6** embaixo, sua **casa (7)**
à direita, as do ZX81 **8–13** em cima (da direita para a
esquerda) e a casa dele **(14)** à esquerda. Cada tigela começa
com **4 feijões** (48 no total) e as casas vazias.

- Escolha uma tigela sua não vazia e **semeie** os feijões um a
  um nas tigelas seguintes, em sentido anti-horário, **incluindo
  a sua casa** e **pulando a casa do ZX81**.
- Último feijão na sua casa: **joga de novo**.
- Último feijão numa tigela sua **vazia**: **captura** esse feijão
  e todos os da tigela oposta para a sua casa.
- Quando uma fileira esvazia, a partida acaba e os feijões
  restantes vão para a casa do dono da fileira. **Mais feijões
  na casa vence** (25 garante; 24×24 empata e repete a partida).

São 3 rodadas contra CPU cada vez mais forte (1: joga a primeira
tigela; 2: gulosa pela casa; 3: gulosa com peso maior para jogar
de novo e capturar). Vencer avança a rodada e rende 500 pontos
mais 10 por feijão na casa; vencer a rodada 3 é o campeonato.
Perder custa 1 vida (3 vidas). Empate repete a rodada.

- Nível 1–3 (tecla `A` no título): escolhe em qual rodada começar.

## Controles

Quem começa escolhe o controle, e não se mistura no meio do jogo:

- `M` (ou espaço/ENTER) começa pelo **teclado**: `A`/`L` move o
  cursor entre as tigelas 1–6, `K`/`S`/`M` semeia a tigela
  escolhida.
- Fogo do **joystick 1** começa pelo joystick: esquerda/direita
  move o cursor, cima, baixo (baixo é a linha do `Q`) ou fogo
  semeia.
- `H` ajuda no título, `T` volta ao título durante o jogo.

## Versões

Três versões, cada uma com fita principal (modo de jogo, `TLOAD`) e
alternativa BASIC (`LOAD` + `RUN`), em WAV e CAS (`-Cz--fast`, para
emulador; para hardware real, regrave sem o `--fast`):

| Versão | Arquivos | Vídeo |
|---|---|---|
| Colorida | `awari`, `awari-basic` | CG6 128×192, porta `$80=$98` |
| Monocromática fiel | `awari-mono`, `awari-mono-basic` | RG6/HGR 256×192, porta `$80=$9E` |
| Blocos | `awari-sg6`, `awari-sg6-basic` | SG6 64×48, porta `$80=$60` |

Na versão SG6 a tela inteira é de blocos (o pino A/S é global na
porta `$80`, sem misturar texto com blocos): placar, painel e
mensagens são desenhados em letras de bloco. **O EMU1000 não
renderiza SG6**; essa versão foi conferida no harness próprio do
smoke test, pelo datasheet do MC6847.

Para carregar: copie o WAV para a pasta das ROMs, inicie a máquina
vazia até o prompt do BASIC, monte e rebobine a fita (Gerenciador de
Arquivos → Cassette), digite `TLOAD`, aperte Play no Controle da
Fita e aguarde. Alternativa: monte o WAV `-basic`, digite `LOAD`,
aperte Play e depois `RUN` (rebobine antes de tentar de novo).

## Técnica

z88dk `+mc1000`, modo de jogo (gaming), IRQ própria de tick, matriz
de teclado lida direto pelo AY-3-8910 com o registrador de direção
(reg 7) reescrito a cada varredura, desenho incremental (só a faixa
do tabuleiro, o placar e a mensagem são redesenhados quando mudam),
sem soma de comparações booleanas. `./build.sh` recompila os seis
builds e confere `BSS < $4000` em todos (última conferência:
`$29FE`, `$2BDC`, `$2A25`, `$2C03`, `$2C1C`, `$2DFA`).

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 com a matriz de
teclado simulada, o mesmo roteiro nas três versões, jogando de
verdade e sem pokes: título, `A` girando o nível 1→2→3→1, ajuda,
início pelo teclado, tabuleiro inicial (4 por tigela, casas
vazias), cursor com `A`/`L`, semear a tigela 3 caindo na casa e
jogando de novo, tigela vazia recusada, semear com `K` e com `S`
com resposta da CPU, vitória na partida da rodada 1 (jogadas
escolhidas por minimax lendo as tigelas da memória, com capturas e
jogadas extras), avanço para a rodada 2, volta ao título com `T`,
vitória na rodada 3 e campeonato, e volta ao título; depois início
pelo fogo do joystick, cursor com esquerda/direita, semear com cima
(jogando de novo), com baixo (`Q` = baixo do joystick 1) e com o
fogo, sempre com a soma dos feijões conferida em 48. Resultado:
**28/28 verificações nas três versões** (CG6, RG6 e SG6), com
previews de título e de jogo gerados do próprio teste e conferidos
visualmente (`preview*.png`).

O que o smoke **não** prova: carregamento real da fita, cores e
ritmo exatos no MAME4droid/hardware, leitura do joystick físico e
a renderização SG6 fora do harness (o EMU1000 não renderiza SG6).
Isso só o teste na máquina/emulador do usuário confirma.
