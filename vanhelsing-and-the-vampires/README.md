# Vanhelsing and the Vampires — ZX 81 para MC-1000 (sequência 223)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era
**The Fox and the Grapes**. Não foi confirmada
edição ZX81/TS1000 desse título nas buscas: é a
fábula de Esopo, sem jogo ZX81 localizado com
esse nome.

Substituto: **Vanhelsing and the Vampires**, de
S Martin, type-in para o ZX81 16K em *Sinclair
Programs*, agosto de 1984, p. 39. Pela descrição
da revista, o herói Vanhelsing mata os morcegos
que atacam a vítima atirando crucifixos com a
tecla F; são 10 crucifixos e só o acerto na
cabeça do morcego mata. O slug
`vanhelsing-and-the-vampires` estava livre no
catálogo, no repositório e nas sequências
(conferido antes de fixar, incluindo a variante
sem hífen e a fonte revista + edição + página);
a pasta reservada `the-fox-and-the-grapes/` foi
renomeada para `vanhelsing-and-the-vampires/`.

Nenhuma ROM, código, arte ou listagem original
foi copiada. A mecânica foi recriada a partir da
descrição pública, com as adaptações declaradas
abaixo. Textos em pt-BR sem acentos.

## Como jogar

Adaptação declarada: o caçador fica na torre à
esquerda e mira a altura da cruz entre as 6
fileiras de altitude; o morcego nasce no alto e
desce em diagonal sobre a donzela à direita. A
cruz voa na horizontal: na cabeça do morcego
mata e vale 20 mais 10 por fileira de altitude
(quanto mais alto, mais vale); nas asas (a
fileira logo abaixo da cabeça) só espanta,
empurrando o morcego 2 fileiras para cima e
valendo 5 pontos; errar custa 5 pontos. São 10
cruzes por vida, como no original: acabar as
cruzes ou o morcego morder a donzela custa uma
vida (3 no total). A cada 5 morcegos vem um
dourado, mais rápido e valendo o dobro.

- Cota de 6 ou 10 morcegos abatidos; bônus de
  100 por vida restante.
- Título: **A** muda o nível (velocidade da
  descida do morcego: fácil, normal, difícil),
  **B** muda a cota (6/10), **H** mostra a ajuda.
- Teclado: **A/Z** mira a cruz para cima/baixo,
  **M** atira. A tecla **Q** é inerte no teclado
  (é o "baixo" do joystick 1) e O/P também não
  fazem nada.
- Joystick 1: cima/baixo mira, fogo atira.
- Quem começa a partida escolhe o controle
  (ENTER/M = teclado; fogo ou direção do
  joystick = joystick). Não misture os dois no
  meio do jogo.
- **ESPAÇO** pausa (ENTER volta, **R** recomeça,
  **T** volta ao título).

## Versões e fitas

Três versões, cada uma com a fita principal
(modo de jogo, `TLOAD`) e a reserva BASIC
(`LOAD` + `RUN`): 6 builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida (noite azul, lua e textos amarelos, morcegos vermelhos, chão verde) | `vanhelsing-and-the-vampires.wav/.cas` | `vanhelsing-and-the-vampires-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `vanhelsing-and-the-vampires-mono.wav/.cas` | `vanhelsing-and-the-vampires-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos; noite preta, morcego vermelho e chão verde pela cor por byte) | `vanhelsing-and-the-vampires-sg6.wav/.cas` | `vanhelsing-and-the-vampires-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos
cabem em 16 KB (BSS_END < $4000 nos seis builds;
ver `./build.sh`): CG6 $2BD0, CG6-BASIC $2DAE,
RG6 $2C1A, RG6-BASIC $2DF8, SG6 $2B5F,
SG6-BASIC $2D3D.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura
de texto com blocos célula a célula — por isso o
placar e as mensagens também são desenhados em
blocos e a cor é por byte (o morcego e a donzela
podem tingir a casa vizinha).

Para carregar: copie o WAV para a pasta das ROMs
ao lado de `mc1000.zip`, inicie a máquina até o
prompt BASIC, monte e rebobine a fita no
Gerenciador de Arquivos > Cassette, digite
`TLOAD`, aperte Play no Controle da Fita e
aguarde. Na reserva BASIC, monte a fita
`-basic`, digite `LOAD`, aperte Play e depois
`RUN` (rebobine antes de repetir).

## Testes

Smoke Z80 sem pokes (`tests/smoke_z80.py`), nas
três versões: opções de nível/cota, ajuda, Q
inerte no teclado, mirar com A/Z, O/P inertes,
cruz nas asas espantando, cruz errada custando
5, piloto que mira a fileira do morcego e atira
até cumprir a cota de 6 e vencer, morcego
mordendo a donzela no difícil até zerar as
vidas, pausa/recomeçar/título, cota 10 e
joystick (inclusive o "baixo" em Q e cota
completa pelo joystick). Tudo verde: CG6 67/67,
RG6 68/68 (checagem extra de preto sobre
branco), SG6 67/67. Os 6 previews PNG
(`preview`, `preview-mono`, `preview-sg6` e os
três de título) saem desse smoke e foram
conferidos visualmente.

O que o smoke **não** prova: carregamento da
fita, cores exatas, ritmo e leitura do
teclado/joystick no MAME4droid real são teste de
Marcelo. A versão SG6 não tem teste em hardware
e o EMU1000 não renderiza SG6.

## Arquivos

- `src/vanhelsing-and-the-vampires.c` — fonte C
  original (z88dk +mc1000), modo de jogo, IRQ
  própria, teclado direto da matriz AY (reg7
  reescrito), desenho incremental sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
