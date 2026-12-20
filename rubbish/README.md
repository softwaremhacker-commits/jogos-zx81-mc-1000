# Rubbish — ZX 81 para MC-1000 (sequência 190)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The
Bright Sun Brings It to Light**. Não foi confirmada
edição ZX81/TS1000 distinta desse título nas buscas
(NVG/WOS, Sinclair Library, Timex/Sinclair
Computers, zx81stuff, The Type Fantastic): é o
conto 115 dos Grimm, sem jogo ZX81 localizado com
esse nome.

Substituto: **Rubbish**, type-in para o ZX81 de 16K
em *Sinclair Programs*, setembro de 1983, p. 37
(sumário da revista, seção ZX-81; a Sinclair
Library também o registra como ZX81 16K). O slug
`rubbish` estava livre no catálogo, no repositório
e na sequência 190 (conferido antes de fixar e de
novo antes de escrever); a pasta reservada
`the-bright-sun-brings-it-to-light/` foi renomeada
para `rubbish/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir do título
(lixo), com as adaptações declaradas abaixo. Textos
em pt-BR sem acentos.

## Como jogar

Você é a lixeira na calçada, em frente ao prédio.
Sacos de lixo caem das janelas: apanhar um vale
+10, e a garrafa dourada vale +30. Lixo que bate
no chão soma sujeira — com 5 sujeiras, perde uma
vida (3 no total). De vez em quando cai um tijolo:
apanhá-lo custa uma vida, mas com a tampa fechada
ele rebate (+5) e o lixo escorrega sem sujar
(também sem pontuar). Você tem 3 sacos: usar um
recolhe todo o lixo que está no ar (+5 cada, sem
contar na cota).

- Cota de 12 ou 20 itens apanhados; bônus de 100
  por vida restante e 20 por saco que sobrar.
- Título: **A** muda o nível (ritmo da queda:
  fácil/normal/difícil), **B** muda a cota (12/20),
  **H** mostra a ajuda.
- Teclado: **O/P** move, **A** ou **M** usa um saco,
  **Z** fecha a tampa (segurar). A tecla **Q** é
  inerte no teclado (é o "baixo" do joystick 1).
- Joystick 1: esquerda/direita move, cima ou fogo
  usa um saco, baixo fecha a tampa.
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
| CG6 colorida (fundo verde, prédio com janelas amarelas, tijolo e garrafa vermelhos) | `rubbish.wav/.cas` | `rubbish-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `rubbish-mono.wav/.cas` | `rubbish-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos) | `rubbish-sg6.wav/.cas` | `rubbish-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $2A90, CG6-BASIC $2C6E, RG6
$2AB3, RG6-BASIC $2C91, SG6 $29D3, SG6-BASIC $2BB1.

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
teclado, movimento, uso de saco, tampa fechada e
aberta, piloto que se posiciona sob o lixo e desvia
de tijolo até fechar a cota de 12, derrota parado no
nível difícil, pausa/recomeçar/título, cota 20 e
joystick (inclusive o "baixo" em Q fechando a
tampa). Tudo verde: CG6 64/64, RG6 65/65 (checagem
extra de preto sobre branco), SG6 64/64. Os 6
previews PNG (`preview`, `preview-mono`,
`preview-sg6` e os três de título) saem desse smoke;
o preview mono foi conferido visualmente (preto
sobre branco).

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/rubbish.c` — fonte C original (z88dk +mc1000),
  modo de jogo, IRQ própria, teclado direto da
  matriz AY (reg7 reescrito), desenho incremental
  sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
