# Government Generator — ZX 81 para MC-1000 (sequência 204)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era
**Thumbling**. Não foi confirmada edição
ZX81/TS1000 distinta desse título nas buscas: é
conto dos Grimm, sem jogo ZX81 localizado com esse
nome.

Substituto: **Government Generator**, de John
Wood, type-in para o ZX81 em *Sinclair Programs*,
outubro de 1984, p. 53 (seção ZX-81 da revista).
O slug `government-generator` estava livre no
catálogo, no repositório e nas sequências
(conferido antes de fixar e de novo antes de
escrever; `applejack` e `number-blast` foram
descartados por colisão com outros jogos da
sequência 204, e `apple-jack` já estava
convertido); a pasta reservada `thumbling/` foi
renomeada para `government-generator/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir do título
e da descrição pública (tanques levam as peças do
gerador pela ponte e o jogador os bombardeia antes
de chegarem), com as adaptações declaradas abaixo.
Textos em pt-BR sem acentos.

## Como jogar

Tanques cruzam as 5 pontes da esquerda para a
torre do gerador, à direita. Mova a mira e lance a
bomba sobre o tanque (acerta o tanque na mira ou o
vizinho na mesma ponte). Tanque destruído vale
+20 mais bônus pela distância que faltava; tanque
dourado vale +50 e rende uma defesa; tanque
blindado (placa amarela; azul na SG6) aguenta
duas bombas. Tanque que chega à torre instala a
peça e gasta uma defesa ou, sem defesa, uma das
3 vidas. Bomba na água só gasta o tempo de recarga.

- Cota de 12 ou 20 tanques; bônus de 100 por vida
  restante e 25 por defesa que sobrar.
- Título: **A** muda o nível (velocidade e ritmo
  de nascimento dos tanques: fácil/normal/difícil),
  **B** muda a cota (12/20), **H** mostra a ajuda.
- Teclado: **O/P** move a mira para os lados,
  **A/Z** sobe e desce, **M** lança a bomba. A
  tecla **Q** é inerte no teclado (é o "baixo" do
  joystick 1).
- Joystick 1: direções movem a mira, fogo lança a
  bomba.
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
| CG6 colorida (céu azul, pontes verdes, tanques vermelhos, dourado amarelo, torre do gerador à direita) | `government-generator.wav/.cas` | `government-generator-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `government-generator-mono.wav/.cas` | `government-generator-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos, blindado azul) | `government-generator-sg6.wav/.cas` | `government-generator-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em
16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $2CD0, CG6-BASIC $2EAE, RG6
$2CF0, RG6-BASIC $2ECE, SG6 $2D0C, SG6-BASIC $2EEA.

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
teclado, mira nas quatro direções, bomba na água,
piloto que bombardeia os tanques até fechar a cota
de 12, derrota por peças instaladas no difícil
(defesa gasta antes das vidas), pausa/recomeçar/
título, cota 20 e joystick (inclusive o "baixo" em
Q movendo a mira). Tudo verde: CG6 65/65, RG6 66/66
(checagem extra de preto sobre branco), SG6 65/65.
Os 6 previews PNG (`preview`, `preview-mono`,
`preview-sg6` e os três de título) saem desse smoke
e foram conferidos visualmente.

O que o smoke **não** prova: carregamento da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid real são teste de Marcelo. A versão SG6
não tem teste em hardware e o EMU1000 não renderiza
SG6.

## Arquivos

- `src/government-generator.c` — fonte C original
  (z88dk +mc1000), modo de jogo, IRQ própria,
  teclado direto da matriz AY (reg7 reescrito),
  desenho incremental sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
