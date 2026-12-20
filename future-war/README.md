# Future War — ZX 81 para MC-1000 (sequência 222)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era
**The Foundling-Bird**. Não foi confirmada edição
ZX81/TS1000 desse título nas buscas: é o conto
dos Grimm, sem jogo ZX81 localizado com esse nome.

Substituto: **Future War**, de Jerome Laskowski
(Londres), type-in para o ZX81 16K em
*Sinclair Programs*, julho de 1984, p. 9.
Pela descrição da revista, é um jogo de estratégia:
a força do computador fica à esquerda da tela e a
do jogador à direita, cada uma com lasers e um rei,
e há escudos no meio que qualquer um dos lados
pode mover. A entrada é de três caracteres — coluna
de escudos, direção e laser a disparar —, o jogador
move primeiro, mas o computador atira antes dele, o
rei anda na direção contrária à dos escudos, escudo
que sai por baixo volta por cima e o rei também
atira (atirar no próprio laser o perde). O slug
`future-war` estava livre no catálogo, no repositório
e nas sequências (conferido antes de fixar, incluindo
a variante sem hífen e a fonte revista + edição +
página); a pasta reservada `the-foundling-bird/` foi
renomeada para `future-war/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir da
descrição pública, com as adaptações declaradas
abaixo. Textos em pt-BR sem acentos.

## Como jogar

Adaptação declarada: campo de 16×9 casas, 8 lasers
e o rei de cada lado e 5 colunas de escudos com 4
placas cada. O turno tem relógio e dois passos:
primeiro **O/P** escolhe a coluna de escudos e
**A/Z** a direção (sobe/desce), **M** move — os
escudos da coluna giram com volta e o seu rei anda
ao contrário — e a CPU atira antes de você; depois
**A/Z** mira a fileira do laser e **M** atira.
Escudo no caminho segura o tiro (e some): o seu
vale +10, laser da CPU +100, o rei da CPU +500.
Vence a batalha quem acertar o rei adversário ou
todos os lasers dele; perder o seu rei custa uma
vida (3 no total). Depois do seu tiro, a CPU
reposiciona escudos e o rei dela. Tempo esgotado
dá tiro livre à CPU.

- Cota de 2 ou 3 batalhas vencidas; bônus de 100
  por vida restante e 10 por laser que sobrar.
- Título: **A** muda o nível (mira da CPU — fácil
  aleatória, normal nos seus lasers, difícil no seu
  rei — e relógio do turno de 20/15/10 segundos),
  **B** muda a cota (2/3), **H** mostra a ajuda.
- Teclado: **O/P** coluna, **A/Z** direção/mira,
  **M** confirma e atira. A tecla **Q** é inerte
  no teclado (é o "baixo" do joystick 1).
- Joystick 1: direções escolhem, fogo confirma e
  atira.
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
| CG6 colorida (campo azul, seus lasers e textos amarelos, CPU vermelha, escudos verdes) | `future-war.wav/.cas` | `future-war-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `future-war-mono.wav/.cas` | `future-war-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos; escudos azuis e CPU vermelha pela cor por byte) | `future-war-sg6.wav/.cas` | `future-war-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem
em 16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $3066, CG6-BASIC $3244, RG6
$3089, RG6-BASIC $3267, SG6 $305A, SG6-BASIC
$3238.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura
de texto com blocos célula a célula — por isso o
placar e as mensagens também são desenhados em
blocos e a cor é por byte (um laser pode tingir a
casa vizinha).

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
inerte no teclado, coluna e direção dos escudos,
rei andando ao contrário, CPU atirando antes,
mira e tiro com M, piloto que planeja os escudos
e atira até cumprir a cota de 2 batalhas e vencer,
relógio curto no difícil, CPU acertando o rei do
jogador parado até zerar as vidas,
pausa/recomeçar/título, cota 3 e joystick
(inclusive o "baixo" em Q e cota completa pelo
joystick). Tudo verde: CG6 71/71, RG6 72/72
(checagem extra de preto sobre branco), SG6
71/71. Os 6 previews PNG (`preview`,
`preview-mono`, `preview-sg6` e os três de título)
saem desse smoke e foram conferidos visualmente.

O que o smoke **não** prova: carregamento da
fita, cores exatas, ritmo e leitura do
teclado/joystick no MAME4droid real são teste de
Marcelo. A versão SG6 não tem teste em hardware e
o EMU1000 não renderiza SG6.

## Arquivos

- `src/future-war.c` — fonte C original
  (z88dk +mc1000), modo de jogo, IRQ própria,
  teclado direto da matriz AY (reg7 reescrito),
  desenho incremental sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
