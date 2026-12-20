# Locust Attack — ZX 81 para MC-1000 (sequência 194)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **Bearskin**.
Não foi confirmada edição ZX81/TS1000 distinta desse
título nas buscas: é conto dos Grimm, sem jogo ZX81
localizado com esse nome.

Substituto: **Locust Attack**, de Andrew Bates, type-in
para o ZX81 em *Sinclair Programs*, agosto de 1984,
p. 20 (The Type Fantastic também o registra com autor,
edição e página). O slug `locust-attack` estava livre
no catálogo, no repositório e nas sequências
(conferido antes de fixar e de novo antes de
escrever); a pasta reservada `bearskin/` foi renomeada
para `locust-attack/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir do título
(ataque de gafanhotos), com as adaptações declaradas
abaixo. Textos em pt-BR sem acentos.

## Como jogar

Os gafanhotos descem em zigue-zague rumo à plantação
e você comanda o pulverizador na faixa de baixo. O
jato acerta o inseto mais baixo da sua coluna:
gafanhoto vale +50 e o dourado, mais rápido, +100.
Cuidado com a abelha protegida: acertá-la custa 50
pontos e atordoa o pulverizador por um instante.
Gafanhoto que pousa come um ponto da saúde da
plantação; sem plantação, perde uma vida (3 no
total) e replanta com saúde 6.

- Cota de 12 ou 20 gafanhotos derrubados; bônus de
  100 por vida restante e 10 por ponto de plantação
  que sobrar.
- Título: **A** muda o nível (ritmo de surgimento e
  descida e saúde inicial da plantação:
  fácil/normal/difícil), **B** muda a cota (12/20),
  **H** mostra a ajuda.
- Teclado: **O/P** move o pulverizador, **M** solta
  o jato, **A** solta a nuvem de inseticida que
  congela os insetos por um instante (com recarga),
  **Z** alterna o bico largo, que acerta três colunas
  de uma vez mas demora mais para recarregar. A tecla
  **Q** é inerte no teclado (é o "baixo" do
  joystick 1).
- Joystick 1: lados movem, cima solta a nuvem, baixo
  alterna o bico, fogo solta o jato.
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
| CG6 colorida (campo verde, plantação amarela, gafanhotos azuis, dourado e abelha amarelos, trator vermelho) | `locust-attack.wav/.cas` | `locust-attack-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `locust-attack-mono.wav/.cas` | `locust-attack-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos) | `locust-attack-sg6.wav/.cas` | `locust-attack-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $3060, CG6-BASIC $323E, RG6
$30B2, RG6-BASIC $3290, SG6 $2FF7, SG6-BASIC $31D5.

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
teclado, pulverizador para os lados, bico largo
ligando e desligando, nuvem congelando os insetos
com recarga, piloto que derruba os gafanhotos até
fechar a cota de 12, gafanhoto dourado valendo 100,
abelha protegida custando erro e atordoando, derrota
sem defender a plantação até zerar as vidas no
difícil, pausa/recomeçar/título, cota 20 e joystick
(inclusive o "baixo" em Q alternando o bico e o
"cima" soltando a nuvem). Tudo verde: CG6 72/72, RG6
73/73 (checagem extra de preto sobre branco), SG6
72/72. Os 6 previews PNG (`preview`, `preview-mono`,
`preview-sg6` e os três de título) saem desse smoke;
os previews foram conferidos visualmente.

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/locust-attack.c` — fonte C original (z88dk
  +mc1000), modo de jogo, IRQ própria, teclado direto
  da matriz AY (reg7 reescrito), desenho incremental
  sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
