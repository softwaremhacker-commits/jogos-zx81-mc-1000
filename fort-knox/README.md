# Fort Knox — ZX 81 para MC-1000 (sequência 217)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The
Ungrateful Son**. Não foi confirmada edição
ZX81/TS1000 desse título nas buscas: é o conto
dos Grimm, sem jogo ZX81 localizado com esse nome.

Substituto: **Fort Knox**, de Gordon Bold
(Edimburgo), type-in para o ZX81 de 16K em
*Sinclair Programs*, janeiro de 1984, p. 39
(seção ZX-81). Pela descrição da revista, o
jogador tenta invadir Fort Knox para roubar o
máximo de dinheiro, passando por muitas provas
antes de sair morto ou milionário; no original,
em fases: escolher uma de três passagens (uma
tem alarme), pôr a chave na porta certa (a
errada é um poço), atravessar uma prancha podre
sobre cães de guarda com um pé-de-cabra no fim,
corredor e porta de aço. O slug `fort-knox`
estava livre no catálogo, no repositório e nas
sequências (conferido antes de fixar, incluindo
a variante sem hífen; um primeiro candidato,
Sharp Shooter, foi descartado por colisão com
outro conversor da mesma sequência); a pasta
reservada `the-ungrateful-son/` foi renomeada
para `fort-knox/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir da
descrição pública, com as adaptações declaradas
abaixo. Textos em pt-BR sem acentos.

## Como jogar

Adaptação declarada: as fases do original viram
um assalto contínuo por cofre. Cada cofre é uma
sala de 16×9 casas com pilares, 8 sacos de
dinheiro (+100 cada), uma chave (+50), 4 placas
de alarme e a porta de aço na borda direita
(+200 e bônus do tempo restante, até 50, ao sair
com a chave). Dois guardas perseguem o ladrão
(no segundo cofre em diante, três — o terceiro é
o cão de guarda); encostar num guarda, ou deixar
o tempo acabar (90/75/60 segundos conforme o
nível), custa uma vida (3 no total) e o cofre
recomeça. Pisar no alarme desconta 50 pontos e
acelera os guardas por 5 segundos. Sem a chave,
a porta de aço não abre.

- Cota de 3 ou 5 cofres; bônus de 100 por vida
  restante e 25 por carga de pé-de-cabra que
  sobrar.
- Título: **A** muda o nível (ritmo dos guardas:
  fácil, normal, difícil), **B** muda a cota
  (3/5), **H** mostra a ajuda.
- Teclado: **O/P/A/Z** move o ladrão, **M** usa o
  pé-de-cabra — atordoa por 3 segundos os guardas
  a até 2 casas (3 cargas, +1 a cada cofre, teto
  de 3). A tecla **Q** é inerte no teclado (é o
  "baixo" do joystick 1).
- Joystick 1: direção move, fogo usa o pé-de-cabra.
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
| CG6 colorida (chão do cofre azul, sacos e textos amarelos, guardas e pilares verdes, ladrão, porta e alarme vermelhos) | `fort-knox.wav/.cas` | `fort-knox-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `fort-knox-mono.wav/.cas` | `fort-knox-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos; sacos amarelos, pilares verdes, alarme vermelho pela cor por byte) | `fort-knox-sg6.wav/.cas` | `fort-knox-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem
em 16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $3462, CG6-BASIC $3640, RG6
$348B, RG6-BASIC $3669, SG6 $3373, SG6-BASIC
$3551.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura
de texto com blocos célula a célula — por isso o
placar e as mensagens também são desenhados em
blocos e a cor é por byte (o ladrão pode tingir-se
da cor do saco ou do pilar vizinho).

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
inerte no teclado, mover para a direita e para
cima, pé-de-cabra com M, piloto que pega os 8
sacos e a chave fugindo dos guardas e do alarme
(Dijkstra na grade) e sai pela porta até cumprir
a cota de 3 cofres e vencer, guarda pegando o
ladrão parado até zerar as vidas no difícil,
pausa/recomeçar/título, cota 5 e joystick
(inclusive o "baixo" em Q e cota completa pelo
joystick). Tudo verde: CG6 64/64, RG6 65/65
(checagem extra de preto sobre branco), SG6
64/64. Os 6 previews PNG (`preview`,
`preview-mono`, `preview-sg6` e os três de título)
saem desse smoke e foram conferidos visualmente.

O que o smoke **não** prova: carregamento da
fita, cores exatas, ritmo e leitura do
teclado/joystick no MAME4droid real são teste de
Marcelo. A versão SG6 não tem teste em hardware e
o EMU1000 não renderiza SG6.

## Arquivos

- `src/fort-knox.c` — fonte C original (z88dk
  +mc1000), modo de jogo, IRQ própria, teclado
  direto da matriz AY (reg7 reescrito), desenho
  incremental sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
