# Number Blast — ZX 81 para MC-1000 (sequência 214)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The
Three Journeymen**. Não foi confirmada edição
ZX81/TS1000 desse título nas buscas: é conto dos
Grimm (também conhecido como The Three
Apprentices), sem jogo ZX81 localizado com esse
nome.

Substituto: **Number Blast**, de A West, type-in
para o ZX81 1K em *Sinclair Programs*, outubro de
1984, p. 51 (seção ZX-81 da revista). O slug
`number-blast` estava livre no catálogo, no
repositório e nas sequências (conferido antes de
fixar, incluindo variantes com e sem hífen e o
fragmento "blast", que só aparece em títulos
distintos já convertidos); a pasta reservada
`the-three-journeymen/` foi renomeada para
`number-blast/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir da
descrição pública do original, com as adaptações
declaradas abaixo. Textos em pt-BR sem acentos.

## Como jogar

Como no original, um asterisco corre da esquerda
da tela até o número sorteado à direita (faixas de
1 a 9, caixa da vez vermelha na CG6): o jogador
tem de apertar a tecla do número antes de o
asterisco chegar. No original cada acerto valia 1
ponto e a chegada do asterisco reiniciava a
partida; aqui, adaptações declaradas: acerto vale
10 mais bônus pela distância que sobrar (até 20)
e pela sequência de acertos (2 por acerto seguido
anterior), tecla errada adianta o asterisco de um
sexto da corrida e zera a sequência, asterisco
que chega custa uma vida (3 no total) e a corrida
acelera um quadro a cada acerto, até metade do
tempo inicial.

- Cota de 12 ou 20 acertos; bônus de 100 por vida
  restante e 10 por acerto da maior sequência.
- Título: **A** muda o nível (tempo da corrida:
  fácil 3 s, normal 2 s, difícil 1,2 s — o original
  levava cerca de 1 s), **B** muda a cota (12/20),
  **H** mostra a ajuda.
- Teclado: **1** a **9** acerta o número da vez. A
  tecla **Q** é inerte no teclado (é o "baixo" do
  joystick 1).
- Joystick 1: como não tem teclas de número, a
  mira (seta à esquerda) sobe/desce entre as
  faixas e o fogo dispara na faixa da mira.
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
| CG6 colorida (fundo verde, trilho azul na faixa da vez, asterisco e caixa da vez vermelhos, números amarelos) | `number-blast.wav/.cas` | `number-blast-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco, dígito da vez vazado em branco na caixa preta) | `number-blast-mono.wav/.cas` | `number-blast-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos; caixa da vez verde com dígito vazado, dígitos 3×3 próprios) | `number-blast-sg6.wav/.cas` | `number-blast-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $29C4, CG6-BASIC $2BA2, RG6
$29ED, RG6-BASIC $2BCB, SG6 $2AE2, SG6-BASIC
$2CC0.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura de
texto com blocos célula a célula — por isso o placar
e as mensagens também são desenhados em blocos, os
dígitos das faixas usam padrão 3×3 próprio (a fonte
mini amostrada viraria bloco sólido no 5, 6, 8 e 9)
e a cor é por byte, então a caixa da vez é verde com
o dígito vazado nela.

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
teclado, tecla errada contando e adiantando o
asterisco, piloto que aperta a tecla do número da
vez até a cota de 12 e vence, asterisco chegando e
tirando vida até zerar as vidas no difícil,
pausa/recomeçar/título, cota 20 e joystick
(inclusive o "baixo" em Q, a mira descendo e a cota
completa mirando e atirando). Tudo verde: CG6
64/64, RG6 65/65 (checagem extra de preto sobre
branco), SG6 64/64. Os 6 previews PNG (`preview`,
`preview-mono`, `preview-sg6` e os três de título)
saem desse smoke e foram conferidos visualmente.

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/number-blast.c` — fonte C original (z88dk
  +mc1000), modo de jogo, IRQ própria, teclado direto
  da matriz AY (reg7 reescrito), desenho incremental
  sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
