# Asteroid Belt — ZX 81 para MC-1000 (sequência 193)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The Seven
Ravens**. Não foi confirmada edição ZX81/TS1000
distinta desse título nas buscas: é conto dos Grimm,
sem jogo ZX81 localizado com esse nome.

Substituto: **Asteroid Belt**, type-in para o ZX81 em
*Computer Spacegames*, de Daniel Isaaman e Jenny
Tyler (Usborne, 1982), p. 18 — no livro, a listagem
principal de cada programa é a do ZX81. O slug
`asteroid-belt` estava livre no catálogo, no
repositório e nas sequências (conferido antes de
fixar); a pasta reservada `the-seven-ravens/` foi
renomeada para `asteroid-belt/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir da
descrição pública do programa, com as adaptações
declaradas abaixo. Textos em pt-BR sem acentos.

## Como jogar

Você atravessa o cinturão de asteroides. Cada rocha
que se aproxima aparece como um grupo de estrelas
(1 a 9), e a força necessária para destruí-la é
exatamente o número de estrelas: conte e aperte a
tecla do número certo antes da colisão. A barra em
baixo da rocha mostra a aproximação. Força errada
adianta a colisão; colidir custa uma vida (3 no
total).

- Acerto vale 10 pontos por estrela mais bônus pelo
  tempo que sobrava; cota de 10 ou 20 asteroides
  destruídos (o original tem 10), com bônus de 100
  por vida restante ao fechar a cota.
- Título: **A** muda o nível (fácil/normal/difícil —
  tempo de aproximação e, no fácil, no máximo 6
  estrelas), **B** muda a cota (10/20), **H** mostra
  a ajuda.
- Teclado: teclas **1–9** disparam a força direto;
  **O/P/A/Z** ajustam a força mostrada e **M**
  dispara. A tecla **Q** é inerte no teclado (é o
  "baixo" do joystick 1).
- Joystick 1: direções ajustam a força, fogo dispara.
- Quem começa a partida escolhe o controle (ENTER/M =
  teclado; fogo ou direção do joystick = joystick).
  Não misture os dois no meio do jogo.
- **ESPAÇO** pausa (ENTER volta, **R** recomeça, **T**
  volta ao título).

Adaptações declaradas: cota de 20 como opção, nível
de dificuldade, 3 vidas, força errada adiantando a
colisão, pontos por estrela com bônus de tempo e de
vidas, barra de distância, nave, rocha e explosão
desenhadas para o MC-1000 e ajuste de força para o
joystick (que não tem teclas de número).

## Versões e fitas

Três versões, cada uma com a fita principal (modo de
jogo, `TLOAD`) e a reserva BASIC (`LOAD` + `RUN`): 6
builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida (espaço azul, rocha verde com estrelas amarelas, nave verde) | `asteroid-belt.wav/.cas` | `asteroid-belt-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `asteroid-belt-mono.wav/.cas` | `asteroid-belt-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos, estrelas em blocos amarelos) | `asteroid-belt-sg6.wav/.cas` | `asteroid-belt-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $2A08, CG6-BASIC $2BE6, RG6
$2A2D, RG6-BASIC $2C0B, SG6 $2AF7, SG6-BASIC $2CD5.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura de
texto com blocos célula a célula — por isso o placar
e as mensagens também são desenhados em blocos, e
cada estrela vira um bloco amarelo contável na
rocha azul (a cor na SG6 é por byte).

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
teclado, ajuste de força por O/P/A/Z, força errada
contando erro e adiantando a colisão, piloto que lê
o número de estrelas e aperta o número certo até
fechar a cota de 10, derrota por colisões no
difícil, pausa/recomeçar/título, cota 20 e joystick
(ajuste de força com o "baixo" em Q e fogo
destruindo). Tudo verde: CG6 67/67, RG6 68/68
(checagem extra de preto sobre branco), SG6 67/67.
Os 6 previews PNG (`preview`, `preview-mono`,
`preview-sg6` e os três de título) saem desse smoke
e foram conferidos visualmente.

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/asteroid-belt.c` — fonte C original (z88dk
  +mc1000), modo de jogo, IRQ própria, teclado direto
  da matriz AY (reg7 reescrito), desenho incremental
  sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
