# Plutonium — ZX 81 para MC-1000 (sequência 212)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The Old
Rinkrank**. Não foi confirmada edição ZX81/TS1000
desse título nas buscas: é conto dos Grimm, sem jogo
ZX81 localizado com esse nome.

Substituto: **Plutonium**, de S Huggins, type-in
para o ZX81 1K em *Sinclair Programs*, agosto de
1984, p. 16 (seção ZX-81 da revista). A descrição
pública da revista: naves carregando resíduo
mortal de plutônio tentam pousar numa plataforma
móvel controlada pelo jogador; como a nave só viaja
numa direção, é preciso guiar a plataforma para o
pouso seguro; se errar, a nave bate e os destroços
se acumulam, e se os destroços alcançarem a
plataforma o jogo acaba; nível de habilidade de 1 a
4. O slug `plutonium` estava livre no catálogo, no
repositório e nas sequências (conferido antes de
fixar, inclusive variantes com e sem hífen); a pasta
reservada `the-old-rinkrank/` foi renomeada para
`plutonium/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir do título
e da descrição pública, com as adaptações declaradas
abaixo. Textos em pt-BR sem acentos.

## Como jogar

A nave desce em coluna fixa numa arena 16×9 e a
plataforma (largura 3, na fileira de baixo) precisa
estar embaixo dela quando ela chegar: pouso no
centro da plataforma vale +100, na borda vale +50.
Se errar, a nave bate, o destroço empilha naquela
coluna e custa uma vida (3 no total); se uma pilha
de destroços chegar a 6 de altura, alcança a
plataforma e o jogo acaba também. A descida acelera
um pouco a cada 4 pousos.

- Cota de 12 ou 20 pousos; bônus de 100 por vida
  restante e 25 por carga de limpeza que sobrar.
- Título: **A** muda o nível (ritmo da descida:
  fácil, normal, difícil), **B** muda a cota
  (12/20), **H** mostra a ajuda.
- Teclado: **O/P** move a plataforma, **M** limpa o
  destroço mais alto (3 cargas por partida). A tecla
  **Q** é inerte no teclado (é o "baixo" do joystick
  1).
- Joystick 1: esquerda/direita move, fogo limpa.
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
| CG6 colorida (céu azul, nave vermelha, plataforma e textos amarelos, destroços e solo verdes) | `plutonium.wav/.cas` | `plutonium-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `plutonium-mono.wav/.cas` | `plutonium-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos) | `plutonium-sg6.wav/.cas` | `plutonium-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $27DA, CG6-BASIC $29B8, RG6
$2803, RG6-BASIC $29E1, SG6 $2866, SG6-BASIC
$2A44.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura de
texto com blocos célula a célula — por isso o placar
e as mensagens também são desenhados em blocos, e a
cor é por byte, então a nave aparece em vermelho
sobre o céu preto.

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
teclado, mover a plataforma com O/P (A/Z não movem),
piloto que centra a plataforma na coluna da nave e
apara os 12 pousos da cota, batida empilhando
destroço e tirando vida, limpeza com M gastando
carga e tirando o destroço, vidas zeradas batendo
no difícil, pausa/recomeçar/título, cota 20 e
joystick (inclusive o "baixo" em Q e pousos pelo
joystick). Tudo verde: CG6 74/74, RG6 75/75
(checagem extra de preto sobre branco), SG6 74/74.
Os 6 previews PNG (`preview`, `preview-mono`,
`preview-sg6` e os três de título) saem desse smoke
e foram conferidos visualmente.

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/plutonium.c` — fonte C original (z88dk
  +mc1000), modo de jogo, IRQ própria, teclado direto
  da matriz AY (reg7 reescrito), desenho incremental
  sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
