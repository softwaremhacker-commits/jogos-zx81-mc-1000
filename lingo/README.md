# Lingo — ZX 81 para MC-1000 (sequência 218)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The
Nixie of the Mill-Pond**. Não foi confirmada edição
ZX81/TS1000 desse título nas buscas: é o conto
dos Grimm, sem jogo ZX81 localizado com esse nome.

Substituto: **Lingo**, de Brian Nicol (Glenrothes,
Fife), type-in para o ZX81 de 16K em
*Sinclair Programs*, agosto de 1985 (página não
localizada no texto digitalizado). Pela descrição
da revista, a um toque de tecla o ZX81 produz uma
frase gramaticalmente certa mas absurda —
"o pterodátilo raivoso sorve incessantemente do
lado de fora do poço podre", no exemplo dela —,
sorteando adjetivo, sujeito, verbo, advérbio e
lugar do vocabulário da listagem, que o leitor
podia ampliar com palavras próprias. O slug
`lingo` estava livre no catálogo, no repositório
e nas sequências (conferido antes de fixar,
incluindo a própria sequência 218); a pasta
reservada `the-nixie-of-the-mill-pond/` foi
renomeada para `lingo/`.

Nenhuma ROM, código, arte ou listagem original foi
copiada; o vocabulário é próprio. A mecânica foi
recriada a partir da descrição pública, com as
adaptações declaradas abaixo. Textos em pt-BR sem
acentos.

## Como jogar

Adaptação declarada: o gerador de frases vira jogo
de reflexo. A frase pedida aparece no topo em
vermelho (adjetivo + sujeito, verbo + lugar) e os
4 rolos de palavras — adjetivo, sujeito, verbo e
lugar, 8 palavras cada — giram juntos, trocando
de palavra no ritmo do nível. Mova o cursor até o
rolo e trave-o quando a palavra atual for a
pedida: +100 pontos, a palavra fica verde e entra
na frase montada embaixo. Travar na palavra
errada desconta 50 pontos e custa uma vida (3 no
total); deixar o relógio da frase zerar
(60/50/40 segundos conforme o nível) também custa
uma vida e sorteia outra frase. Frase completa
vale bônus do tempo restante, até 50.

- Cota de 6 ou 10 frases; bônus de 100 por vida
  restante ao cumprir a cota.
- Título: **A** muda o nível (giro dos rolos e
  relógio: fácil, normal, difícil), **B** muda a
  cota (6/10), **H** mostra a ajuda.
- Teclado: **O/P/A/Z** move o cursor entre os
  rolos, **M** trava a palavra. A tecla **Q** é
  inerte no teclado (é o "baixo" do joystick 1).
- Joystick 1: direção move o cursor, fogo trava.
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
| CG6 colorida (fundo azul, textos amarelos, pedido e cursor vermelhos, palavra travada verde) | `lingo.wav/.cas` | `lingo-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `lingo-mono.wav/.cas` | `lingo-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos; pedido vermelho, travada azul pela cor por byte) | `lingo-sg6.wav/.cas` | `lingo-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem
em 16 KB (BSS_END < $4000 nos seis builds; ver
`./build.sh`): CG6 $29CB, CG6-BASIC $2BA9, RG6
$29F4, RG6-BASIC $2BD2, SG6 $2AFD, SG6-BASIC
$2CDB.

Na SG6, o modo semigráfico do MC-1000 é global
(porta $80): a tela toda é de blocos, sem mistura
de texto com blocos célula a célula — por isso o
placar e as mensagens também são desenhados em
blocos e a cor é por byte (a palavra pode tingir-se
da cor da vizinha na mesma célula).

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
inerte no teclado, cursor para a direita e para
cima, piloto que escolhe o rolo cuja palavra
pedida chega primeiro e trava as 4 palavras até
cumprir a cota de 6 frases e vencer, travas
erradas de propósito zerando as vidas no difícil,
pausa/recomeçar/título, cota 10 e joystick
(inclusive o "baixo" em Q e cota completa pelo
joystick). Tudo verde: CG6 61/61, RG6 62/62
(checagem extra de preto sobre branco), SG6
61/61. Os 6 previews PNG (`preview`,
`preview-mono`, `preview-sg6` e os três de título)
saem desse smoke e foram conferidos visualmente.

O que o smoke **não** prova: carregamento da
fita, cores exatas, ritmo e leitura do
teclado/joystick no MAME4droid real são teste de
Marcelo. A versão SG6 não tem teste em hardware e
o EMU1000 não renderiza SG6.

## Arquivos

- `src/lingo.c` — fonte C original (z88dk
  +mc1000), modo de jogo, IRQ própria, teclado
  direto da matriz AY (reg7 reescrito), desenho
  incremental sem flicker.
- `build.sh` — recompila os 6 builds e confere
  BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas
  três versões).
