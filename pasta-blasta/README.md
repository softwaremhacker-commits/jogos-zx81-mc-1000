# Pasta Blasta — ZX 81 para MC-1000 (sequência 207)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **Many
Fur**. Não foi confirmada edição ZX81/TS1000
distinta desse título nas buscas: é conto dos
Grimm (Allerleirauh), sem jogo ZX81 localizado
com esse nome.

Substituto: **Pasta Blasta**, de Karl Gibson e
Adrian Wilson, type-in para o ZX81 16K em
*Sinclair Programs*, agosto de 1984, p. 27 (seção
ZX-81 da revista). O slug `pasta-blasta` estava
livre no catálogo, no repositório e nas
sequências (conferido antes de fixar e de novo
antes de escrever); a pasta reservada `many-fur/`
foi renomeada para `pasta-blasta/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir do título
e da descrição pública (num restaurante italiano,
os ladrões de massa atacam e o jogador os espanta
a tiros para salvar a massa), com as adaptações
declaradas abaixo. Textos em pt-BR sem acentos.

## Como jogar

Os ladrões de massa descem pelo salão em direção
às mesas. Você é o chef nos corredores sob as
mesas: alinhe-se com o ladrão e tire molho para
cima para espantá-lo (+50). Se um ladrão alcançar
o prato, ele rouba a massa e você perde uma vida
(3 no total). O ladrão dourado vale +100, mas pede
2 tiros. De vez em quando cai uma pimenta:
apanhe-a com o chef para o tiro alargar para as
colunas vizinhas por um tempo (+30).

- Cota de 12 ou 20 ladrões espantados; bônus de
  100 por vida restante e 50 se o molho picante
  ainda durar ao fechar a cota.
- Título: **A** muda o nível (surgimento e descida
  dos ladrões: fácil/normal/difícil), **B** muda a
  cota (12/20), **H** mostra a ajuda.
- Teclado: **O/P** move o chef para os lados,
  **A/Z** troca de corredor, **M** tira o molho. A
  tecla **Q** é inerte no teclado (é o "baixo" do
  joystick 1).
- Joystick 1: direções movem o chef, fogo tira.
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
| CG6 colorida (piso verde, pratos amarelos com massa vermelha, chef e ladrões azuis, molho vermelho) | `pasta-blasta.wav/.cas` | `pasta-blasta-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `pasta-blasta-mono.wav/.cas` | `pasta-blasta-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos) | `pasta-blasta-sg6.wav/.cas` | `pasta-blasta-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $308E, CG6-BASIC $326C, RG6
$30AB, RG6-BASIC $3289, SG6 $2FE5, SG6-BASIC $31C3.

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
teclado, chef nas quatro direções, primeiro ladrão
espantado com pontos, pimenta apanhada e molho
picante, piloto que espanta até fechar a cota de
12 com bônus, derrota no difícil deixando os
ladrões roubarem os pratos até zerar as vidas,
pausa/recomeçar/título, cota 20 e joystick
(inclusive o "baixo" em Q trocando de corredor).
Tudo verde: CG6 65/65, RG6 66/66 (checagem extra
de preto sobre branco), SG6 65/65. Os 6 previews
PNG (`preview`, `preview-mono`, `preview-sg6` e os
três de título) saem desse smoke e foram conferidos
visualmente.

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/pasta-blasta.c` — fonte C original (z88dk
  +mc1000), modo de jogo, IRQ própria, teclado
  direto da matriz AY (reg7 reescrito), desenho
  incremental sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
