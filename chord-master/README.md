# Chord Master — ZX 81 para MC-1000 (sequência 217)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The
Wedding of Mrs Fox**. Não foi confirmada edição
ZX81/TS1000 desse título nas buscas: é o conto
dos Grimm, sem jogo ZX81 localizado com esse nome.

Substituto: **Chord Master**, de Jon McNamara
(Bishops Stortford, Hertfordshire), type-in para
o ZX81 de 16K em *Sinclair Programs*, novembro
de 1983, p. 40 (seção ZX-81). Pela descrição da
revista, o programa desenha a janela de cerca de
1.000 acordes de violão — maior, dominante 7, 6,
maior 7, menor, menor 7, menor 6, aumentado,
aumentado 7 e diminuto — sem bemóis (acorde com
bemol entra como o sustenido correspondente),
com as notas a tocar listadas sob a janela. O
slug `chord-master` estava livre no catálogo, no
repositório e nas sequências, e a fonte
revista+edição+página não estava usada
(conferido antes de fixar; Sharp Shooter, do
mesmo número, já estava com outro conversor
desta sequência, e Constellations é variante de
título já convertido); a pasta reservada
`the-wedding-of-mrs-fox/` foi renomeada para
`chord-master/`.

Nenhuma ROM, código, arte ou listagem original
foi copiada. A mecânica foi recriada a partir da
descrição pública, com as adaptações declaradas
abaixo. Textos em pt-BR sem acentos.

## Como jogar

Adaptação declarada: em vez de só desenhar a
janela do acorde, o jogo pede um acorde por vez
(MI, LA, RE, SOL, LAm, MIm, REm, MI7, LA7 e
SOL7, com capotraste sorteado de 0 a 4) e você
coloca os dedos no braço do violão seguindo os
fantasmas verdes. Dedo certo vale +10, dedo
errado −10; três erros no mesmo acorde ou o
tempo esgotado (45/35/25 segundos conforme o
nível) custam uma vida (3 no total) e o acorde
recomeça. Completar o acorde vale +50 e o bônus
do tempo restante (até 30); combo de 5 dedos
certos seguidos vale +20. No fácil o fantasma
fica visível, no normal ele pisca e no difícil
some depois do preparo.

- Cota de 6 ou 10 acordes; bônus de 100 por
  vida restante e do tempo restante (até 60).
- Título: **A** muda o nível (fácil, normal,
  difícil — tempo e fantasma), **B** muda a cota
  (6/10), **H** mostra a ajuda.
- Teclado: **O**/**P**/**A**/**Z** movem o cursor
  pelo braço, **M** coloca o dedo. A tecla **Q**
  é inerte no teclado (é o "baixo" do joystick 1).
- Joystick 1: direções movem o cursor, fogo
  coloca o dedo.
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
| CG6 colorida (fundo azul, braço e corpo amarelos, dedos e capotraste vermelhos, fantasma e cursor verdes) | `chord-master.wav/.cas` | `chord-master-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `chord-master-mono.wav/.cas` | `chord-master-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos; braço amarelo, dedo vermelho e cursor verde pela cor por byte) | `chord-master-sg6.wav/.cas` | `chord-master-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem
em 16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $2C2F, CG6-BASIC $2E0D, RG6
$2D2C, RG6-BASIC $2F0A, SG6 $2CB4, SG6-BASIC
$2E92.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura
de texto com blocos célula a célula — por isso o
placar e as mensagens também são desenhados em
blocos e a cor é por byte (o dedo pode tingir-se
da cor do cursor vizinho).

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
três versões: opções de nível/cota, ajuda, Q
inerte no teclado, cursor nas quatro direções,
dedo errado −10, piloto que coloca cada dedo
pedido até cumprir a cota de 6 acordes e vencer,
três erros tirando vida até zerar no difícil,
pausa/recomeçar/título, cota 10 e joystick
(inclusive o "baixo" em Q e cota completa pelo
joystick). Tudo verde: CG6 62/62, RG6 63/63
(checagem extra de preto sobre branco), SG6
62/62. Os 6 previews PNG (`preview`,
`preview-mono`, `preview-sg6` e os três de título)
saem desse smoke e foram conferidos visualmente.

O que o smoke **não** prova: carregamento da
fita, cores exatas, ritmo e leitura do
teclado/joystick no MAME4droid real são teste de
Marcelo. A versão SG6 não tem teste em hardware e
o EMU1000 não renderiza SG6.

## Arquivos

- `src/chord-master.c` — fonte C original (z88dk
  +mc1000), modo de jogo, IRQ própria, teclado
  direto da matriz AY (reg7 reescrito), desenho
  incremental sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
