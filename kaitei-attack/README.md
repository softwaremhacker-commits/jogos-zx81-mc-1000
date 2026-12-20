# Kaitei Attack — ZX 81 para MC-1000 (sequência 208)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The
Moon**. Não foi confirmada edição ZX81/TS1000 desse
título nas buscas: é conto dos Grimm, sem jogo ZX81
localizado com esse nome.

Substituto: **Kaitei Attack** (Ataque Submarino), de
Tatsuya Watanabe, type-in para o ZX81 em *Micom
BASIC*, novembro de 1982 (registro público com autor,
sistema e edição; a página não consta do registro).
O slug `kaitei-attack` estava livre no catálogo, no
repositório e nas sequências (conferido antes de
fixar); a pasta reservada `the-moon/` foi renomeada
para `kaitei-attack/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir da
descrição pública, com as adaptações declaradas
abaixo. Textos em pt-BR sem acentos.

## Como jogar

Um navio de guerra navega na superfície e o seu
torpedo corre em profundidade, da esquerda para a
direita. Lance o torpedo no instante certo para ele
subir e acertar limpo a sala de comando, o ponto
mais alto do navio: **+50**. Acertar só o casco vale
**+10** e não conta para a cota; errar o navio custa
**-20**. O placar começa em 100, como no original.

- Cota de 6 ou 10 acertos na sala; bônus de 100 por
  vida restante e 10 por torpedo que sobrar.
- Torpedos limitados por nível (cota + 8/5/2 no
  fácil/normal/difícil); sem torpedos, perde uma
  vida (3 no total) e ganha 6 torpedos novos.
- Adaptações: o navio navega e congela durante a
  subida do torpedo; **O/P** freia/acelera o torpedo
  e **A/Z** muda a profundidade.
- Título: **A** muda o nível (velocidade do navio e
  do torpedo e torpedos iniciais: fácil/normal/
  difícil), **B** muda a cota (6/10), **H** mostra a
  ajuda.
- Teclado: **M** lança o torpedo. A tecla **Q** é
  inerte no teclado (é o "baixo" do joystick 1).
- Joystick 1: direções ajustam velocidade e
  profundidade, fogo lança.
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
| CG6 colorida (mar azul, céu verde, navio amarelo com sala vermelha, torpedo amarelo) | `kaitei-attack.wav/.cas` | `kaitei-attack-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `kaitei-attack-mono.wav/.cas` | `kaitei-attack-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos) | `kaitei-attack-sg6.wav/.cas` | `kaitei-attack-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $29CC, CG6-BASIC $2BAA, RG6
$2996, RG6-BASIC $2B74, SG6 $2A68, SG6-BASIC $2C46.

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
versões: opções de nível/cota, ajuda, placar inicial
100, Q inerte no teclado, freio/aceleração e
profundidade, piloto que acerta a sala (+50) até
fechar a cota de 6, erro -20, derrota gastando os
torpedos até zerar as vidas no difícil,
pausa/recomeçar/título, cota 10 e joystick
(inclusive o "baixo" em Q mudando a profundidade e
o fogo acertando a sala). Tudo verde: CG6 67/67,
RG6 68/68 (checagem extra de preto sobre branco),
SG6 67/67. Os 6 previews PNG (`preview`,
`preview-mono`, `preview-sg6` e os três de título)
saem desse smoke e foram conferidos visualmente.

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/kaitei-attack.c` — fonte C original (z88dk
  +mc1000), modo de jogo, IRQ própria, teclado direto
  da matriz AY (reg7 reescrito), desenho incremental
  sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
