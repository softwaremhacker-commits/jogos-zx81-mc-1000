# Risky Business — ZX 81 para MC-1000 (sequência 210)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **Hans My
Hedgehog**. Não foi confirmada edição ZX81/TS1000
desse título nas buscas: é conto dos Grimm
(KHM 108), sem jogo ZX81 localizado com esse nome.

Substituto: **Risky Business**, de Matthew Norman,
type-in para o ZX81 16K em *Sinclair Programs*,
junho de 1984, p. 15 (seção ZX-81 da revista). A
descrição pública da revista: atravessar a rua
fugindo dos caminhões e demais veículos que correm
pela pista, completando 10 telas. O slug
`risky-business` estava livre no catálogo, no
repositório e nas sequências (conferido antes de
fixar); a pasta reservada `hans-my-hedgehog/` foi
renomeada para `risky-business/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir do título
e da descrição pública, com as adaptações declaradas
abaixo. Textos em pt-BR sem acentos.

## Como jogar

O pedestre sai da calçada e atravessa 8 faixas de
veículos em sentidos alternados (2 por faixa, carros
e caminhões) até as casas do outro lado. Veículo que
encosta, ou o tempo da tela zerado, perde uma vida
(3 no total) e volta à calçada. Chegar às casas vale
+100 mais o tempo que sobrar e conta para a cota; a
cada duas telas o trânsito anda um pouco mais rápido.

- Cota de 5 ou 10 telas (as 10 do original são a
  cota maior); bônus de 100 por vida restante e 5
  por segundo que sobrar na última tela.
- Título: **A** muda o nível (velocidade do trânsito
  e tempo por tela: fácil 40 s, normal 30 s, difícil
  20 s), **B** muda a cota (5/10), **H** mostra a
  ajuda.
- Teclado: **O/P** anda para os lados, **A** sobe
  uma faixa, **Z** desce uma faixa, **M** é o salto
  de duas faixas. A tecla **Q** é inerte no teclado
  (é o "baixo" do joystick 1).
- Joystick 1: direções movem, fogo é o salto.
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
| CG6 colorida (pista azul, calçada e casas verdes, veículos amarelos de frente vermelha) | `risky-business.wav/.cas` | `risky-business-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `risky-business-mono.wav/.cas` | `risky-business-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos) | `risky-business-sg6.wav/.cas` | `risky-business-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $2B5B, CG6-BASIC $2D39, RG6
$2BA2, RG6-BASIC $2D80, SG6 $2B64, SG6-BASIC
$2D42.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura de
texto com blocos célula a célula — por isso o placar
e as mensagens também são desenhados em blocos, e a
cor é por byte, então os veículos aparecem em
vermelho/verde sobre a pista preta.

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
teclado, andar para os lados, subir para a faixa
livre, descer de volta, salto de duas faixas, piloto
que prevê o trânsito e atravessa a rua até fechar a
cota de 5, atropelamento tirando vida até zerar as
vidas no difícil, pausa/recomeçar/título, cota 10 e
joystick (inclusive o "baixo" em Q e travessia
completa pelo joystick). Tudo verde: CG6 73/73, RG6
74/74 (checagem extra de preto sobre branco), SG6
73/73. Os 6 previews PNG (`preview`, `preview-mono`,
`preview-sg6` e os três de título) saem desse smoke
e foram conferidos visualmente.

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/risky-business.c` — fonte C original (z88dk
  +mc1000), modo de jogo, IRQ própria, teclado direto
  da matriz AY (reg7 reescrito), desenho incremental
  sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
