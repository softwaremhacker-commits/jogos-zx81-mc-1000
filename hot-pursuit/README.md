# Hot Pursuit — ZX 81 para MC-1000 (sequência 179)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The Three
Snake-Leaves**. Não foi confirmada edição ZX81/TS1000 distinta
desse título nas buscas (NVG/WOS, Sinclair Library,
Timex/Sinclair Computers, zx81stuff, The Type Fantastic): é o
conto dos Grimm, sem jogo ZX81 localizado com esse nome.

Substituto: **Hot Pursuit**, type-in ZX81 em *Sinclair
Programs*, novembro/dezembro de 1982, p. 10 (sumário da edição,
seção ZX-81). O slug `hot-pursuit` estava livre no catálogo, no
repositório e na sequência 179 (conferido antes de fixar e de
novo antes de escrever); a pasta reservada
`the-three-snake-leaves/` foi renomeada para `hot-pursuit/`.

Nenhuma ROM, código, arte ou listagem original foi copiada: a
mecânica foi recriada a partir do título, com as adaptações
declaradas abaixo. Textos em pt-BR sem acentos.

## Como jogar

Grade 16x11. A viatura larga junto à delegacia (coluna 2,
fileira 1), captura o suspeito que aparece nas ruas (fileiras 3
a 8, +50 ao pegar) e o leva de volta à delegacia (+100 por
preso). Três carros de fuga patrulham as fileiras 3, 5 e 7:
bater num carro custa uma vida (3 no total) e o suspeito
carregado renasce nas ruas. A gasolina drena enquanto a viatura
está longe da delegacia; junto a ela se repõe, e ficar sem
gasolina também custa vida. A sirene espanta por alguns
segundos o carro que estiver na mesma fileira, a até 4 colunas,
mas gasta gasolina. A barricada no canto superior direito
bloqueia a passagem.

- Cota de 6 ou 10 presos entregues; bônus de 100 por vida
  restante.
- Título: **A** muda o nível (ritmo dos carros:
  fácil/normal/difícil), **B** muda a cota (6/10), **H** mostra
  a ajuda.
- Teclado: **O/P/A/Z** move, **M** aciona a sirene. A tecla
  **Q** é inerte no teclado (é o "baixo" do joystick 1).
- Joystick 1: direções movem, fogo aciona a sirene.
- Quem começa a partida escolhe o controle (ENTER/M = teclado;
  fogo ou direção do joystick = joystick). Não misture os dois
  no meio do jogo.
- **ESPAÇO** pausa (ENTER volta, **R** recomeça, **T** volta ao
  título).

## Versões e fitas

Três versões, cada uma com a fita principal (modo de jogo,
`TLOAD`) e a reserva BASIC (`LOAD` + `RUN`): 6 builds, 12 fitas
WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida (ruas verdes, suspeito amarelo, carros vermelhos) | `hot-pursuit.wav/.cas` | `hot-pursuit-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `hot-pursuit-mono.wav/.cas` | `hot-pursuit-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos) | `hot-pursuit-sg6.wav/.cas` | `hot-pursuit-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em 16 KB
(BSS_END < $4000 nos seis builds; ver `./build.sh`): CG6 $2EF4,
CG6-BASIC $30D2, RG6 $2F19, RG6-BASIC $30F7, SG6 $2D48,
SG6-BASIC $2F26.

Na SG6, o modo semigráfico do MC-1000 é global (porta $80): a
tela toda é de blocos, sem mistura de texto com blocos célula a
célula — por isso o placar e as mensagens também são desenhados
em blocos.

Para carregar: copie o WAV para a pasta das ROMs ao lado de
`mc1000.zip`, inicie a máquina até o prompt BASIC, monte e
rebobine a fita no Gerenciador de Arquivos > Cassette, digite
`TLOAD`, aperte Play no Controle da Fita e aguarde. Na reserva
BASIC, monte a fita `-basic`, digite `LOAD`, aperte Play e
depois `RUN` (rebobine antes de repetir).

## Testes

Smoke Z80 sem pokes (`tests/smoke_z80.py`), nas três versões:
opções de nível/cota, ajuda, Q inerte no teclado, movimento nas
quatro direções, sirene, piloto que captura o suspeito e entrega
até fechar a cota de 6, derrota nos carros, pausa/recomeçar/
título, cota 10 e joystick (inclusive o "baixo" em Q). Tudo
verde: CG6 65/65, RG6 66/66 (checagem extra de preto sobre
branco), SG6 65/65. Os 6 previews PNG (`preview`,
`preview-mono`, `preview-sg6` e os três de título) saem desse
smoke; o preview mono foi conferido visualmente (preto sobre
branco).

O que o smoke **não** prova: carregamento da fita, cores exatas,
ritmo e leitura do teclado/joystick no MAME4droid real são teste
de Marcelo. A versão SG6 não tem teste em hardware e o EMU1000
não renderiza SG6.

## Arquivos

- `src/hot-pursuit.c` — fonte C original (z88dk +mc1000), modo
  de jogo, IRQ própria, teclado direto da matriz AY (reg7
  reescrito), desenho incremental sem flicker.
- `build.sh` — recompila os 6 builds e confere BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas três versões).
