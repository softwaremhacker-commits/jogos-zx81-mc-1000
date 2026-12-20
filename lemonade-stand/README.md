# Lemonade Stand — ZX 81 para MC-1000 (sequência 198)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The Goose
Girl**. Não foi confirmada edição ZX81/TS1000 distinta
desse título nas buscas: é conto dos Grimm, sem jogo
ZX81 localizado com esse nome.

Substituto: **Lemonade Stand**, de Robert Street,
type-in para o ZX81 em *Sinclair Programs*, dezembro
de 1984, p. 63 (The Type Fantastic registra autor,
edição e página). O slug `lemonade-stand` estava livre
no catálogo, no repositório e nas sequências (conferido
antes de fixar e de novo antes de escrever); a pasta
reservada `the-goose-girl/` foi renomeada para
`lemonade-stand/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir do título
(banca de limonada), com as adaptações declaradas
abaixo. Textos em pt-BR sem acentos.

## Como jogar

Você comanda uma banca de limonada. A cada dia o clima
é anunciado (sol, nublado ou chuva): compre limões e
açúcar, fixe o preço do copo e abra a banca. A fila de
clientes é atendida um a um; cada copo gasta 1 limão e
1 açúcar, entra o preço no caixa e vale +10 pontos. A
procura depende do clima e do preço — sol vende mais,
chuva vende menos, e preço alto espanta a fila. Limão
que sobra estraga no fim do dia; açúcar fica para o
dia seguinte. No fechamento entra o aluguel do ponto;
se o caixa ficar negativo, perde uma vida (3 no total)
e o banco empresta 60.

- Limões: 5 por 10; açúcar: 5 por 5; preço do copo de
  5 a 25. Devolver estoque pelo mesmo valor é
  permitido no preparo.
- Cota de 60 ou 100 copos vendidos na temporada (15 ou
  25 dias); bônus de 100 por vida restante e 2 por
  dinheiro em caixa.
- Título: **A** muda o nível (caixa inicial, aluguel e
  clima: fácil/normal/difícil), **B** muda a cota
  (60/100), **H** mostra a ajuda.
- Teclado: **A/Z** escolhe o campo do menu, **O/P**
  ajusta (compra/devolve, baixa/sobe o preço), **M**
  compra ou abre a banca. A tecla **Q** é inerte no
  teclado (é o "baixo" do joystick 1).
- Joystick 1: cima/baixo escolhe o campo,
  esquerda/direita ajusta, fogo compra ou abre.
- Quem começa a partida escolhe o controle (ENTER/M =
  teclado; fogo ou direção do joystick = joystick).
  Não misture os dois no meio do jogo.
- **ESPAÇO** pausa (ENTER volta, **R** recomeça, **T**
  volta ao título).

## Versões e fitas

Três versões, cada uma com a fita principal (modo de
jogo, `TLOAD`) e a reserva BASIC (`LOAD` + `RUN`): 6
builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida (céu azul, grama verde, toldo vermelho/amarelo, limões amarelos) | `lemonade-stand.wav/.cas` | `lemonade-stand-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `lemonade-stand-mono.wav/.cas` | `lemonade-stand-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos) | `lemonade-stand-sg6.wav/.cas` | `lemonade-stand-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $3318, CG6-BASIC $34F6, RG6 $333A,
RG6-BASIC $3518, SG6 $3307, SG6-BASIC $34E5.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura de
texto com blocos célula a célula — por isso o placar
e as mensagens também são desenhados em blocos.

Para carregar: copie o WAV para a pasta das ROMs ao
lado de `mc1000.zip`, inicie a máquina até o prompt
BASIC, monte e rebobine a fita no Gerenciador de
Arquivos > Cassette, digite `TLOAD`, aperte Play no
Controle da Fita e aguarde. Na reserva BASIC, monte
a fita `-basic`, digite `LOAD`, aperte Play e depois
`RUN` (rebobine antes de repetir).

## Testes

Smoke Z80 sem pokes (`tests/smoke_z80.py`), nas três
versões: opções de nível/cota, ajuda, Q inerte no
teclado, campo sobe/desce, compra e devolução de
limões, compra até 25/25, preço sobe/baixa, banca
aberta vendendo com estoque baixando, limão
estragando no fim do dia, piloto que compra e abre a
banca dia após dia até bater a cota de 60, falência
gastando tudo em limão sem açúcar até zerar as vidas
no difícil, pausa/recomeçar/título, cota 100 com
temporada de 25 dias e joystick (inclusive o "baixo"
em Q movendo o campo e um dia inteiro de venda).
Tudo verde: CG6 73/73, RG6 74/74 (checagem extra de
preto sobre branco), SG6 73/73. Os 6 previews PNG
(`preview`, `preview-mono`, `preview-sg6` e os três de
título) saem desse smoke e foram conferidos
visualmente.

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/lemonade-stand.c` — fonte C original (z88dk
  +mc1000), modo de jogo, IRQ própria, teclado direto
  da matriz AY (reg7 reescrito), desenho incremental
  sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
