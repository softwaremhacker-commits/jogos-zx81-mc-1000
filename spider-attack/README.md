# Spider Attack — ZX 81 para MC-1000 (sequência 212)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The
Stolen Farthings**. Não foi confirmada edição
ZX81/TS1000 desse título nas buscas: é conto dos
Grimm, sem jogo ZX81 localizado com esse nome.

Substituto: **Spider Attack**, de Michael Fear e
Garry Davenport, type-in para o ZX81 16K em
*Sinclair Programs*, janeiro de 1985 (página não
localizada no texto digitalizado da revista). A
descrição pública da revista: a aranha atravessa
a tela; é preciso atirar nela dez vezes para
matá-la, evitando as teias que ela dispara — três
acertos de teia matam o jogador. O slug
`spider-attack` estava livre no catálogo, no
repositório e nas sequências (conferido antes de
fixar; distinto do Spider-Dan já convertido); a
pasta reservada `the-stolen-farthings/` foi
renomeada para `spider-attack/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir do título
e da descrição pública, com as adaptações declaradas
abaixo. Textos em pt-BR sem acentos.

## Como jogar

Numa arena 16×9, o caçador se move nas fileiras
de baixo e atira para cima. A aranha (3 células)
vai e volta nas fileiras de cima, mudando de
fileira de vez em quando, e dispara teias que
caem com leve deriva na direção do caçador. Cada
acerto vale +100; dez acertos matam a aranha
(+250) e trazem a próxima, um pouco mais rápida
e com teias mais frequentes. Teia que acerta tira
uma vida (3 no total, como os três acertos do
original), com invencibilidade breve ao voltar.

- Cota de 2 ou 3 aranhas; bônus de 100 por vida
  restante ao fechar a cota.
- Título: **A** muda o nível (ritmo da aranha e
  das teias: fácil, normal, difícil), **B** muda
  a cota (2/3), **H** mostra a ajuda.
- Teclado: **O/P/A/Z** move, **M** atira. A tecla
  **Q** é inerte no teclado (é o "baixo" do
  joystick 1).
- Joystick 1: direções movem, fogo atira.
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
| CG6 colorida (noite azul, aranha vermelha, caçador verde, balas e teias amarelas) | `spider-attack.wav/.cas` | `spider-attack-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `spider-attack-mono.wav/.cas` | `spider-attack-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos) | `spider-attack-sg6.wav/.cas` | `spider-attack-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $2E55, CG6-BASIC $3033, RG6
$2E84, RG6-BASIC $3062, SG6 $2E6D, SG6-BASIC
$304B.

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
teclado, mover nas quatro direções, atirar, piloto
que persegue a coluna da aranha com mira adiantada,
foge das teias e mata as duas aranhas da cota,
teia tirando vida até zerar as vidas no difícil,
pausa/recomeçar/título, cota 3 e joystick
(inclusive o "baixo" em Q e aranha morta pelo
joystick). Tudo verde: CG6 72/72, RG6 73/73
(checagem extra de preto sobre branco), SG6 72/72.
Os 6 previews PNG (`preview`, `preview-mono`,
`preview-sg6` e os três de título) saem desse smoke
e foram conferidos visualmente.

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/spider-attack.c` — fonte C original (z88dk
  +mc1000), modo de jogo, IRQ própria, teclado direto
  da matriz AY (reg7 reescrito), desenho incremental
  sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
