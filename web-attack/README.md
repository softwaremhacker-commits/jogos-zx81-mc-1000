# Web Attack — ZX 81 para MC-1000 (sequência 196)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **Fred and
Catherine**. Não foi confirmada edição ZX81/TS1000
desse título nas buscas: é conto dos Grimm, sem jogo
ZX81 localizado com esse nome.

Substituto: **Web Attack** (artigo *Spider Attack*),
de Michael Fear e Garry Davenport, type-in para o
ZX81 16K em *Sinclair Programs*, janeiro de 1985,
p. 21 (The Type Fantastic registra título, autores,
edição e página). A descrição pública da revista diz:
a aranha cruza a tela, é preciso atirar nela dez
vezes e evitar as teias que ela dispara; três
acertos de teia matam. O slug `web-attack` estava
livre no catálogo, no repositório e na sequência 196
(conferido antes de fixar e de novo antes de
escrever); a pasta reservada `fred-and-catherine/`
foi renomeada para `web-attack/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir da
descrição pública, com as adaptações declaradas
abaixo. Textos em pt-BR sem acentos.

## Como jogar

A aranha patrulha o alto da tela pendurada na teia,
trocando de linha nas bordas. Você é o caçador na
base: alinhe-se e atire nela até fechar a cota de
acertos. Cada acerto vale +100, atordoa a aranha por
um instante e faz ela trocar de linha — e a cada 5
acertos ela patrulha mais rápido. Ela dispara teias
que caem (metade mirando em você): teia que pega
custa uma vida (3 no total); teia que cai no chão
sem pegar é desvio, +10.

- Cota de 10 ou 15 acertos; bônus de 100 por vida
  restante e 200 se fechar a cota com no máximo 5
  tiros perdidos.
- Título: **A** muda o nível (velocidade da aranha e
  ritmo/queda das teias: fácil/normal/difícil), **B**
  muda a cota (10/15), **H** mostra a ajuda.
- Teclado: **O/P** move o caçador, **M** atira (um
  tiro por vez). A tecla **Q** é inerte no teclado
  (é o "baixo" do joystick 1).
- Joystick 1: esquerda/direita move, fogo atira.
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
| CG6 colorida (fundo verde, aranha e tiro vermelhos, teia amarela, caçador azul) | `web-attack.wav/.cas` | `web-attack-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `web-attack-mono.wav/.cas` | `web-attack-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos) | `web-attack-sg6.wav/.cas` | `web-attack-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $2A98, CG6-BASIC $2C76, RG6
$2ABF, RG6-BASIC $2C9D, SG6 $2B44, SG6-BASIC $2D22.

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
teclado, caçador para os dois lados, aranha em
patrulha, piloto que mira (com avanço na direção da
aranha) e acerta até fechar a cota de 10, bônus,
derrota ficando parado até as teias zerarem as 3
vidas, pausa/recomeçar/título, cota 15 e joystick
(inclusive o "baixo" em Q). Tudo verde: CG6 56/56,
RG6 57/57 (checagem extra de preto sobre branco),
SG6 56/56. Os 6 previews PNG (`preview`,
`preview-mono`, `preview-sg6` e os três de título)
saem desse smoke e foram conferidos visualmente.

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/web-attack.c` — fonte C original (z88dk
  +mc1000), modo de jogo, IRQ própria, teclado direto
  da matriz AY (reg7 reescrito), desenho incremental
  sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
