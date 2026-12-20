# Symmetry — ZX 81 para MC-1000 (sequência 208)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The Poor
Tailor**. Não foi confirmada edição ZX81/TS1000
distinta desse título nas buscas: é conto dos Grimm,
sem jogo ZX81 localizado com esse nome.

Substituto: **Symmetry**, de Paul Mott, type-in para
o ZX81 16K em *Sinclair Programs*, maio de 1983,
p. 20 (seção ZX-81 da revista). A descrição pública
da revista: rotina que cria um padrão simétrico como
se um espelho fosse colocado na vertical e na
horizontal da tela, útil para labirintos e palavras
cruzadas; a demonstração gera caracteres aleatórios
no quadrante superior esquerdo e os ecoa nos outros
três quadrantes. O slug `symmetry` estava livre no
catálogo, no repositório e nas sequências (conferido
antes de fixar e de novo antes de escrever); a pasta
reservada `the-poor-tailor/` foi renomeada para
`symmetry/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir do título
e da descrição pública, com as adaptações declaradas
abaixo. Textos em pt-BR sem acentos.

## Como jogar

A rotina vira jogo: o desenho simétrico completo
aparece por um instante, os três espelhos somem e
fica só o modelo no canto superior esquerdo. Pinte
as casas espelhadas nos outros três quadrantes
(espelho vertical e horizontal). Ao completar a
contagem de casas, a conferência é automática:
desenho certo vale 100 mais o tempo restante; erro
apaga só as casas erradas, mantém as certas e custa
10 segundos. Três erros no mesmo desenho, ou o
tempo zerado, custam uma vida (3 no total).

- Cota de 4 ou 8 desenhos; bônus de 100 por vida
  restante ao fechar a cota.
- Título: **A** muda o nível (casas do modelo e
  tempo por desenho: fácil 4 casas/90s, normal
  5/60s, difícil 7/30s), **B** muda a cota (4/8),
  **H** mostra a ajuda.
- Teclado: **O/P** move o cursor para os lados,
  **A/Z** sobe e desce, **M** pinta/apaga a casa.
  A tecla **Q** é inerte no teclado (é o "baixo" do
  joystick 1). O canto modelo não pinta.
- Joystick 1: direções movem o cursor, fogo
  pinta/apaga.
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
| CG6 colorida (fundo verde, quadro azul, modelo vermelho, pintado em losango amarelo) | `symmetry.wav/.cas` | `symmetry-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco, pintado em losango preto sobre branco) | `symmetry-mono.wav/.cas` | `symmetry-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos, fundo preto e ponto colorido por casa) | `symmetry-sg6.wav/.cas` | `symmetry-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $2D29, CG6-BASIC $2F07, RG6
$2D75, RG6-BASIC $2F53, SG6 $2F6C, SG6-BASIC $314A.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura de
texto com blocos célula a célula — por isso o placar
e as mensagens também são desenhados em blocos. Como
a cor na SG6 é por byte, cada casa é um ponto
colorido sobre fundo preto, para a cor não vazar
para a casa vizinha.

Para carregar: copie o WAV para a pasta das ROMs ao
lado de `mc1000.zip`, inicie a máquina até o prompt
BASIC, monte e rebobine a fita no Gerenciador de
Arquivos > Cassette, digite `TLOAD`, aperte Play no
Controle da Fita e aguarde. Na reserva BASIC, monte
a fita `-basic`, digite `LOAD`, aperte Play e depois
`RUN` (rebobine antes de repetir).

## Testes

Smoke Z80 sem pokes (`tests/smoke_z80.py`), nas três
versões: opções de nível/cota, ajuda, desenho
completo mostrado e só o modelo ficando, Q inerte no
teclado, cursor nas quatro direções, canto modelo
que não pinta, pinta/apaga, piloto que espelha os
desenhos até fechar a cota de 4, conferência errada
custando tempo no difícil, derrota sem tempo até
zerar as vidas, pausa/recomeçar/título, cota 8 e
joystick (inclusive o "baixo" em Q movendo o
cursor). Tudo verde: CG6 73/73, RG6 74/74 (checagem
extra de preto sobre branco), SG6 73/73. Os 6
previews PNG (`preview`, `preview-mono`,
`preview-sg6` e os três de título) saem desse smoke;
os previews foram conferidos visualmente (na SG6 a
casa é ponto sobre fundo preto pela cor por byte).

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/symmetry.c` — fonte C original (z88dk +mc1000),
  modo de jogo, IRQ própria, teclado direto da
  matriz AY (reg7 reescrito), desenho incremental
  sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
