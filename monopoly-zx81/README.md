# Monopoly ZX81 — MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 68 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **The Last of Us**. Nas descrições públicas
consultadas não se confirmou edição para o Sinclair ZX81: é o jogo
da Naughty Dog lançado em 2013 para PlayStation 3, sem versão para
o ZX81 (1981). O substituto é um clássico confirmado do ZX81 e
ainda não convertido neste conjunto: **Monopoly**, da Work Force
para o ZX81 (1982), citado na *Sinclair User* de abril/1982 — até
seis jogadores competem e o ZX81 faz de tabuleiro, livro de regras,
árbitro, lançador de dados, contador e cobrador de aluguéis. A
troca também está declarada no cabeçalho da fonte.

## O jogo

O computador é o tabuleiro, o árbitro, o lançador de dados, o
contador e o cobrador de aluguéis. Você e o **computador** percorrem
um tabuleiro de **24 casas** com dois dados: caindo num imóvel livre,
você pode **comprá-lo**; caindo no imóvel do outro, paga **aluguel**
(o **dobro** se ele tiver o par do grupo; a companhia cobra pela
soma dos dados). Há **estações**, cartas de **sorte**, **imposto**,
**prisão** e **salário de 200** ao passar pelo início. Dados iguais
jogam de novo. Na prisão, o fogo paga 50 e rola; o baixo espera
(sai grátis após duas esperas).

Adaptações declaradas desta recriação original (nenhuma ROM, código,
desenho ou texto do original foi copiado; os nomes das casas são
inventados):

- **2 jogadores** (você contra o computador), em vez de até seis;
- partida curta de **15 rodadas**: vence o **maior patrimônio**
  (caixa + imóveis); a **falência** encerra antes;
- sem casas/hotéis, hipoteca, leilões nem negociação entre
  jogadores;
- **dificuldade com Z/X** no título: muda o caixa inicial do
  computador (1200/1500/1800).

## Controles

Quem começa escolhe o controle, e não se mistura no meio da partida:

- **Teclado:** **M** (ou espaço/ENTER) começa; **M**/espaço rola os
  dados, compra e paga a saída da prisão; **A** (baixo) passa na
  compra e espera na prisão.
- **Joystick 1:** **fogo** começa, rola, compra e paga a prisão;
  **baixo** (tecla **Q** na matriz) passa e espera. No MAME4droid, a
  opção de mapeamento JOYSTICK A precisa estar ligada nas
  configurações da máquina.
- **H** ajuda no título, **Z/X** dificuldade, **T** volta ao título
  durante a partida.

## Versões e fitas

Três versões, cada uma com a fita principal de modo de jogo
(**TLOAD**) e a alternativa BASIC (**LOAD** + **RUN**), em WAV e
CAS (12 fitas, geradas com `-Cz--fast`, para emulador):

| Versão | Modo de vídeo | Fitas |
|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `monopoly-zx81.wav/.cas`, `monopoly-zx81-basic.wav/.cas` |
| Fiel monocromática | RG6/HGR 256×192 (`$80=$9E`) | `monopoly-zx81-mono.wav/.cas`, `monopoly-zx81-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `monopoly-zx81-sg6.wav/.cas`, `monopoly-zx81-sg6-basic.wav/.cas` |

Na versão SG6 o A/S é global na porta `$80`: a tela inteira é de
blocos, sem mistura de texto com blocos, e o placar vai em letras
de bloco. O EMU1000 não renderiza SG6; essa versão foi conferida
pelo datasheet do MC6847 no smoke test.

Para carregar: copie o WAV para a pasta `roms` ao lado do
`mc1000.zip`, inicie a máquina até o prompt do BASIC, monte e
rebobine a fita no Gerenciador de Arquivos/Cassette, digite
`TLOAD`, depois Play no Controle da Fita e aguarde (a tela fica
parada enquanto a máquina escuta). Alternativa: monte a fita
`-basic`, digite `LOAD`, Play, e depois `RUN`, rebobinando antes
de qualquer nova tentativa.

## Construção e teste

`./build.sh` recompila as seis variantes com z88dk `+mc1000`
(modo de jogo com página reinicializada, placar espelhado, IRQ
própria de 368 Hz sem encadear a da ROM, matriz de teclado pelo
AY com o registrador 7 reescrito a cada varredura, desenho
incremental) e confere **BSS < $4000** (limite de 16 KB) nos seis
builds.

`tests/smoke_z80.py` roda o mesmo roteiro nas três versões num
emulador Z80 genérico (requer os módulos Python `z80` e Pillow):
título, ajuda, dificuldade, início pelo teclado, rolar os dados e
comprar só pela matriz (sem pokes no essencial) até o fim das 15
rodadas com vencedor e, em máquina fresca, início, rolagem,
passada com o baixo (Q) e compra pelo joystick. Os previews
`preview*.png` (título e partida das três versões) saem desse
smoke. O teste não prova carga por fita, cores exatas, ritmo nem
leitura de teclado no aparelho; isso só o teste no MAME4droid ou
no hardware confirma.
