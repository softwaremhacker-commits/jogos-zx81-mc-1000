# Sky Diver — ZX 81 para MC-1000 (sequência 211)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The
Goose Girl at the Well**. Não foi confirmada edição
ZX81/TS1000 desse título nas buscas: é conto dos
Grimm (KHM 179), sem jogo ZX81 localizado com esse
nome.

Substituto: **Sky Diver**, de Jeremy Bell, type-in
para o ZX81 16K em *Sinclair Programs*, janeiro de
1984, p. 47 (seção ZX-81 da revista). A descrição
pública da revista: soltar o paraquedista com a
tecla 0 para pousar de forma controlada na
plataforma; os números sob a plataforma indicam os
pontos do pouso preciso. O slug `sky-diver` estava
livre no catálogo, no repositório e nas sequências
(conferido antes de fixar); a pasta reservada
`the-goose-girl-at-the-well/` foi renomeada para
`sky-diver/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir do título
e da descrição pública, com as adaptações declaradas
abaixo. Textos em pt-BR sem acentos.

## Como jogar

O avião atravessa o céu sem parar. Solte o
paraquedista na hora certa e guie a queda até a
plataforma: centro vale 100, lados 50 e 25 (os
números sob a plataforma, como no original), fora
dela — nas árvores das bordas — não conta. Cada
salto tem um vento (mostrado no placar) que empurra
a queda conforme o nível.

- Cota de 6 ou 10 pousos no alvo, com cota+4 saltos
  (10 ou 14; os 10 saltos do original são o total da
  cota menor); bônus de 25 por salto restante ao
  fechar a cota.
- Título: **A** muda o nível (velocidade do avião e
  da queda e força do vento: fácil sem vento, normal
  empurra em fileiras alternadas, difícil empurra
  sempre), **B** muda a cota (6/10), **H** mostra a
  ajuda.
- Teclado: **M** solta do avião (no lugar do 0 do
  original), **O/P** guia a queda. A tecla **Q** é
  inerte no teclado (é o "baixo" do joystick 1).
- Joystick 1: fogo solta, direções guiam a queda.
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
| CG6 colorida (céu azul, avião amarelo de cauda vermelha, paraquedas vermelho, chão verde, plataforma amarela e vermelha) | `sky-diver.wav/.cas` | `sky-diver-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `sky-diver-mono.wav/.cas` | `sky-diver-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos) | `sky-diver-sg6.wav/.cas` | `sky-diver-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $2A1E, CG6-BASIC $2BFC, RG6
$2A52, RG6-BASIC $2C30, SG6 $2AAE, SG6-BASIC
$2C8C.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura de
texto com blocos célula a célula — por isso o placar
e as mensagens também são desenhados em blocos, e a
cor é por byte, então o paraquedas pode assumir a
cor da nuvem vizinha.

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
teclado, avião atravessando, piloto que solta no
alvo e guia o pouso até fechar a cota de 6, pouso
fora não contando, derrota sem saltos no difícil,
pausa/recomeçar/título, cota 10 com 14 saltos e
joystick (inclusive o "baixo" em Q e pouso completo
pelo joystick). Tudo verde: CG6 68/68, RG6 69/69
(checagem extra de preto sobre branco), SG6 68/68.
Os 6 previews PNG (`preview`, `preview-mono`,
`preview-sg6` e os três de título) saem desse smoke
e foram conferidos visualmente.

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/sky-diver.c` — fonte C original (z88dk
  +mc1000), modo de jogo, IRQ própria, teclado direto
  da matriz AY (reg7 reescrito), desenho incremental
  sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
