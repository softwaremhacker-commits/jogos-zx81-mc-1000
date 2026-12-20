# The Fireman — ZX 81 para MC-1000 (sequência 198)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The
Twelve Huntsmen**. Não foi confirmada edição
ZX81/TS1000 distinta desse título nas buscas: é
conto dos Grimm, sem jogo ZX81 localizado com esse
nome.

Substituto: **The Fireman**, de Andrew Cassell,
type-in para o ZX81 em *Sinclair Programs*, maio de
1984, p. 39 (The Type Fantastic também o registra
com autor, edição e página). O slug `the-fireman`
estava livre no catálogo, no repositório e nas
sequências (conferido antes de fixar); a pasta
reservada `the-twelve-huntsmen/` foi renomeada
para `the-fireman/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir do título
(bombeiro), com as adaptações declaradas abaixo.
Textos em pt-BR sem acentos.

## Como jogar

Um prédio de 6×4 janelas está pegando fogo: focos
acendem nas janelas, crescem de pequeno para
grande e, se ninguém apagar, queimam a janela.
Você é o bombeiro na rua: anda até ficar sob a
janela, mira o andar e joga água com a mangueira.
Acerto vale +10 e apagar o foco vale +40 a mais.
O tanque esvazia a cada jato e enche de novo nos
hidrantes das duas pontas da rua. Três janelas
queimadas derrubam o prédio (3 vidas).

- Cota de 8 ou 14 fogos apagados; bônus de 100 por
  vida restante e 5 por água que sobrar no tanque.
- Título: **A** muda o nível (ritmo dos focos,
  velocidade do crescimento e tamanho do tanque:
  fácil/normal/difícil), **B** muda a cota (8/14),
  **H** mostra a ajuda.
- Teclado: **O/P** anda para os lados, **A/Z** mira
  o andar, **M** joga água. A tecla **Q** é inerte
  no teclado (é o "baixo" do joystick 1).
- Joystick 1: direções andam e miram, fogo joga
  água.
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
| CG6 colorida (prédio azul, janelas acesas amarelas, fogo vermelho, jato azul) | `the-fireman.wav/.cas` | `the-fireman-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-fireman-mono.wav/.cas` | `the-fireman-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos) | `the-fireman-sg6.wav/.cas` | `the-fireman-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $2EDA, CG6-BASIC $30B8, RG6
$2EFD, RG6-BASIC $30DB, SG6 $2F46, SG6-BASIC $3124.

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
versões: opções de nível/cota, ajuda, focos
iniciais, Q inerte no teclado, bombeiro e mira nas
quatro direções, jato acertando e gastando água,
piloto que apaga os fogos até fechar a cota de 8,
derrota deixando o prédio queimar no difícil,
tanque esvaziando e hidrante enchendo,
pausa/recomeçar/título, cota 14 e joystick
(inclusive o "baixo" em Q descendo a mira). Tudo
verde: CG6 70/70, RG6 71/71 (checagem extra de
preto sobre branco), SG6 70/70. Os 6 previews PNG
(`preview`, `preview-mono`, `preview-sg6` e os três
de título) saem desse smoke e foram conferidos
visualmente.

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/the-fireman.c` — fonte C original (z88dk
  +mc1000), modo de jogo, IRQ própria, teclado
  direto da matriz AY (reg7 reescrito), desenho
  incremental sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
