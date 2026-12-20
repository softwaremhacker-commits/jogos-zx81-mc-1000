# Loadstone — ZX 81 para MC-1000 (sequência 199)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The Six
Servants**. Não foi confirmada edição ZX81/TS1000
distinta desse título nas buscas: é conto dos
Grimm, sem jogo ZX81 localizado com esse nome.

Substituto: **Loadstone**, de Luuk Hilhorst,
type-in para o ZX81 em *Sinclair Programs*, julho
de 1984, p. 36 (The Type Fantastic também o
registra com autor, edição e página). O slug
`loadstone` estava livre no catálogo, no
repositório e nas sequências (conferido antes de
fixar e de novo antes de escrever); a pasta
reservada `the-six-servants/` foi renomeada para
`loadstone/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir do título
(ímã de guindaste), com as adaptações declaradas
abaixo. Textos em pt-BR sem acentos.

## Como jogar

Pátio de sucata com guindaste: a caçamba fica na
baia 0 e as pilhas de peças nas baias 1 a 7. Mova
o carrinho na viga, baixe o ímã até perto do topo
da pilha e ligue o ímã para pendurar a peça;
suba, leve até a caçamba e desligue o ímã para
entregar. Engrenagem (E) vale +50 e peça de ouro
(O) vale +150. Barril de pólvora (P) explode se
cair de alto ou for jogado na caçamba: perde uma
vida (3 no total) e as pilhas são refeitas. A
pólvora pode ser mudada de pilha com cuidado,
soltando de baixo, para desenterrar o que está
embaixo. Com peça pendurada, só anda com o ímã
alto. O relógio da cota corre; sem tempo, perde
uma vida e ganha 30 segundos.

- Cota de 8 ou 14 peças entregues; bônus de 100
  por vida restante e 2 por segundo que sobrar.
- Título: **A** muda o nível (tempo da cota e
  pólvora nas pilhas: fácil/normal/difícil), **B**
  muda a cota (8/14), **H** mostra a ajuda.
- Teclado: **O/P** move o carrinho, **A/Z** sobe e
  desce o ímã, **M** liga/desliga o ímã. A tecla
  **Q** é inerte no teclado (é o "baixo" do
  joystick 1).
- Joystick 1: direções movem carrinho e ímã, fogo
  liga/desliga o ímã.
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
| CG6 colorida (pátio verde, viga e engrenagens azuis, ouro amarelo, pólvora e ímã vermelhos) | `loadstone.wav/.cas` | `loadstone-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `loadstone-mono.wav/.cas` | `loadstone-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos, peças sólidas pela cor e pólvora com X preto) | `loadstone-sg6.wav/.cas` | `loadstone-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $33B1, CG6-BASIC $358F, RG6
$33D4, RG6-BASIC $35B2, SG6 $328F, SG6-BASIC $346D.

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
versões: opções de nível/cota, ajuda, pólvora no
topo da baia 1 e ouro no topo da baia 3, Q inerte
no teclado, carrinho e ímã nas quatro direções,
ímã longe não pega, piloto pega o ouro e entrega
(+150), entrega até fechar a cota de 8, explosões
de pólvora na caçamba zerando as vidas no difícil,
pausa/recomeçar/título, cota 14 e joystick
(inclusive o "baixo" em Q descendo o ímã e entrega
com fogo). Tudo verde: CG6 70/70, RG6 71/71
(checagem extra de preto sobre branco), SG6 70/70.
Os 6 previews PNG (`preview`, `preview-mono`,
`preview-sg6` e os três de título) saem desse smoke;
os previews foram conferidos visualmente (na SG6 as
peças são sólidas pela cor, com X preto na pólvora,
porque a letra mini virava bloco na cor por byte).

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/loadstone.c` — fonte C original (z88dk +mc1000),
  modo de jogo, IRQ própria, teclado direto da
  matriz AY (reg7 reescrito), desenho incremental
  sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
