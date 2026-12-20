# Formulae — ZX 81 para MC-1000 (sequência 212)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The
Singing, Springing Lark**. Não foi confirmada edição
ZX81/TS1000 desse título nas buscas: é conto dos
Grimm (KHM 88), sem jogo ZX81 localizado com esse
nome.

Substituto: **Formulae**, de Oliver Stockton, type-in
para o ZX81 16K em *Sinclair Programs*, dezembro de
1983, p. 19 (seção de iniciantes ZX-81 da revista). A
descrição pública da revista: programa de matemática
que calcula a área de retângulos, triângulos e
círculos, escrito para ajudar no dever de casa (a
listagem usa pi = 3,14 no círculo). O slug `formulae`
estava livre no catálogo, no repositório e nas
sequências, inclusive variantes com e sem hífen
(conferido antes de fixar); a pasta reservada
`the-singing-springing-lark/` foi renomeada para
`formulae/`. Carol e Dunkirk, da mesma edição da
revista, são programas de Spectrum e foram
descartados como substitutos.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir do título e
da descrição pública, com as adaptações declaradas
abaixo. Textos em pt-BR sem acentos.

## Como jogar

O utilitário de áreas vira jogo: a forma (retângulo,
triângulo ou círculo) aparece desenhada no quadro com
as medidas (base e altura, ou raio) e o jogador
escolhe a área certa entre 4 cartões contra o
relógio. Um dos cartões errados costuma ser o erro
clássico: perímetro no retângulo, base×altura sem
dividir por 2 no triângulo e 2×pi×raio no círculo.
Acertar mostra a fórmula montada (ex.: `3.14X6X6=
113.04`) e enche a barra de progresso. Errar risca o
cartão e custa 5 segundos; 2 erros na mesma forma ou
o tempo esgotado custam uma vida (3 no total).
Acerto vale 50 + segundos restantes.

- Cota de 10 ou 20 acertos; bônus de 100 por vida
  restante ao fechar a cota.
- Título: **A** muda o nível (fácil: só retângulo e
  triângulo, medidas 2–9, 30s; normal: entra o
  círculo, medidas 3–12 e raio 2–6, 20s; difícil:
  medidas 6–15 e raio 4–9, 12s), **B** muda a cota
  (10/20), **H** mostra a ajuda com as fórmulas.
- Teclado: **O/P** move entre os cartões, **A/Z** pula
  2 cartões, **M** confirma. A tecla **Q** é inerte no
  teclado (é o "baixo" do joystick 1).
- Joystick 1: direções movem, fogo confirma.
- Quem começa a partida escolhe o controle
  (ENTER/M = teclado; fogo ou direção do joystick
  = joystick). Não misture os dois no meio do jogo.
- **ESPAÇO** pausa (ENTER volta, **R** recomeça, **T**
  volta ao título).

## Versões e fitas

Três versões, cada uma com a fita principal (modo de
jogo, `TLOAD`) e a reserva BASIC (`LOAD` + `RUN`): 6
builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida (quadro verde, forma amarela/vermelha, cartões azuis, texto amarelo) | `formulae.wav/.cas` | `formulae-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `formulae-mono.wav/.cas` | `formulae-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos) | `formulae-sg6.wav/.cas` | `formulae-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $36A7, CG6-BASIC $3885, RG6
$36C9, RG6-BASIC $38A7, SG6 $3B66, SG6-BASIC
$3D44.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura de
texto com blocos célula a célula — por isso o placar
e as mensagens também são desenhados em blocos. O
cartão de blocos não comporta os centésimos, então na
SG6 os cartões mostram só a parte inteira da área (as
opções seguem distintas e a certa continua
identificável).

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
teclado, cursor nos cartões (O/P e salto A/Z), área
conferida contra a fórmula da forma sorteada, opções
distintas com a certa, erro riscando o cartão e
custando 5s, repetir cartão riscado sem contar,
piloto acertando até fechar a cota de 10 com bônus,
2 erros e derrota por tempo até zerar as vidas no
difícil, pausa/recomeçar/título, cota 20 e joystick
(inclusive o "baixo" em Q). Tudo verde: CG6 74/74,
RG6 75/75 (checagem extra de preto sobre branco),
SG6 74/74. Os 6 previews PNG (`preview`,
`preview-mono`, `preview-sg6` e os três de título)
saem desse smoke e foram conferidos visualmente.

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/formulae.c` — fonte C original (z88dk
  +mc1000), modo de jogo, IRQ própria, teclado direto
  da matriz AY (reg7 reescrito), desenho incremental
  sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
