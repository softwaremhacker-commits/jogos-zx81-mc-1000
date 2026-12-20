# Speed Trap — ZX 81 para MC-1000 (sequência 197)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The
Golden Key**. Não foi confirmada edição ZX81/TS1000
distinta desse título nas buscas: é conto dos
Grimm, sem jogo ZX81 localizado com esse nome.

Substituto: **Speed Trap**, de Roland Waddilove,
type-in para o ZX81 em *Sinclair Programs*, junho
de 1983, p. 49 (seção ZX-81 da revista; The Type
Fantastic também o registra com autor, edição e
página). O slug `speed-trap` estava livre no
catálogo, no repositório e nas sequências
(conferido antes de fixar e de novo antes de
escrever); a pasta reservada `the-golden-key/` foi
renomeada para `speed-trap/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir do título
(radar de velocidade), com as adaptações declaradas
abaixo. Textos em pt-BR sem acentos.

## Como jogar

Você comanda o radar na beira da pista: carros
cruzam as 4 pistas da esquerda para a direita com
a velocidade escrita no teto. Mova a mira sobre um
carro e fotografe — só vale multar quem passa do
limite mostrado no placar (LIM).

- Multa certa: +50 mais o excesso de velocidade, e
  conta para a cota. Carro legal fotografado: perde
  o filme da foto e 30 pontos. Foto sem carro também
  gasta filme.
- Carro legal que passa sem foto: +10. Infrator que
  escapa pela direita: perde uma vida (3 no total).
- Filme zerado sem fechar a cota: perde uma vida e
  ganha um rolo novo de 6 fotos.
- Cota de 8 ou 12 multas; bônus de 100 por vida
  restante e 10 por foto que sobrar no filme.
- Título: **A** muda o nível (limite 70/60/50,
  filme inicial e ritmo dos carros:
  fácil/normal/difícil), **B** muda a cota (8/12),
  **H** mostra a ajuda.
- Teclado: **O/P** move a mira para os lados,
  **A/Z** sobe e desce, **M** fotografa. A tecla
  **Q** é inerte no teclado (é o "baixo" do
  joystick 1).
- Joystick 1: direções movem a mira, fogo
  fotografa.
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
| CG6 colorida (grama verde, asfalto azul, infrator vermelho, legal amarelo, mira vermelha) | `speed-trap.wav/.cas` | `speed-trap-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `speed-trap-mono.wav/.cas` | `speed-trap-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos, velocidade em amarelo sobre interior preto) | `speed-trap-sg6.wav/.cas` | `speed-trap-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $2E39, CG6-BASIC $3017, RG6
$2E62, RG6-BASIC $3040, SG6 $2ED4, SG6-BASIC $30B2.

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
versões: opções de nível/cota, ajuda, carros na
pista, Q inerte no teclado, mira nas quatro
direções, foto em carro legal gastando filme e
contando erro, piloto que persegue os infratores
até fechar a cota de 8, derrota deixando os
infratores fugirem no difícil, pausa/recomeçar/
título, cota 12 e joystick (inclusive o "baixo" em
Q movendo a mira e multa com o fogo). Tudo verde:
CG6 69/69, RG6 70/70 (checagem extra de preto
sobre branco), SG6 69/69. Os 6 previews PNG
(`preview`, `preview-mono`, `preview-sg6` e os três
de título) saem desse smoke; os previews foram
conferidos visualmente (na SG6 a velocidade fica em
amarelo sobre interior preto para não sumir na cor
por byte dos blocos).

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/speed-trap.c` — fonte C original (z88dk +mc1000),
  modo de jogo, IRQ própria, teclado direto da
  matriz AY (reg7 reescrito), desenho incremental
  sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
