# Sequence — ZX 81 para MC-1000 (sequência 216)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The
Water Nixie**. Não foi confirmada edição
ZX81/TS1000 desse título nas buscas: é o conto dos
Grimm (KHM 79), sem jogo ZX81 localizado com esse
nome.

Substituto: **Sequence**, de Gavin Aitken
(Warrington, Cheshire), type-in para o ZX81 de
16K em *Sinclair Programs*, novembro de 1983,
p. 16 (seção ZX-81). Pela descrição da revista,
o jogador lembra e digita de volta uma série de
letras e números; a cada acerto a série volta com
um caractere a mais, até a sequência final de 15
caracteres; o erro mostra a sequência e o placar
"out of 15". O slug `sequence` estava livre no
catálogo, no repositório e nas sequências
(conferido antes de fixar); a pasta reservada
`the-water-nixie/` foi renomeada para
`sequence/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada. A mecânica foi recriada a partir da
descrição pública, com as adaptações declaradas
abaixo. Textos em pt-BR sem acentos.

## Como jogar

A série aparece na faixa superior por alguns
segundos ("MEMORIZE!") e some: digite-a de volta
movendo o cursor num teclado 6×6 (A–Z e 0–9) e
escolhendo cada caractere. A série começa com 3
caracteres e cresce um a cada acerto, sem repetir
o mesmo caractere duas vezes seguidas. Erro ou
tempo esgotado custa uma vida (3 no total) e a
mesma série é mostrada de novo. A célula "?"
abaixo do teclado gasta uma de 3 dicas e faz a
próxima letra piscar. Pontos: +10 por letra, +50
por série e bônus do tempo restante (teto de 30).
Os tempos de memorizar e de digitar encurtam
conforme o nível.

- Cota de série de 8 ou 12 caracteres (o original
  ia até 15); bônus de 100 por vida restante e 25
  por dica que sobrar.
- Título: **A** muda o nível (tempos de memorizar
  e digitar: fácil, normal, difícil), **B** muda a
  cota (8/12), **H** mostra a ajuda.
- Teclado: **O/P/A/Z** move o cursor, **M**
  escolhe a tecla (ou a célula "?" da dica). A
  tecla **Q** é inerte no teclado (é o "baixo" do
  joystick 1).
- Joystick 1: direções movem, fogo escolhe.
- Quem começa a partida escolhe o controle
  (ENTER/M = teclado; fogo ou direção do joystick
  = joystick). Não misture os dois no meio do jogo.
- **ESPAÇO** pausa (ENTER volta, **R** recomeça,
  **T** volta ao título).

## Versões e fitas

Três versões, cada uma com a fita principal (modo
de jogo, `TLOAD`) e a reserva BASIC (`LOAD` +
`RUN`): 6 builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida (fundo verde, teclas azuis com letras amarelas, cursor e série vermelhos) | `sequence.wav/.cas` | `sequence-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `sequence-mono.wav/.cas` | `sequence-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos; teclado espaçado em mini-glifos amarelos, cursor vermelho) | `sequence-sg6.wav/.cas` | `sequence-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem
em 16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $2B27, CG6-BASIC $2D05, RG6
$2B50, RG6-BASIC $2D2E, SG6 $2ED9, SG6-BASIC
$30B7.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura
de texto com blocos célula a célula — por isso o
placar e as mensagens também são desenhados em
blocos e a cor é por byte (o teclado SG6 é
espaçado e sem fundo de tecla para não tingir o
byte inteiro).

Para carregar: copie o WAV para a pasta das ROMs
ao lado de `mc1000.zip`, inicie a máquina até o
prompt BASIC, monte e rebobine a fita no
Gerenciador de Arquivos > Cassette, digite
`TLOAD`, aperte Play no Controle da Fita e
aguarde. Na reserva BASIC, monte a fita `-basic`,
digite `LOAD`, aperte Play e depois `RUN`
(rebobine antes de repetir).

## Testes

Smoke Z80 sem pokes (`tests/smoke_z80.py`), nas
três versões: opções de nível/cota, ajuda, Q
inerte no teclado, mover nas quatro direções,
dica com M gastando e piscando, piloto que lê a
série da memória e digita de volta até cumprir a
cota de 8 e vencer, erros propositais até zerar
as vidas no difícil, pausa/recomeçar/título,
cota 12 e joystick (inclusive o "baixo" em Q e
cota completa pelo joystick). Tudo verde: CG6
66/66, RG6 67/67 (checagem extra de preto sobre
branco), SG6 66/66. Os 6 previews PNG (`preview`,
`preview-mono`, `preview-sg6` e os três de título)
saem desse smoke e foram conferidos visualmente.

O que o smoke **não** prova: carregamento da
fita, cores exatas, ritmo e leitura do
teclado/joystick no MAME4droid real são teste de
Marcelo. A versão SG6 não tem teste em hardware e
o EMU1000 não renderiza SG6.

## Arquivos

- `src/sequence.c` — fonte C original (z88dk
  +mc1000), modo de jogo, IRQ própria, teclado
  direto da matriz AY (reg7 reescrito), desenho
  incremental sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
