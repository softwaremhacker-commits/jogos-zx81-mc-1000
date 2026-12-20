# Sow Sow — ZX 81 para MC-1000 (sequência 200)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The
Little Farmer**. Não foi confirmada edição
ZX81/TS1000 distinta desse título nas buscas: é
conto dos Grimm, sem jogo ZX81 localizado com esse
nome.

Substituto: **Sow Sow**, de David Knight, type-in
para o ZX81 em *Sinclair Programs*, outubro de
1983, p. 20 (seção ZX-81 da revista; The Type
Fantastic também o registra com autor, edição e
página). O slug `sow-sow` estava livre no catálogo,
no repositório e nas sequências (conferido antes de
fixar e de novo antes de escrever); a pasta
reservada `the-little-farmer/` foi renomeada para
`sow-sow/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir do título
(semear), com as adaptações declaradas abaixo.
Textos em pt-BR sem acentos.

## Como jogar

Você é o fazendeiro de um canteiro 8×4. Semeie nos
canteiros vazios (+5); a planta cresce em dois
tempos — semente, broto e trigo maduro — e colher
madura vale +50 e devolve uma semente à mão. Um
corvo vem de tempos em tempos comer semente ou
broto: chegue perto dele e aperte a ação num
canteiro vizinho plantado para espantá-lo (+25).
Colha a cota antes do fim da estação; se o tempo
acabar (ou acabarem as sementes sem nada
crescendo), perde uma vida (3 no total) e a estação
recomeça com o canteiro limpo.

- Cota de 8 ou 14 colheitas; bônus de 100 por vida
  restante e 5 por segundo que sobrar da estação.
- Título: **A** muda o nível (tempo de crescimento,
  duração da estação e ritmo do corvo:
  fácil/normal/difícil), **B** muda a cota (8/14),
  **H** mostra a ajuda.
- Teclado: **O/P** move o fazendeiro para os lados,
  **A/Z** sobe e desce, **M** semeia/colhe/espanta.
  A tecla **Q** é inerte no teclado (é o "baixo" do
  joystick 1).
- Joystick 1: direções movem o fazendeiro, fogo
  semeia/colhe/espanta.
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
| CG6 colorida (campo verde, canteiros azuis, trigo amarelo, fazendeiro de chapéu vermelho) | `sow-sow.wav/.cas` | `sow-sow-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `sow-sow-mono.wav/.cas` | `sow-sow-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos) | `sow-sow-sg6.wav/.cas` | `sow-sow-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $3453, CG6-BASIC $3631, RG6
$34E3, RG6-BASIC $36C1, SG6 $33C0, SG6-BASIC $359E.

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
teclado, fazendeiro nas quatro direções, semear sem
duplicar, fileira semeada amadurecendo, piloto que
colhe até fechar a cota de 8, corvo aparecendo e
sendo espantado no difícil, derrota por fim das
estações até zerar as vidas, pausa/recomeçar/título,
cota 14 e joystick (inclusive o "baixo" em Q
movendo o fazendeiro, semear e colher com o fogo).
Tudo verde: CG6 72/72, RG6 73/73 (checagem extra de
preto sobre branco), SG6 72/72. Os 6 previews PNG
(`preview`, `preview-mono`, `preview-sg6` e os três
de título) saem desse smoke e foram conferidos
visualmente (trigo preto no RG6 para não sumir sobre
o branco; contorno azul na SG6 pela cor por byte dos
blocos).

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/sow-sow.c` — fonte C original (z88dk +mc1000),
  modo de jogo, IRQ própria, teclado direto da
  matriz AY (reg7 reescrito), desenho incremental
  sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
