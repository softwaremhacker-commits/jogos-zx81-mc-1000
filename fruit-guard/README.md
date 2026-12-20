# Fruit Guard — ZX 81 para MC-1000 (sequência 208)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The
Stork and the Hoopoe**. Não foi confirmada edição
ZX81/TS1000 distinta desse título nas buscas: é
conto dos Grimm, sem jogo ZX81 localizado com esse
nome.

Substituto: **Fruit Guard**, de C Regaud, type-in
para o ZX81 em *Sinclair Programs*, novembro/
dezembro de 1982, p. 10 (The Type Fantastic também
o registra com autor, edição e página). O slug
`fruit-guard` estava livre no catálogo, no
repositório e nas sequências (conferido antes de
fixar e de novo antes de escrever); a pasta
reservada `the-stork-and-the-hoopoe/` foi renomeada
para `fruit-guard/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir do título
(guardar a fruta), com as adaptações declaradas
abaixo. Textos em pt-BR sem acentos.

## Como jogar

Você é o guarda do pomar: 8 árvores com fruta e
pássaros vindo das bordas para comê-las. Ande pelo
pomar e abane os braços perto de um pássaro para
espantá-lo (+50; o dourado, mais rápido, vale
+150). Pássaro que alcança a árvore come a fruta e
custa uma vida (3 no total); sem vidas, fim de
jogo.

- Cota de 12 ou 20 pássaros espantados; bônus de
  100 por vida restante e 25 por fruta que sobrar.
- Título: **A** muda o nível (velocidade e ritmo
  dos pássaros: fácil/normal/difícil), **B** muda a
  cota (12/20), **H** mostra a ajuda.
- Teclado: **O/P** move para os lados, **A/Z** sobe
  e desce, **M** abana os braços. A tecla **Q** é
  inerte no teclado (é o "baixo" do joystick 1).
- Joystick 1: direções movem o guarda, fogo abana.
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
| CG6 colorida (pomar verde, copas azuis com fruta vermelha, pássaros vermelhos e dourado amarelo) | `fruit-guard.wav/.cas` | `fruit-guard-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `fruit-guard-mono.wav/.cas` | `fruit-guard-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos, árvore numa cor só pela cor por byte) | `fruit-guard-sg6.wav/.cas` | `fruit-guard-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $3225, CG6-BASIC $3403, RG6
$323B, RG6-BASIC $3419, SG6 $3139, SG6-BASIC $3317.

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
teclado, guarda nas quatro direções, piloto que
persegue e espanta os pássaros até fechar a cota de
12, derrota deixando os pássaros comerem a fruta até
zerar as vidas no difícil, pausa/recomeçar/título,
cota 20 e joystick (inclusive o "baixo" em Q movendo
o guarda e o fogo abanando). Tudo verde: CG6 66/66,
RG6 67/67 (checagem extra de preto sobre branco),
SG6 66/66. Os 6 previews PNG (`preview`,
`preview-mono`, `preview-sg6` e os três de título)
saem desse smoke; os previews foram conferidos
visualmente (na SG6 a árvore fica numa cor só, pois
a cor é por byte dos blocos).

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/fruit-guard.c` — fonte C original (z88dk
  +mc1000), modo de jogo, IRQ própria, teclado
  direto da matriz AY (reg7 reescrito), desenho
  incremental sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
