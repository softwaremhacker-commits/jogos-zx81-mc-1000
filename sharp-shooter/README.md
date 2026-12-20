# Sharp Shooter — ZX 81 para MC-1000 (sequência 217)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The
Spindle, the Shuttle, and the Needle**. Não foi
confirmada edição ZX81/TS1000 desse título nas
buscas: é o conto dos Grimm, sem jogo ZX81
localizado com esse nome.

Substituto: **Sharp Shooter**, de Colin Baxter
(Crawley, Sussex), type-in para o ZX81 de 1K em
*Sinclair Programs*, novembro de 1983, p. 21
(seção ZX-81). Pela descrição da revista, deve-se
atirar em todas as caixas sem errar nenhuma nem
sair da tela: errar uma caixa desconta dois
pontos, sair da tela desconta cinco e o placar
máximo é 100. O slug `sharp-shooter` estava livre
no catálogo, no repositório e nas sequências
(conferido antes de fixar, incluindo variantes de
grafia e a fonte revista+edição+página); a pasta
reservada `the-spindle-the-shuttle-and-the-needle/`
foi renomeada para `sharp-shooter/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir da
descrição pública, com as adaptações declaradas
abaixo. Textos em pt-BR sem acentos.

## Como jogar

Adaptações declaradas: o jogo é dividido em séries
de 10 caixas. As caixas atravessam 7 fileiras nos
dois sentidos, até 3 por vez, e o canhão na base
anda para os lados e atira para cima, um tiro por
vez — mire onde a caixa estará quando o tiro
chegar à fileira dela. Cada série começa com 100
pontos, como no original: tiro que sai da tela sem
acertar custa 2 pontos e caixa que sai da tela
custa 5. Série terminada com 60 pontos ou mais
conta para a cota e soma seus pontos ao placar
(série perfeita de 100 ganha bônus de 25); série
abaixo de 60 custa uma vida (3 no total) e não
conta. As caixas andam mais depressa no nível
difícil.

- Cota de 3 ou 5 séries boas; bônus final de 50
  por vida restante.
- Título: **A** muda o nível (ritmo das caixas:
  fácil, normal, difícil), **B** muda a cota
  (3/5), **H** mostra a ajuda.
- Teclado: **O** esquerda, **P** direita, **M**
  atira. **A**/**Z** não têm uso no jogo e a tecla
  **Q** é inerte no teclado (é o "baixo" do
  joystick 1).
- Joystick 1: esquerda/direita move, fogo atira.
- Quem começa a partida escolhe o controle
  (ENTER/M = teclado; fogo ou direção do joystick
  = joystick). Não misture os dois no meio do jogo.
- **ESPAÇO** pausa (ENTER volta, **R** recomeça,
  **T** volta ao título).

## Versões e fitas

Três versões, cada uma com a fita principal (modo
de jogo, `TLOAD`) e a reserva BASIC (`LOAD` +
`RUN`): 6 builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida (estande azul, caixas vermelhas de miolo amarelo, textos amarelos, fileiras verdes) | `sharp-shooter.wav/.cas` | `sharp-shooter-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `sharp-shooter-mono.wav/.cas` | `sharp-shooter-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos; caixas vermelhas, canhão azul, fileiras verdes pela cor por byte) | `sharp-shooter-sg6.wav/.cas` | `sharp-shooter-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem
em 16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $2BAA, CG6-BASIC $2D88, RG6
$2BCD, RG6-BASIC $2DAB, SG6 $2B91, SG6-BASIC
$2D6F.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura
de texto com blocos célula a célula — por isso o
placar e as mensagens também são desenhados em
blocos e a cor é por byte (a caixa pode tingir-se
da cor da fileira vizinha).

Para carregar: copie o WAV para a pasta das ROMs
ao lado de `mc1000.zip`, inicie a máquina até o
prompt BASIC, monte e rebobine a fita no
Gerenciador de Arquivos > Cassette, digite
`TLOAD`, aperte Play no Controle da Fita e
aguarde. Na reserva BASIC, monte a fita `-basic`,
digite `LOAD`, aperte Play e depois `RUN`
(rebobine antes de repetir).

## Testes

Smoke Z80 sem pokes (`tests/smoke_z80.py`), nas
três versões: opções de nível/cota, ajuda, tiro no
vazio custando 2 pontos, Q/A/Z inertes no teclado,
canhão para esquerda/direita, piloto que atira nas
caixas prevendo a coluna de chegada do tiro até
cumprir a cota de 3 séries e vencer, caixas saindo
da tela e zerando as vidas no difícil, pausa/
recomeçar/título, cota 5 e joystick (inclusive o
"baixo" em Q e cota completa pelo joystick). Tudo
verde: CG6 66/66, RG6 67/67 (checagem extra de
preto sobre branco), SG6 66/66. Os 6 previews PNG
(`preview`, `preview-mono`, `preview-sg6` e os três
de título) saem desse smoke e foram conferidos
visualmente.

O que o smoke **não** prova: carregamento da
fita, cores exatas, ritmo e leitura do
teclado/joystick no MAME4droid real são teste de
Marcelo. A versão SG6 não tem teste em hardware e
o EMU1000 não renderiza SG6.

## Arquivos

- `src/sharp-shooter.c` — fonte C original (z88dk
  +mc1000), modo de jogo, IRQ própria, teclado
  direto da matriz AY (reg7 reescrito), desenho
  incremental sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
