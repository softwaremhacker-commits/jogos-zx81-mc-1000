# Octopus — ZX 81 para MC-1000 (sequência 174)

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta sequência era **The Happy Family**. Não foi
confirmada edição ZX81/TS1000 desse título nas buscas (NVG/WOS, Sinclair
Library, Timex/Sinclair Computers, zx81stuff, The Type Fantastic): é
conto/cantiga infantil, sem jogo ZX81 localizado.

Substituto: **Octopus**, type-in da seção ZX-81 de *Sinclair Programs*,
julho/agosto de 1982, p. 8 (sumário da edição; a Sinclair Library registra
"Octopus — ZX81 16K"). O slug `octopus` estava livre no catálogo, no
repositório e na sequência 174 (conferido antes de fixar e de novo antes de
escrever); a pasta reservada `the-happy-family/` foi renomeada para
`octopus/`.

Nenhuma ROM, código, arte ou listagem original foi copiada: a mecânica foi
recriada a partir do título, com as adaptações declaradas abaixo. Textos em
pt-BR sem acentos.

## Como jogar

Grade 16x11. O mergulhador larga junto ao barco (coluna 2, fileira 1),
desce até a pérola no fundo (fileira 9, +50) e a leva de volta ao barco
(+100 por entrega). O polvo mora no canto superior direito, com 3
tentáculos em patrulha nas fileiras 4, 6 e 8: tocar num tentáculo custa
uma vida (3 no total) e a pérola carregada volta ao fundo. O oxigênio
gasta enquanto o mergulhador está submerso e enche na superfície
(fileira 1); acabar o ar também custa vida. A bolha atordoa por alguns
segundos o tentáculo que estiver na mesma fileira, a até 4 colunas.

- Cota de 6 ou 10 pérolas entregues; bônus de 100 por vida restante.
- Título: **A** muda o nível (ritmo dos tentáculos: fácil/normal/difícil),
  **B** muda a cota (6/10), **H** mostra a ajuda.
- Teclado: **O/P/A/Z** move, **M** solta a bolha. A tecla **Q** é inerte
  no teclado (é o "baixo" do joystick 1).
- Joystick 1: direções movem, fogo solta a bolha.
- Quem começa a partida escolhe o controle (ENTER/M = teclado; fogo ou
  direção do joystick = joystick). Não misture os dois no meio do jogo.
- **ESPAÇO** pausa (ENTER volta, **R** recomeça, **T** volta ao título).

## Versões e fitas

Três versões, cada uma com a fita principal (modo de jogo, `TLOAD`) e a
reserva BASIC (`LOAD` + `RUN`): 6 builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida (água azul, polvo vermelho) | `octopus.wav/.cas` | `octopus-basic.wav/.cas` |
| RG6 fiel monocromática (preto sobre branco) | `octopus-mono.wav/.cas` | `octopus-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda em blocos, placar em blocos) | `octopus-sg6.wav/.cas` | `octopus-sg6-basic.wav/.cas` |

Cada build acompanha `.bin` e `.map`. Todos cabem em 16 KB
(BSS_END < $4000 nos seis builds; ver `./build.sh`).

Na SG6, o modo semigráfico do MC-1000 é global (porta $80): a tela toda é
de blocos, sem mistura de texto com blocos célula a célula — por isso o
placar e as mensagens também são desenhados em blocos.

Para carregar: copie o WAV para a pasta das ROMs ao lado de `mc1000.zip`,
inicie a máquina até o prompt BASIC, monte e rebobine a fita no
Gerenciador de Arquivos > Cassette, digite `TLOAD`, aperte Play no
Controle da Fita e aguarde. Na reserva BASIC, monte a fita `-basic`,
digite `LOAD`, aperte Play e depois `RUN` (rebobine antes de repetir).

## Testes

Smoke Z80 sem pokes (`tests/smoke_z80.py`), nas três versões: opções de
nível/cota, ajuda, Q inerte no teclado, movimento nas quatro direções,
bolha, piloto que busca a pérola e entrega até fechar a cota de 6,
derrota nos tentáculos, pausa/recomeçar/título, cota 10 e joystick
(inclusive o "baixo" em Q). Tudo verde: CG6 65/65, RG6 66/66 (checagem
extra de preto sobre branco), SG6 65/65. Os 6 previews PNG
(`preview`, `preview-mono`, `preview-sg6` e os três de título) saem desse
smoke; o preview mono foi conferido visualmente (preto sobre branco).

O que o smoke **não** prova: carregamento da fita, cores exatas, ritmo e
leitura do teclado/joystick no MAME4droid real são teste de Marcelo. A
versão SG6 não tem teste em hardware e o EMU1000 não renderiza SG6.

## Arquivos

- `src/octopus.c` — fonte C original (z88dk +mc1000), modo de jogo, IRQ
  própria, teclado direto da matriz AY (reg7 reescrito), desenho
  incremental sem flicker.
- `build.sh` — recompila os 6 builds e confere BSS_END < $4000.
- `tests/smoke_z80.py` — smoke Z80 sem pokes.
- `preview*.png` — 6 previews (jogo e título, nas três versões).
