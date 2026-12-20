# Semaphore — ZX 81 para MC-1000 (sequência 199)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The Lady
and the Lion**. Não foi confirmada edição ZX81/TS1000
desse título nas buscas: é conto dos Grimm (A Dama e
o Leão), sem jogo ZX81 localizado com esse nome.

Substituto: **Semaphore**, de G A Jeffery, type-in
para o ZX81 em *Sinclair Programs*, setembro/outubro
de 1982, p. 12 (16K ZX-81): um instrutor animado que
sinaliza com as bandeiras a letra apertada, com sinal
de atenção. O slug `semaphore` estava livre no
catálogo, no repositório e nas sequências (conferido
antes de fixar); a pasta reservada
`the-lady-and-the-lion/` foi renomeada para
`semaphore/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir da
descrição pública, com as adaptações declaradas
abaixo. Textos em pt-BR sem acentos.

## Como jogar

Depois do sinal de atenção (as duas bandeiras para
cima), o instrutor sinaliza uma letra do alfabeto
semáforo e você responde qual é, antes de a barra de
tempo acabar. Acerto vale +50 mais 2 por segundo que
sobrar; 4 acertos seguidos valem +100 de bônus. Erro
ou tempo esgotado mostra a letra certa e custa uma
vida (3 no total). A letra **Q** fica fora do sorteio:
no teclado ela é inerte, pois é o "baixo" do
joystick 1.

- Cota de 8 ou 12 acertos; bônus de 100 por vida
  restante ao fechar a cota.
- Título: **A** muda o nível (fácil: letras A–G e 15
  segundos por sinal; normal: A–S sem Q e 10
  segundos; difícil: A–Z sem Q e 7 segundos), **B**
  muda a cota (8/12), **H** mostra a ajuda.
- Teclado: digite a letra da resposta. A tecla **Q**
  é inerte no teclado (é o "baixo" do joystick 1).
- Joystick 1: esquerda/direita escolhem a letra
  anterior/seguinte, cima/baixo pulam 7 letras, fogo
  confirma a letra da caixinha.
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
| CG6 colorida (céu azul, grama verde, bandeiras vermelhas de miolo amarelo) | `semaphore.wav/.cas` | `semaphore-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `semaphore-mono.wav/.cas` | `semaphore-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos) | `semaphore-sg6.wav/.cas` | `semaphore-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $28F7, CG6-BASIC $2AD5, RG6
$296A, RG6-BASIC $2B48, SG6 $2A1F, SG6-BASIC $2BFD.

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
versões: opções de nível/cota, ajuda, sinal de
atenção, Q inerte no teclado e fora do sorteio,
piloto que lê a letra sinalizada e responde até
fechar a cota de 8 (com bônus de 4 seguidos), erro
custando vida até zerar as 3, pausa/recomeçar/título,
cota 12, nível difícil com tempo esgotado custando
vida e joystick (inclusive o "baixo" em Q mudando a
escolha, escolha da letra e fogo confirmando). Tudo
verde: CG6 65/65, RG6 66/66 (checagem extra de preto
sobre branco), SG6 65/65. Os 6 previews PNG
(`preview`, `preview-mono`, `preview-sg6` e os três
de título) saem desse smoke e foram conferidos
visualmente.

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/semaphore.c` — fonte C original (z88dk
  +mc1000), modo de jogo, IRQ própria, teclado direto
  da matriz AY (reg7 reescrito), desenho incremental
  sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
