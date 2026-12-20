# Armida — ZX 81 para MC-1000 (sequência 178)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The Four Clever
Brothers**. Não foi confirmada edição ZX81/TS1000 distinta desse
título nas buscas (NVG/WOS, Sinclair Library, Timex/Sinclair
Computers, zx81stuff, The Type Fantastic): é o conto dos irmãos
Grimm, sem jogo ZX81 localizado.

Substituto: **Armida**, de Timothy England, type-in ZX81 em
*Sinclair Programs*, agosto de 1984, p. 9 (índice The Type
Fantastic, lista de type-ins ZX80/81 da revista). O slug
`armida` estava livre no catálogo, no repositório e na
sequência 178 (conferido antes de fixar e de novo antes de
escrever); a pasta reservada `the-four-clever-brothers/` foi
renomeada para `armida/`.

Nenhuma ROM, código, arte ou listagem original foi copiada: a
mecânica foi recriada a partir do título, com as adaptações
declaradas abaixo. Textos em pt-BR sem acentos.

## Como jogar

Grade 16x11. O cavaleiro larga junto ao portal (coluna 2, fileira
1), busca o anel mágico que aparece no jardim de Armida (fileiras
3 a 8, +50 ao pegar) e o leva de volta ao portal (+100 por
entrega). Três guardiões patrulham as fileiras 3, 5 e 7: tocar
num guardião custa uma vida (3 no total) e o anel carregado
renasce no jardim. O encanto drena a energia (MAG no placar)
enquanto o cavaleiro está longe do portal; junto ao portal ela
se repõe, e acabar a energia também custa vida. Gritar espanta
por alguns segundos o guardião que estiver na mesma fileira, a
até 4 colunas, mas gasta energia. O lago encantado no canto
superior direito bloqueia a passagem.

- Cota de 6 ou 10 anéis entregues; bônus de 100 por vida restante.
- Título: **A** muda o nível (ritmo dos guardiões:
  fácil/normal/difícil), **B** muda a cota (6/10), **H** mostra a
  ajuda.
- Teclado: **O/P/A/Z** move, **M** grita. A tecla **Q** é
  inerte no teclado (é o "baixo" do joystick 1).
- Joystick 1: direções movem, fogo grita.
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
| CG6 colorida (jardim amarelo, anel azul, guardiões vermelhos) | `armida.wav/.cas` | `armida-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `armida-mono.wav/.cas` | `armida-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos) | `armida-sg6.wav/.cas` | `armida-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em 16 KB
(BSS_END < $4000 nos seis builds; ver `./build.sh`): CG6 $2EC6,
CG6-BASIC $30A4, RG6 $2EEE, RG6-BASIC $30CC, SG6 $2D48,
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
quatro direções, grito, piloto que busca o anel e entrega até
fechar a cota de 6, derrota nos guardiões, pausa/recomeçar/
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

- `src/armida.c` — fonte C original (z88dk +mc1000), modo de
  jogo, IRQ própria, teclado direto da matriz AY (reg7
  reescrito), desenho incremental sem flicker.
- `build.sh` — recompila os 6 builds e confere BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas três versões).
